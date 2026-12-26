struct BfmeResultCCH
{
	unsigned char m_bfmeHead[8];
	void *m_bfmeVal;
};

class BfmeSubCCH
{
public:
	BfmeResultCCH *bfmeGetCCH();
};

class BfmeThingCCH
{
public:
	int bfmeGoCCH(void *what);
	BfmeSubCCH *m_bfmeSub;
};

int bfmeCallCCH(void *value, void *what, int spare);

// Both callees are pinned to thunks: 0x00046538 (-> 0x00478C70) and
// 0x00009084 (-> 0x004B84F0).
#pragma comment(linker, "/alternatename:?bfmeGetCCH@BfmeSubCCH@@QAEPAUBfmeResultCCH@@XZ=?j_00046538@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCallCCH@@YAHPAX0H@Z=?j_00009084@@YAXXZ")

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in GadgetImageComboBox.cpp.
inline __declspec(noinline) int BfmeThingCCH::bfmeGoCCH(void *what)
{
	BfmeSubCCH *sub = m_bfmeSub;
	if (sub == 0)
		return 0;
	void *value = sub->bfmeGetCCH()->m_bfmeVal;
	return bfmeCallCCH(value, what, 0);
}

// ?forceBfmeThingCCHGoCCH@@YAPAXXZ absent-from-retail
// Emits the pick-any body above for the link.
void *forceBfmeThingCCHGoCCH() { int (BfmeThingCCH::*f)(void *) = &BfmeThingCCH::bfmeGoCCH; return *(void **)&f; }
