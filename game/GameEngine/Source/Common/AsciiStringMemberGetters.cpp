// cl: /DNDEBUG /MD /EHsc
// Two 32-byte accessors that return an AsciiString member. Each caller reaches its body through
// a pinned ILT: 0x00047AFF -> 0x001C2E20 and 0x00041BB4 -> 0x001A6F60.
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class AttackPriorityInfo
{
public:
	AsciiString getName() const;

private:
	void *m_vfptr;
	AsciiString m_name;									// +0x04
};

AsciiString AttackPriorityInfo::getName() const
{
	return m_name;
}

class Waypoint
{
public:
	AsciiString getPathLabel1() const;

private:
	unsigned char m_unknown00[0x50];
	AsciiString m_pathLabel1;							// +0x50
};

AsciiString Waypoint::getPathLabel1() const
{
	return m_pathLabel1;
}
