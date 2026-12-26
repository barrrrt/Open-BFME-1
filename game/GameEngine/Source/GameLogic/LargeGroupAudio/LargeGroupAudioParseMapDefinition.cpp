// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// LargeGroupAudio::parseLargeGroupAudioMapDefinition, retail 0x003D2490 (800
// bytes, cdecl). The INI block table names it. It creates TheLargeGroupAudio on
// demand, finds the named audio map in the full list and in the base list, and
// then either registers a new map, chains an override onto the found one, or
// reparses the found one in place. The base-list search result is unused, as in
// retail.

#include <vector>
#include "ascii_string.h"

extern "C" __declspec(dllimport) int __cdecl _memicmp(const void *buf1, const void *buf2, unsigned int count);

extern const char g_bfmeEmptyAscii[];

// The case-insensitive comparison is inlined at this call site.
template<> inline int StringBase<char>::compareNoCase(const StringBase<char> &str) const
{
	int len = str.m_data ? str.m_data->length : 0;
	const char *data = str.m_data ? str.m_data->data : g_bfmeEmptyAscii;
	int myLen = m_data ? m_data->length : 0;
	const char *myData = m_data ? m_data->data : g_bfmeEmptyAscii;
	int result = _memicmp(myData, data, myLen < len ? myLen : len);
	return result != 0 ? result : myLen - len;
}

struct FieldParse;

enum { INI_LOAD_CREATE_OVERRIDES = 2 };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	int getLoadType() const { return m_loadType; }

	const char *getNextToken( const char *seps = 0 );
	void initFromINI( void *what, const FieldParse *parseTable );
	static void parseBool( INI *ini, void *instance, void *store, const void *userData );
	static void parseInt( INI *ini, void *instance, void *store, const void *userData );
	static void parseReal( INI *ini, void *instance, void *store, const void *userData );

private:
	unsigned char m_unmodelled_00[ 8 ];
	int m_loadType;										// +0x08
};

extern void j_0000d84b();		// ILT to SoundKeyPair's reset 0x003CFBA0
extern void j_0004994a();		// ILT to the audio-map copy 0x003D21C0

class SoundKeyPair
{
public:
	__forceinline void clear()
	{
		typedef void (SoundKeyPair::*Clear)();
		union { void (*raw)(); Clear member; } call;
		call.raw = j_0000d84b;
		(this->*call.member)();
	}
};

class LargeGroupAudio
{
public:
	// The ILT order confirms the nested name.
	class AudioMap
	{
	public:
		AudioMap( AsciiString name );

		__forceinline void copy( const AudioMap &source )
		{
			typedef void (AudioMap::*Copy)( const AudioMap & );
			union { void (*raw)(); Copy member; } call;
			call.raw = j_0004994a;
			(this->*call.member)( source );
		}
		void markAsOverride() { m_isOverride = true; }
		void setNextOverride( AudioMap *next ) { m_nextOverride = next; }
		const AsciiString &getName() const { return m_name; }
		void clearSounds()
		{
			for( _STL::vector<SoundKeyPair *>::iterator it = m_sounds.begin(); it != m_sounds.end(); ++it )
				(*it)->clear();
		}

	private:
		void *m_vtable;
		AudioMap *m_nextOverride;						// +0x04
		bool m_isOverride;								// +0x08
		unsigned char m_unmodelled_0C[ 8 ];
		AsciiString m_name;								// +0x14
		_STL::vector<SoundKeyPair *> m_sounds;			// +0x18
		unsigned char m_unmodelled_24[ 0xA8 - 0x24 ];
	};

	LargeGroupAudio();

	static void parseLargeGroupAudioMapDefinition( INI *ini );

private:
	unsigned char m_unmodelled_00[ 0x0C ];
	_STL::vector<AudioMap *> m_audioMaps;				// +0x0C
	_STL::vector<AudioMap *> m_baseAudioMaps;			// +0x18
	_STL::vector<AudioMap *> m_mapSpecificAudioMaps;	// +0x24
	unsigned char m_unmodelled_30[ 8 ];
};

