# GameClient Snapshot table at VA 0x010F37DC and `?LoadPostProcess@GameClient@@MAEXXZ`

## BFME 1 target evidence

The 16-byte table at VA 0x010F37DC is followed by a zero word. The GameClient
constructor 0x00433340 and destructor 0x00431380 install it at `this+8`. Its
four slots are ILT thunks:

| slot | ILT | body | `tools/ilt_oracle.py check` |
|---|---|---|---|
| 0 | 0x00049A8A | 0x004318F0 (`sub ecx,8; jmp`) | `??_EGameClient@@W7AEPAXI@Z` CONFIRMED exact, p_false 3.13e-03 |
| 1 | 0x000115EA | 0x00430540 | `?LoadPostProcess@GameClient@@MAEXXZ` CONFIRMED exact, p_false 2.61e-04 |
| 2 | 0x00047F6E | 0x004318E0 (`mov eax,0x010F38CC; ret`) | `?GetSnapshotName@GameClient@@MAEPBDXZ` CONFIRMED exact, p_false 1.76e-03 |
| 3 | 0x00020B4E | 0x00432010 | `?DoXfer@GameClient@@MAEXAAVXfer@@@Z` CONFIRMED exact, p_false 1.30e-04 |

The oracle CONTRADICTS the earlier row name `?loadPostProcess@GameClient@@MAEXXZ`
(lower-case, the Zero Hour spelling) at 0x00430540, and CONTRADICTS public
access (`UAE`) for slots 1 to 3.

## What changed

- The row at 0x00430540 takes the confirmed spelling; its body is unchanged.
- The constructor and destructor units declared Zero Hour's Snapshot
  (`crc`, `xfer`, `loadPostProcess`). They now declare BFME's slot order from
  `game/GameEngine/Source/Common/System/snapshot.h` with the three protected
  GameClient overrides, so the table they emit names retail's slots.
- Slots 0 and 2 are pinned; slots 1 and 3 are matched rows.

## Known limits

`GameClient.cpp` (the Zero Hour-derived unit) still declares its own class
view and was not changed. The rows at 0x004318F0 and 0x004318E0 keep their
address-derived placeholder names.
