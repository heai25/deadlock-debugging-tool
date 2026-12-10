#!/usr/bin/env python3
"""Bootstrap the RAC4 decomp agent: check tools, set the repo-local git author
identity, and register the rac4-decomp MCP server with Strata AI.

Run: python tools/install_decomp_agent.py [--github heai25] [--email ...]
"""
import argparse
import getpass
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path


def main():
    parser = argparse.ArgumentParser(description="Bootstrap RAC4 Decomp AI Agent & Strata MCP Server")
    parser.add_argument("--github", default="", help="GitHub username (defaults to machine git config / OS user)")
    parser.add_argument("--email", default="", help="Git author email")
    parser.add_argument("--strata-config", default=str(Path.home() / ".strata" / "mcp_servers.json"))
    args = parser.parse_args()

    repo_root = Path(__file__).resolve().parents[1]
    mcp_script = repo_root / "tools" / "rac4_mcp_server.py"

    print("=== 1. Checking Toolchain ===")
    for bin_name in (sys.executable, "mips64r5900el-ps2-elf-objdump", "m2c", "git"):
        path = shutil.which(bin_name)
        status = f"OK ({path})" if path else "MISSING (optional for m2c/objdump; required for git)"
        print(f"  {bin_name:35s}: {status}")

    print("\n=== 2. Configuring Local Contributor Identity ===")
    cur_name = subprocess.run(["git", "config", "user.name"], cwd=repo_root,
                              capture_output=True, text=True).stdout.strip()
    cur_email = subprocess.run(["git", "config", "user.email"], cwd=repo_root,
                               capture_output=True, text=True).stdout.strip()
    final_name = args.github.strip() or cur_name or os.environ.get("GITHUB_USER", "") or getpass.getuser()
    final_email = args.email.strip() or cur_email or f"{final_name}@https://github.com"
    subprocess.run(["git", "config", "--local", "user.name", final_name], cwd=repo_root, check=True)
    subprocess.run(["git", "config", "--local", "user.email", final_email], cwd=repo_root, check=True)
    print(f"  Repo local author set to: {final_name} <{final_email}>")

    print("\n=== 3. Registering Strata MCP Server ===")
    cfg_path = Path(args.strata_config)
    cfg_path.parent.mkdir(parents=True, exist_ok=True)
    cfg = {"mcpServers": {}}
    if cfg_path.exists():
        try:
            cfg = json.loads(cfg_path.read_text(encoding="utf-8"))
            cfg.setdefault("mcpServers", {})
        except json.JSONDecodeError:
            pass
    cfg["mcpServers"]["rac4-decomp"] = {
        "command": sys.executable,
        "args": [str(mcp_script)],
        "env": {
            "RAC4_REPO_ROOT": str(repo_root),
            "PYTHONUNBUFFERED": "1",
        },
    }
    cfg_path.write_text(json.dumps(cfg, indent=2), encoding="utf-8")
    print(f"  Wrote rac4-decomp MCP entry to: {cfg_path}")
    print("\nSetup complete! Launch OpenRAC or Strata AI to begin matching.")


if __name__ == "__main__":
    main()