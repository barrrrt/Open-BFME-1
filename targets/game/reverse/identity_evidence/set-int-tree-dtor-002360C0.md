# set<int> tree destructor: 0x002360C0, not 0x00076000

`_STL::_Rb_tree<int, int, _Identity<int>, less<int>, allocator<int> >::~_Rb_tree`
is the 124-byte body at 0x002360C0. Its erase helper `_M_erase` is 0x00234730.

Retail (BFME 1 1.03) evidence, read from the image:

- ILT 0x00032FD3 jumps to 0x002360C0; 21 calls and one tail jump (0x002369B0) reach it. Callers whose
  source uses `set<int>` include GameSpyInfo::~GameSpyInfo (0x006375D6), MpGameSetup
  (0x00527D65, 0x00527E79) and AptInGameChat (0x00515C88).
- 0x002360C0 calls ILT 0x00016ED2 -> 0x00234730.
- The matched set<int> bodies _M_insert (0x002348E0), insert_unique (0x00235A30)
  and insert (0x00236040) sit in the same region.
- 0x00076000 is a byte twin apart from relocations. Its one route, ILT 0x00009647,
  is used only by the jump at 0x00076D10. It calls ILT 0x0003EC20 -> 0x0006EC60.
- Retail has no identical-COMDAT folding, so the twin is another four-byte
  instantiation. Its key type is unknown. The rows at 0x00076000 and 0x0006EC60
  keep opaque names and
  use the placeholder instantiation Gen_t_0006f5e0_m4pod in fam_007.cpp, which
  claims nothing about the real key type.

- Retail's incremental-link thunk table agrees (`tools/ilt_oracle.py check`):
  the int destructor name is CONFIRMED at 0x002360C0 (exact, p_false 2.61e-04)
  and CONTRADICTED at 0x00076000; the int `_M_erase` name is CONFIRMED at
  0x00234730 and CONTRADICTED at 0x0006EC60; the former placeholder name
  (`Gen_t_002360c0_k4`) is CONTRADICTED at 0x002360C0.

Carried from reference source, not BFME 1 proof: Zero Hour declares
`std::set<Int> m_preorderPlayers` in GameSpyInfo (PeerDefsImplementation.h:178),
whose BFME 1 destructor is one of the callers above. BFME2-Rebuild declares two
adjacent `set<Int>` rank members in HordeContainModuleData, the shape of the two
trees the HorseHordeContainModuleData bodies destroy through this thunk.

Known limits:

- The twin rows borrow the placeholder `Gen_t_0006f5e0_m4pod` only because it
  reproduces their bytes. Sharing it with the `_M_create_node` row at 0x0006F5E0
  is not a claim that the three bodies belong to one tree type.
- `Gen_setmd_00234730` still owns 0x00234730 under its placeholder name; the int
  `_M_erase` name reaches that address as a pin. Renaming that row is left open.
- Other `_Rb_tree<int>` object-symbol rows in tgrid_006.cpp were not re-checked.

This retires `?dup_00032FD3@@YAXXZ`. That row asked thunks_024.obj for the
destructor symbol, which it never emits, so the row could not pass. The thunk
stays owned by `?j_00032fd3@@YAXXZ`.
