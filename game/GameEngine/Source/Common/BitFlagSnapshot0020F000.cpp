// cl: /Iinputs/reference/shims/zhcanonascii /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include
// stlport
struct FlagVersion0020F000
{
	unsigned char data[2];
	unsigned char padding[2];
};

struct FlagError0020F000
{
	char *text;
	int tag;
};

#define __PLACEMENT_VEC_NEW_INLINE
#include "ascii_string.h"

class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};

// The throw record at 0x011DFE5C is recorded as g_guardTargetTypeThrowInfo, and
// the _CxxThrowException entry 0x009F6D00 is defined as ji_009f6d00.
#pragma comment(linker, "/alternatename:?_CxxThrowException@@YGXPAX0@Z=?ji_009f6d00@@YAXXZ")
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;

class FlagXfer0020F000
{
public:
	virtual void slot00();
	virtual bool IsLoading();
	virtual bool IsStoring();
	virtual bool IsCRC();
	virtual bool IsLightCRC();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual FlagXfer0020F000 &xferUser(void *, unsigned int);
	virtual FlagXfer0020F000 &xferVersion(FlagVersion0020F000 &);
	virtual void slot11();
	virtual void xferSnapshot(void *);
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual FlagXfer0020F000 &xferAsciiString(AsciiString &);
	virtual void slot27();
	virtual void slot28();
	virtual FlagXfer0020F000 &xferUnsignedInt(unsigned int &);
	virtual FlagXfer0020F000 &xferInt(int &);
	virtual FlagXfer0020F000 &xferUnsignedShort(unsigned short &);
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual FlagXfer0020F000 &xferBool(bool &);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Xfer.h
class Xfer
{
public:
	virtual void unused0() = 0;
	virtual void unused1() = 0;
	virtual void unused2() = 0;
	virtual void unused3() = 0;
	virtual void unused4() = 0;
	virtual void unused5() = 0;
	virtual void unused6() = 0;
	virtual void unused7() = 0;
	virtual void unused8() = 0;
	virtual void xferUser(void *data, int dataSize) = 0;
};

#include <bitset>
#include <string.h>

// Retail keeps this second copy of the eleven-bit packed Xfer at 0x0020ECA0,
// apart from BitFlags<11>::xfer at 0x001C4150.
class PackedFlags0020ECA0
{
public:
	void xfer(Xfer *xfer);

private:
	_STL::bitset<11> m_bits;
};

inline __declspec(noinline) void PackedFlags0020ECA0::xfer(Xfer *xfer)
{
	unsigned char packed[2];
	memset(packed, 0, sizeof(packed));
	for (int i = 0; i < 11; ++i)
	{
		if (m_bits._Unchecked_test(i))
			packed[i / 8] |= (1 << (i % 8));
	}
	xfer->xferUser(packed, sizeof(packed));
}

#include "Common/BitFlags.h"
int __cdecl bfmeLookupC(void *name);

class BitFlagSnapshot0020F000
{
public:
	void xfer(FlagXfer0020F000 *xfer);

	unsigned int bits;
};

// ?xfer@BitFlagSnapshot0020F000@@QAEXPAVFlagXfer0020F000@@@Z
void BitFlagSnapshot0020F000::xfer(FlagXfer0020F000 *xfer)
{
	FlagVersion0020F000 version;
	version.data[0] = 1;
	version.data[1] = 1;
	xfer->xferVersion(version);
	if (xfer->IsLightCRC())
	{
		reinterpret_cast<PackedFlags0020ECA0 *>(this)->xfer(reinterpret_cast<Xfer *>(xfer));
		return;
	}

	if (xfer->IsStoring())
	{
		const unsigned char *cursor = reinterpret_cast<const unsigned char *>(this);
		const unsigned char *end = cursor + 4;
		int total = 0;
		while (cursor < end)
		{
			total += _STL::_Bs_G<bool>::_S_bit_count[*cursor];
			++cursor;
		}
		int checksum = total;
		xfer->xferInt(checksum);

		for (int bit = 0; bit < 11; ++bit)
		{
			if ((bits & (1 << (bit & 31))) != 0)
			{
				const char *name = BitFlags<11>::getBitNames()[bit];
				if (name != 0)
				{
					AsciiString string(name);
					xfer->xferAsciiString(reinterpret_cast<AsciiString &>(string));
					--checksum;
				}
			}
		}
	}
	else
	{
		bits = 0;
		int count;
		xfer->xferInt(count);
		AsciiString string;
		for (int bit = 0; bit < count; ++bit)
		{
			xfer->xferAsciiString(reinterpret_cast<AsciiString &>(string));
			int flag = bfmeLookupC((void*)string.str());
			if (flag < 0)
			{
				union { char storage[sizeof(XferException)]; int alignment; } error;
				((XferException *)&error)->XferException::XferException(0, 0);
				_CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
			}
			bits |= 1 << (flag & 31);
		}
	}
}

