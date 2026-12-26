// Tests whether the string stored under one lazily initialized key is nonempty.

// Retail calls StringBase<char>::releaseBuffer 0x00887940 for this destructor.
#pragma comment(linker, "/alternatename:??1BfmeStringPresenceValue@@QAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// ILT 0x0002FF6D leads to Dict::getAsciiString at 0x00068580.
#pragma comment(linker, "/alternatename:?getAsciiString@BfmeStringPresenceDict@@QBE?AVBfmeStringPresenceValue@@HPA_N@Z=?getAsciiString@Dict@@QBE?AVAsciiString@@W4NameKeyType@@PA_N@Z")
class BfmeStringPresenceValue
{
public:
	~BfmeStringPresenceValue(void);
	bool isEmpty(void) const
	{
		return m_header == 0 || m_header->length == 0;
	}

private:
	struct Header
	{
		int references;
		unsigned short length;
	};

	Header *m_header;
};

#include "../../Include/Common/NameKeyType.h"

class StaticNameKey
{
public:
	NameKeyType key() const;
};

class BfmeStringPresenceDict
{
public:
	BfmeStringPresenceValue getAsciiString(int key, bool *exists) const;
};

extern const StaticNameKey TheKey_playerName;

class BfmeStringPresenceOwner
{
public:
	bool bfmeHasString(void) const;

private:
	int m_prefix;
	BfmeStringPresenceDict m_dict;
};

// ?bfmeHasString@BfmeStringPresenceOwner@@QBE_NXZ
bool BfmeStringPresenceOwner::bfmeHasString(void) const
{
	const BfmeStringPresenceDict *dict = &m_dict;
	bool initialized;
	return dict != 0 &&
		dict->getAsciiString(TheKey_playerName.key(), &initialized).isEmpty();
}
