// cl: /Igame/Libraries/Source/WWVegas/WWLib /DNDEBUG /MD /EHsc
// Real C++ reconstruction of ??0RTS2DScene@@QAE@XZ (retail 0x00712590,
// 209 bytes).
//
// Identity is established by the two constructor-installed tables, not by
// adjacency: the primary table 0x01120A80 carries SimpleSceneClass's Add /
// Remove / iterator slots, and the secondary table 0x01120A50 carries
// SubsystemInterface::loadIniFilesFromLegend at slot 2.  W3DDisplay::init's
// NEW_REF(RTS2DScene) call is the named construction path.  The matched
// destructor independently fixes the second base at +0x108 and the two scene
// members at +0x110 / +0x114.
//
// The local string view deliberately keeps the canonical StringInline shape:
// StringBase owns one data pointer, while the AsciiString copy constructor and
// destructor remain inline forwarders. In setNameLocal, assignment also
// forwards directly to StringBase<char>::set at RVA 0x00887C90.

template <typename T> struct StringInlineData
{
	int m_refCount;
	int m_length;
	T m_text[1];
};

template <typename T> class StringBase
{
	friend class AsciiString;

public:
	void set( const StringBase<T> &other );

private:
	StringBase() : m_data( 0 ) {}
	StringBase( const T *text );
	StringBase( const StringBase<T> &other );
	void releaseBuffer();
	~StringBase() { releaseBuffer(); }
	StringInlineData<T> *m_data;
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString( const char *text ) : StringBase<char>( text ) {}
	AsciiString( const AsciiString &other ) : StringBase<char>( other ) {}
	~AsciiString() {}

	AsciiString &operator=( const AsciiString &other )
	{
		StringBase<char>::set( other );
		return *this;
	}
};

class SceneClass;

#define NEW_REF( C, P ) ( new C P )

// These are the real BFME data-bearing bases of RenderObjClass.  The
// constructor only needs their object size here, but keeping the proven field
// declarations makes the W3DStatusCircle allocation a normal C++ lifetime
// operation instead of a raw buffer/placement-new substitute.
#include "../../../../Libraries/Source/WWVegas/WWMath/vector3.h"

#include "../../../../Libraries/Source/WWVegas/WWMath/vector4.h"

class Matrix3D
{
public:
	Vector4 m_row[3];
};

class SphereClass
{
public:
	Vector3 m_center;
	float m_radius;
};

class AABoxClass
{
public:
	Vector3 m_center;
	Vector3 m_extent;
};

class RefCountClass
{
public:
	virtual void Delete_This();
	int m_numRefs;
};

class MultiListObjectClass
{
public:
	virtual ~MultiListObjectClass();
	void *m_listNode;
};

class RenderHookClass;

class RenderObjClass : public RefCountClass, public MultiListObjectClass
{
public:
	enum { CLASSID_UNKNOWN = -1 };
	virtual ~RenderObjClass();
	virtual int Class_ID() const;

	unsigned long m_bits;
	unsigned long m_unknown14;
	Matrix3D m_transform;
	float m_objectScale;
	unsigned int m_objectColor;
	SphereClass m_cachedBoundingSphere;
	AABoxClass m_cachedBoundingBox;
	float m_nativeScreenSize;
	bool m_isTransformIdentity;
	SceneClass *m_scene;
	RenderObjClass *m_container;
	void *m_userData;
	float m_unknown8c;
	unsigned long m_unknown90;
	unsigned long m_unknown94;
	float m_unknown98;
	RenderHookClass *m_renderHook;
	unsigned long m_unknownA0;
	bool m_unknownA4;
	unsigned char m_unknownA5[0x1f];
	bool m_unknownC4;
	unsigned char m_unknownC5[3];
};

class ShaderClass
{
public:
	unsigned int m_shaderBits;
	unsigned int m_bfmeReserved4;
	unsigned int m_bfmeReserved8;
	unsigned int m_bfmeReservedC;
};

class W3DStatusCircle : public RenderObjClass
{
public:
	W3DStatusCircle();

	int m_numTriangles;
	void *m_indexBuffer;
	ShaderClass m_shaderClass;
	void *m_vertexMaterialClass;
	void *m_vertexBufferCircle;
	void *m_vertexBufferScreen;
};

#include "rts2dscene_bases.h"

typedef char BfmeRenderObjClassSizeCheck[( sizeof( RenderObjClass ) == 0xc8 ) ? 1 : -1];
typedef char BfmeW3DStatusCircleSizeCheck[( sizeof( W3DStatusCircle ) == 0xec ) ? 1 : -1];

// ??0RTS2DScene@@QAE@XZ
RTS2DScene::RTS2DScene()
{
	setNameLocal( AsciiString( "RTS2DScene" ) );

	m_status = NEW_REF( W3DStatusCircle, () );
	Add_Render_Object( m_status );
	m_camera = 0;
}
