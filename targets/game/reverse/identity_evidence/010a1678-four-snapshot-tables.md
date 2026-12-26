# The four-slot Snapshot tables of WeaponSet, AIGroup, TAiData and W3DShrubBuffer

All four classes derive from BFME's Snapshot, whose table 0x01073744 holds the
destructor and three pure slots in the order LoadPostProcess, GetSnapshotName,
DoXfer (Common/System/snapshot.h).

| table VA | RVA | was | now |
|---|---|---|---|
| 0x010A1678 | 0x001EACF0 | `??0Gen_001EACF0@@QAE@XZ` | `??0WeaponSet@@QAE@XZ` |
| | 0x001EAD40 | `??1WeaponSet@@QAE@XZ` | `??1WeaponSet@@UAE@XZ` |
| | 0x001EB0D0 | `??_GGen_dtor_001eb0d0@@UAEPAXI@Z` | `??_GWeaponSet@@UAEPAXI@Z` |
| | 0x001EB0B0 | `?Rva001EB0B0@@YAXXZ` | `?LoadPostProcess@WeaponSet@@MAEXXZ` |
| | 0x001EB0C0 | `?name@Rva001EB0C0Named@@QBEPBDXZ` | `?GetSnapshotName@WeaponSet@@MAEPBDXZ` |
| | 0x001EB5C0 | `?xfer@WeaponSet@@MAEXPAVXfer@@@Z` | `?DoXfer@WeaponSet@@MAEXAAVXfer@@@Z` |
| 0x01095F24 | 0x00151CF0 | `?loadPostProcess@AIGroup@@UAEXXZ` | `?LoadPostProcess@AIGroup@@UAEXXZ` |
| | 0x00151D00 | `?name@Rva00151D00Named@@QBEPBDXZ` | `?GetSnapshotName@AIGroup@@UAEPBDXZ` |
| | 0x001515C0 | `?xfer@AIGroup@@QAEXPAVXfer@@@Z` | `?DoXfer@AIGroup@@UAEXAAVXfer@@@Z` |
| 0x01095754 | 0x0014AD70 | `?loadPostProcess@TAiData@@UAEXXZ` | `?LoadPostProcess@TAiData@@UAEXXZ` |
| | 0x0014AD80 | `?name@Rva0014AD80Named@@QBEPBDXZ` | `?GetSnapshotName@TAiData@@UAEPBDXZ` |
| | 0x0014A6C0 | `?populateFromQuery@Rva0014A6C0Filler@@QAEXPAVBfmeQuery0014A6C0@@@Z` | `?DoXfer@TAiData@@UAEXAAVXfer@@@Z` |
| 0x01120F94 | 0x0071CF10 | `?reset@Rva0071CF10@@QAEXXZ` | `?LoadPostProcess@W3DShrubBuffer@@MAEXXZ` |
| | 0x007207E0 | `?get_007207e0@@YAPADXZ` | `?GetSnapshotName@W3DShrubBuffer@@MAEPBDXZ` |
| | 0x00721380 | `?xfer00721380@W3DShrubBuffer@@MAEXPAVXfer@@@Z` | `?DoXfer@W3DShrubBuffer@@MAEXAAVXfer@@@Z` |

BFME 1 target evidence:
- The matched constructors and destructors install the four tables. Slot 0 is the
  scalar deleting destructor; slots 1 to 3 route through the ILT to the bodies above.
- `tools/ilt_oracle.py check` returns CONFIRMED (exact) for every new name. For the
  other access level it returns CONTRADICTED, except LoadPostProcess@TAiData, where
  both fit and the public form follows its two siblings. It also contradicts the
  Zero Hour spellings loadPostProcess and xfer(Xfer *), and the non-virtual
  ??1WeaponSet.
- Slot 2 returns the literal class name in all four classes.
- W3DShrubBuffer::LoadPostProcess sets four flags at +0x1E1CCC, +0x1E1CCD, +0x1E1CD1
  and +0x1E391C, inside the object the matched constructor lays out.
