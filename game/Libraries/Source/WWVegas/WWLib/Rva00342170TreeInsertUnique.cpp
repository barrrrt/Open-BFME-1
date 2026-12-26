// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/asciistring_downloadmanager /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport

// ScriptEngine::assignTeamReference calls this tree insertion for the map at
// ScriptEngine+0x16064.  The canonical two-AsciiString key is shared with the
// unit-reference tree; the mapped word is the Team reference.
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#define _STLP_NO_EXCEPTIONS
#include "PreRTS.h"
#include "Common/AsciiString.h"

struct Rva0019BC70Key
{
	AsciiString first;
	AsciiString second;
};

namespace _STL
{
template <> struct less<Rva0019BC70Key>
{
	bool operator()( const Rva0019BC70Key &left,
		const Rva0019BC70Key &right ) const
	{
		return left.first.compare( right.first ) < 0
			|| ( !( right.first.compare( left.first ) < 0 )
				&& left.second.compare( right.second ) < 0 );
	}
};
}

class Team;
typedef _STL::pair<const Rva0019BC70Key, Team *> Rva00342170Pair;

typedef _STL::_Rb_tree<Rva0019BC70Key, Rva00342170Pair,
	_STL::_Select1st<Rva00342170Pair>, _STL::less<Rva0019BC70Key>,
	_STL::allocator<Rva00342170Pair> > Rva00342170Tree;

// The four-argument insert is retail 0x0033F780, matched under the mapped value
// Rva0033F780Value in RvaTreeMInsertRva0033F780.cpp; this unit only calls it.
namespace _STL
{
template <>
Rva00342170Tree::iterator Rva00342170Tree::_M_insert( _Rb_tree_node_base *x,
	_Rb_tree_node_base *y, const Rva00342170Pair &value, _Rb_tree_node_base *w );
}
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@URva0019BC70Key@@U?$pair@$$CBURva0019BC70Key@@PAVTeam@@@_STL@@U?$_Select1st@U?$pair@$$CBURva0019BC70Key@@PAVTeam@@@_STL@@@3@U?$less@URva0019BC70Key@@@3@V?$allocator@U?$pair@$$CBURva0019BC70Key@@PAVTeam@@@_STL@@@3@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBURva0019BC70Key@@PAVTeam@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBURva0019BC70Key@@PAVTeam@@@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBURva0019BC70Key@@PAVTeam@@@2@0@Z=?_M_insert@?$_Rb_tree@URva0019BC70Key@@U?$pair@$$CBURva0019BC70Key@@URva0033F780Value@@@_STL@@U?$_Select1st@U?$pair@$$CBURva0019BC70Key@@URva0033F780Value@@@_STL@@@3@U?$less@URva0019BC70Key@@@3@V?$allocator@U?$pair@$$CBURva0019BC70Key@@URva0033F780Value@@@_STL@@@3@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBURva0019BC70Key@@URva0033F780Value@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBURva0019BC70Key@@URva0033F780Value@@@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBURva0019BC70Key@@URva0033F780Value@@@2@0@Z")

template _STL::pair<Rva00342170Tree::iterator, bool>
Rva00342170Tree::insert_unique( const Rva00342170Pair & );
