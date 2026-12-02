# Historical component qualification

The archived mstan/m68k-recomp-core-candidate-20261124 snapshot
c16f305fc7ae78ddc729cf9053ce6247cb32258c recorded a standalone Windows native build
and 5 passing CTest cases against dedicated-core baseline
ddae973072ce7ec56407a89d1d7a3e6a94e1487e.

This preserves the extraction qualification record. It qualifies the component
contracts at that snapshot; it does not establish current system integration,
gameplay, audio quality or a performance improvement. Later changes require
their own validation.

The later SCC68070 reconciliation at cf9aaeb00318337142594b69f1821a797cba0f76
recorded positive and negative register-indexed table discovery checks and
353 BIOS/module output files matching the then-current CD-i profile
cd1e5e28dc26ec6a887197aac7eaaf8c8c870019. That historical comparison does
not qualify replacing the canonical generator: canonical PR #22 retained its
split-tail stack/return fix. Recovery retains that fix and portable file I/O
while carrying forward the missing discovery patterns.

The extraction also consolidated owner-authored architecture changes from
mstan/saturnllr branch deps/m68k-recomp-core at
d77705edbd81aeb9c0ecd322d57098d4c475b626. Consumer pins were unchanged.
