// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
#include <hash_map>

// BFME's SubsystemInterface has nine slots. Retail's FXListStore table
// (VA 0x010F35A4) overrides 0, 1, 4 and 5 and inherits the other five.
// Slots 6 to 8 have no proven name (ILT 0x00033497, 0x009A16C0 and 0x009A16D0).
class SubsystemInterface
{
public:
    SubsystemInterface();
    virtual ~SubsystemInterface();
    virtual void init() = 0;
    virtual bool loadIniFilesFromLegend();
    virtual void postProcessLoad();
    virtual void reset() = 0;
    virtual void update() = 0;
    virtual bool rva00067940(int arg);
    virtual void unidentifiedSlot07();
    virtual void unidentifiedSlot08(int arg);

private:
    void *m_name;
};

// The store's 44-byte nodes contain a link, a key and this 36-byte value.
// Its fields are opaque here because only the container's lifetime is used.
class FXList
{
public:
    virtual ~FXList();

private:
    unsigned char m_opaque[32];
};

class FXListStore : public SubsystemInterface
{
public:
    FXListStore();
    virtual ~FXListStore();
    virtual void init();
    virtual void reset();
    virtual void update();

private:
    _STL::hash_map<int, FXList> m_fxmap;
};

FXListStore::FXListStore()
{
}

FXListStore::~FXListStore()
{
    m_fxmap.clear();
}
