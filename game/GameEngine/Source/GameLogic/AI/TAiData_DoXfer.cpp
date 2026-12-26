// cl: /DNDEBUG /MD /EHsc
// TAiData::DoXfer, retail 0x0014A6C0, 311 bytes: slot 3 of the table at VA
// 0x01095754; identity_evidence/010a1678-four-snapshot-tables.md.
//
// Saving and loading transfer only a version. Under CRC mode the body transfers
// the fields at +0x04 to +0x64, skipping +0x48 and +0x58. The slots of Xfer are
// named here by what the body uses them for.

class Xfer
{
public:
	virtual void v00();
	virtual void v04();
	virtual void v08();
	virtual bool hasData();				// +0x0C
	virtual void v10();
	virtual void v14();
	virtual void v18();
	virtual void v1C();
	virtual void v20();
	virtual void v24();
	virtual void getDefault(void *out);			// +0x28
	virtual void v2C();
	virtual void v30();
	virtual void v34();
	virtual void v38();
	virtual void v3C();
	virtual void v40();
	virtual void v44();
	virtual void v48();
	virtual void v4C();
	virtual void v50();
	virtual void v54();
	virtual void v58();
	virtual void v5C();
	virtual void v60();
	virtual void v64();
	virtual void v68();
	virtual void getA(void *out);				// +0x6C
	virtual void v70();
	virtual void getC(void *out);				// +0x74
	virtual void getB(void *out);				// +0x78
	virtual void v7C();
	virtual void v80();
	virtual void v84();
	virtual void v88();
	virtual void getLast(void *out);			// +0x8C
};

class TAiData
{
public:
	virtual void DoXfer(Xfer &stream);
};

void TAiData::DoXfer(Xfer &stream)
{
	Xfer *query = &stream;
	char *base = reinterpret_cast<char *>(this);

	if (query->hasData())
	{
		query->getA(base + 0x04);
		query->getA(base + 0x08);
		query->getB(base + 0x0C);
		query->getB(base + 0x10);
		query->getC(base + 0x14);
		query->getA(base + 0x18);
		query->getA(base + 0x1C);
		query->getA(base + 0x20);
		query->getA(base + 0x24);
		query->getA(base + 0x28);
		query->getA(base + 0x2C);
		query->getA(base + 0x30);
		query->getA(base + 0x34);
		query->getA(base + 0x38);
		query->getC(base + 0x3C);
		query->getC(base + 0x40);
		query->getC(base + 0x44);
		query->getA(base + 0x4C);
		query->getA(base + 0x50);
		query->getA(base + 0x54);
		query->getA(base + 0x5C);
		query->getA(base + 0x60);
		query->getLast(base + 0x64);
		return;
	}

	char fallback[2];
	fallback[0] = 1;
	fallback[1] = 1;
	query->getDefault(fallback);
}
