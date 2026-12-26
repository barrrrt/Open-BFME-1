// cl: /DNDEBUG /MD /EHsc
// ?GetSnapshotName@LivingWorldLogic@@UAEPBDXZ, retail RVA 0x003C31B0, 6 bytes:
// mov eax,<literal>; ret. Slot 2 of the LivingWorldLogic Snapshot table at
// VA 0x010EDBC8 through ILT 0x0001278D; ilt_oracle confirms the name and the
// public access exactly. verify_string_refs checks the literal against retail.
// Only the one virtual is declared: the decorated name needs nothing else.

class LivingWorldLogic
{
public:
	virtual const char *GetSnapshotName();
};

const char *LivingWorldLogic::GetSnapshotName()
{
	return "LivingWorldLogic";
}
