# `?getModuleNameKey@W3DPropDraw@@UBE?AW4NameKeyType@@XZ` at RVA 0x007593C0 (104 bytes)

The row at 0x007593C0 was `?dup_007593c0@@YAXXZ`, built from
`W3DPropDraw.cpp`'s pool getter through `object-symbol=` (a Zero Hour twin
that matches with relocations masked). The name itself sat on an alias row at
0x0027F130, the shared pool-glue body.

## BFME 1 target evidence

- `python3 tools/ilt_oracle.py check '?getModuleNameKey@W3DPropDraw@@UBE?AW4NameKeyType@@XZ' 0x007593C0`:
  CONFIRMED, exact, p_false 7.83e-04.
- The same check for `?getClassMemoryPool@W3DPropDraw@@CAPAVMemoryPool@@XZ` is
  CONTRADICTED at 0x007593C0 and at 0x0027F130.
- The body pushes the literal at VA 0x0111D214, which reads `W3DPropDraw`,
  and calls through to the name-key generator, then stores the static at
  VA 0x01304BC8 under the guard word at VA 0x01304BCC.
- Placement: the body sits between `??1W3DPropDraw@@MAE@XZ` (0x00759350) and
  `??_GW3DPropDraw@@MAEPAXI@Z` (0x00759530), where the sibling class has
  `?getModuleNameKey@W3DQuadrupedDraw@@UBE?AW4NameKeyType@@XZ` (0x007597B0,
  104 bytes, same shape).

## What changed

The body is written in `ModuleNameKeys_02.cpp` beside its siblings, and the
name's row moves from the 0x0027F130 alias to 0x007593C0. The full gate had
refused the old unit's guard name
`?$S18@?1??getClassMemoryPool@W3DPropDraw@@CAPAVMemoryPool@@XZ@4IA` at
VA 0x01304BCC, which was the wrong function's guard.

## Known limits

`W3DPropDraw.cpp` still compiles its Zero Hour pool getter; no row builds
from it now. The other alias rows at 0x0027F130 were not reviewed.
