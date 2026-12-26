// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: LANPreferences scalar-deleting destructor at retail RVA
// 0x00086410 (30 bytes). The matched constructor at 0x00086480 installs
// vtable 0x0107C6F8, whose first slot routes here through ILT 0x00036BBF.
// This wrapper calls the pinned LANPreferences destructor through ILT
// 0x00040DB3 before conditionally invoking scalar operator delete.

class AsciiString;
class UnicodeString;

// Slots of the retail table 0x0107C6F8; the overloads are laid out last to first.
class UserPreferences
{
public:
	UserPreferences();
	virtual ~UserPreferences();
	virtual bool load(AsciiString filename);
	virtual bool load(const UnicodeString &filename);
	virtual bool write();
};

class LANPreferences : public UserPreferences
{
public:
	// The real constructor 0x00086480 is in LANPreferencesCtorThunk.cpp; this one
	// only makes the compiler emit the table and the deleting destructor.
	LANPreferences(int);
	virtual ~LANPreferences();
};

// ??0LANPreferences@@QAE@H@Z absent-from-retail
LANPreferences::LANPreferences(int) {}

void forceLANPreferencesDeletingDestructor()
{
	LANPreferences value(0);
}
