// RTS2DScene and its two bases as retail lays them out, shared by the units that
// hold its constructor and destructor. The includer supplies RefCountClass,
// RenderObjClass and AsciiString.
//
// Primary table 0x01120A80 (28 slots) and SubsystemInterface table 0x01120A50 (nine
// slots). Evidence: identity_evidence/00711a40-rts2dscene-tables.md.

#pragma once

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

class Vector3;
class CameraClass;
class ChunkLoadClass;
class ChunkSaveClass;
class RenderInfoClass;
class SceneIterator;
struct Rva00943FF0Bounds;

class SceneClass : public RefCountClass
{
public:
	enum RegType { ON_FRAME_UPDATE = 0, LIGHT, RELEASE };

	virtual ~SceneClass();
	virtual void Add_Render_Object( RenderObjClass *obj );
	virtual void Remove_Render_Object( RenderObjClass *obj );
	virtual SceneIterator *Create_Iterator() = 0;
	virtual void Destroy_Iterator( SceneIterator *it ) = 0;
	virtual void Set_Ambient_Light( const Vector3 &color );
	virtual const Vector3 &Get_Ambient_Light();
	virtual void Set_Fog_Enable( bool set );
	virtual bool Get_Fog_Enable();
	virtual void Set_Fog_Color( const Vector3 &color );
	virtual const Vector3 &Get_Fog_Color();
	virtual void Set_Fog_Range( float start, float end );
	virtual void Get_Fog_Range( float *start, float *end );
	virtual void Register( RenderObjClass *obj, RegType for_what ) = 0;
	virtual void Unregister( RenderObjClass *obj, RegType for_what ) = 0;
	virtual float Compute_Point_Visibility( RenderInfoClass &rinfo, const Vector3 &point );
	virtual int rva006FCBC0() = 0;
	virtual void forwardBounds( const Rva00943FF0Bounds &bounds ) = 0;
	virtual void rva009448D0( unsigned int level ) = 0;
	virtual void Save( ChunkSaveClass &csave );
	virtual void Load( ChunkLoadClass &cload );

protected:
	virtual void Render( RenderInfoClass &rinfo );

private:
	virtual void Customized_Render( RenderInfoClass &rinfo ) = 0;
	virtual void Pre_Render_Processing( RenderInfoClass &rinfo );
	virtual void Post_Render_Processing( RenderInfoClass &rinfo );
};

class SimpleSceneClass : public SceneClass
{
public:
	SimpleSceneClass();
	virtual ~SimpleSceneClass();
	virtual void Add_Render_Object( RenderObjClass *obj );
	virtual void Remove_Render_Object( RenderObjClass *obj );
	virtual void Remove_All_Render_Objects();
	virtual void Register( RenderObjClass *obj, RegType for_what );
	virtual void Unregister( RenderObjClass *obj, RegType for_what );
	virtual SceneIterator *Create_Iterator();
	virtual void Destroy_Iterator( SceneIterator *it );
	virtual void Visibility_Check( CameraClass *camera );
	virtual float Compute_Point_Visibility( RenderInfoClass &rinfo, const Vector3 &point );
	virtual int rva006FCBC0();
	virtual void forwardBounds( const Rva00943FF0Bounds &bounds );
	virtual void rva009448D0( unsigned int level );

protected:
	virtual void Customized_Render( RenderInfoClass &rinfo );
	virtual void Post_Render_Processing( RenderInfoClass &rinfo );

private:
	unsigned char m_sceneLayout[0x100];
};

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual Bool loadIniFilesFromLegend();
	virtual void postProcessLoad();
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual Bool rva00067940( Int arg );
	virtual void draw();
	virtual void unidentifiedSlot08( Int arg );

	void setNameLocal( AsciiString name )
	{
		AsciiString &nameSlot = m_name;
		nameSlot = name;
	}

private:
	AsciiString m_name;
};

class RTS2DScene : public SimpleSceneClass, public SubsystemInterface
{
public:
	RTS2DScene();
	virtual ~RTS2DScene();
	virtual void Customized_Render( RenderInfoClass &rinfo );
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void draw();

private:
	RenderObjClass *m_status;
	void *m_camera;
};
