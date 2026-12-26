// cl: /DNDEBUG /MD /EHsc

// ModelConditionUpgradeModuleData::buildFieldParse, retail 0x002D66A0, 35 bytes.
//
// Its only reference is ILT 0x0003B41C, which the matched
// ModelConditionUpgrade::friend_newModuleData (0x0011DD90) hands
// INI::initFromINIMultiProc after constructing a ModelConditionUpgradeModuleData
// (0x002D6A20). See
// identity_evidence/002d66a0-modelconditionupgrade-buildfieldparse.md.
//
// The body adds the upgrade-mux table at 0x010898A0 at offset 8, then the table
// at 0x010CD328 (BFME's two condition-flag keys) at offset 0.

#include "../../../../Include/Common/FieldParse.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class MultiIniFieldParse
{
public:
	void add(const FieldParse *fields, unsigned int extraOffset = 0);
};

// Both keys parse through the incremental-link thunk 0x00022BE7.
void j_00022be7();

// Retail 0x010898A0: UpgradeMuxData's field-parse table, added at the mux's +8.
extern const FieldParse g_bfmeBaseTableABF[];

// Retail 0x010CD328.
extern const FieldParse ModelConditionUpgradeModuleDataFieldParse[] =
{
	{ "AddConditionFlags", (INIFieldParseProc)j_00022be7, 0, 0x70 },
	{ "RemoveConditionFlags", (INIFieldParseProc)j_00022be7, 0, 0x98 },
	{ 0, 0, 0, 0 }
};

class ModelConditionUpgradeModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &p);
};

// ?buildFieldParse@ModelConditionUpgradeModuleData@@SAXAAVMultiIniFieldParse@@@Z
void ModelConditionUpgradeModuleData::buildFieldParse(MultiIniFieldParse &p)
{
	p.add(g_bfmeBaseTableABF, 8);
	p.add(ModelConditionUpgradeModuleDataFieldParse);
}
