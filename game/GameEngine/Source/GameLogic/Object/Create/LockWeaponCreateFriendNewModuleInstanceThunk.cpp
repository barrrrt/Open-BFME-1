// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: LockWeaponCreate::friend_newModuleInstance factory, retail 0x0011E2D0.
//
// One of the create-module factories that are the same three lines and differ
// only in the size operator new is handed and the constructor called. The
// ModuleFactory registration block names this factory: it builds the AsciiString
// "LockWeaponCreate" and pushes this factory's address as the argument beside
// it, the way addModule takes them.
//
// Retail allocates 0x18 bytes here, which is sizeof(LockWeaponCreate), and calls
// the constructor through link thunk 0x0002DED4 -> 0x0024FC20. The EH cleanup
// funclet (uw_00c00460, 11 B) calls the global operator delete (??3@YAXPAX@Z at
// 0x00881EB0), matching the plain-new pattern of every sibling thunk TU. In
// ModuleFactory.cpp the class-specific placement delete produced a 15 B funclet
// calling ??3LockWeaponCreate@@SAXPAXW4LockWeaponCreateMagicEnum@0@@Z instead.

class Module;
class Thing;
class ModuleData;

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/LockWeaponCreate.h
class LockWeaponCreate
{
public:
	LockWeaponCreate(Thing *, const ModuleData *);
	static Module *friend_newModuleInstance(Thing *, const ModuleData *);

private:
	unsigned char m_pad[0x18];
};

// ?friend_newModuleInstance@LockWeaponCreate@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z
Module *LockWeaponCreate::friend_newModuleInstance(Thing *thing, const ModuleData *data)
{
	return (Module *)new LockWeaponCreate(thing, data);
}
