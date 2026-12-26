// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: LargeGroupAudioKeyMap key-string builder, retail 0x003D37E0,
// 264 bytes. The xfer method at 0x003D3930 calls this helper while saving.

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

template <> inline bool StringBase<char>::isEmpty() const
{
	return m_data == 0 || m_data->length == 0;
}

template <> inline void StringBase<char>::concat(char c)
{
	concat(&c, 1);
}

template <> inline void StringBase<char>::concat(const StringBase<char> &s)
{
	const int length = s.m_data ? s.m_data->length : 0;
	const char *data = s.m_data ? s.m_data->data : "";
	concat(data, length);
}

namespace _STL
{

struct _Rb_tree_node_base
{
	bool m_color;
	_Rb_tree_node_base *m_parent;
	_Rb_tree_node_base *m_left;
	_Rb_tree_node_base *m_right;
};

template <class Dummy> class _Rb_global
{
public:
	static _Rb_tree_node_base *_M_increment(_Rb_tree_node_base *node);
};

}

struct LargeGroupAudioKeyRecord : _STL::_Rb_tree_node_base
{
	AsciiString m_name;
	unsigned int m_key;
	unsigned int m_useCount;
};

// The key-record tree at VA 012F1050 is defined (and constructed by $E
// initializer 0x00C6B390) in Rva00C6B390StaticInitializers.cpp; its first
// word is the header node this TU walks from.
struct Rva00C6B390Init;
// Retire ?g_rva012F1050@@3URva00C6B390Init@@A
extern "C" Rva00C6B390Init __identifier("?TheBfmeObject_00C6FF00@@3VGen_00C6FF00Target@@A");
#define g_lgaKeyRecordSentinel (*reinterpret_cast<LargeGroupAudioKeyRecord **>(&__identifier("?TheBfmeObject_00C6FF00@@3VGen_00C6FF00Target@@A")))

class LargeGroupAudioKeyMap
{
public:
	AsciiString bfmeBuildKeyString();

private:
	unsigned int *m_wordsBegin;
	unsigned int *m_wordsEnd;
	unsigned int *m_wordsCapacity;
};

// ?bfmeBuildKeyString@LargeGroupAudioKeyMap@@QAE?AVAsciiString@@XZ
AsciiString LargeGroupAudioKeyMap::bfmeBuildKeyString()
{
	AsciiString result;
	LargeGroupAudioKeyRecord *record =
		(LargeGroupAudioKeyRecord *)g_lgaKeyRecordSentinel->m_left;

	while (record != g_lgaKeyRecordSentinel)
	{
		unsigned int key = record->m_key;
		unsigned int word = key >> 5;
		unsigned int mask = 1 << (key & 0x1F);
		if (m_wordsEnd - m_wordsBegin > word &&
			(m_wordsBegin[word] & mask) != 0)
		{
			if (!result.isEmpty())
				result.StringBase<char>::concat(' ');
			result.StringBase<char>::concat(record->m_name);
		}

		record = (LargeGroupAudioKeyRecord *)
			_STL::_Rb_global<bool>::_M_increment(record);
	}

	return result;
}
