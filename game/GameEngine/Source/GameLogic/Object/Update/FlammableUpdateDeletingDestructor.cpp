// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: FlammableUpdate scalar-deleting destructor at retail RVA
// 0x002937D0 (30 bytes). Its exact constructor at 0x00293270, complete
// destructor at 0x00293440, factories, pool, module name, and landed update
// methods establish the class. The destructor ILT is 0x0001BADB.

class FlammableUpdate
{
protected:
	virtual ~FlammableUpdate();
private:
	// Retail's destructor is protected (ILT 0x0001BADB CONFIRMS @@MAE and
	// contradicts @@UAE), so only a friend can instantiate the class to make
	// MSVC emit the scalar-deleting destructor. A friend declaration changes
	// no code; ilt_repair.py moves the declaration to protected: itself.
	friend void forceFlammableUpdateDeletingDestructor();
};

void forceFlammableUpdateDeletingDestructor()
{
	FlammableUpdate value;
}
