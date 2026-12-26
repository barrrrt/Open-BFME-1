// 0x008365B0 by its ledger row, called through its one-argument stdcall ABI.
void dup_008365B0();

bool __stdcall bfmeGoDSD(void *what)
{
	return reinterpret_cast<char (__stdcall *)(void *)>(dup_008365B0)(what) == 0;
}
