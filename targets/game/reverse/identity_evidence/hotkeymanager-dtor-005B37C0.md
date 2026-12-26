# `??1HotKeyManager@@UAE@XZ` at RVA 0x005B37C0 (95 bytes)

The row was `??1S4Dtor005B37C0@@UAE@XZ`, an address-derived class placeholder
whose notes say "identity not recovered".

## BFME 1 target evidence

- `python3 tools/ilt_oracle.py check '??1HotKeyManager@@UAE@XZ' 0x005B37C0`:
  CONFIRMED, exact, p_false 1.96e-04.
- `symbols.csv` already pins `??1HotKeyManager@@UAE@XZ` at ILT 0x0003FFCB, the
  thunk that reaches this body.
- The retail vtable at VA 0x0110DE08 is recorded as `??_7HotKeyManager@@6B@`.
  Its slot 0 (ILT 0x00046F1A) reaches the matched row
  `??_GHotKeyManager@@UAEPAXI@Z` at 0x005B3AA0, and slot 4 reaches
  `?reset@HotKeyManager@@UAEXXZ` at 0x005B38D0. This destructor installs that
  same table, so its object referenced it as `??_7S4Dtor005B37C0@@6B@`, a name
  no ledger identity backs (full gate, DIR32 consistency).

## What changed

Only the class spelling in `S4TwoMemberDestructors.cpp`; the body, layout and
bytes are the ones already matched. `HotKey.cpp` keeps its Zero Hour body marked
`present-unmatched`.

## Known limits

The unit models only the two destructible members and the padding between
them. The members' real types (the hot-key maps) are not recovered here.
