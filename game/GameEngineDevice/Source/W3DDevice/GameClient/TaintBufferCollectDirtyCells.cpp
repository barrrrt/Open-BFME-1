// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Retail 0x007279B0: clear the dirty-cell tree and collect changed taint cells.
//
// TaintBuffer is a descriptive name, not a recovered EA one.  What the exe
// proves is the subject: the GlobalData FieldParse table at 0x00C77018 maps the
// INI keys TaintOn to +0xCF5, TaintAlpha to +0xCA0 and TaintColor to +0xC88
// (targets/game/reverse/field_names.csv), every body in this family gates on TheWritableGlobalData
// ->m_taintOn, TaintBuffer::init drives TheTaintManager -- the literal at 0x79060 --
// and the shaders it feeds are shaders\terraintaint.pso and terraintaint2.pso.
// The object itself is the render-side cell buffer for that overlay: a cell grid
// sized from WorldHeightMap, a destination texture it reacquires, and a dirty-cell
// set, which is the same shape W3DShroud has for the shroud.  No __FILE__ literal
// reaches this code run, so the retail class name is still unknown.

#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <set>

// The set<int> insert at 0x002348E0 is owned by stlport_rb_tree_int_set_insert.cpp;
// declare it here so this unit does not emit a copy that differs from retail.
namespace _STL {
template <> _Rb_tree_iterator<int, _Nonconst_traits<int> >
_Rb_tree<int, int, _Identity<int>, less<int>, allocator<int> >::_M_insert(
	_Rb_tree_node_base *, _Rb_tree_node_base *, const int &, _Rb_tree_node_base *);
}

// Retail clears the set through the folded _M_erase at 0x00234730, which the
// ledger matches under this four-byte element.
struct Gen_t_00234730_m4pod
{
	int m_value;
};

namespace _STL {
template <> void _Rb_tree<Gen_t_00234730_m4pod, Gen_t_00234730_m4pod,
	_Identity<Gen_t_00234730_m4pod>, less<Gen_t_00234730_m4pod>,
	allocator<Gen_t_00234730_m4pod> >::_M_erase(_Rb_tree_node<Gen_t_00234730_m4pod> *);
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/texture.h
class TextureBaseClass
{
public:
	void Release_Ref();
};

class TexHandle
{
public:
	TexHandle() : m_p(0) {}
	~TexHandle()
	{
		if (m_p)
			m_p->Release_Ref();
	}
	TextureBaseClass *m_p;
};

class TaintBuffer
{
public:
	void collectDirtyCells();

	int m_numCellsX;
	int m_numCellsY;
	int m_numMaxVisibleCellsX;
	int m_numMaxVisibleCellsY;
	float m_cellWidth;
	float m_cellHeight;
	void *m_taintData;
	TexHandle m_dstTexture;
	void *m_20;
	void *m_24;
	int m_shroudFilter;
	int m_2c;
	int m_30;
	unsigned char m_34;
	unsigned char m_clearDstTexture;
	unsigned char m_borderShroudLevel;
	unsigned char m_pad37;
	unsigned char *m_cellLevels;
	unsigned char *m_referenceCellLevels;
	unsigned char m_trackDirtyCells;
	unsigned char m_pad41[3];
	_STL::set<int> m_dirty;
};

// ?collectDirtyCells@TaintBuffer@@QAEXXZ
void TaintBuffer::collectDirtyCells()
{
	reinterpret_cast<_STL::set<Gen_t_00234730_m4pod> &>(m_dirty).clear();

	unsigned char *a = m_referenceCellLevels;
	unsigned char *cellLevel = m_cellLevels;
	int cell;
	int y = 0;
	cell = 0;
	for (; y < m_numCellsY; ++y)
	{
		for (int x = 0; x < m_numCellsX; ++x, ++a, ++cellLevel, ++cell)
		{
			if (*a != *cellLevel)
				m_dirty.insert(cell);
		}
	}
	m_trackDirtyCells = 1;
}
