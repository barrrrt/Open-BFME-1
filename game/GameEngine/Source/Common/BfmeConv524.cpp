extern "C" __declspec(dllimport) char *__cdecl strncpy(char *destination, const char *source,
	unsigned int count);
extern const char g_Rva0107301CEmptyString[];

template <typename T> class StringBase
{
	friend class BFMERetailAsciiString;

private:
	StringBase(const T *text);
	StringBase(const StringBase<T> &other);
	void releaseBuffer();

	void *m_data;
};

class BFMERetailAsciiString : private StringBase<char>
{
public:
	// Declared only: the emitted forwarders are not retail's bodies. Copies go
	// through the base-typed constructor, expanded to 0x00887B60 as in retail.
	BFMERetailAsciiString(const char *text);
	BFMERetailAsciiString(const BFMERetailAsciiString &other);
	BFMERetailAsciiString(const StringBase<char> &other) : StringBase<char>(other) {}
	~BFMERetailAsciiString() { releaseBuffer(); }
};

struct BfmeSubBSD
{
	unsigned char m_bfmeHead[4];
};

BFMERetailAsciiString bfmeDoBSD(void *what)
{
	char buffer[0x8000];
	const char *source = (const char *)what;

	if (source == 0)
		source = g_Rva0107301CEmptyString;
	else if (*source == '.')
		++source;

	strncpy(buffer, source, 0x7fff);
	char *cursor = buffer;
	if (buffer[0] != 0)
	{
		do
		{
			if (*cursor == '.')
				*cursor = '/';
			++cursor;
		}
		while (*cursor != 0);
	}

	BFMERetailAsciiString text(buffer);
	return BFMERetailAsciiString((const StringBase<char> &)text);
}

// The owning API is not identified; retain the body address in this
// address-derived name.  The operation is the slash-to-dot counterpart of
// bfmeDoBSD above.
BFMERetailAsciiString Rva0046F6F0SlashToDot(void *what)
{
	char buffer[0x8000];
	const char *source = (const char *)what;

	if (source == 0)
		source = g_Rva0107301CEmptyString;
	else if (*source == '/')
		++source;

	strncpy(buffer, source, 0x7fff);
	char *cursor = buffer;
	if (buffer[0] != 0)
	{
		do
		{
			if (*cursor == '/')
				*cursor = '.';
			++cursor;
		}
		while (*cursor != 0);
	}

	BFMERetailAsciiString text(buffer);
	return BFMERetailAsciiString((const StringBase<char> &)text);
}

void bfmeDoBSD(BfmeSubBSD *sub, void *what);

class BfmeThingBSD
{
public:
	BfmeThingBSD *bfmeGoBSD(char kind, void *what);
	char m_bfmeKind;
	unsigned char m_bfmePad[3];
	BfmeSubBSD m_bfmeSub;
};

BfmeThingBSD *BfmeThingBSD::bfmeGoBSD(char kind, void *what)
{
	m_bfmeKind = kind;
	bfmeDoBSD(&m_bfmeSub, what);
	return this;
}

// 0x00888BC0: StringBase<char> text constructor.
#pragma comment(linker, "/alternatename:??0BFMERetailAsciiString@@QAE@PBD@Z=??0?$StringBase@D@@AAE@PBD@Z")

// 0x00041AFB (ILT, body 0x0046F800): the normalizer defined above.
#pragma comment(linker, "/alternatename:?bfmeDoBSD@@YAXPAUBfmeSubBSD@@PAX@Z=?bfmeDoBSD@@YA?AVBFMERetailAsciiString@@PAX@Z")
