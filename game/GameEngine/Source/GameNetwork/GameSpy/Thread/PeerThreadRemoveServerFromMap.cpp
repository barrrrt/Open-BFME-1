// ?removeServerFromMap@PeerThreadClass@@QAEHPAU_SBServer@@@Z
// Retail RVA 0x00647F90; PeerThreadClass callback target through ILT 0x0000252C.
// Exact BFME body: 519 bytes, 13 relocations, verified by the limited fleet probe.
// This TU is intentionally focused: PeerThread.cpp's broader STL configuration
// selects different incremental-link helper routes for the same source shape.
// The 4-byte key queue view preserves the retail j_00036c82 helper route;
// the integer key remains an lvalue at the call site, so no conversion code is
// emitted.  The map value facade is one pointer slot with the production
// SBServer comparison; its existing Gen_t_00644050_p4pod erase body is the
// verified 146-byte ICF twin at retail 0x00644BB0, reached via j_0004a8db.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
#define _STLP_NO_EXCEPTIONS 1
#include <queue>
#include <map>
#include "../../../../Include/Common/ScalarTypes.h"
struct _SBServer;
typedef _SBServer *SBServer;
struct Gen_t_00644050_p4pod
{
    SBServer value;
    bool operator==(SBServer other) const { return value == other; }
};
// Retail's queue calls land at ILT 0x0002694A (_M_initialize_map, 0x003684C0)
// and 0x00036C82 (_M_push_back_aux_v, 0x00369710). The ledger owns both as the
// deque of this 4-byte element, not as deque<void *> (0x003546E0).
struct ModifierKey0036A140
{
    int value;
};
// The key needs no destruction, so retail's deque destructor only frees blocks.
namespace _STL {
    template<> struct __type_traits<ModifierKey0036A140> {
        typedef __true_type this_dummy_member_must_be_first;
        typedef __false_type has_trivial_default_constructor;
        typedef __false_type has_trivial_copy_constructor;
        typedef __false_type has_trivial_assignment_operator;
        typedef __true_type has_trivial_destructor;
        typedef __false_type is_POD_type;
    };
}
namespace Rva00647F90
{
class PeerThreadClass
{
public:
    Int removeServerFromMap(SBServer server);
private:
    char m_beforeStagingMap[0x20c];
    std::map<Int, Gen_t_00644050_p4pod> m_stagingServers;
};
Int PeerThreadClass::removeServerFromMap(SBServer server)
{
    std::queue<ModifierKey0036A140> handles;
    for (std::map<Int, Gen_t_00644050_p4pod>::iterator it = m_stagingServers.begin();
        it != m_stagingServers.end(); ++it)
    {
        if (it->second == server)
            handles.push(*(ModifierKey0036A140 *)&it->first);
    }
    Int result = 0;
    while (!handles.empty())
    {
        result = (Int)handles.front().value;
        m_stagingServers.erase(result);
        handles.pop();
    }
    return result;
}
}
