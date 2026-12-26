// ?parse_002368c0@@YAXPAVINI@@PAX1PBX@Z
// FieldParse table VA 0x010AF710 maps two rank-set fields to this parser.
// Retail RVA 0x002368C0 has a 90-byte body.
// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB
// stlport

#include <set>

// The set<int> insert at 0x002348E0 is owned by stlport_rb_tree_int_set_insert.cpp;
// declare it here so this unit does not emit a copy that differs from retail.
namespace _STL {
template <> _Rb_tree_iterator<int, _Nonconst_traits<int> >
_Rb_tree<int, int, _Identity<int>, less<int>, allocator<int> >::_M_insert(
	_Rb_tree_node_base *, _Rb_tree_node_base *, const int &, _Rb_tree_node_base *);
}

#include "../../../../Include/Common/ScalarTypes.h"



class INI
{
public:
	const char *getNextTokenOrNull( const char *seps );
	const char *getSeps( void ) const { return m_seps; }

	char m_unreconstructed_000[ 0x414 ];
	const char *m_seps;
};

typedef _STL::set<Int> BfmeRankSet;

void parse_002368c0( INI *ini, void *, void *store, const void * )
{
	for ( const char *token = ini->getNextTokenOrNull( ini->getSeps() ); token != 0;
		token = ini->getNextTokenOrNull( ini->getSeps() ) )
	{
		( (BfmeRankSet *)store )->insert( atoi( (char *)token ) );
	}
}
