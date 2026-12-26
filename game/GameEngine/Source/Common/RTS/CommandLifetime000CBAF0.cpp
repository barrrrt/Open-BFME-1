// cl: /DNDEBUG /MD /EHsc /O2
// Command's constructor (retail RVA 0x000CBAF0, 30 bytes) and destructor
// (retail RVA 0x000CBB40, 7 bytes).
//
// Identity: the class's Snapshot name getter (slot 2 of its table at VA 0x01083D34)
// returns the literal "Command", and ilt_oracle confirms ??0Command@@QAE@XZ,
// ??1Command@@UAE@XZ and ??_GCommand@@UAEPAXI@Z exactly. Player holds one by
// value and its constructor 0x000DD980 installs the same table.
//
// The constructor stores the table and the fields; the destructor only
// restores Snapshot's table (VA 0x01073744). The three Snapshot overrides live
// at their own addresses and are only declared here.

#include "../System/snapshot.h"

class Command : public Snapshot
{
public:
	Command();
	virtual ~Command();

protected:
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void DoXfer(Xfer &xfer);

private:
	int m_04;
	int m_08;
	int m_0C;
	int m_10;
	int m_14;
};

Command::Command()
	: m_04(100), m_08(0), m_0C(0), m_10(0), m_14(0)
{
}

Command::~Command()
{
}
