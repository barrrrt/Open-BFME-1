// cl: /O2
// Open-BFME: SubsystemInterface::postProcessLoad, retail 0x00067930
// (1 byte).  This inherited no-op occupies slot 3 in the BFME subsystem
// vtables, including ParticleSystemManager and W3DParticleSystemManager.

class SubsystemInterface
{
public:
	virtual void postProcessLoad();
	virtual bool rva00067940(int);
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in ActionManager.cpp,
// Anim2D.cpp,
// Armor.cpp,
// others.
inline __declspec(noinline) void SubsystemInterface::postProcessLoad()
{
}

// Slot 6 of the same tables, retail 0x00067940 (5 bytes, ILT 0x00033497). Its name
// is not proven.
bool SubsystemInterface::rva00067940(int)
{
	return false;
}

// ?forceSubsystemInterfacePostProcessLoad@@YAXPAVSubsystemInterface@@@Z absent-from-retail
void forceSubsystemInterfacePostProcessLoad(SubsystemInterface *object)
{
	object->SubsystemInterface::postProcessLoad();
}
