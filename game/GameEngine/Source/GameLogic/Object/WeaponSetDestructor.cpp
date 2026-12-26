// cl: /DNDEBUG /MD /EHsc

// WeaponSet's retail destructor owns four pointer slots at +0x08 and then
// performs the inlined base teardown.  Keep the recovered object view in the
// proper WeaponSet source family.

#include "../../Common/System/snapshot.h"

class WeaponSetElement
{
public:
	virtual ~WeaponSetElement();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/WeaponSet.h
class WeaponSet : public Snapshot
{
public:
	WeaponSet();
	virtual ~WeaponSet();

protected:
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void DoXfer(Xfer &xfer);

private:
	int m_curWeaponTemplateSet;					// +0x04
	WeaponSetElement *m_slots[4];				// +0x08
	int m_field18;
	int m_field1C;
	int m_field20;
	int m_field24;
	int m_field28;
	bool m_field2C;
	bool m_field2D;
	bool m_flags2E[4];
	int m_field34;
};

// Retail 0x001EACF0.
WeaponSet::WeaponSet()
{
	m_field18 = 0;
	m_field1C = 0;
	m_curWeaponTemplateSet = 0;
	m_field20 = 0;
	m_field24 = 0;
	m_field28 = 0;
	m_field2C = false;
	m_field2D = false;

	for (int index = 0; index < 4; ++index)
	{
		m_slots[index] = 0;
		m_flags2E[index] = false;
	}

	m_field34 = 0;
}

WeaponSet::~WeaponSet()
{
	for (int i = 0; i < 4; ++i)
	{
		if (m_slots[i])
		{
			delete m_slots[i];
		}
	}
}

// Slots 1 and 2 of the table at VA 0x010A1678; identity_evidence/010a1678-four-snapshot-tables.md.
void WeaponSet::LoadPostProcess()
{
}

const char *WeaponSet::GetSnapshotName()
{
	return "WeaponSet";
}
