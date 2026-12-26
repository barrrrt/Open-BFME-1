# ModelConditionUpgradeModuleData::buildFieldParse at 0x002D66A0

The 35-byte body at RVA 0x002D66A0 (ret at +0x22) adds UpgradeMuxData's table at
VA 0x010898A0 at offset 8, then the table at VA 0x010CD328 at offset 0. That
table holds two rows and a NULL terminator: AddConditionFlags (+0x70) and
RemoveConditionFlags (+0x98), both through ILT 0x00022BE7.

The body's only reference is ILT 0x0003B41C, and that thunk's address occurs once
in the image: the `push` operand at RVA 0x0011DDE2, inside the matched
`ModelConditionUpgrade::friend_newModuleData` (0x0011DD90). That factory
constructs the matched `ModelConditionUpgradeModuleData` constructor (0x002D6A20)
and hands the thunk to `INI::initFromINIMultiProc`.

`tools/ilt_oracle.py check` CONFIRMS
`?buildFieldParse@ModelConditionUpgradeModuleData@@SAXAAVMultiIniFieldParse@@@Z`
at 0x002D66A0 (exact, p_false=1.37e-03).

The old name, `Rva002D66A0::buildFieldParse(WideMulti &)`, was address-derived.
Zero Hour's body of the same name (one ConditionFlag key after
UpgradeModuleData::buildFieldParse) is not retail's.
