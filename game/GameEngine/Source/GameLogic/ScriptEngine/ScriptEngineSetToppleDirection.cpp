// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB
// stlport
// ScriptEngine::setToppleDirection, retail 0x0034EA70, 451 bytes.
//
// The action-template table assigns action 230 to NAMED_SET_TOPPLE_DIRECTION.
// ScriptActions::doSetToppleDirection passes the named unit and an optional
// Coord3D to TheScriptEngine, whose global is also loaded by the direct caller
// at 0x002EFF20.  Retail stores the pairs in the list immediately before the
// named-reveal vector: the list object is at this+0x175F4 and its 0x18-byte
// nodes contain two links followed by {AsciiString, Coord3D}.
#define _STLP_NO_EXCEPTIONS 1
#include <list>

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

struct Coord3D
{
	Coord3D(void) {}
	Coord3D(const Coord3D &other) : x(other.x), y(other.y), z(other.z) {}
	Real x;
	Real y;
	Real z;
};

template <> inline bool StringBase<char>::isEmpty() const
{
	return m_data == 0 || m_data->length == 0;
}

template <> inline int StringBase<char>::compare(const StringBase<char> &other) const
{
	const int len = other.m_data ? other.m_data->length : 0;
	const char *data = other.m_data ? other.m_data->data : "";
	const int myLen = m_data ? m_data->length : 0;
	const char *myData = m_data ? m_data->data : "";
	const int result = memcmp(myData, data, myLen < len ? myLen : len);
	return result != 0 ? result : myLen - len;
}

typedef std::pair<AsciiString, Coord3D> AsciiStringCoord3DPair;
typedef std::list<AsciiStringCoord3DPair> ListAsciiStringCoord3D;
typedef ListAsciiStringCoord3D::iterator ListAsciiStringCoord3DIt;

class ScriptEngine
{
public:
	void setToppleDirection(const AsciiString &objectName,
		const Coord3D *direction);

private:
	char m_slice_pad[0x175F4];
	ListAsciiStringCoord3D m_toppleDirections;
};

// ?setToppleDirection@ScriptEngine@@QAEXABVAsciiString@@PBUCoord3D@@@Z
void ScriptEngine::setToppleDirection(const AsciiString &objectName,
	const Coord3D *direction)
{
	if (objectName.isEmpty()) {
		return;
	}

	ListAsciiStringCoord3DIt it;
	for (it = m_toppleDirections.begin(); it != m_toppleDirections.end(); ++it) {
		if (it->first.StringBase<char>::compare(objectName) == 0) {
			if (direction) {
				it->second = *direction;
			} else {
				m_toppleDirections.erase(it);
			}
			return;
		}
	}

	AsciiStringCoord3DPair newPair;
	newPair.first = objectName;
	newPair.second = *direction;
	m_toppleDirections.push_front(newPair);
}
