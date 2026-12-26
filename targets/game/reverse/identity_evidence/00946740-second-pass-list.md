# Mesh renderer second material-pass list at 0x00946740

MeshClass::Render at 0x0092E4B0 directly calls this body at 0x0092E849
after selecting a pass from the second list of RenderInfoClass. The
container arrives in ECX, with the pass and mesh on the stack. Both
paths return with ret 8. The 109 bytes end at 0x009467AD before INT3.
See also [the caller evidence](0092e4b0-render-shape.md).

The old `?d_00946740@@YAXXZ` row claimed the object symbol of
DX8RigidFVFCategoryContainer::Add_Delayed_Visible_Material_Pass. The
retail image has three distinct 109-byte insertion functions.

| RVA | List head and tail | Flag | Witness |
| --- | --- | --- | --- |
| 0x009466D0 | +0xC8 and +0xCC | +0xED | Render direct call at 0x0092E7FA |
| 0x00946740 | +0xD0 and +0xD4 | +0xED | Render direct call at 0x0092E849 |
| 0x009468A0 | +0xF8 and +0xFC | +0xEE | Rigid container vtable entry at VA 0x0113D054 |

Only the third function has a literal function pointer in the image.
Keep that virtual override intact. The direct member at 0x00946740
retains its address in the new name
`?method@Rva00946740@@QAEXPAVMaterialPassClass@@PAVMeshClass@@@Z`.
Its original class and member spelling remain unknown.

All three load the pool at VA 0x0134B13C and call its matched allocator
at 0x009452D0. The allocator and pool in dx8renderer.cpp use
AutoPoolClass<MatPassTaskClass, 256>. The deallocator at 0x009453B0 is
the 38-byte locking implementation in ObjectPoolFreeObjectMemory.cpp.
Declare both specializations to avoid emitting a different 16-byte
generic free operation. The task constructor and pool new and delete
copies match the renderer's bytes and relocations.

BFME2-Rebuild d4b755ce6711, src/Code/Libraries/Source/WWVegas/WW3D2/dx8renderer.cpp
lines 431-445 and include/WW3D2/DX8RigidFVFCategoryContainer.h show
the rigid delayed list at +0xF0 and +0xF4. Its DX8FVFCategoryContainer.h
places the index buffer at +0xD0. worklist/link_ranked.tsv lists
MeshClass::Render as unwritten. Open-BFME-2 e2e99959950e's
Code/Libraries/Source/WWVegas/WW3D2/MeshClassRender.cpp and Zero Hour
GeneralsMD 8b7e3c9c22ef's mesh.cpp support the visible and virtual
delayed paths. None establishes a name for BFME1's extra direct pass.
The BFME1 code and call sites determine its layout and ABI.
