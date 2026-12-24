// cl: /DNDEBUG /MD /EHsc
// stlport
// Retail 0x0023CDD0 (184 bytes, HordeContain.cpp region): selects the first
// matching split result entry for the input template's final override, or
// falls back to entry 0 when no match is found or override flag 0x1000 is set.
// Caller: HordeContainAddMemberSyncXP_rva00245b20.cpp (0x00245B20) via ILT
// 0x0003087D -> 0x0023CDD0.
// Matched using early-return fallback polarity (`if (check->m_kindFlags & 0x1000)`)
// which aligns VC7.1's scratch register allocation in both return tails.

typedef unsigned int UnsignedInt;

class BfmeOverridable
{
public:
	BfmeOverridable *friend_getFinalOverride( void );
	BfmeOverridable *getFinalOverride( void )
	{
		return m_next == 0 ? this : m_next->friend_getFinalOverride();
	}

	char m_zero[ 4 ];
	BfmeOverridable *m_next;
	char m_head[ 0xd4 - 8 ];
	UnsignedInt m_kindFlags;
};

class Rva0023CDD0Input
{
public:
	char m_head[ 4 ];
	BfmeOverridable *m_template;
};

struct Rva0023CDD0Selected
{
	BfmeOverridable *m_value;
};

class Rva0023CDD0Result
{
public:
	BfmeOverridable *m_value;
	int m_rank;
};

class Rva0023CDD0Owner
{
public:
	int rva0023cdd0( Rva0023CDD0Input *input, Rva0023CDD0Selected *selectedTemplate );

	char m_head[ 0x1c0 ];
	Rva0023CDD0Result **m_splitResultsBegin;
	Rva0023CDD0Result **m_splitResultsEnd;
};

// ?rva0023cdd0@Rva0023CDD0Owner@@QAEHPAVRva0023CDD0Input@@PAURva0023CDD0Selected@@@Z
int Rva0023CDD0Owner::rva0023cdd0(
	Rva0023CDD0Input *input, Rva0023CDD0Selected *selectedTemplate )
{
	Rva0023CDD0Input *source = input;
	BfmeOverridable *volatile wanted;
	if ( source->m_template == 0 )
		wanted = 0;
	else
		wanted = source->m_template->getFinalOverride();

	Rva0023CDD0Result **first = m_splitResultsBegin;
	Rva0023CDD0Result **last = m_splitResultsEnd;
	if ( first == last )
		return -1;

	BfmeOverridable *check = source->m_template;
	if ( check != 0 )
		check = check->getFinalOverride();

	if ( check->m_kindFlags & 0x1000 )
	{
		selectedTemplate->m_value = first[ 0 ]->m_value;
		return m_splitResultsBegin[ 0 ]->m_rank;
	}
	{
		UnsignedInt count = last - first;
		UnsignedInt i = 0;
		if ( count > 0 )
		{
			BfmeOverridable *wantedValue = wanted;
			Rva0023CDD0Result **current = first;
			do
			{
				Rva0023CDD0Result *candidate = *current;
				if ( candidate->m_value == wantedValue )
				{
					selectedTemplate->m_value = first[ i ]->m_value;
					int rank = m_splitResultsBegin[ i ]->m_rank;
					return rank;
				}
				++i;
				++current;
			}
			while ( i < count );
		}
	}

	selectedTemplate->m_value = first[ 0 ]->m_value;
	int rank = m_splitResultsBegin[ 0 ]->m_rank;
	return rank;
}
