# Stuck-function derivation loop

When a function has byte-exact donor C but still will not land (audit
mismatch, unresolved data symbol, missing callee), run this loop before
giving up:

1. **Build the packet** with `build/crossport/stuck_packet.py FUNC`:
   - RAC4 name, program, place, size;
   - donor repo/ident and candidate path;
   - every relocation in the compiled candidate object (offset, type, symbol)
     and the disc instruction word at each offset;
   - the last audit failure message.
2. **Ask the web** (Google results via the agent's web search, or a
   subagent when a different model is wanted) with the packet's
   `QUERY:` line. Look for:
   - another decomp (rac1/rac2/rac3, other levels) that names the data
     symbol or the missing callee;
   - the symbol's canonical RAC4 name in `config/pal/data_symbols.tsv` or
     `symbol_addrs` style lists;
   - struct-offset notes for Moby/Player/weapon structs.
3. **Apply** the finding: rename the extern, add the declaration, or fix the
   address, then re-run `unlock_bulk` / `audit_pal_relocs` as usual. The
   relocation audit stays the gate; a wrong finding fails closed.

Functions that exhaust the loop stay in `build/crossport/stuck_functions.md`
and on the reservation issue's blocklist notes.