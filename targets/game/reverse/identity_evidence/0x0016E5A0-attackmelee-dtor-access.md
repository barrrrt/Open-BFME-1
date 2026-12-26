# AttackMeleeStateMachine destructor access: public UAE -> protected MAE

## Summary

Retail BFME 1.03 declares AttackMeleeStateMachine's destructor as **protected**
(`??1AttackMeleeStateMachine@@MAE@XZ` and `??_GAttackMeleeStateMachine@@MAEPAXI@Z`),
not public (`@@UAE@XZ` / `@@UAEPAXI@Z`). The ILT oracle confirms the protected
spellings and contradicts the public ones. This change de-macros the class in
AttackStateMachineDeletingDestructors.cpp into the friend-line pattern (as
already done for AttackContesterStateMachine in the same file), moves the
complete destructor body from the address-derived placeholder
`??1Rva0016AB50TailDtor@@UAE@XZ` to its proper class identity
`??1AttackMeleeStateMachine@@MAE@XZ` in VptrTailJumpDestructors.cpp, and
reconciles the constructor TU's class view.

## Native evidence

Verified against retail BFME 1.03 unpacked `lotrbfme.exe`. Addresses are RVAs;
image base is `0x00400000`.

* Constructor `0x00180EE0` (770 bytes, matched in
  AttackMeleeStateMachineCtor.cpp) installs vtable VA `0x010971D0`
  (RVA `0x00C971D0`).
* Vtable slot zero contains an ILT through `0x0003F67A` to the scalar-deleting
  destructor `0x0016E5A0` (30 bytes, matched).
* The scalar wrapper's +3 call reaches ILT `0x0000F349`, which routes to the
  complete destructor `0x0016AB50` (11 bytes, matched).
* The complete destructor re-seats vtable VA `0x010971D0` and tail-jumps
  through `0x00031D5E` to StateMachine's protected destructor `0x000A1130`.
* Slot 2 of the vtable routes to name getter `0x0016AB60`, whose bytes return
  the literal `AttackMeleeStateMachine`.

## ILT oracle results

```
??1AttackMeleeStateMachine@@MAE@XZ   @ ILT 0x0000F349: CONFIRMED  p_false=2.61e-04  (exact)
??_GAttackMeleeStateMachine@@MAEPAXI@Z @ ILT 0x0003F67A: CONFIRMED  p_false=2.61e-04  (G/E alias twin)
```

The oracle contradicts the public UAE spellings at the same addresses.

## Why the tool-only approach failed

w8 commit 383198e2052f440cade5f55f6b79d1f3a859a2ee documented that
`ilt_repair.py apply --kind tu-access` refused this class because the wrapper
TU (AttackStateMachineDeletingDestructors.cpp) declared the destructor through
the `PUBLIC_STATE_MACHINE_DTOR` macro with an inline public body, which
`edit_member` cannot rewrite. After the tool moved other class views, the macro
TU still emitted the UAE wrapper, so the scoped build failed with
"symbol not found in object: ??_G...@@MAEPAXI@Z".

Landing requires manual de-macroing into the friend-line pattern (documented in
docs/shape_levers.md, "A friend line lets a protected destructor stay protected
while the wrapper still emits", 2026-11-30) plus a proper home for the complete
destructor body under the proven class identity.

## Source changes

1. **AttackStateMachineDeletingDestructors.cpp**: `PUBLIC_STATE_MACHINE_DTOR(AttackMeleeStateMachine)`
   replaced with the friend-line pattern (class derived from StateMachine with
   `friend void forceAttackMeleeStateMachineDeletingDestructor();`, protected
   virtual destructor, out-of-class force function constructing a local value).
2. **AttackMeleeStateMachineCtor.cpp**: inline public `virtual ~AttackMeleeStateMachine() {}`
   changed to `protected: virtual ~AttackMeleeStateMachine();` (declaration only;
   the body lives in VptrTailJumpDestructors.cpp).
3. **VptrTailJumpDestructors.cpp**: `BFME_VPTR_TAIL_JUMP_DTOR(Rva0016AB50TailDtor, StateMachine)`
   replaced with a named `class AttackMeleeStateMachine` with protected
   destructor and out-of-class empty body, matching the AttackContesterStateMachine
   pattern already in the same file.

## Ledger changes

* functions.csv: `??1Rva0016AB50TailDtor@@UAE@XZ` (0x0016AB50, 11B) ->
  `??1AttackMeleeStateMachine@@MAE@XZ`; `??_GAttackMeleeStateMachine@@UAEPAXI@Z`
  (0x0016E5A0, 30B) -> `??_GAttackMeleeStateMachine@@MAEPAXI@Z`.
* symbols.csv: pin `??1AttackMeleeStateMachine@@UAE@XZ` at ILT `0x0000F349` ->
  `??1AttackMeleeStateMachine@@MAE@XZ`.
* dir32_addresses.csv: retire placeholder vtable spelling
  `??_7Rva0016AB50TailDtor@@6B@` at VA `0x010971D0` in favor of the existing
  `??_7AttackMeleeStateMachine@@6B@`.
* deleted_rows.csv: tombstones for the retired spellings.

Byte-matched delta: 0 (access-only renames of already-matched rows; the
complete destructor body keeps its exact 11 bytes and tail-jump).
