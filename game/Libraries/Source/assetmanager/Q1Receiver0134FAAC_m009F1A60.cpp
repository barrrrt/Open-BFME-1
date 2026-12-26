// ?m009F1A60@Q1Receiver0134FAAC@@QAEXH@Z
// cl: /DNDEBUG /MD /EHsc

// Retail 0x00135DF0 (ILT 0x00015280) is matched as _Rb_tree::operator= in tgrid_104.cpp.
// Retail 0x009EFF50 is matched as AssetManagerImpl::UpdateActiveAssets.
extern "C" void __identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00135df0_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00135df0_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00135df0_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z")(void);
extern "C" void __identifier("?UpdateActiveAssets@AssetManagerImpl@@QAEXXZ")(void);

struct Q1ReceiverState
{
	unsigned char m_lock[0x1C];
	unsigned char m_unmodelled[0x114];
};

class BfmeThingBVA
{
public:
	unsigned char m_unmodelled_000[0x0C];
	int m_value;
	bool m_active;

	void set_value(int value)
	{
		m_value = value;
	}
};

static __forceinline void copyRecord00135DF0_LocalView(BfmeThingBVA *self, BfmeThingBVA *other)
{
	typedef void (BfmeThingBVA::*CopyFn)(BfmeThingBVA *);
	union { void (*raw)(void); CopyFn fn; } u;
	u.raw = __identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00135df0_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00135df0_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00135df0_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z");
	(self->*u.fn)(other);
}

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(
	CRITICAL_SECTION *lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(
	CRITICAL_SECTION *lock);

class Q1Receiver0134FAAC
{
public:
	void m009F1A60(int source);

private:
	unsigned char m_unmodelled_000[0x60];
	Q1ReceiverState m_state;
	unsigned char m_gap[0x14];
	BfmeThingBVA m_record;
};

static __forceinline void updateActiveAssets_LocalView(Q1Receiver0134FAAC *self)
{
	typedef void (Q1Receiver0134FAAC::*RefreshFn)(void);
	union { void (*raw)(void); RefreshFn fn; } u;
	u.raw = __identifier("?UpdateActiveAssets@AssetManagerImpl@@QAEXXZ");
	(self->*u.fn)();
}

class CriticalSectionLock
{
public:
	explicit CriticalSectionLock(int state) : m_state(state)
	{
		EnterCriticalSection((CRITICAL_SECTION *)m_state);
	}
	~CriticalSectionLock()
	{
		LeaveCriticalSection((CRITICAL_SECTION *)m_state);
	}

	int m_state;
};

void Q1Receiver0134FAAC::m009F1A60(int source)
{
	CriticalSectionLock lock((int)&m_state);
	BfmeThingBVA *record = &m_record;
	BfmeThingBVA &source_record = *(BfmeThingBVA *)(unsigned int)source;

	if (record != &source_record)
	{
		copyRecord00135DF0_LocalView(record, &source_record);
		record->m_active = true;
		record->set_value(source_record.m_value);
	}
	updateActiveAssets_LocalView(this);
}
