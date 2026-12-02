# Provenance

The author-owned frontend originated in `segagenesisrecomp`. CD-i copied the
frontend from `segagenesisrecomp` commit `5aa0c4f` on 2026-05-28 and developed
SCC68070/OS-9 behavior independently afterward.

This repository was seeded on 2026-07-17 from:

- Genesis profile: `segagenesisrecomp` commit `cb1a686`.
- SCC68070 profile: `cdirecomp` commit `09136eb`.
- Common annotations: byte-identical in both consumers at extraction.
- Common decoder/validator: the CD-i superset, which adds validated MOVEC
  decoding required by SCC68070 while retaining the shared 68000 instruction
  set.

The clean-room sources are copyright Matthew Stan and licensed under the
included PolyForm Noncommercial License 1.0.0. No Clown68000/ClownMDEmu or
CeDImu source is included.

# Archived extraction candidate

Candidate: mstan/m68k-recomp-core-candidate-20261124.
Root snapshot: c16f305fc7ae78ddc729cf9053ce6247cb32258c.

The candidate is fully absorbed or superseded as of
8bf3c13fdd57345d8b932a8b7d9f15bf0e824957. QUALIFICATION.md retains its
historical extraction and SCC68070 discovery qualification records.
The register-indexed table discovery from cf9aaeb00318337142594b69f1821a797cba0f76
is retained by 5ba04a5f5e01ec8129f13da677dc4adb481ec0f5; OS-9 callback discovery
from fcc490ffb8ea1627841f55f767c600694779ca67 and library-return discovery from
ed3422e8fa91601e7e358d31c00bce469b33af46 are retained by
0465b2c3773aa30509e59aef856043176ff303bf and
3aade65476822253373337bee7bd1c693a7d5984 respectively.

The original-profile reversions in 4335c8d158c6cd881598675d623dd3fe3e1f84da
and cf9aaeb are superseded by the canonical SCC68070 split-tail stack/return
handling and portable file I/O. Shared bound-block execution and inline native
retirement remain as integrated by canonical PR #22. The whole repository is
licensed under PolyForm Noncommercial 1.0.0, as established on canonical main.

