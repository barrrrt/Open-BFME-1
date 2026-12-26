# Apt stack ownership at 0x0089C290

## BFME 1

The static initializer at RVA 0x00C6DCC0 passes VA 0x01338748 to the
constructor at 0x008C5FD0. It clears 22 consecutive 32-bit words. Its
stores at 0x008C5FE5, 0x008C5FEB, 0x008C5FF7 and 0x008C5FFD cover the
fields at offsets 0x18, 0x20, 0x30 and 0x38. The definition in
`game/GameEngine/Source/Common/Rva00C6DCC0StaticInit.cpp` and the DIR32
entry for `?Rva008AE770TheStack@@3URva008AE770Stack@@A` agree on the base.

At 0022649076 the compiled `BfmeSlotTaggedReplace.cpp` allocates
`g_Va01338760` and `g_Va01338778` at offsets 0 and 12 in its own
`.bss` section. The retail addresses are 24 bytes apart. The corrected
object instead imports the same interpreter symbol as `Apt.cpp` and
`AptCIHQueueClipEvents.cpp`. These matched functions establish where
the two arrays are allocated, updated and freed.

- In `game/Libraries/Source/Apt/Apt.cpp`, 0x0089485D loads ECX with
  0x01338748 before the call at 0x00894862 to 0x008C6130. In
  `game/Libraries/Source/Apt/BfmePoolXA008C6130Setup.cpp`, ESI receives
  ECX at 0x008C6139. The setup stores capacities at +0x1C and +0x34
  and writes the corresponding allocated arrays at +0x20 and +0x38
  at 0x008C6176 and 0x008C61A0.
- `game/Libraries/Source/Apt/AptCIHQueueClipEvents.cpp` and
  `game/Libraries/Source/Apt/Rva008A1940QueueFlush.cpp` both use the same
  receiver array at 0x01338780. They increment its count at 0x01338778
  at 0x008D23D6 and 0x008A1A07 respectively.
- `game/Libraries/Source/Apt/AptShutdown00894A90.cpp` loads the same
  ECX at 0x00894C0B and calls 0x008C6220. After freeing the arrays,
  `game/GameEngine/Source/Common/Rva008C6220Clear.cpp` clears the
  count and array fields at 0x008C6282, 0x008C6285, 0x008C62C4 and
  0x008C62C7.

| Lookup operand | VA | Instruction RVAs |
| --- | --- | --- |
| With-scope count | 0x01338760 | 0x0089C2F6 |
| With-scope items | 0x01338768 | 0x0089C2FF |
| Receiver count | 0x01338778 | 0x0089C2DF, 0x0089C36C, 0x0089C424 |
| Receiver items | 0x01338780 | 0x0089C2DA, 0x0089C366, 0x0089C42A |

## Name checks

`AptValueStack` remains the 12-byte type of both members.
`Rva008AE770Stack` is the enclosing 88-byte type. The lookup now accesses
the former `g_Va01338760` and `g_Va01338778` globals as `withScope` and
`receivers` on `Rva008AE770TheStack`. All eight effective addresses
match retail after relocation. The compiler renumbered local jump table
labels but their code offsets remain unchanged.

The name check on this source change reports no regressions. The
SHA-256 digests of the LF-normalized source are recorded here to
distinguish the comparison from the earlier external declarations.

- 0022649076 before the repair
  `d365a727c6ebbc5be02ec1b42ef51a4c8a067d8036e7218e8f862d63ec70395a`
- Shared interpreter after the repair
  `d44cbc30a62f0f7f5705da90af0dfe1199436624a93b2bd8a9487a8af87d3e58`

## BFME 2 references

Open-BFME-2 e2e9995995 `Code/Libraries/Source/Apt/AptValue.cpp`
uses `contexts.top()` and `withScope` on one interpreter in
`FindChildThis`. This supports the roles of the two BFME 1 stacks.

BFME2-Rebuild d4b755ce67 `src/Code/Libraries/Source/Apt/AptValue.cpp`
records the 1,012-byte BFME 2 lookup at 0x006DF9A0.
`include/Apt/AptValue.h` declares it. The initialization at 0x006FEAF0
and cleanup at 0x006FEB50 in
`src/Code/Libraries/Source/Apt/AptActionInterpreter.cpp` handle both
stacks. Its `include/Apt/AptActionInterpreter.h` places `withStack` at
+0x0C and `thisStack` at +0x24. The BFME 1 accesses above establish
+0x18 and +0x30 independently.
