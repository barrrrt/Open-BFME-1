# The handle class in part_buf.cpp is BfmeHandleCX

`ParticleBufferClass`'s copy constructor (0x00989A20) receives four texture
handles by value. The file called their class `RefCountedHandle`, a local name.

- The unwind map of 0x00989A20 destroys the four temporaries in the fragments
  0x00C5FDFE, 0x00C5FE11, 0x00C5FE2F and 0x00C5FE55. Each one jumps to the
  thunk 0x00030652, which leads to 0x0005CC00.
- 0x0005CC00 is the matched destructor `??1BfmeHandleCX@@QAE@XZ`
  (TextureHandleDestructor.cpp): a null guard and a tail call to
  `TextureClass::Release_Ref`. Retail has other copies of this body, so the
  address identifies the class.
- Our object lists the same four cleanups in the same states.

The two affected getters keep their address-derived owners and their
29-byte extents. Only the return type changes. The other two 29-byte
getters in this file have no corresponding texture-use evidence.

- 0x00912850 changes from `?getHandle@Rva00912850Owner@@QBE?AVRefCountedHandle@@XZ`
  to `?getHandle@Rva00912850Owner@@QBE?AVBfmeHandleCX@@XZ`.
  Calls at 0x0098A7A7 and 0x0098A842 return the first two temporaries.
- 0x0098ECE0 changes from `?getHandle@Rva0098ECE0Owner@@QBE?AVRefCountedHandle@@XZ`
  to `?getHandle@Rva0098ECE0Owner@@QBE?AVBfmeHandleCX@@XZ`.
  Calls at 0x0098A936 and 0x0098AA16 return the next two.

Both getters read the pointer at this+0x24, return one pointer through a
hidden buffer and increment the non-null target's 16-bit count at +4.
TextureClass::Release_Ref at 0x009EB7A0 decrements that same field. States
0x10, 0x12, 0x15 and 0x19 destroy the four results through the same
verified destructor. This identifies the existing BFME 1 handle type for
both caller and providers. The local class names are not asserted EA names.
