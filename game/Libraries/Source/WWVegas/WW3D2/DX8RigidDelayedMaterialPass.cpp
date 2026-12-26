// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/sweep

#include "mempool.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/matpass.h
class MaterialPassClass
{
public:
    int vtable;
    int references;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/mesh.h
class MeshClass
{
public:
    int vtable;
    int references;
};

class MatPassTaskClass;

// dx8renderer.cpp defines the pool at VA 0x0134B13C and its allocator
// at RVA 0x009452D0. Use its specialization here.
template <> MatPassTaskClass *ObjectPoolClass<MatPassTaskClass, 256>::Allocate_Object_Memory();
template <> void ObjectPoolClass<MatPassTaskClass, 256>::Free_Object_Memory(MatPassTaskClass *);

class MatPassTaskClass : public AutoPoolClass<MatPassTaskClass, 256>
{
public:
    MaterialPassClass *pass;
    MeshClass *mesh;
    MatPassTaskClass *next;

    MatPassTaskClass(MaterialPassClass *new_pass, MeshClass *new_mesh) :
        pass(new_pass), mesh(new_mesh), next(0)
    {
        ++pass->references;
        ++mesh->references;
    }
};

// The call at 0x0092E849 targets a nonvirtual list insertion at +0xD0.
// The rigid delayed-pass override uses +0xF8 and a different flag.
class Rva00946740
{
public:
    void method(MaterialPassClass *pass, MeshClass *mesh);
};

void Rva00946740::method(MaterialPassClass *pass, MeshClass *mesh)
{
    struct Layout
    {
        unsigned char prefix[0xd0];
        MatPassTaskClass *head;
        MatPassTaskClass *tail;
        unsigned char middle[0x15];
        bool anything_to_render;
    };
    Layout *list = reinterpret_cast<Layout *>(this);
    MatPassTaskClass *task = new MatPassTaskClass(pass, mesh);
    if (list->head == 0) {
        list->head = task;
    } else {
        list->tail->next = task;
    }
    list->tail = task;
    list->anything_to_render = true;
}
