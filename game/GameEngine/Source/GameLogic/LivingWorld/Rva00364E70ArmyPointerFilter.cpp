// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// The retail vector insert at 0x00363890 has no exception cleanup.
#define _STLP_NO_EXCEPTIONS 1

#include <vector>

extern "C" __declspec(dllimport) void *__cdecl memmove( void *destination, const void *source,
	unsigned int bytes );

class LivingWorldPlayerArmy
{
public:
	char m_unmodelled00[ 0x20 ];
	int m_startingCommandPoints;
	char m_unmodelled24[ 0x34 ];
};

struct Rva00364E70SelectedPointer
{
	LivingWorldPlayerArmy *m_army;
};


class Gen_ve_003628f0;

typedef std::vector<Gen_ve_003628f0 *> RvaPointerStdVector;
typedef _STL::allocator<Gen_ve_003628f0 *> RvaPointerAllocator;

// Four-byte element under the ledger's name. Declared only: gen_small/tgrid_111.cpp
// emits the retail base constructor, 0x003620E0.
struct Gen_t_003620e0_p4cd
{
	Gen_ve_003628f0 *m_pointer;
};
typedef _STL::allocator<Gen_t_003620e0_p4cd> RvaElementAllocator;
template <>
_STL::_Vector_base<Gen_t_003620e0_p4cd, RvaElementAllocator>::_Vector_base(
	size_t __n, const RvaElementAllocator &__a );

// The retail insert at 0x00363890 copies the elements with memmove, so this is
// STLport's body for trivially copyable elements under the pinned name.
template <>
inline __declspec( noinline ) void std::vector<Rva00364E70SelectedPointer>::_M_insert_overflow(
	Rva00364E70SelectedPointer *__position, const Rva00364E70SelectedPointer &__x,
	const _STL::__false_type &, size_type __fill_len, bool __atend )
{
	const size_type __old_size = size();
	const size_type __len = __old_size + _STL::max( __old_size, __fill_len );
	pointer __new_start = this->_M_end_of_storage.allocate( __len );
	pointer __new_finish = (pointer)_STL::__copy_trivial( this->_M_start, __position, __new_start );
	__new_finish = _STL::fill_n( __new_finish, __fill_len, __x );
	if( !__atend )
		__new_finish = (pointer)_STL::__copy_trivial( __position, this->_M_finish, __new_finish );
	_M_clear();
	_M_set( __new_start, __new_finish, __new_start + __len );
}

template <>
__declspec( noinline ) RvaPointerAllocator RvaPointerStdVector::get_allocator() const
{
	return _STLP_CONVERT_ALLOCATOR( ( const allocator_type & )this->_M_end_of_storage, Gen_ve_003628f0 * );
}

class RvaPointerVector : public
	_STL::_Vector_base<Gen_t_003620e0_p4cd, RvaElementAllocator>
{
public:
	typedef _STL::_Vector_base<Gen_t_003620e0_p4cd, RvaElementAllocator> Base;

	RvaPointerVector( const RvaPointerVector &other ) :
		Base( static_cast<unsigned int>( other._M_finish - other._M_start ),
			reinterpret_cast<const RvaElementAllocator &>( static_cast<const RvaPointerAllocator &>(
				reinterpret_cast<const RvaPointerStdVector &>( other ).get_allocator() ) ) )
	{
		Gen_ve_003628f0 * const *last = &other._M_finish->m_pointer;
		Gen_ve_003628f0 * const *first = &other._M_start->m_pointer;
		Gen_ve_003628f0 **destination = &this->_M_start->m_pointer;
		Gen_ve_003628f0 **finish = destination;
		if( last != first )
		{
			unsigned int bytes = static_cast<unsigned int>(
				reinterpret_cast<const char *>( last ) -
				reinterpret_cast<const char *>( first ) );
			finish = reinterpret_cast<Gen_ve_003628f0 **>(
				static_cast<char *>( memmove( destination, first, bytes ) ) + bytes );
		}
		this->_M_finish = reinterpret_cast<Gen_t_003620e0_p4cd *>( finish );
	}
};

class BfmeLivingWorldPlayerArmyCollection
{
public:
	RvaPointerVector collectModeFourArmyPointers();

private:
	char m_unmodelled[ 0x18 ];
	std::vector<LivingWorldPlayerArmy> m_playerArmies;
};

// ?collectModeFourArmyPointers@BfmeLivingWorldPlayerArmyCollection@@QAE?AVRvaPointerVector@@XZ
RvaPointerVector BfmeLivingWorldPlayerArmyCollection::collectModeFourArmyPointers()
{
	std::vector<Rva00364E70SelectedPointer> selected;
	for( unsigned int i = 0; i < m_playerArmies.size(); ++i )
	{
		if( m_playerArmies[ i ].m_startingCommandPoints == 4 )
		{
			Rva00364E70SelectedPointer army = { &m_playerArmies[ i ] };
			selected.push_back( army );
		}
	}
	return reinterpret_cast<const RvaPointerVector &>( selected );
}
