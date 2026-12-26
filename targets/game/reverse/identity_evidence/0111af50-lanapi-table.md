# LANAPI's table (0x0111AF50) and LANAPIInterface's (0x0111AE50)

~LANAPI (0x00688680) installs 0x0111AF50 and, on the way to
~SubsystemInterface, restores 0x0111AE50. The interface table has 52 slots: the
nine of SubsystemInterface and 43 of its own, all _purecall. LANAPI's has 56; the
last four are LANAPI's alone, as OnInActive, LookupPlayer and GetLocalIP are in
Zero Hour.

Names added here. "exact" is `ilt_oracle.py check NAME RVA` answering CONFIRMED
(exact).

| slot | body | name | was | oracle |
|---|---|---|---|---|
| 5 | 0x006870F0 | LANAPI::update | Rva006870F0State::step | exact |
| 27 | 0x00688B10 | LANAPI::OnGameList | BfmeThingELE::bfmeGoELE | exact |
| 30 | 0x006893D0 | LANAPI::OnPlayerJoin | BfmeHostTL::bfmeApplyTL | exact |
| 31 | 0x00688AD0 | LANAPI::OnHostLeave | BfmeA1006::bfmeGo1006A | exact |
| 48 | 0x00685620 | LANAPI::rva00685620 | Rva00685620Dword::get | no name fits |
| 49 | 0x00686A60 | LANAPI::fillInLANMessage | BfmeSrcVOC::bfmeFillVOC | exact |
| 50 | 0x00684E10 | LANAPI::checkMOTD | Rva00684E10Empty | exact |
| 52 | 0x00688AB0 | LANAPI::OnEnableMPSetupUI | bfmeForward_00688AB0 | exact |
| 55 | 0x00685630 | LANAPI::rva00685630 | Rva00685630Address::get | no name fits |

Slot 48 returns m_currentGame (+0x40) and slot 55 the address pair at +0x44, the
places of Zero Hour's GetMyGame and GetLocalIP, but the oracle contradicts every
spelling of those two that was tried. The class is proven by the table; the member
names give the address.

0x00688AB0 was written as a free `__stdcall` function. It is a virtual member that
ignores `this`, which the bytes cannot show and the table does.

## Signatures

The oracle confirms each of these exactly and contradicted or could not confirm the
spelling the ledger had. A peer address is `const IPAddr &`, not
`BfmeNetAddress *` or `UnsignedInt`, and LANPlayer is a struct.

| body | name |
|---|---|
| 0x00685240 | `?LookupPlayer@LANAPI@@UAEPAULANPlayer@@ABUIPAddr@@@Z` |
| 0x00685290 | `?removePlayer@LANAPI@@IAEXPAULANPlayer@@@Z` |
| 0x006852E0 | `?AmIHost@LANAPI@@UAE_NXZ` |
| 0x00685E90 | `?RequestGameJoinDirectConnect@LANAPI@@UAEXABUIPAddr@@@Z` |
| 0x00686850 | `?RequestGameOptions@LANAPI@@UAEXVAsciiString@@_NABUIPAddr@@@Z` |
| 0x00686FD0 | `?addPlayer@LANAPI@@IAEXPAULANPlayer@@@Z` |
| 0x00688770 | `?RequestGameJoin@LANAPI@@UAEXPAVLANGameInfo@@ABUIPAddr@@@Z` |
| 0x006889B0 | `?OnAccept@LANAPI@@UAEXABUIPAddr@@_N@Z` |
| 0x00688B40 | `?OnInActive@LANAPI@@UAEXABUIPAddr@@@Z` |
| 0x00688CD0 | `?OnHasMap@LANAPI@@UAEXABUIPAddr@@_N@Z` |
| 0x006894B0 | `?OnGameJoin@LANAPI@@UAEXW4ReturnType@LANAPIInterface@@PAVLANGameInfo@@PBULANMessage@@@Z` |
| 0x00689A40 | `?OnPlayerList@LANAPI@@UAEXPAULANPlayer@@@Z` |
| 0x00689B70 | `?OnNameChange@LANAPI@@UAEXABUIPAddr@@VUnicodeString@@@Z` |
| 0x00689BD0 | `?OnChat@LANAPI@@UAEXVUnicodeString@@ABUIPAddr@@0W4ChatType@LANAPIInterface@@@Z` |
| 0x00689F00 | `?OnGameOptions@LANAPI@@UAEXABUIPAddr@@HVAsciiString@@@Z` |
| 0x0068DE20 | `?getUser@LANGameSlot@@QAEPAULANPlayer@@XZ` |

AmIHost was typed Int because the body sets all of eax. A Bool function returning one
`&&` expression does that too, and is byte-exact.

Still contradicted, with no confirmed replacement: RequestGameStart,
isLoopbackAddress, _bfme_requestSerializedGameInfo, _bfme_onSerializedGameInfo_00689170
and sendMessage.
