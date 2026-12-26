// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/psplayerstats /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include
// stlport

// Retail's PSPlayerStats map accessor uses the direct value-type constructor.
// Keep this STLport instantiation isolated from PersistentStorageThread.cpp,
// whose PreRTS include has already selected the VC7 default-constructor bug
// workaround before its map templates are parsed.
#include <stl/_config.h>
#undef _STLP_DEFAULT_CONSTRUCTOR_BUG
#include <map>
#include <string>

#include "Lib/BaseType.h"
#include "GameNetwork/GameSpy/PersistentStorageThread.h"

typedef _STL::map<Int, PSPlayerStats> PlayerStatsMap;

// Declared only: PersistentStorageThread.cpp instantiates the tree insert.
namespace _STL {
typedef _Rb_tree<Int, pair<const Int, PSPlayerStats>, _Select1st<pair<const Int, PSPlayerStats> >,
	less<Int>, allocator<pair<const Int, PSPlayerStats> > > PlayerStatsTree;
template <> PlayerStatsTree::iterator PlayerStatsTree::_M_insert(_Rb_tree_node_base *,
	_Rb_tree_node_base *, const pair<const Int, PSPlayerStats> &, _Rb_tree_node_base *);
}

template PSPlayerStats &PlayerStatsMap::operator[](const Int &key);
