# GameSpy Chat array destructor and channel comparator

The matched BFME 1 callers in `chatCallbacks.c` already name both hooks.
Their DIR32 operands select distinct bodies at the recorded addresses.
These are local C names for the roles. The SDK used different static names.

## Callback array

At 0x008702C0, `_ciInitCallbacks` pushes 0x00C6FD80, 128 and 0x18
before calling `_ArrayNew` at 0x00869DD0. The first push supplies its
element destructor, a cdecl function taking one element pointer.

At 0x0086FD80 the complete 17-byte body loads the pointer at element
offset 0x14, replaces the argument on the stack and jumps to the
MSVCR71 `free` import at VA 0x013593D4. Both boundaries have INT3 padding.
The member occupies the last four bytes of the caller's 0x18-byte
stride. Keep the existing generic field name `data` since the element
offset alone does not establish what it points to.

Replace the split `?Rva0086FD80FreeCallback@@YAXPAURva0086FD80Callback@@@Z`
with `_ciCallbackFree` in the same unit as its registration.

## Channel table

At 0x008717B0, `_ciInitChannels` passes element size 0x1E4, 7 buckets,
2 chains and three callbacks to `_TableNew2` at 0x00866D80. In argument
order these are the hash at VA 0x00C716D0, compare at VA 0x00C71710
and free at VA 0x00C71720. The matched hash and free are in
`chatChannel.c`. The hash reads a string starting at byte zero,
where that unit's channel layout places the name.

At 0x00871710 the six-byte body between INT3 runs jumps through IAT
VA 0x0135933C, MSVCR71 `_strcmpi`. It forwards both cdecl arguments
unchanged and returns the signed comparison result. The pushed address
distinguishes this comparator from other tail jumps to the same import.
Replace `?Rva00871710_strcmpi@@YAHXZ` in the scattered import unit with
`_ciChannelCompare` alongside the channel hash and free. Keep all other
copies separate.

## Reference check

Open-BFME-2 e2e99959950e, `Code/GameEngine/Source/GameNetwork/GameSpy/chat/`,
and BFME2-Rebuild d4b755ce6711, `src/Code/Libraries/Source/GameSpy/GameSpy/chat/`,
both register `ciCallbacksArrayElementFreeFn` in `chatCallbacks.c` and
`ciChannelTableCompareFn` in `chatChannel.c`. The former frees a field
without a null guard and the latter compares the channel names using
`strcasecmp` mapped to `_strcmpi`. Open-BFME-2 records matched
`_ciInitCallbacks` and `_ciInitChannels` and a six-byte comparator.
The references support the callback roles and signature choices.
The addresses, extents, field offsets and import slots above come from
the BFME 1 executable.
