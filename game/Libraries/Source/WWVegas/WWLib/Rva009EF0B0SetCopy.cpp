// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
#pragma auto_inline(off)
#include <set>
#pragma auto_inline(on)
struct Gen_t_009ee8e0_k4 {
 int a[1];
 Gen_t_009ee8e0_k4();
 Gen_t_009ee8e0_k4(const Gen_t_009ee8e0_k4 &);
 Gen_t_009ee8e0_k4 &operator=(const Gen_t_009ee8e0_k4 &);
};
// Declared only: retail 0x00135D10 is emitted by Gen00135D10TreeCopy.cpp; the
// copy this TU would emit has an exception frame that retail lacks.
namespace _STL {
template <> _Rb_tree_node<Gen_t_009ee8e0_k4> *_Rb_tree<Gen_t_009ee8e0_k4, Gen_t_009ee8e0_k4,
	_Identity<Gen_t_009ee8e0_k4>, less<Gen_t_009ee8e0_k4>, allocator<Gen_t_009ee8e0_k4> >::_M_copy(
	_Rb_tree_node<Gen_t_009ee8e0_k4> *, _Rb_tree_node<Gen_t_009ee8e0_k4> *);
}
bool operator<(const Gen_t_009ee8e0_k4 &, const Gen_t_009ee8e0_k4 &);
template class _STL::set<Gen_t_009ee8e0_k4>;
