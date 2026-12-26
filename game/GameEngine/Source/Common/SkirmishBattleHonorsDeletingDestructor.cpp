// cl: /DNDEBUG /MD /EHsc
// stlport
//
// Open-BFME5: SkirmishBattleHonors scalar-deleting destructor at retail
// 0x0009C1F0 (30 bytes).  The constructor-installed vtable 0x01080460 and
// matched complete destructor at 0x0009C1E0 establish the identity.

class AsciiString;
class UnicodeString;

// Vtable 0x01080460: deleting destructor, load(UnicodeString) 0x000ACD50,
// load(AsciiString) 0x000A9230 and write 0x0009EA10. MSVC lays adjacent
// overloads out in reverse order.
class UserPreferences
{
public:
	UserPreferences();
	virtual ~UserPreferences();
	virtual bool load(AsciiString filename);
	virtual bool load(const UnicodeString &filename);
	virtual bool write();
};

class SkirmishBattleHonors : public UserPreferences
{
public:
	virtual ~SkirmishBattleHonors();
	virtual bool write();
};

void forceSkirmishBattleHonorsDeletingDestructor()
{
	SkirmishBattleHonors value;
}
