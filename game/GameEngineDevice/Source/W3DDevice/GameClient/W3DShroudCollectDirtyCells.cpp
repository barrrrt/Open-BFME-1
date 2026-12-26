// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Retail 0x0071B770. Walk the two fog byte planes and collect changed cells.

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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DShroud.h
class W3DShroud
{
public:
	void collectDirtyCells();

	int m_numCellsX;
	int m_numCellsY;
	int m_numMaxVisibleCellsX;
	int m_numMaxVisibleCellsY;
	float m_cellWidth;
	float m_cellHeight;
	void *m_shroudData;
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
	unsigned char *m_finalFogData;
	unsigned char *m_currentFogData;
	unsigned char m_trackDirtyCells;
	unsigned char m_pad41[3];
	_STL::set<int> m_dirty;
};

void W3DShroud::collectDirtyCells()
{
	reinterpret_cast<_STL::set<Gen_t_00234730_m4pod> &>(m_dirty).clear();

	unsigned char *a = m_currentFogData;
	unsigned char *b = m_finalFogData;
	int cell;
	int y = 0;
	cell = 0;
	for (; y < m_numCellsY; ++y)
	{
		for (int x = 0; x < m_numCellsX; ++x, ++a, ++b, ++cell)
		{
			if (*a != *b)
				m_dirty.insert(cell);
		}
	}
	m_trackDirtyCells = 1;
}
