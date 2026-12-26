# beginSlowDeath ZH-duplicate removal: EH proof and remaining prerequisite

Date: 2026-12-26
Worker: w2 (mistral-5-0-flash)
Target: ?beginSlowDeath@SlowDeathBehavior@@UAEXPBVDamageInfo@@@Z at 0x00209BB0, 1151B

## EH proof for uw_00c0c1a0 (0x00C0C1A0, 14B) — PROVEN

`tools/eh_info.py 0x00209BB0` reads the retail FuncInfo at 0x00DFABCC directly
from the image. The unwind map has three states:

- state 0 -> -1: no cleanup
- state 1 -> 0: no cleanup
- state 2 -> -1: cleanup RVA **0x00C0C1A0**

The cleanup body at 0x00C0C1A0 is:
```
mov eax, dword ptr [0x12EF8FC]
and eax, 0xFFFFFFFE
mov dword ptr [0x12EF8FC], eax
ret
```

This is the guard-variable cleanup for the function-local static
`key_SlavedUpdate` in the retail beginSlowDeath body. The FuncInfo→unwind-map
chain is raw retail EH metadata, not adjacency inference. The prior session's
hypothesis that 0x00C0C1A0 might belong to the nearby SlowDeathBehaviorModuleData
dtor funclets (0x00C0C0EE/0x00C0C106) is **refuted**: the EH tables bind it to
parent 0x00209BB0 exclusively.

## Retail TU emits byte-identical funclet

`SlowDeathBehavior_beginSlowDeath.cpp` compiles to an object whose `$L5297`
label is byte-identical to retail's 0x00C0C1A0 (14 bytes, same opcodes; only
the guard-variable DIR32 relocation differs, as expected). The retail TU's
guard symbol is `?$S4@?CH@??beginSlowDeath@SlowDeathBehavior@@UAEXPBVDamageInfo@@@Z@4IA`.

The funclet row can be rehomed from SlowDeathBehavior.cpp to
SlowDeathBehavior_beginSlowDeath.cpp (object-symbol $L71644 → $L5297) via
add_match/eh_state_pins.

## Gen-alias ?dup_007b7d60 (setExtraFriction, 0x007B7D60, 10B) — rehomable

Retail bytes at 0x007B7D60: `8b 44 24 04 89 41 7c c2 04 00`
(`mov eax,[esp+4]; mov [ecx+0x7C],eax; ret 4`).

Both SlowDeathBehavior.cpp and Locomotor.cpp emit byte-identical COMDATs for
`?setExtraFriction@PhysicsBehavior@@QAEXM@Z`. The gen-alias can be rehomed to
Locomotor.cpp.

## Gen-alias ?dup_007b7d80 (setExtraBounciness, 0x007B7D80, 10B) — NO HOME

Retail bytes at 0x007B7D80: `8b 44 24 04 89 41 78 c2 04 00`
(`mov eax,[esp+4]; mov [ecx+0x78],eax; ret 4`).

Only SlowDeathBehavior.cpp emits this COMDAT (from the beginSlowDeath body at
lines 433-434). ObjectCreationList.cpp calls `setExtraBounciness` at line 1174
but its object does NOT emit the COMDAT — the call is inlined or resolved
differently via that TU's headers. Locomotor.cpp does not call the method at
all. No alternative emitter exists in the current build.

The names `setExtraFriction`/`setExtraBounciness` for PhysicsBehavior were
previously retired as unproven identities (see deleted_rows.csv entries for
0x000AF9D0 and 0x0018F307, and name_corrections.json). The gen-alias rows
still carry these as object-symbols.

## Remaining prerequisite

A verified home for `?dup_007b7d80` (0x007B7D80, 10B,
object-symbol=?setExtraBounciness@PhysicsBehavior@@QAEXM@Z). Options:

1. Find or create a TU that emits a byte-identical COMDAT for this symbol
   (e.g. fix ObjectCreationList.cpp's header so the call emits the COMDAT
   instead of inlining).
2. Prove the retail body at 0x007B7D80 belongs to a different identity and
   re-row it under that identity via the normal evidence process.
3. Establish the correct PhysicsBehavior member name for the +0x78 float
   setter via naming evidence, then land a clean-C++ definition in the
   PhysicsBehavior TU.

Until one of these lands, the ZH beginSlowDeath body at
SlowDeathBehavior.cpp:343 must NOT be removed.

## w2 follow-up: independent twin home and remaining +0x7C blocker

The earlier same-name emitter search was too narrow. This follow-up checked the
retail ILT windows, all retail occurrences of both exact 10-byte patterns, and
the current COFF emitters. It supersedes the earlier proposed reused
`setExtraFriction`/`setExtraBounciness` homes; it does not rename either
`?dup_` target.

### The retired PhysicsBehavior spellings are contradicted

`tools/name_oracle.py --class PhysicsBehavior --offset 0x78` and `--offset 0x7C`
report no BFME-witnessed layout. Their Zero Hour `m_extraBounciness` and
`m_extraFriction` output is only a hint. The matched BFME constructor in
`PhysicsBehaviorConstructor.cpp` instead documents the compact 0x60-byte BFME
layout, so the Zero Hour fields cannot simply be inherited at +0x78/+0x7C.

