# 0x0075A730 W3DRopeDraw complete destructor: protected MAE, not public UAE

`targets/game/reverse/functions.csv` rows 0x0075A730 (143B) as
`??1W3DRopeDraw@@UAE@XZ` (public virtual destructor). Retail's incremental-link
thunk table contradicts that decorated name and confirms
`??1W3DRopeDraw@@MAE@XZ` (protected virtual destructor) at the same address.

Evidence:

- `tools/ilt_oracle.py check '??1W3DRopeDraw@@MAE@XZ' 0x0075A730` reports
  CONFIRMED (exact, p_false=1.30e-04); `tools/ilt_oracle.py check
  '??1W3DRopeDraw@@UAE@XZ' 0x0075A730` reports CONTRADICTED (outside every
  window of the target's slots 9647:8017-8018).
- `tools/ilt_oracle.py repair` proposes
  `functions,0x0075A730,??1W3DRopeDraw@@UAE@XZ,??1W3DRopeDraw@@MAE@XZ,T1-access,6.52e-04,slot [9647]`.
- The scalar deleting destructor `??_GW3DRopeDraw@@MAEPAXI@Z` at 0x0075A960
  (30B) is protected MAE and ILT-CONFIRMED; it calls the complete destructor
  through ILT slot 0x0000CC70, which `symbols.csv` already pins as
  `??1W3DRopeDraw@@MAE@XZ`.
- The Zero Hour reference header
  `inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DRopeDraw.h`
  declares the class with `MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE`, whose
  expansion (`MEMORY_POOL_GLUE_WITHOUT_GCMP` in
  `inputs/reference/shims/sweep/Common/GameMemory.h`) opens with
  `protected: virtual ~ARGCLASS();` — the destructor is protected in the
  upstream declaration.

Repair: the TU-scoped class shim in
`game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DRopeDrawDestructorThunk.cpp`
declared the destructor under `public:`; moved to `protected:` to match retail
and the upstream macro. The competing `present-unmatched` destructor definition
in `game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DRopeDraw.cpp`
was removed so exactly one definition emits the body. The 143B body, the 30B
wrapper, the 136B constructor, and all relocations are unchanged.
