# Exception dialog callback at 0x0088DFE0

The matched exception filter at RVA 0x0088E5F0 pushes VA 0x00C8DFE0
at operand 0x0088E84F for EnumThreadWindows. The preceding instructions
push the address of its local HWND. The callback stores its first
argument there through its second argument and returns FALSE. The
17-byte function ends with ret 8 followed by INT3. This establishes
the Windows enumeration callback ABI independently of the donor.

The old row `?dup_0088dfe0@@YAXXZ` used the object symbol
`?EnumThreadWndProc@@YGHPAXJ@Z` of the byte-identical retail function at
0x00889700. Its other three references at 0x0088A546, 0x0088B86C and
0x0088BF73 all push 0x00C89700. They still need that separate definition.
The new object symbol `?Rva0088DFE0EnumThreadWndProc@@YGHPAUHWND__@@J@Z`
identifies the exception filter's own copy and keeps this source's
HWND type. The original source spelling for this copy is unknown.

The same filter pushes the exception dialog template at operand
0x0088E888. The DLGTEMPLATEEX header at VA 0x012D4D98 gives ten items.
Walking the UTF-16 fields, optional font and DWORD-aligned items ends
after item 105's zero extra-data size at exclusive VA 0x012D4FC4.
The next twelve zero bytes and the Assert/Crash template at 0x012D4FD0
are separate.

BFME2-Rebuild d4b755ce6711, src/Code/Libraries/Source/debug/debug_except.cpp
lines 323-328 shows the same 17-byte stdcall store and return operation.
Its include/debug/DebugExceptionhandler.h describes the static filter.
worklist/link_ranked.tsv line 337 still lists its ExceptionFilter as
unwritten. Open-BFME-2 e2e99959950e, Code/Libraries/Source/debug/debug_except.cpp
uses an eleven-item, 606-byte dialog. Zero Hour GeneralsMD at 8b7e3c9c22ef
uses rcException in Code/Libraries/Source/debug/debug_except.cpp.
Neither donor supplies the BFME1 template extent, contents or callback
address.