The ILT oracle returns CONTRADICTED for
`?setExtraFriction@PhysicsBehavior@@QAEXM@Z` at thunk 0x000299B5 / body
0x007B7D60 (slot 33264, window 20645-20656), and for
`?setExtraBounciness@PhysicsBehavior@@QAEXM@Z` at thunk 0x0001A2E9 / body
0x007B7D80 (slot 20628, window 13934-13938). Thus those spellings were not
reused.

With VA = RVA + 0x400000, raw retail scans find no branch or absolute reference
to either target ILT (VA 0x004299B5 and 0x0041A2E9). Each body has only its own
ILT jump and no absolute reference (VA 0x00BB7D60 and 0x00BB7D80). There is
therefore no caller or vtable evidence for a semantic target identity.

The exact +0x7C pattern occurs only at 0x007B7D60 and 0x0018F307. The latter is
the already-retired +7 interior tail of the 17-byte body at 0x0018F300, not a
separate function or valid home. Current objects provide no independent
BFME-proven +0x7C emitter: Locomotor.cpp repeats only the contradicted
`setExtraFriction` spelling, and the WW3D2 `Set_Native_Screen_Size` copies in
the ZH spike objects use a different layout and are not BFME identity proof.

### +0x78 has an independent byte-twin home, not a target rename

The exact +0x78 pattern occurs at 0x000AF9D0, 0x006CF990 and 0x007B7D80.
The middle body is independently matched as
`?Set_Native_Screen_Size@RenderObjClass@@UAEXM@Z` from
`game/GameEngineDevice/Source/W3DDevice/GameClient/BaseHeightMap.cpp`, vtable
slot 124. Its own ILT slot 0x000432E8 is CONFIRMED by the oracle, and its
scoped build passes. The oracle CONTRADICTED that name at the target thunk
0x0001A2E9, so the target remains `?dup_007b7d80@@YAXXZ`; `Set_Native_Screen_Size`
is only the object-symbol of a byte-identical gen-alias emitter.

`add_match.py --replace-existing` rehomed `?dup_007b7d80` to BaseHeightMap.cpp
with that emitter and verified all 94 rows in the TU. This resolves the earlier
"no alternative emitter" result without claiming that the target is a
RenderObjClass method.

### Funclet rehome proved by EH state

`add_match.py --replace-existing` moved `uw_00c0c1a0` to
`SlowDeathBehavior_beginSlowDeath.cpp`, initially retaining stale `$L71644` so
no label was hand-written. `tools/eh_state_pins.py --fix --model
mistral-5-0-flash` then wrote `$L5297` and byte-verified the TU. The following
read-only run reports `proven unique`: retail FuncInfo 0x00DFABCC state 2 binds
the action to `$L5297`, with the expected guard-variable DIR32. The matched
1151-byte parent body was not edited.

### What remains blocked

`?dup_007b7d60` at 0x007B7D60 remains in SlowDeathBehavior.cpp. No independent
name, retail caller, valid second retail function twin, or evidence-backed
alternative current emitter establishes a new home. Consequently not every
dependent row has a verified home and the ZH `beginSlowDeath` definition at
SlowDeathBehavior.cpp:343 remains in place. The duplicate-link blocker is not
claimed as fixed.

Donor review used clean official checkouts open-bfme-2
e2e99959950e6eebfe1ced5663aa05de320afc52 and bfme2-rebuild
d4b755ce67119375ac0f7d1961fd510738682628. In particular,
`bfme2-rebuild/src/unk/O000EFB3E.cpp` marks the PhysicsBehavior spellings as
invented/hypotheses, and `open-bfme-2/Code/Libraries/Source/WWVegas/WW3D2/distlod.cpp`
discusses NativeScreenSize layout differences. These are leads only; no donor
name, address, layout, or ledger row was imported as BFME proof.

### Verification and measured delta

The final scoped build of SlowDeathBehavior.cpp,
SlowDeathBehavior_beginSlowDeath.cpp, Locomotor.cpp, ObjectCreationList.cpp and
BaseHeightMap.cpp passes 213/213 matched rows, with DIR32, string/constant
reference and body-guard checks green. The target-only EH run passes `proven
unique`. The combined SlowDeath EH run still reports the pre-existing unrelated
`uw_00c0bfb0` stale label (`$L70668` -> `$L71658`), unchanged from the baseline
report; it is not part of this repair. `check_csv.py` and
`pin_consistency.py --check` pass. `one_identity.py --list` contains none of the
three target RVAs or the retired/emitter names.

Census-only and current `link_check.py` runs over the same five TUs both report
0 of 5 linking and LINKED 0 -> 0 bytes, with the same beginSlowDeath duplicate.
The current preview additionally reports UNKNOWN because 23,004 ledger objects
are new or changed since the old census; no linking improvement is claimed and
the census was not refreshed.

`tools/progress.py origin/master` measures +0 bytes for BYTE-MATCHED, GAME CODE
C++, LINKING and LINKED. The rows remain gen-alias/gen-funclet; this is two
verified rehomes plus one EH label proof, not a fictitious +14/+20-byte gain or
a conversion to authored C++.