extern LargeGroupAudio *TheLargeGroupAudio;				// 0x012F1044
struct FieldParse
{
	const char *token;
	void (*parse)( INI *ini, void *instance, void *store, const void *userData );
	const void *userData;
	int offset;
};

extern void j_00042b4a();		// ILT to LargeGroupAudioMap::parseSound 0x003D0C40
extern void j_0002ba94();		// ILT to 0x000B9CC0
extern void j_00038708();		// ILT to 0x000B9D20
extern void j_00022be7();		// ILT to 0x00369AD0
class Rva00029B9AThunk { public: static void parseFromINI( INI *ini, void *instance, void *store, const void *userData ); };
typedef void (*FieldParseProc)( INI *ini, void *instance, void *store, const void *userData );

// Retail .rdata VA 0x010EE310 (176 B + 16 B terminator): the LargeGroupAudioMap
// block fields. Slots and offsets are read from the retail table.
extern const FieldParse g_Va010EE310[];
const FieldParse g_Va010EE310[] =
{
	{ "Size", INI::parseReal, 0, 0x0C },
	{ "Sound", (FieldParseProc)j_00042b4a, 0, 0x18 },
	{ "StartThreshold", INI::parseInt, 0, 0x8C },
	{ "StopThreshold", INI::parseInt, 0, 0x90 },
	{ "HandOffModeDuration", (FieldParseProc)j_0002ba94, 0, 0x94 },
	{ "MaximumAudioSpeed", (FieldParseProc)j_00038708, 0, 0x10 },
	{ "RequiredModelConditionFlags", (FieldParseProc)j_00022be7, 0, 0x24 },
	{ "ExcludedModelConditionFlags", (FieldParseProc)j_00022be7, 0, 0x4C },
	{ "RequiredObjectStatusBits", Rva00029B9AThunk::parseFromINI, 0, 0x74 },
	{ "ExcludedObjectStatusBits", Rva00029B9AThunk::parseFromINI, 0, 0x80 },
	{ "IgnoreStealthedUnits", INI::parseBool, 0, 0x96 },
	{ 0, 0, 0, 0 }
};

// ?parseLargeGroupAudioMapDefinition@LargeGroupAudio@@SAXPAVINI@@@Z
void LargeGroupAudio::parseLargeGroupAudioMapDefinition( INI *ini )
{
	if( TheLargeGroupAudio == 0 )
		TheLargeGroupAudio = new LargeGroupAudio;

	AsciiString name( ini->getNextToken( 0 ) );

	_STL::vector<AudioMap *>::iterator it;
	for( it = TheLargeGroupAudio->m_audioMaps.begin(); it != TheLargeGroupAudio->m_audioMaps.end(); ++it )
		if( (*it)->getName().StringBase<char>::compareNoCase( (const StringBase<char> &)name ) == 0 )
			break;

	_STL::vector<AudioMap *>::iterator baseIt;
	for( baseIt = TheLargeGroupAudio->m_baseAudioMaps.begin(); baseIt != TheLargeGroupAudio->m_baseAudioMaps.end(); ++baseIt )
		if( (*baseIt)->getName().StringBase<char>::compareNoCase( (const StringBase<char> &)name ) == 0 )
			break;

	AudioMap *audioMap;
	if( it == TheLargeGroupAudio->m_audioMaps.end() )
	{
		audioMap = new AudioMap( name );
		TheLargeGroupAudio->m_audioMaps.push_back( audioMap );
		if( ini->getLoadType() == INI_LOAD_CREATE_OVERRIDES )
		{
			audioMap->markAsOverride();
			TheLargeGroupAudio->m_mapSpecificAudioMaps.push_back( audioMap );
		}
		else
		{
			TheLargeGroupAudio->m_baseAudioMaps.push_back( audioMap );
		}
	}
	else if( ini->getLoadType() == INI_LOAD_CREATE_OVERRIDES )
	{
		audioMap = new AudioMap( name );
		audioMap->copy( **it );
		audioMap->markAsOverride();
		(*it)->setNextOverride( audioMap );
		(*it)->clearSounds();
		*it = audioMap;
	}
	else
	{
		audioMap = *it;
	}

	ini->initFromINI( audioMap, g_Va010EE310 );
}
