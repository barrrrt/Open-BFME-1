// cl: /DNDEBUG /MD
// Slots 7 and 8 of BFME's nine-slot SubsystemInterface table (VA 0x01141640),
// which every subsystem inherits. Zero Hour has neither, so the names only give
// the slot. Slot 8 ignores one stack word, whose original type is unknown.
// Evidence: identity_evidence/009a16c0-009a16d0-empty-slots.md.
class SubsystemInterface
{
public:
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08(int);
};

void SubsystemInterface::unidentifiedSlot07() {}

void SubsystemInterface::unidentifiedSlot08(int) {}
