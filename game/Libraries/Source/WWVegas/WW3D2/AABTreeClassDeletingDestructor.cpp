// cl: /DNDEBUG /MD /EHsc
//
// WW3D AABTreeClass scalar-deleting destructor.  Three matched constructors
// install vtable 0x0113E678; after RefCountClass::Delete_This, its second slot
// is the deleting wrapper at retail RVA 0x0096ACA0.

// The first slot of vtable 0x0113E678 is RefCountClass::Delete_This.
class __declspec(novtable) RefCountClass
{
public:
	RefCountClass();
	virtual void Delete_This();

protected:
	virtual ~RefCountClass();
};

class AABTreeClass : public RefCountClass
{
public:
	enum ForceTag { FORCE };
	__forceinline AABTreeClass(ForceTag) {}
	virtual ~AABTreeClass();
};

// Retail 0x0096A920 is matched as bfmeClearVJS in Common/BfmeConv1393.cpp; the
// constructors above prove it is this destructor.
#pragma comment(linker, "/alternatename:??1AABTreeClass@@UAE@XZ=?bfmeClearVJS@BfmeThingVJS@@QAEXXZ")

// ?Force_AABTreeClass_Deleting_Destructor@@YAPAVAABTreeClass@@XZ absent-from-retail
// Emits the wrapper through the vtable of a constructed object.
AABTreeClass *Force_AABTreeClass_Deleting_Destructor()
{
	return new AABTreeClass(AABTreeClass::FORCE);
}
