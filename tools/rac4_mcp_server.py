#!/usr/bin/env python3
"""Strata AI MCP server for rac4-decomp: exposes the decomp agent tools and
the PS2 GS texture diagnostics over stdio JSON-RPC 2.0.

Register with tools/install_decomp_agent.py, or point an MCP client at:
  command: python  args: [tools/rac4_mcp_server.py]
  env: RAC4_REPO_ROOT=<repo root>
"""
import json
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from decomp_agent_tool import Rac4DecompTool

REPO_ROOT = os.environ.get("RAC4_REPO_ROOT", str(Path(__file__).resolve().parents[1]))
tool = Rac4DecompTool(REPO_ROOT)

TOOLS_SCHEMA = [
    {
        "name": "rac4_discover_unmatched",
        "description": "List unmatched Ratchet: Deadlocked functions sorted smallest-first.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "max_bytes": {"type": "integer", "default": 256},
                "with_c": {"type": "boolean", "default": False,
                           "description": "Also list .c near-misses in nonmatching/."},
            },
        },
    },
    {
        "name": "rac4_decode_function",
        "description": "Decode spimdisasm raw .word R5900 assembly, resolve symbols, and return m2c + surrounding C context.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "func_name": {"type": "string"},
                "s_file_rel": {"type": "string"},
            },
            "required": ["func_name", "s_file_rel"],
        },
    },
    {
        "name": "rac4_verify_c_candidate",
        "description": "Compile C code with the repo toolchain and check byte-for-byte match via tools/try_func.py.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "func_name": {"type": "string"},
                "s_file_rel": {"type": "string"},
                "c_code": {"type": "string"},
            },
            "required": ["func_name", "s_file_rel", "c_code"],
        },
    },
    {
        "name": "rac4_promote_and_commit",
        "description": "Promote a 100% matched function out of nonmatching/ and commit on a feature branch when 10+ are staged.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "func_name": {"type": "string"},
                "s_file_rel": {"type": "string"},
                "auto_commit": {"type": "boolean", "default": True},
                "auto_branch": {"type": "boolean", "default": True},
            },
            "required": ["func_name", "s_file_rel"],
        },
    },
    {
        "name": "rac4_scan_textures",
        "description": "Scan symbol_addrs.txt and C source for PS2 GS texture descriptors, TBP/CBP addresses, and null handles.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "scan_dir_rel": {"type": "string", "default": "src"},
            },
        },
    },
    {
        "name": "rac4_lookup_struct",
        "description": "Search include/**/*.h structs by struct name (e.g. Moby) or hex byte offset (e.g. 0x10).",
        "inputSchema": {
            "type": "object",
            "properties": {
                "query": {"type": "string", "description": "Struct name or hex offset (e.g. '0x10' or 'Moby')"}
            },
            "required": ["query"],
        },
    },
    {
        "name": "rac4_decode_ps2_texture",
        "description": "Decode raw PS2 GS texture binary (PSMCT32, PSMT8 with CSM1 CLUT unswizzle, PSMT4) into a preview PPM image.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "bin_path_rel": {"type": "string"},
                "width": {"type": "integer"},
                "height": {"type": "integer"},
                "psm": {"type": "string", "enum": ["PSMCT32", "PSMT8", "PSMT4"], "default": "PSMCT32"},
                "offset": {"type": "integer", "default": 0},
                "clut_offset": {"type": "integer", "default": -1},
            },
            "required": ["bin_path_rel", "width", "height"],
        },
    },
]


def handle_tool_call(name: str, args: dict) -> str:
    if name == "rac4_discover_unmatched":
        items = tool.discover_unmatched(int(args.get("max_bytes", 256)),
                                        with_c=bool(args.get("with_c", False)))
        return json.dumps(items[:40], indent=2)

    if name == "rac4_decode_function":
        func_name = args["func_name"]
        s_file_rel = args["s_file_rel"]
        decoded = tool.decode_s_file(s_file_rel)
        c_path = tool.find_target_c_file(func_name, s_file_rel)
        decoded["target_c_file"] = str(c_path.relative_to(tool.repo_root))
        decoded["c_context"] = tool.extract_local_c_context(c_path, func_name)
        return json.dumps(decoded, indent=2)

    if name == "rac4_verify_c_candidate":
        func_name = args["func_name"]
        s_file_rel = args["s_file_rel"]
        c_path = tool.find_target_c_file(func_name, s_file_rel)
        res = tool.verify_c_candidate(func_name, c_path, args["c_code"])
        return json.dumps(res, indent=2)

    if name == "rac4_promote_and_commit":
        msg = tool.promote_function(args["func_name"], args["s_file_rel"])
        if args.get("auto_commit", True) and tool.get_staged_count() >= 10:
            msg += "\n" + tool.batch_commit(min_batch_size=10, force=False,
                                            auto_branch=args.get("auto_branch", True))
        return msg

    if name == "rac4_lookup_struct":
        return json.dumps(tool.lookup_struct_offset(args["query"]), indent=2)

    if name == "rac4_scan_textures":
        items = tool.scan_texture_mappings(args.get("scan_dir_rel", "src"))
        return json.dumps(items[:80], indent=2)

    if name == "rac4_decode_ps2_texture":
        res = tool.decode_ps2_texture_to_ppm(
            args["bin_path_rel"], int(args["width"]), int(args["height"]),
            args.get("psm", "PSMCT32"), int(args.get("offset", 0)),
            int(args.get("clut_offset", -1)))
        return json.dumps(res, indent=2)

    raise ValueError(f"Unknown tool: {name}")


def send_response(req_id, result=None, error=None):
    payload = {"jsonrpc": "2.0", "id": req_id}
    if error is not None:
        payload["error"] = {"code": -32603, "message": str(error)}
    else:
        payload["result"] = result
    sys.stdout.write(json.dumps(payload) + "\n")
    sys.stdout.flush()


def main():
    for line in sys.stdin:
        line = line.strip()
        if not line:
            continue
        try:
            msg = json.loads(line)
        except json.JSONDecodeError:
            continue

        req_id = msg.get("id")
        method = msg.get("method")
        params = msg.get("params", {})

        if method == "initialize":
            send_response(req_id, {
                "protocolVersion": "2024-11-05",
                "capabilities": {"tools": {}},
                "serverInfo": {"name": "rac4-decomp-mcp", "version": "1.1.0"},
            })
        elif method == "notifications/initialized":
            continue
        elif method == "tools/list":
            send_response(req_id, {"tools": TOOLS_SCHEMA})
        elif method == "tools/call":
            try:
                text_out = handle_tool_call(params["name"], params.get("arguments", {}))
                send_response(req_id, {"content": [{"type": "text", "text": text_out}]})
            except Exception as exc:
                send_response(req_id, error=exc)
        elif req_id is not None:
            send_response(req_id, error=f"Unsupported method: {method}")


if __name__ == "__main__":
    main()