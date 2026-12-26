// cl: /DNDEBUG /MD
// Slots 7 and 8 of BFME's nine-slot SubsystemInterface table (VA 0x01141640),
// which every subsystem inherits. The names only give the slot. Slot 7 is
// Zero Hour's draw; slot 8 is new and ignores one stack word of unknown type.
// Evidence: identity_evidence/009a16c0-009a16d0-empty-slots.md and
// identity_evidence/00711a40-rts2dscene-tables.md.
class SubsystemInterface
{
public:
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08(int);
};

void SubsystemInterface::unidentifiedSlot07() {}

void SubsystemInterface::unidentifiedSlot08(int) {}
