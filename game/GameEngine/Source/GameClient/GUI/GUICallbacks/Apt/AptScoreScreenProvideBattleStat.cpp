// ?provideBattleStat@BfmeAptScreenScoreScreen@@QAEXHPAD_N@Z
// cl: /DNDEBUG /MD /EHsc
// Retail 0x00570300 (116 bytes, AptScoreScreen family): formats one cell of
// the 7x3 battle-stat table at this+0x294 into text ("0" by default, "x %d"
// for column 1, "%d" for columns 0 and 2) unless setting is true.
// Adjacent landed providers: 0x005702B0 and 0x005703A0 (BfmeAptScreenScoreScreen).
// Exact match achieved by storing *(short *)text = '0' before computing
// row = index / 3 and column = index % 3, keeping 3 in EDI and text in ESI.

extern "C" int __declspec(dllimport) __cdecl sprintf(
	char *buffer, const char *format, ... );

class BfmeAptScreenScoreScreen
{
public:
	void provideBattleStat( int index, char *text, bool setting );

	unsigned char m_unmodelled00[0x294];
	int m_battleStats[7][3];				// +0x294
};

void BfmeAptScreenScoreScreen::provideBattleStat(
	int index, char *text, bool setting )
{
	if (setting)
		return;

	*(short *)text = '0';
	int row = index / 3;
	int column = index % 3;
	if (row < 0 || row >= 7 || column < 0 || column >= 3)
		return;

	if (column == 1)
		sprintf(text, "x %d", m_battleStats[row][1]);
	else
		sprintf(text, "%d", m_battleStats[row][column]);
}
