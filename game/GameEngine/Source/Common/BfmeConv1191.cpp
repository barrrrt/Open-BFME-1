// cl: /EHsc
// Open-BFME5 conversions.

// Retail 0x0107388B, the one-byte empty text of the string class.
extern const char g_bfmeEmptyAscii[];
extern "C" __declspec(dllimport) void * __cdecl fopen(const char *, const char *);
extern "C" __declspec(dllimport) int __cdecl fprintf(void *, const char *, ...);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

class Rva0036CA00Str
{
public:
	Rva0036CA00Str() : m_item(0) {}

	void *m_item;
};

// The row's reset at retail 0x0013A820 is matched under this class.
class Rva0013A820
{
public:
	void reset();
};

// The same row, under the class that owns its destructor at retail 0x0013A8E0.
// The constructor's unwind state 0 reaches it through the thunk 0x0000B488.
class Open2Dtor13A8E0
{
public:
	Open2Dtor13A8E0() {}
	~Open2Dtor13A8E0();

	Rva0036CA00Str m_00;
	Rva0036CA00Str m_04;
	Rva0036CA00Str m_08;
	Rva0036CA00Str m_0C;
	Rva0036CA00Str m_10;
	int m_14;
	int m_18;
	Rva0036CA00Str m_1C;
	Rva0036CA00Str m_20;
	int m_24;
	Rva0036CA00Str m_28;
	int m_2C;
	int m_30;
	int m_34;
	int m_38;
	Rva0036CA00Str m_3C;
	int m_40;
	Rva0036CA00Str m_44;
};

class BfmeD1191 : public Open2Dtor13A8E0
{
public:
	BfmeD1191(const char *filename);
	void bfmeDump1191(void);
	char *m_bfme48;
};

BfmeD1191::BfmeD1191(const char *filename)
{
	reinterpret_cast<Rva0013A820 *>(this)->reset();
	m_bfme48 = (char *)fopen(filename, "w+");
	GetLastError();
	fprintf(m_bfme48, "Thing,Class,Draw,Tag,Model,Verts,Polys,Skel,Anim,Frames,Texture,Width,Height,Depth,TexTotl,File,Line,Desc\n");
}

void BfmeD1191::bfmeDump1191(void)
{
	const char *s0 = m_00.m_item != 0 ? (char *)m_00.m_item + 8 : g_bfmeEmptyAscii;
	int (__cdecl *fn)(void *dst, const char *fmt, ...) = fprintf;	// import slot 0x013593C0

	fn(m_bfme48, "%s,", s0);
	fn(m_bfme48, "%s,", m_04.m_item != 0 ? (char *)m_04.m_item + 8 : g_bfmeEmptyAscii);
	fn(m_bfme48, "%s,", m_08.m_item != 0 ? (char *)m_08.m_item + 8 : g_bfmeEmptyAscii);
	fn(m_bfme48, "%s,", m_0C.m_item != 0 ? (char *)m_0C.m_item + 8 : g_bfmeEmptyAscii);
	fn(m_bfme48, "%s,", m_10.m_item != 0 ? (char *)m_10.m_item + 8 : g_bfmeEmptyAscii);
	fn(m_bfme48, "%d,", m_14);
	fn(m_bfme48, "%d,", m_18);
	fn(m_bfme48, "%s,", m_1C.m_item != 0 ? (char *)m_1C.m_item + 8 : g_bfmeEmptyAscii);
	fn(m_bfme48, "%s,", m_20.m_item != 0 ? (char *)m_20.m_item + 8 : g_bfmeEmptyAscii);
	fn(m_bfme48, "%d,", m_24);
	fn(m_bfme48, "%s,", m_28.m_item != 0 ? (char *)m_28.m_item + 8 : g_bfmeEmptyAscii);
	fn(m_bfme48, "%d,", m_2C);
	fn(m_bfme48, "%d,", m_30);
	fn(m_bfme48, "%d,", m_34);
	fn(m_bfme48, "%d,", m_38);
	fn(m_bfme48, "%s,", m_3C.m_item != 0 ? (char *)m_3C.m_item + 8 : g_bfmeEmptyAscii);
	fn(m_bfme48, "%d,", m_40);
	fn(m_bfme48, "%s\n", m_44.m_item != 0 ? (char *)m_44.m_item + 8 : g_bfmeEmptyAscii);
}
