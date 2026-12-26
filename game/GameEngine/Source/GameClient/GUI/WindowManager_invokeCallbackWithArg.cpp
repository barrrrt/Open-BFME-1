// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stringinline /D_STLP_USE_STATIC_LIB
// stlport
//
// The argument-carrying callback map at WindowManager+0x1C (filled by
// bindShownWithArg).  The only caller, the static wrapper at 0x007832B0, loads
// ECX from g_theWindowManager (0x012F19E8) and calls ILT 0x000095A2.  Retail
// looks the name up, retries without the level prefix, then invokes the
// stored functor (vtable slot 1) with the stored argument.  The method's own
// name is not proven, so it keeps its address.

#include "StringInline.h"
#include <exception>
#include <hash_map>
#include <string.h>
#pragma intrinsic(memcmp)

class FunctorNotSet : public std::exception
{
public:
	FunctorNotSet() : std::exception() {}
};

class FunctorWrapperHead
{
public:
	virtual ~FunctorWrapperHead();
	virtual void invoke( void *argument, void *context, int flag );

	int m_refCount;
};

struct Rva0046C2A0Mapped
{
	FunctorWrapperHead *m_callback;
	void *m_value;
};

namespace rts
{
template <class T> struct hash;
template <class T> struct equal_to;

template <> struct hash<AsciiString>
{
	unsigned int operator()( AsciiString value ) const;
};

// Retail's lookups (0x0046A130, 0x0046A200, 0x0046A610) inline this compare: the
// length halfword at +4 and the characters at +8, as RvaHashFindAsciiString.cpp has it.
struct StringBody
{
	int m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	char m_text[1];
};

struct StringView
{
	StringBody *m_data;

	__forceinline int compare( const StringView &other ) const
	{
		const int length = other.m_data ? other.m_data->m_length : 0;
		const char *text = other.m_data ? &other.m_data->m_text[0] : "";
		const int ownLength = m_data ? m_data->m_length : 0;
		const char *ownText = m_data ? &m_data->m_text[0] : "";
		int result = memcmp( ownText, text, ownLength < length ? ownLength : length );
		return result != 0 ? result : ownLength - length;
	}
};

template <> struct equal_to<AsciiString>
{
	__forceinline int operator()( const AsciiString &left, const AsciiString &right ) const
	{
		return reinterpret_cast<const StringView &>( left ).compare(
			reinterpret_cast<const StringView &>( right ) ) == 0;
	}
};
}

typedef std::hash_map<AsciiString, Rva0046C2A0Mapped,
	rts::hash<AsciiString>, rts::equal_to<AsciiString> > CallbackWithArgumentMap;

extern const char *__cdecl bfmeSkipLevelPrefix( const char *key );

class WindowManager
{
public:
	void invokeCallbackWithArg_0046CE60( const char *name, void *context );
	char *method_0046CF80( const char *name );

private:
	unsigned char m_pad[0x1C];
	CallbackWithArgumentMap m_callbacks;
};

void WindowManager::invokeCallbackWithArg_0046CE60( const char *name, void *context )
{
	CallbackWithArgumentMap::iterator it = m_callbacks.find( AsciiString( name ) );
	if( it == m_callbacks.end() )
		it = m_callbacks.find( AsciiString( bfmeSkipLevelPrefix( name ) ) );
	if( it != m_callbacks.end() )
	{
		void *argument = it->second.m_value;
		FunctorWrapperHead *callback = it->second.m_callback;
		if( callback == 0 )
			throw FunctorNotSet();
		callback->invoke( argument, context, 1 );
	}
}

// The same lookup as above, but the callback writes text into a fresh 255-byte
// buffer (flag 0), which is returned whether or not a callback was found.  The
// wrapper at 0x007832D0 reaches it through ILT 0x0001DF43.
char *WindowManager::method_0046CF80( const char *name )
{
	char *result = new char[255];
	result[0] = 0;
	CallbackWithArgumentMap::const_iterator it;
	const CallbackWithArgumentMap *map;
	{
		AsciiString key( name );
		map = &m_callbacks;
		it._M_cur = map->find( key )._M_cur;
	}
	if( it._M_cur == 0 )
	{
		AsciiString key( bfmeSkipLevelPrefix( name ) );
		it = map->find( key );
	}
	if( it._M_cur != 0 )
	{
		void *argument = it->second.m_value;
		FunctorWrapperHead *callback = it->second.m_callback;
		if( callback == 0 )
			throw FunctorNotSet();
		callback->invoke( argument, result, 0 );
		return result;
	}
	return result;
}
