// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/asciistring_downloadmanager /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x001426A0 (629 B): STLport _Rb_tree::insert_unique(iterator hint,
// const value&) for SparseMatchFinder<ArmorTemplateSet, BitFlags<11>>::MatchMap,
// a byte-twin (tools/twin_scan.py) of the hinted insert_unique at 0x0019AA50
// (Rva0019AA50TreeInsertUnique.cpp): same compile chain (PreRTS.h,
// _BFME_RETAIL_TREE_INSERT_LAYOUT, _STLP_NO_EXCEPTIONS), only the comparator
// and node-insert callees differ. The comparator is the already-matched
// out-of-line ??RMapHelper@?$SparseMatchFinder@VArmorTemplateSet@@V?$BitFlags@$0L@@@@@
// (SparseMatchFinderMapHelperThunks.cpp; the Armor sibling of the WeaponTemplateSet body in STLWeaponTemplateSetBitFlagsHintedInsertUnique.cpp, proven by the matched ILT caller in SparseMatchFinderArmorBitFlagsTreeInsertUniqueThunk.cpp). SparseMatchFinder is restated here with
// MapHelper::operator() given a VISIBLE body under __declspec(noinline): a
// declared-only comparator is opaque to MSVC 7.1, which then assumes the call may
// write the tree, reloads the header pointer after it and cannot cross-jump the
// three `return insert_unique(v).first;` tails (661 B). With the body visible the
// call is still emitted out of line (and pinned), but the compiler knows it is
// side-effect free and produces retail's 629 B layout. See docs/shape_levers.md.
// The reference BitFlags template is renamed away with a macro so a one-word
// stand-in can carry the mangled name; the body only compares keys by reference.

#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#define _STLP_NO_EXCEPTIONS
#define BitFlags RealBitFlags   // keep the reference header's template out of the way
#include "PreRTS.h"
#include "Common/AsciiString.h"
#undef BitFlags

class ArmorTemplateSet;

template <int Bits>
class BitFlags
{
public:
	unsigned int m_bits;
	bool test(int pos) const { return (m_bits & (1u << (pos & 0x1f))) != 0; }
};

// The retail 0x0000A9A2 thunk and 0x00140740 loop, identical COMDATs of the ones in
// SparseMatchFinderMapHelperThunks.cpp.
class ArmorMapHelperShim
{
public:
	__declspec(noinline) bool call(const BitFlags<11> &a, const BitFlags<11> &b) const
	{
		int i;
		for (i = 0; i < 29; ++i)
		{
			bool aVal = a.test(i);
			bool bVal = b.test(i);
			if (aVal && bVal) continue;
			if (!aVal && !bVal) continue;
			if (!aVal) return true;
			return false;
		}
		return false;
	}
};

template <class Set, class Flags>
class SparseMatchFinder
{
public:
	struct MapHelper
	{
		__declspec(noinline) bool operator()(const Flags &a, const Flags &b) const
		{
			return ((const ArmorMapHelperShim *)this)->call(a, b);
		}
	};
};

typedef BitFlags<11> WeaponSetFlags;
typedef SparseMatchFinder<ArmorTemplateSet, WeaponSetFlags>::MapHelper ArmorTemplateSetMapHelper;
typedef _STL::pair<const WeaponSetFlags, const ArmorTemplateSet *> ArmorTemplateSetPair;
typedef _STL::_Rb_tree<const WeaponSetFlags, ArmorTemplateSetPair,
	_STL::_Select1st<ArmorTemplateSetPair>, ArmorTemplateSetMapHelper,
	_STL::allocator<ArmorTemplateSetPair> > ArmorTemplateSetTree;

// Not emitted here: this header's node allocation differs from retail 0x00140EA0.
template <> ArmorTemplateSetTree::iterator ArmorTemplateSetTree::_M_insert(
	_STL::_Rb_tree_node_base *, _STL::_Rb_tree_node_base *,
	const ArmorTemplateSetPair &, _STL::_Rb_tree_node_base * );

template ArmorTemplateSetTree::iterator
ArmorTemplateSetTree::insert_unique( ArmorTemplateSetTree::iterator,
	const ArmorTemplateSetPair & );

// The un-hinted insert_unique and the find of the same tree (dumps beside the
// hinted insert: 0x00140F90/0x00141150 and 0x00141220/0x001412A0).
template _STL::pair<ArmorTemplateSetTree::iterator, bool> ArmorTemplateSetTree::insert_unique( const ArmorTemplateSetPair & );
const ArmorTemplateSetPair *bfmeFindAnchorArmorTemplateSetTree( const ArmorTemplateSetTree &tree, const WeaponSetFlags &key )
{
	ArmorTemplateSetTree::const_iterator it = tree.find( key );
	if ( it == tree.end() )
		return 0;
	return &( *it );
}
