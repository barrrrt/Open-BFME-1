// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for Script.
// Constructor 0x00352BA0 installs dedicated vtable 0x00CE858C; its slot
// zero routes through ILT 0x0002D510 to this 30-byte wrapper, whose complete
// destructor route ILT 0x0003F94F reaches cleanup body 0x00352C20.

// Retail reaches 0x00352C20 through ILT 0x0003F94F; BfmeConv1653.cpp holds that body.
#pragma comment(linker, "/alternatename:??1Script@@MAE@XZ=??1Script@@UAE@XZ")
// Vtable 0x010E858C: destructor, 0x00352C00, 0x00352C10 and 0x00350EF0.
#pragma comment(linker, "/alternatename:?getSnapshotName@Script@@UBEPBDXZ=?name@Rva00352C10Named@@QBEPBDXZ")
#pragma comment(linker, "/alternatename:?xfer@Script@@UAEXPAVXfer@@@Z=?run@Rva00350EF0@@QAEXPAVGen00350EF0Arg@@@Z")
class Xfer;
class Script
{
protected:
	virtual ~Script();
	virtual void loadPostProcess();
public:
	virtual const char *getSnapshotName() const;
	virtual void xfer( Xfer *xfer );
private:
	// ??0Script@@AAE@H@Z absent-from-retail: only emits the vtable, so that the
	// real constructor 0x00352BA0 keeps its name for itself.
	Script( int ) {}
	friend void forceScriptDeletingDestructor();
};

void forceScriptDeletingDestructor()
{
	Script value( 0 );
}
