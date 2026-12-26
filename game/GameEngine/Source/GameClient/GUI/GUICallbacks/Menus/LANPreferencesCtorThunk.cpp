// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// LANPreferences::LANPreferences, retail RVA 0x00086480 (92 bytes).
// The reference constructor supplies only the leaf preference filename; the
// superclass puts it in the per-user directory through UserPreferences::load.

#include "../../../../../Include/Common/ScalarTypes.h"

#include "ascii_string.h"

class UnicodeString;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UserPreferences.h
class UserPreferences
{
public:
	UserPreferences(void);                    // ILT 0x0004B19B

	virtual ~UserPreferences();
	// Retail's table 0x0107C6F8 holds 0x000ACD50, 0x000A9230, 0x000A9F60 after
	// the deleting destructor; the compiler lays the overloads out last to first.
	virtual Bool load(AsciiString filename);  // ILT 0x00014308
	virtual Bool load(const UnicodeString &filename);  // ILT 0x00021AD5
	virtual Bool write(void);  // ILT 0x00030495

private:
	char m_bfme_body[0x20];
};

class LANPreferences : public UserPreferences
{
public:
	LANPreferences(void);
	// Retail 0x00086320 stores the table again, so the destructor is written out.
	virtual ~LANPreferences() {}
};

// ??0LANPreferences@@
LANPreferences::LANPreferences(void)
{
	load("Network.ini");
}
