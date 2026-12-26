# Nine-slot SubsystemInterface tables: credits, display strings, CD manager

BFME's SubsystemInterface has nine virtual slots; Zero Hour's has six. Retail's
base table (VA 0x01141640) and every derived one below agree:

| Slot | Method | Body |
|---|---|---|
| 0 | deleting destructor | per class |
| 1 | init | per class |
| 2 | legend lookup | 0x009A1A50 |
| 3 | postProcessLoad | 0x00067930 |
| 4 | reset | per class |
| 5 | update | per class |
| 6 | unnamed; returns false, `ret 4` | 0x00067940 |
| 7 | draw, see 00711a40-rts2dscene-tables.md; `ret` | 0x009A16C0 |
| 8 | unnamed; `ret 4` | 0x009A16D0 |

Five units built the six-slot base, so their tables were not retail's:
CreditsManager 0x010F0D04, DisplayStringManager 0x010F1014,
W3DDisplayStringManager 0x0111FF1C, CDManager 0x01086210 and Win32CDManager
0x0111C950. With the nine-slot base every slot reaches retail's body.

The slots also name bodies that were matched under stand-ins.
`tools/ilt_oracle.py check` tests a decorated name against retail's
incremental-link thunk table; each name here is CONFIRMED (exact).

| Address | Old row | Real name | Slot |
|---|---|---|---|
| 0x0040C310 | `?load@CreditsManager@@QAE_NXZ` (CONTRADICTED) | `?load@CreditsManager@@UAE_NXZ` | CreditsManager 2 |
| 0x0040C600 | `?bfmeReset@Gen_0040C600@@QAEXXZ` | `?reset@CreditsManager@@UAEXXZ` | CreditsManager 4 |
| 0x00410260 | `?b_00410260@@YAXXZ` | `?init@DisplayStringManager@@UAEXXZ` | DisplayStringManager 1 |
| 0x00410270 | `?Rva00410270Noop@@YAXXZ` | `?reset@DisplayStringManager@@UAEXXZ` | DisplayStringManager 4 |
| 0x00410280 | `?dup_00410280@@YAXXZ` | `?update@DisplayStringManager@@UAEXXZ` | DisplayStringManager 5 |
| 0x00101C80 | `?invoke@Rva00101C80@@QAEXXZ` | `?driveCount@CDManager@@UAEHXZ` | CDManager 9 |
| 0x00101F20 | `?dup_00101f20@@YAXXZ` | `?getPath@CDDrive@@UAE?AVAsciiString@@XZ` | CDDrive 3 |
| 0x006BA440 | `??0Rva006BA440@@QAE@XZ` | `??0Win32CDDrive@@QAE@XZ` | - |
| 0x006BA460 | `??1Rva006BA460TailDtor@@UAE@XZ` | `??1Win32CDDrive@@UAE@XZ` | - |
| 0x006BA470 | `??0Rva006BA470@@QAE@XZ` | `??0Win32CDManager@@QAE@XZ` | - |
| 0x006BA490 | `??1Rva006BA490TailDtor@@UAE@XZ` | `??1Win32CDManager@@UAE@XZ` | - |
| 0x006BA5B0 | `??_GGen_dtor_006ba5b0@@UAEPAXI@Z` | `??_GWin32CDDrive@@UAEPAXI@Z` | Win32CDDrive 0 |
| 0x006BA5E0 | `??_GGen_dtor_006ba5e0@@UAEPAXI@Z` | `??_GWin32CDManager@@UAEPAXI@Z` | Win32CDManager 0 |
| 0x006BA720 | `?bfmeScanAK@BfmeScannerAK@@QAEXXZ` | `?init@Win32CDManager@@UAEXXZ` | Win32CDManager 1 |

Slot 2 of CreditsManager is `load`, not `loadIniFilesFromLegend`: the oracle
CONTRADICTS the latter at 0x0040C310.

Slots 6 to 8 keep names that only give the address or the slot. Their bodies are
now defined under the SubsystemInterface names the tables use, in place of
`?d_00067940@@YAXXZ`, `?method@Rva009A16C0@@UAEXXZ` and
`?method@Rva009A16D0@@UAEXI@Z`, so no unit needs an alias to reach them. The
oracle CONTRADICTS `rva00067940` at 0x00067940 (it is not retail's name) and
cannot test the other two, which have no thunk.

0x00067940 was written as a free `__stdcall stdcall_false(int)`. It is a virtual
member: every table above holds its thunk 0x00033497 in slot 6. It ignores `this`,
so the bytes cannot tell the two apart, but the tables do.

The stand-in for `Win32CDManager::init` declared its own string pair,
StringBaseNarrowAK and AsciiStringAK. The real body uses AsciiString, so both go
without a successor.

The two Win32 deleting destructors, 0x006BA5B0 and 0x006BA5E0, still have their
generated rows: `add_match` cannot follow the thunk its placeholder calls.

Open: 0x00101EB0 and 0x00102060 are rowed as DieModuleData's destructor pair. The
oracle CONTRADICTS both and CONFIRMS CDDrive's; CDDrive's table 0x01086258 holds
0x00102060. Other units still link against the DieModuleData names, so those rows
are left for a separate change and `??1CDDrive@@UAE@XZ` is only pinned.
