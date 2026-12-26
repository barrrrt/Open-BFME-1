# CreateCrateDie wrapper note contradiction — handoff

## Summary

The functions.csv note for `??_GCreateCrateDie@@UAEPAXI@Z` (0x00253F60, 30B)
claims "class complete destructor 0x00379440". Retail call-chain evidence
proves this is wrong: the wrapper calls ILT 0x0004142A which routes to
0x00253D30, not 0x00379440.

## Retail evidence

`tools/callees.py 0x00253F60 30` output:
```
  0x4142a -> 0x253d30  x1  ?j_0004142a@@YAXXZ
  0x881eb0  x1  ??3@YAXPAX@Z
```

- ILT thunk 0x0004142A routes to RVA 0x00253D30 (VA 0x00653D30), which is
  `??1Rva00253D30NestedDtor@@UAE@XZ` (25B, matched, leaf function — 0 call
  targets per callees.py).
- Second call is `??3@YAXPAX@Z` (operator delete) at 0x881EB0.
- The wrapper does NOT call 0x00379440.

## The 0x00379440 row

`?findCrateTemplate@CrateSystem@@QBEPBVCrateTemplate@@VAsciiString@@@Z`
(323B, matched) is attempt-capped (5) and servable=False. Per assignment,
DO NOT reconstruct or edit its body. symbols.csv also carries a conflicting
`?b_00379440@@YAXXZ` gen-thunk-body pin at the same address.

## ILT oracle results

All tested names are CONTRADICTED at both addresses:

| Address | Name | Verdict |
|---------|------|---------|
| 0x00253F60 | `??_GCreateCrateDie@@UAEPAXI@Z` | CONTRADICTED (p=3.78e-03) |
| 0x00253F60 | `??_GGen_dtor_00253f60@@UAEPAXI@Z` | CONTRADICTED (p=3.78e-03) |
| 0x00253D30 | `??1Rva00253D30NestedDtor@@UAE@XZ` | CONTRADICTED (p=1.96e-04) |
| 0x00253D30 | `??1Gen_dtor_00253f60@@UAE@XZ` | CONTRADICTED (p=1.96e-04) |
| 0x00253D30 | `??1CreateCrateDie@@UAE@XZ` | CONTRADICTED (p=1.96e-04) |
| 0x00253E70 | `??0CreateCrateDie@@QAE@PAVThing@@PBVModuleData@@@Z` | CONFIRMED (p=1.17e-03) |

The ILT repair proposal (`tools/ilt_oracle.py repair`) contains no entries
for any of these addresses — the oracle has no safe rename to propose.

## Why no mechanical fix was attempted

1. The wrong note lives in functions.csv (a gate-read file; never edited by
   hand). add_match.py replaces entire rows, not individual note fields.
2. The findCrateTemplate row at 0x00379440 is attempt-capped and
   servable=False — touching it is forbidden.
3. All three RVAs (wrapper 0x00253F60, constructor 0x00253E70, nested
   0x00253D30) are already matched. No genuinely unmatched destructor row
   exists here for a byte gain.
4. NestedInlineDestructors.cpp explicitly states "IDENTITY IS NOT
   RECOVERED. Every name is derived from an address." The Rva00253D30
   placeholder is intentional.
5. symbols.csv carries conflicting gen-thunk-body pins (`?b_00253d30@@YAXXZ`,
   `?b_00379440@@YAXXZ`) and a gen-dtor pin (`??1Gen_dtor_00253f60@@UAE@XZ`
   at ILT 0x0004142A) that would need separate cleanup.

## Recommended next steps

1. The wrapper note in functions.csv should be corrected to reference
   0x00253D30 (via ILT 0x0004142A) instead of 0x00379440. This needs a
   tool that can edit a row's notes field without replacing the row.
2. The ILT oracle contradictions on the wrapper and nested destructor names
   need deeper investigation — possibly the vtable slot layout for
   CreateCrateDie needs class_contract analysis.
3. The conflicting gen-thunk-body pins in symbols.csv should be cleaned up
   through the normal pin tools.
