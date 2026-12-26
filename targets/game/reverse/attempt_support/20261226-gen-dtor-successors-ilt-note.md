# Gen_dtor placeholders with a proven successor that add_match refuses

Every row below is a 30-byte `??_GGen_dtor_*` placeholder in `game/gen_small/` whose real
name is ready. `add_match.py --replace-rva` refuses each one in
`gen_dtor_successor_problem`: the destructor pin is an ILT thunk, and the thunk's ledger
note spells its target the Ghidra way (`FUN_XXXXXXXX`, a VA), while the check reads only
`target=0x<rva>`. Recorded as a false reject; no row, note or tool was changed.

Measured on 2026-12-26 at master 6dff7fa6a9, for each row:

- `tools/ilt_oracle.py check` CONFIRMS the name (exact); p_false is in the table.
- `tools/probe.py` finds the 30 bytes EXACT in the object of the listed source, which
  already emits the function. No source edit is needed, except for PingThreadClass.
- the wrapper's first call reaches the ILT in the table, whose retail `jmp` goes to the
  listed body; that body is a matched `??1` row of the same class.

PingThreadClass: PingThread.cpp emits only the complete destructor. The wrapper is exact in
Pinger_startThreads.cpp once `startThreads` constructs a real polymorphic PingThreadClass
(startThreads stays exact, 234/234). That form also emits `??_7PingThreadClass@@6B@`, whose
dir32 ownership needs this deleting-destructor row first.

Two ways to unblock, both for a maintainer: let the check follow the thunk's retail `jmp`
bytes, or respell the thunk notes in hex as 234d37cd5d did for Waypoint.

