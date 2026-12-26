// cl: /O2 /DNDEBUG /MD
// Slots 17 to 19 of SimpleSceneClass's table (VA 0x0113CF48), which Zero Hour lacks.
// The first returns the word the constructor sets to 1; the other two adjust the
// receiver by +0x34 and tail-call the matched BfmeSceneVector methods below.
// Evidence: identity_evidence/00711a40-rts2dscene-tables.md.
struct Rva00943FF0Bounds { float value[6]; };
class BfmeSceneVector
{
public:
    void rva00943FF0(const Rva00943FF0Bounds &bounds);
    void Set_Level(unsigned int level);
private:
    Rva00943FF0Bounds m_bounds;
    void *m_vector;
    int m_vectorMax;
    float m_scale;
    unsigned int m_levelMask;
};
class SimpleSceneClass
{
public:
    virtual int rva006FCBC0();
    virtual void forwardBounds(const Rva00943FF0Bounds &bounds);
    virtual void rva009448D0(unsigned int level);
private:
    unsigned char m_prefix[0x30];
    BfmeSceneVector m_grid;
    unsigned char m_lists[0xA8];
    int m_104;
};
typedef char SimpleSceneClassSizeCheck[(sizeof(SimpleSceneClass) == 0x108) ? 1 : -1];

int SimpleSceneClass::rva006FCBC0()
{
    return m_104;
}
void SimpleSceneClass::forwardBounds(const Rva00943FF0Bounds &bounds)
{
    m_grid.rva00943FF0(bounds);
}
void SimpleSceneClass::rva009448D0(unsigned int level)
{
    m_grid.Set_Level(level);
}
