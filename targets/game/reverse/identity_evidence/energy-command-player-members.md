# Player's `Energy` and `Command` members: tables 0x01083CFC and 0x01083D34

## BFME 1 target evidence

`??0Player@@QAE@H@Z` (0x000DD980) constructs two Snapshot-derived members in
place and installs their tables. Each table has four ILT slots and a zero word
after it. `tools/ilt_oracle.py check` results, all exact:

| table | slot | ILT | body | confirmed name | p_false |
|---|---|---|---|---|---|
| 0x01083CFC | 0 | 0x00035EB3 | 0x000CD500 | `??_GEnergy@@UAEPAXI@Z` | 1.04e-03 |
| | 1 | 0x00003F99 | 0x000CBA70 | `?LoadPostProcess@Energy@@MAEXXZ` (`UAE` equally) | 8.48e-04 |
| | 2 | 0x0002138C | 0x000CBA80 | `?GetSnapshotName@Energy@@MAEPBDXZ` | 2.61e-04 |
| | 3 | 0x0001B43C | 0x000C7F80 | `?DoXfer@Energy@@MAEXAAVXfer@@@Z` | 4.57e-04 |
| 0x01083D34 | 0 | 0x000033FA | 0x000CD560 | `??_GCommand@@UAEPAXI@Z` | 1.44e-03 |
| | 1 | 0x00008891 | 0x000CBB20 | `?LoadPostProcess@Command@@MAEXXZ` | 3.91e-04 |
| | 2 | 0x00017DD7 | 0x000CBB30 | `?GetSnapshotName@Command@@MAEPBDXZ` | 3.26e-04 |
| | 3 | 0x0002291C | 0x000C7C40 | `?DoXfer@Command@@MAEXAAVXfer@@@Z` | 1.83e-03 |

Slot 2 of each returns a literal: VA 0x01083D10 reads `Energy`, VA 0x01083D48
reads `Command`.

Constructors and destructors, also exact:

| body | size | confirmed name | p_false |
|---|---|---|---|
| 0x000CBA50 | 20 | `??0Energy@@QAE@XZ` | 4.57e-04 |
| 0x000CBA90 | 7 | `??1Energy@@UAE@XZ` | 3.91e-04 |
| 0x000CBAF0 | 30 | `??0Command@@QAE@XZ` | 4.57e-04 |
| 0x000CBB40 | 7 | `??1Command@@UAE@XZ` | 9.13e-04 |

The deleting destructors 0x000CD500 and 0x000CD560 call those destructors
through ILT 0x0002E113 and 0x00048AA4.

## The earlier `??0Energy@@QAE@XZ` row at 0x00808880 is not Energy

That 32-byte body calls the base constructor 0x007E86B0, zeroes four dwords and
stores the table at VA 0x011296B0. Its source comment says the identification
"rests on that member count ... NOT on the vtable". Retail's table at 0x011296B0
has exactly one slot, and it is the matched deleting destructor
`??_GRva00808CB0LanGameEntry@@UAEPAXI@Z` (0x007E8E70). Retail was linked
without COMDAT folding, so one table means one class: the constructor at
0x00808880 builds that class. The oracle cannot test the body (it is not a thunk
target). The row is now `??0Rva00808CB0LanGameEntry@@QAE@XZ`; its bytes are
unchanged. `Rva00809E40FeslAdmission.cpp` and `Rva008038F0Sender.cpp` carried
the same wrong class name for that table and follow it.

## What landed, and what a gate refuses

Landed: `Command`'s constructor, destructor and deleting destructor as C++ in
`CommandLifetime000CBAF0.cpp`; the stand-in `?Gen01083D34@@3HA` is retired for
`??_7Command@@6B@`; `PlayerConstructor.cpp` names the member class `Command`.

Refused (false-reject, `dir32_record.py retire`): `??_7Energy@@6B@` is still
recorded at 0x011296B0. Moving it needs that record retired, and the guard
refuses twice over: a placeholder owner may not replace a descriptive name, and
the bare word `Energy` appears in other sources (`source_mentions`), which is
unavoidable for a real class name. Until the guard can retire a vtable name
whose table provably reaches another class's deleting destructor, the Energy
table keeps its recorded stand-in `?R2Data01083CFC@@3HA`; `PlayerConstructor.cpp`
now references that name instead of minting `??_7Rva000CBA50@@6B@`. The Energy
rows at 0x000CBA50, 0x000CBA90 and 0x000CD500 keep their placeholder names; the
confirmed names are in the table above for whoever lifts the refusal.

## Known limits

`LoadPostProcess@Energy` is confirmed with both `MAE` and `UAE`; protected is
used because slots 2 and 3 are confirmed protected only. `Command` is retail's
own spelling of the class; what the five fields mean is not recovered.
