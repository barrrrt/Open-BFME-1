// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for InactiveBody.
// The exact constructor at 0x00213BF0 installs dedicated vtable 0x010A8B74;
// slot zero routes through ILT 0x0003648A to this 30-byte wrapper, whose
// complete destructor is reached through ILT 0x0003C867.

class InactiveBody
{
protected:
	virtual ~InactiveBody();
private:
	// Retail's destructor is protected (ILT 0x0003C867 CONFIRMS @@MAE and
	// contradicts @@UAE), so only a friend can instantiate the class to make
	// MSVC emit the scalar-deleting destructor. A friend declaration changes
	// no code; ilt_repair.py moves the declaration to protected: itself.
	friend void forceInactiveBodyDeletingDestructor();
};

void forceInactiveBodyDeletingDestructor()
{
	InactiveBody value;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??1InactiveBody@@MAE@XZ=??1Rva00213B70NestedDtor@@UAE@XZ")
