# Three AsciiString getters and GrantUpgradeCreateModuleData's destructor

Four bodies were matched under stand-in names. Their real names were already
pinned in `symbols.csv` at the link thunks (ILT) that the matched callers reach.
`tools/ilt_oracle.py check` tests each decorated name against retail's
incremental-link thunk table; all four are CONFIRMED (exact).

| Address | Old row | Real name | ILT | p_false |
|---|---|---|---|---|
| 0x001C2E20 | `dup_1c2e20` | `?getName@AttackPriorityInfo@@QBE?AVAsciiString@@XZ` | 0x00047AFF | 5.87e-04 |
| 0x001A6F60 | `?dup_001a6f60@@YAXXZ` | `?getPathLabel1@Waypoint@@QBE?AVAsciiString@@XZ` | 0x00041BB4 | 5.87e-04 |
| 0x000F9C30 | `dup_f9c30` | `?getName@Image@@QBE?AVAsciiString@@XZ` | 0x00047028 | 1.96e-04 |
| 0x0024FB30 | `??1Rva0024FB30@@QAE@XZ` | `??1GrantUpgradeCreateModuleData@@UAE@XZ` | 0x0003DEF1 | 9.13e-04 |

- The getters return an AsciiString member (32 bytes each): at +0x04 for
  AttackPriorityInfo and Image, at +0x50 for Waypoint. `dup_1c2e20` and
  `dup_f9c30` borrowed the bytes of `Rva00093F40StringAccessor::getString`.
- 0x001A6F60 borrowed `?getTextureBroken@TerrainRoadType@@QAE?AVAsciiString@@XZ`;
  the oracle CONTRADICTS that name at this address.
- 0x0024FB30 (67 bytes) destroys the string at +0x08 and stores Snapshot's table
  0x01073744. The matched scalar deleting destructor 0x0024FB00 calls ILT
  0x0003DEF1, which jumps to it. The matched constructor 0x0024FA80 places the
  upgrade name at +0x08. The protected spelling (`MAE`) is CONTRADICTED.
