# GameSpy chat callback ownership in BFME 1

The matched _piNewConnectOperation (RVA 0x0085F2F0) writes two callback
addresses at 0x0085F335 and 0x0085F33D. The DIR32 fields at +0x49 and
+0x51 put VA 0x00C6B2D0 in the disconnected slot and VA 0x00C6B360 in
the private-message slot. Both existing C spellings are recorded at those
addresses in dir32_addresses.csv. Both bodies are bounded by int3 padding
and end in a caller-cleanup ret.

* At 0x0086B2D0 (29 bytes), `_Rva0086B2D0Disconnected` is
  `_piChatDisconnectedA`. The three-argument cdecl callback ignores chat,
  reads the reason and connection from [esp+8] and [esp+12], writes 1 at
  connection +0x1F04, and calls _piAddDisconnectedCallback (0x0085EB50)
  with the connection and reason. Its last instruction is at 0x0086B2EC.
* At 0x0086B360 (203 bytes), `_Rva0086B360Dispatch` is
  `_piChatPrivateMessageA`. The five-argument cdecl callback reads the
  narrow nickname, message, mode and peer. It rejects null or empty
  nicknames, checks the old @@@NFO tag, routes modes 3 and 4 through
  _piParseUTM and _piAddPlayerUTMCallback (0x0085E870), and otherwise
  calls _piAddPlayerMessageCallback (0x0085E820). It ends at 0x0086B42A.

The other operation constructors push VA 0x00C5FCD0 at 0x0085FD5F and
VA 0x00C60020 at 0x0086008F. These are the existing peerOperations.c
definitions _piChangeNickCallback (five arguments) and
_piAuthenticateCDKeyCallback (four). Both callbacks post the appropriate
completion and remove the operation at 0x0085EFD0. Their declarations
in peerOperationsListGroupRooms.cpp have the same C linkage and types.

## Independent SDK evidence

BFME2-Rebuild d4b755ce6711, under
`src/Code/Libraries/Source/GameSpy/GameSpy/peer/`, supplies
`peerGlobalCallbacks.h` (non-Unicode macro expansion and both signatures),
`peerGlobalCallbacks.c` (disconnect flag, NFO and UTM dispatch) and
`peerOperations.c` (the two slots and the unsuffixed completion callbacks).
These facts support the role and ABI. BFME 1 supplies all addresses,
member offsets and instruction boundaries above.

Open-BFME-2 e2e99959950e has the same slots under
`Code/GameEngine/Source/GameNetwork/GameSpy/peer/` in
`peerOperationsListGroupRooms.c`. Its zero-argument declarations and
the aliases in `Rva0086B2D0Disconnected.c` and `Rva0086B360Dispatch.cpp`
were excluded. The BFME 1 providers keep their existing signatures.

The earlier 20261125-peer-operations-callback-name-policy handoff
documented the refusal to replace descriptive names by placeholders.
The caller retains both recorded chat names. Commit 57283ef4ab made
these recorded C spellings visible to the normal name admission check.
