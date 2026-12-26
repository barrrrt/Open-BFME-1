# LockWeaponCreate EH funclet codegen mismatch — blocked (MSVC 7.1 funclet inliner)

## Target

- Funclet `uw_00c00460` at 0x00C00460, 11 B. Retail EH chain: FuncInfo 0x00DEE59C
  state 0 -> handler stub 0x00C0046B -> parent prologue 0x0011E2D0 =
  `?friend_newModuleInstance@LockWeaponCreate@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z`,
  96 B, matched in `game/GameEngine/Source/Common/Thing/ModuleFactory.cpp`.
- Retail cleanup (11 B): `mov -0x10(ebp),eax; push eax; call ??3@YAXPAX@Z@0x00881EB0; pop ecx; ret`
  — global operator delete, one argument, no MagicEnum.
- Current ModuleFactory.cpp emit ($L118003, 15 B cleanup): `push 0; mov -0x10(ebp),eax; push eax;
  call ??3LockWeaponCreate@@SAXPAXW4LockWeaponCreateMagicEnum@0@@Z; add esp,8; ret`
  — class-specific placement delete, two arguments.

## Root cause

MSVC 7.1 (VS 2003, `inputs/toolchains/vs2003/`) does not inline the class-specific
placement `operator delete(void*, MagicEnum)` into the EH cleanup funclet, even though
the function body is a trivial forward to `::operator delete(p)` and is declared
`inline`. The placement `operator new(size_t, MagicEnum)` IS inlined into the parent
body (parent calls `??2@YAPAXI@Z` directly), but the funclet is compiled as a separate
unit where the inliner does not run.

All 183 `friend_newModuleInstance` funclets in ModuleFactory.cpp emit the 15 B
class-specific-delete cleanup. The 11 B global-delete funclets in the same TU belong
to `friend_newModuleData` parents, which use plain `new` (via `MSGNEW` -> `new` in
release), not placement new.

## Approaches tested and ruled out

### 1. `::new cls(thing, moduleData)` instead of placement new (TU-local macro swap)

Retail proof: open-bfme-2 sweep shim `reference/shims/sweep/Common/Module.h` line 143-150:
"retail lotrbfme.exe compiles friend_newModuleInstance as ::new cls(thing, moduleData)
(global operator new + placement ctor) NOT ZH's pool placement newInstance(cls)."

Result: **parent body changes**. `sizeof(LockWeaponCreate)` in the ModuleFactory.cpp
shim layout is 0x1C, not the retail 0x18. The compiled parent pushes `6a 1c` instead
of retail's `6a 18`. The `BFMEFactoryInstanceSize<LockWeaponCreate> = 0x18` override
exists precisely because the shim's Module base class layout (MemoryPoolObject +
Snapshot multiple inheritance, no `/DBFME_MODULE_NO_MPO` in ModuleFactory.cpp flags)
differs from retail. `::new` uses `sizeof(cls)` and bypasses the BFMEFactoryInstanceSize
workaround.

### 2. `__forceinline` on the placement delete (TU-local MEMORY_POOL_GLUE_WITHOUT_GCMP override)

Result: **no effect**. Funclet still 25 B total (15 B cleanup), still calls
`??3LockWeaponCreate@@SAXPAXW4LockWeaponCreateMagicEnum@0@@Z`. MSVC 7.1's funclet
codegen does not inline regardless of the inline keyword.

### 3. Out-of-class inline definition of the placement delete

Declared in-class via macro override, defined out-of-class as `inline` after the
#include. Result: **no effect**. Same 15 B cleanup calling the class-specific symbol.

### 4. Thunk TU with minimal padded class (diagnostic only — NOT implemented)

Created `build/diag_LockWeaponCreateThunk.cpp` following the established pattern from
`AutoHealBehaviorFriendNewModuleInstanceThunk.cpp`, `PreorderCreateFriendNewModuleInstanceThunk.cpp`,
etc. Minimal class with `m_pad[0x18]`, plain `new LockWeaponCreate(thing, data)`.

Diagnostic compile (private object path `build/diag_lwc/`) proves:
- Parent: 96 B, byte-identical instruction stream to the ModuleFactory.cpp parent
  (same push 0x18, same call ??2@YAPAXI@Z, same constructor call, same EH machinery;
  only relocation targets differ, as expected for a different TU).
- Funclet $L308: 11 B cleanup `8b 45 f0 50 e8 <rel> 59 c3` calling `??3@YAXPAX@Z`
  (global delete) — exactly the retail pattern.

This approach works but requires:
- Creating `game/GameEngine/Source/GameLogic/Object/Create/LockWeaponCreateFriendNewModuleInstanceThunk.cpp`
- Switching ModuleFactory.cpp to `BFME_DECLARED_MODULE_MACRO` for LockWeaponCreate
- Re-attributing the parent row (0x0011E2D0) from ModuleFactory.cpp to the thunk TU
- Re-attributing the funclet row (0x00C00460) from module_pool_glue_bulk.cpp to the thunk TU

This moves an already-byte-matched parent row to a different source file, which is
beyond the "preferably TU-local to ModuleFactory.cpp" scope of this assignment.
All sibling create-module factories (SupplyCenterCreate @0x0011E3E0, SupplyWarehouseCreate
@0x0011E460, ExperienceLevelCreate @0x0011E5F0, PreorderCreate @0x0011E700) already use
thunk TUs; LockWeaponCreate @0x0011E2D0 is the anomaly with its parent in ModuleFactory.cpp.

## Recommendation

The thunk TU approach (approach 4) is the proven fix, consistent with all sibling
classes. It needs orchestrator approval to expand scope beyond TU-local ModuleFactory.cpp
edits, since it re-attributes the parent row. Diagnostic evidence is preserved at
`build/diag_LockWeaponCreateThunk.cpp` and `build/diag_lwc/diag_LockWeaponCreateThunk.obj`.

Alternatively, fixing the shim's Module base class layout so `sizeof(LockWeaponCreate)`
== 0x18 (e.g. by adding `/DBFME_MODULE_NO_MPO` to ModuleFactory.cpp) would enable the
`::new` approach, but this affects all 239 functions in the TU and is a much larger change.

## Claims

- 0x00C00460 (funclet): claimed, released
- 0x0011E2D0 (parent): claimed, released
