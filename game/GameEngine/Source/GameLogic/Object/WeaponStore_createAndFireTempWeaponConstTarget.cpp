// Byte-exact BFME overload of WeaponStore::createAndFireTempWeapon.
// The third parameter has type const Object*.
// MSVC gives this body a different decorated name from the nonconst-target
// overload at 0x001EAA40.

#include "../../../../Libraries/Include/Lib/Coord3D.h"


class Object
{
public:
	char m_pad[0x38];
	Coord3D m_position;
	char m_pad44[0x74 - 0x44];
	int m_id;
};

class WeaponTemplate;

#include "../../../Include/Common/Enums/WeaponSlotType.h"




// Retail ILT 0x00030A8A is matched as ?j_00030a8a@@YAXXZ.
extern "C" void __identifier("?j_00030a8a@@YAXXZ")(void);

class Weapon
{
public:
	virtual ~Weapon();
	void loadAmmoNow(const Object *source);
	void deleteInstance() { delete this; }

	int m_pad04;
	int m_sourceId;
};

class WeaponStore
{
public:
	Weapon *allocateNewWeapon(const WeaponTemplate *tmpl, WeaponSlotType slot) const;
	void createAndFireTempWeapon(const WeaponTemplate *weaponTemplate, const Object *source,
		const Object *target);
};

extern WeaponStore *TheWeaponStore;

void WeaponStore::createAndFireTempWeapon(const WeaponTemplate *weaponTemplate,
	const Object *source, const Object *target)
{
	if (weaponTemplate == 0)
		return;
	Weapon *temporaryWeapon = TheWeaponStore->allocateNewWeapon(weaponTemplate, PRIMARY_WEAPON);
	if (source)
		temporaryWeapon->m_sourceId = source->m_id;
	temporaryWeapon->loadAmmoNow(source);
	{
		// Weapon::privateFireWeapon in Zero Hour's role, 0x001E9FD0 through ILT 0x00030A8A.
		typedef bool (Weapon::*Fn)(const Object *, const Coord3D *, Object *, int, const Coord3D *, bool, bool, unsigned int, int *);
		union { void (*raw)(void); Fn fn; } u;
		u.raw = __identifier("?j_00030a8a@@YAXXZ");
		(temporaryWeapon->*u.fn)(source, &source->m_position, const_cast<Object *>(target), target->m_id,
			0, true, true, 0, 0);
	}
	temporaryWeapon->deleteInstance();
}
