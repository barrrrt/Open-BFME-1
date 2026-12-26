# LivingWorldLogic Snapshot table at VA 0x010EDBC8

## BFME 1 target evidence

The 16-byte table at VA 0x010EDBC8 is followed by a zero word. The
LivingWorldLogic constructor 0x003C2FC0 and destructor 0x003C31D0 install it
at `this+8`. Its four slots are ILT thunks:

| slot | ILT | body | `tools/ilt_oracle.py check` |
|---|---|---|---|
| 0 | 0x00035247 | 0x003C31C0 (`sub ecx,8; jmp`) | `??_ELivingWorldLogic@@W7AEPAXI@Z` CONFIRMED exact, p_false 9.13e-04 |
| 1 | 0x0003478E | 0x003BFC20 | `?LoadPostProcess@LivingWorldLogic@@UAEXXZ` CONFIRMED exact, p_false 4.57e-04 |
| 2 | 0x0001278D | 0x003C31B0 (`mov eax,0x010EDC08; ret`) | `?GetSnapshotName@LivingWorldLogic@@UAEPBDXZ` CONFIRMED exact, p_false 1.04e-03 |
| 3 | 0x0000FDBC | 0x003C4490 | `?DoXfer@LivingWorldLogic@@UAEXAAVXfer@@@Z` CONFIRMED exact, p_false 8.48e-04 |

The literal at VA 0x010EDC08 reads `LivingWorldLogic`. The oracle CONTRADICTS
protected access (`MAE`) for slots 1 to 3.

## What changed

- Slot 2's body is written as `LivingWorldLogic::GetSnapshotName` in
  `LivingWorldLogicGetSnapshotName.cpp`; it replaces the address-named getter
  `?name@Rva003C31B0Named@@QBEPBDXZ`.
- Slots 0 and 1 are pinned; slot 3 was already a matched row.
- `add_data_match.py` proves the table from the constructor unit.

## Known limits

Slot 2's oracle confidence alone (1.04e-03) is just short of the pin gate's
0.001 bar; the identity rests on that together with the table position and
the literal. The rows at 0x003C31C0 and 0x003BFC20 keep their address-derived
names beside the two pins.
