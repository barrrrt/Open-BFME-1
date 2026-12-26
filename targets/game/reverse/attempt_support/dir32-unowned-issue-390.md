# Full-gate DIR32 "unrecorded name" findings after issue #390: what is left

A local full gate on `f1c86134c0` (2026-12-26) matched 173524/173524 functions
and failed only DIR32 consistency, on 15 unrecorded names. Eleven were repaired in
the commit that adds this note. Four remain. Data rows, null relocations and
the no-op patch were not reached by that run.

## Left open

### 0x01127A34 `??_7AptPalantir@@6BSnapshot@@@`

Unit: `game/GameEngine/Source/GameClient/GUI/AptPalantirConstructor.cpp`.
Recorded stand-in: `??_7Rva0079D1D0AptPalantir@@6BSnapshot@@@`.

- Observed: slot 2 (0x00596950) returns the literal `Palantir` (VA 0x0110C314).
- Observed: the oracle CONTRADICTS `??_EAptPalantir@@W7AEPAXI@Z` and
  `??_EPalantir@@W7AEPAXI@Z` at slot 0 (0x0079D350), and both
  `??0AptPalantir@@QAE@XZ` and `??0Palantir@@QAE@XZ` at 0x0079D9F0.
- Slots 1 to 3 (0x00596940, 0x00596950, 0x005954E0) belong to the base class
  the unit calls `Rva00597FC0Client`; `LoadPostProcess`/`GetSnapshotName`/
  `DoXfer` under `AptPalantir` and `AptBackgroundRenderer` are all CONTRADICTED.
- The unit's Snapshot view has one slot, so its table is 4 bytes, not 16.
- Next step: the class name is unproven. Find it first; then the table needs
  the full four-slot Snapshot view before `add_data_match.py` can prove 16 B.

### 0x01083CFC `??_7Rva000CBA50@@6B@` and 0x01083D34 `??_7Rva000CBAF0@@6B@`

Unit: `game/GameEngine/Source/Common/RTS/PlayerConstructor.cpp` (`??0Player@@QAE@H@Z`).
Recorded stand-ins: `?R2Data01083CFC@@3HA`, `?Gen01083D34@@3HA`.

Observed, BFME 1 target evidence:

| table | slot | ILT | body | oracle-confirmed name (exact) |
|---|---|---|---|---|
| 0x01083CFC | 0 | 0x00035EB3 | 0x000CD500 | `??_GEnergy@@UAEPAXI@Z` |
| | 1 | 0x00003F99 | 0x000CBA70 | `?LoadPostProcess@Energy@@MAEXXZ` (`UAE` confirmed equally) |
| | 2 | 0x0002138C | 0x000CBA80 | `?GetSnapshotName@Energy@@MAEPBDXZ`, returns `Energy` |
| | 3 | 0x0001B43C | 0x000C7F80 | `?DoXfer@Energy@@MAEXAAVXfer@@@Z` |
| 0x01083D34 | 0 | 0x000033FA | 0x000CD560 | `??_GCommand@@UAEPAXI@Z` |
| | 1 | 0x00008891 | 0x000CBB20 | `?LoadPostProcess@Command@@MAEXXZ` |
| | 2 | 0x00017DD7 | 0x000CBB30 | `?GetSnapshotName@Command@@MAEPBDXZ`, returns `Command` |
| | 3 | 0x0002291C | 0x000C7C40 | `?DoXfer@Command@@MAEXAAVXfer@@@Z` |

Tried and ruled out: renaming the two classes in `PlayerConstructor.cpp`,
declaring the three slots, pinning all eight names and calling
`add_data_match.py --size 16`. It refuses: `relocation to TU-local
??_EEnergy@@UAEPAXI@Z cannot be placed` (slot 0 of a primary table is a weak
alias to the unit's own `??_G`). No primary vtable has a data row; the gate
owns one through a matched, non-generated deleting destructor of the class.

Next step, per table: write the 30-byte deleting destructor as real C++
(`??_GEnergy@@UAEPAXI@Z` replaces `??_GGen_dtor_000cd500@@UAEPAXI@Z` in
`game/gen_small/dtors_000.cpp`), move `R2ZeroingConstructors.cpp` and
`R3ScalarFieldConstructors.cpp` off the stand-ins, then
`dir32_record.py retire OLD --for NEW`, and only then rename the classes here.
Note `??0Energy@@QAE@XZ` is already a row at 0x00808880; reconcile it with the
constructor at 0x000CBA50 first.

### 0x011DFE5C `__TI1?AVXferException@@`

Units: `BfmeConv1912.cpp`, `NamedBits1CB730.cpp`, `RTS/ScoreKeeperXfer.cpp`,
`RTS/TeamFactory_xfer.cpp`, `RTS/Team_DoXfer.cpp`, `RTS/Team_loadPostProcess.cpp`
and possibly more. Not attempted: another seat held claims for "Reconcile
XferArray32 provider throws with their retail 0x011DFE5C owner" at the time.
Commit `0b0014c0aa` shows the accepted repair for one unit.
