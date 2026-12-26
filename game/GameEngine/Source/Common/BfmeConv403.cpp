#define LocomotorVftTable __identifier("??_7Locomotor@@6B@")
extern "C" unsigned char LocomotorVftTable[];

class Locomotor
{
protected:
	Locomotor &operator=(const Locomotor &other);
	friend class BfmeThingTH;
};

class BfmeThingTH
{
public:
	BfmeThingTH *bfmeInitTH(void *what);
	void *volatile m_bfmeVft;
	void *volatile m_bfmeNext;
};

BfmeThingTH *BfmeThingTH::bfmeInitTH(void *what)
{
	m_bfmeVft = LocomotorVftTable;
	m_bfmeNext = 0;
	*reinterpret_cast<Locomotor *>(this) = *static_cast<const Locomotor *>(what);
	return this;
}
