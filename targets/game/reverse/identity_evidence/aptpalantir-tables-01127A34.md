# The tables at VA 0x01127A48 / 0x01127A34 and the class spelling that names them

## BFME 1 target evidence

The constructor at 0x0079D9F0 and the destructor at 0x0079D1D0 install the same
two tables: the primary at VA 0x01127A48 and the Snapshot secondary at VA
0x01127A34. `dir32_addresses.csv` records them as
`??_7Rva0079D1D0AptPalantir@@6BSubsystemInterface@@@` and
`??_7Rva0079D1D0AptPalantir@@6BSnapshot@@@`, the destructor unit's spelling.

The constructor unit spelled the class `AptPalantir`, which gave retail
0x01127A34 a second name no ledger row owns (issue #390 full gate). One table
has one name, so the constructor unit now uses the recorded spelling. Row names
are unchanged: `??0AptPalantir@@QAE@XZ` binds through `object-symbol=`, as
`??1AptPalantir@@UAE@XZ` already did.

## Why the spelling in the source is a placeholder, not `AptPalantir`

`tools/ilt_oracle.py check` contradicts the `AptPalantir` decorated names on
these bodies and confirms others:

| body | name tested | verdict |
|---|---|---|
| 0x0079D9F0 | `??0W3DPalantir@@QAE@XZ` | CONFIRMED, p_false 3.26e-04 |
| 0x0079D350 (Snapshot adjustor) | `??_EW3DPalantir@@W7AEPAXI@Z` | CONFIRMED, p_false 7.83e-04 |
| 0x0079D1D0 | `??1W3DPalantir@@UAE@XZ` (also MAE, QAE) | CONTRADICTED |
| 0x00597FC0 / 0x00596500 / 0x00597680 (base) | `Palantir` ctor / dtor / `??_G` | CONFIRMED exact |
| 0x00596950 (base Snapshot slot 2) | returns the literal `Palantir` (VA 0x0110C314) | |

So the derived class is probably `W3DPalantir` and the base `Palantir`, with
the destructor's access still unexplained. That is a lead for the name lane; no
row is renamed on it here. Until it lands, the address-derived spelling is the
honest one for the class in source, and it is the one retail's tables are
recorded under.
