// cl: /DNDEBUG /MD
// readable body of ?testMinimumRequirements@W3DShaderManager@@SA_NPAW4ChipsetType@@PAW4CpuType@@PAH2PAM33@Z: game/GameEngineDevice/Source/W3DDevice/GameClient/W3DShaderManager.cpp

#include "../../../../GameEngine/Include/Common/Enums/ChipsetType.h"
#include "../../../../GameEngine/Include/Common/Enums/CpuType.h"
#include "../../../../Libraries/Source/WWVegas/WWLib/cpudetect.h"

extern "C" void RunBenchmark(int, void *, float *, float *, float *);

class BfmeChipsetDetector
{
public:
	static void detect();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DShaderManager.h
class W3DShaderManager
{
public:
	static ChipsetType getChipset();
	static bool testMinimumRequirements(ChipsetType *videoChipType, CpuType *cpuType,
		int *cpuFreq, int *numRAM, float *intBenchIndex, float *floatBenchIndex, float *memBenchIndex);

protected:
	static ChipsetType m_currentChipset;
};

bool W3DShaderManager::testMinimumRequirements(ChipsetType *videoChipType, CpuType *cpuType,
	int *cpuFreq, int *numRAM, float *intBenchIndex, float *floatBenchIndex, float *memBenchIndex)
{
	if (videoChipType) {
		BfmeChipsetDetector::detect();
		*videoChipType = m_currentChipset;
	}

	if (cpuType) {
		*cpuType = XX;
		if (CPUDetectClass::Get_Processor_Manufacturer() == CPUDetectClass::MANUFACTURER_AMD &&
			CPUDetectClass::Get_AMD_Processor() >= CPUDetectClass::AMD_PROCESSOR_ATHLON_025)
			*cpuType = K7;
		if (CPUDetectClass::Get_Processor_Manufacturer() == CPUDetectClass::MANUFACTURER_INTEL &&
			CPUDetectClass::Get_Intel_Processor() >= CPUDetectClass::INTEL_PROCESSOR_PENTIUM_III_MODEL_7)
			*cpuType = P3;
		if (CPUDetectClass::Get_Processor_Manufacturer() == CPUDetectClass::MANUFACTURER_INTEL &&
			CPUDetectClass::Get_Intel_Processor() >= CPUDetectClass::INTEL_PROCESSOR_PENTIUM4)
			*cpuType = P4;
	}

	if (cpuFreq)
		*cpuFreq = CPUDetectClass::Get_Processor_Speed();
	if (numRAM)
		*numRAM = CPUDetectClass::Get_Total_Physical_Memory();
	if (intBenchIndex && floatBenchIndex && memBenchIndex)
		RunBenchmark(0, 0, floatBenchIndex, intBenchIndex, memBenchIndex);

	return true;
}
