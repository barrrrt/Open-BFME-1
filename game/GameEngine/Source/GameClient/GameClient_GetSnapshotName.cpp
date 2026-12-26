// cl: /DNDEBUG /MD /EHsc
// ?GetSnapshotName@GameClient@@MAEPBDXZ, retail RVA 0x004318E0, 6 bytes:
// mov eax,<literal>; ret. Slot 2 of the GameClient Snapshot table at
// VA 0x010F37DC through ILT 0x00047F6E; ilt_oracle confirms the name and the
// protected access exactly. verify_string_refs checks the literal against retail.
// Only the one virtual is declared: the decorated name needs nothing else.

class GameClient
{
protected:
	virtual const char *GetSnapshotName();
};

const char *GameClient::GetSnapshotName()
{
	return "GameClient";
}