| RVA | name | p_false | ILT | note target | ILT jumps to | source |
| --- | --- | --- | --- | --- | --- | --- |
| 0x000B1B40 | `??_GAudioEventInfo@@UAEPAXI@Z` | 4.04e-03 | 0x0004243D | `FUN_004b0df0` | 0x000B0DF0 | game/GameEngine/Source/Common/INI/AudioEventInfoDestructor.cpp |
| 0x00103180 | `??_GUserParser@@UAEPAXI@Z` | 1.30e-03 | 0x000068CF | `FUN_005031b0` | 0x001031B0 | game/GameEngine/Source/Common/Bfme5TwoMemberDestructors.cpp |
| 0x00172150 | `??_GAIIdleState@@UAEPAXI@Z` | 1.17e-03 | 0x0000E061 | `thunk_FUN_004a1b30` | 0x00171920 | game/GameEngine/Source/GameLogic/AI/AIStateMachineConstructor.cpp |
| 0x0017F2D0 | `??_GAIStartAttackObjState@@UAEPAXI@Z` | 1.04e-03 | 0x0004339C | `thunk_FUN_004a1b30` | 0x0017F300 | game/GameEngine/Source/GameLogic/AI/AIStateMachineConstructor.cpp |
| 0x00180100 | `??_GAIHordeEnterState@@UAEPAXI@Z` | 4.04e-03 | 0x0000DDEB | `thunk_FUN_004a1b30` | 0x00180130 | game/GameEngine/Source/GameLogic/AI/AIStateMachineConstructor.cpp |
| 0x00180140 | `??_GAIHordeExitState@@UAEPAXI@Z` | 1.96e-03 | 0x0001B64E | `thunk_FUN_004a1b30` | 0x00180170 | game/GameEngine/Source/GameLogic/AI/AIStateMachineConstructor.cpp |
| 0x00185310 | `??_GAIFearState@@UAEPAXI@Z` | 9.13e-04 | 0x00019BE6 | `thunk_FUN_00572430` | 0x00185340 | game/GameEngine/Source/GameLogic/AI/AIStateMachineConstructor.cpp |
| 0x001857D0 | `??_GAICombineState@@UAEPAXI@Z` | 2.61e-03 | 0x0003F3AA | `thunk_FUN_00572430` | 0x00185800 | game/GameEngine/Source/GameLogic/AI/AIStateMachineConstructor.cpp |
| 0x00185810 | `??_GAIEnterAndAttackState@@UAEPAXI@Z` | 2.48e-03 | 0x0000B9F1 | `thunk_FUN_00572430` | 0x00185840 | game/GameEngine/Source/GameLogic/AI/AIStateMachineConstructor.cpp |
| 0x001AE160 | `??_GTerrainLogic@@UAEPAXI@Z` | 9.13e-04 | 0x00008D32 | `FUN_005add90` | 0x001ADD90 | game/GameEngine/Source/GameLogic/Map/TerrainLogicDestructorThunk.cpp |
| 0x001E9350 | `??_GWeaponTemplate@@MAEPAXI@Z` | 2.22e-03 | 0x00046ECF | `FUN_005e7940` | 0x001E7940 | game/GameEngine/Source/GameLogic/Object/WeaponTemplateDestructor.cpp |
| 0x002B55D0 | `??_GDeployStyleAIUpdate@@MAEPAXI@Z` | 3.65e-03 | 0x000396F8 | `FUN_006b53e0` | 0x002B53E0 | game/GameEngine/Source/GameLogic/Object/Update/AIUpdate/DeployStyleAIUpdateDestructorRva002B53E0.cpp |
| 0x0034B970 | `??_GScriptEngine@@UAEPAXI@Z` | 2.35e-03 | 0x00035012 | `FUN_007492a0` | 0x003492A0 | game/GameEngine/Source/GameLogic/ScriptEngine/ScriptEngineDtor.cpp |
| 0x003CA640 | `??_GLivingWorldRegionManager@@UAEPAXI@Z` | 1.04e-03 | 0x0003F48B | `FUN_007ca480` | 0x003CA480 | game/GameEngine/Source/GameLogic/LivingWorld/LivingWorldRegionManagerDestructor.cpp |
| 0x0041B990 | `??_GDrawable@@UAEPAXI@Z` | 2.74e-03 | 0x0004960C | `FUN_00819a10` | 0x00419A10 | game/GameEngine/Source/GameClient/DrawableDestructor.cpp |
| 0x00432750 | `??_GGameClient@@UAEPAXI@Z` | 1.96e-03 | 0x00027D81 | `FUN_00831380` | 0x00431380 | game/GameEngine/Source/GameClient/GameClientDestructor00431380.cpp |
| 0x0053AE30 | `??_G?$basic_stringbuf@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@UAEPAXI@Z` | 1.04e-03 | 0x00044459 | `FUN_0093ac40` | 0x0053AC40 | game/Libraries/Source/WWVegas/WWLib/stlport_narrow_stringbuf.cpp |
| 0x00618570 | `??_GLivingWorldManager@@UAEPAXI@Z` | 2.35e-03 | 0x0002C8F4 | `FUN_00a17fb0` | 0x00617FB0 | game/GameEngine/Source/GameLogic/LivingWorld/LivingWorldManagerDestructor.cpp |
| 0x00640150 | `??_GGameResultsThreadClass@@UAEPAXI@Z` | 1.57e-03 | 0x000447A6 | `thunk_FUN_00ddb530` | 0x00640180 | game/GameEngine/Source/GameNetwork/GameSpy/Thread/GameResultsThread.cpp |
| 0x0065EA50 | `??_GPingThreadClass@@UAEPAXI@Z` | 2.48e-03 | 0x00017D69 | `thunk_FUN_00ddb530` | 0x0065EA80 | game/GameEngine/Source/GameNetwork/GameSpy/Thread/PingThread.cpp |
| 0x006AF7B0 | `??_GMilesAudioManager@@UAEPAXI@Z` | 5.09e-03 | 0x0002C95D | `FUN_00aacf50` | 0x006ACF50 | game/GameEngineDevice/Source/MilesAudioDevice/MilesAudioManagerConstructor.cpp |
| 0x006F02D0 | `??_GW3DDisplay@@UAEPAXI@Z` | 3.52e-03 | 0x0000D5B7 | `FUN_00aefc20` | 0x006EFC20 | game/GameEngineDevice/Source/W3DDevice/GameClient/W3DDisplayDestructor.cpp |
| 0x006FB6E0 | `??_GW3DFontLibrary@@UAEPAXI@Z` | 3.65e-03 | 0x0003FCE7 | `FUN_00b8cd80` | 0x0078CD80 | game/GameEngineDevice/Source/W3DDevice/GameClient/GUI/W3DFontLibraryDestructor.cpp |
