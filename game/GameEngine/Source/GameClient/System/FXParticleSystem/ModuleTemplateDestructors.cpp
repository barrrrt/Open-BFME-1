// cl: /O2
//
// Complete destructors of the FX particle system's module templates, 50 bytes
// each. A module template has three subobjects, and its destructor resets each
// vtable pointer to that base class's own vftable, last subobject first:
//
//   +0x08  the module's info (Snapshot)
//   +0x04  CategoryModuleInfo<Category>
//   +0x00  ModuleTemplate
//
// The destructors are virtual (UAE): the matched scalar and vector deleting
// destructors of each class call them under that name. The bases are defined in
// other units, so the stores name retail's vftables instead of local copies.

extern "C" void *__identifier("??_7Snapshot@@6B@")[];
extern "C" void *__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7BaseY005E7360Secondary@@6B@")[];
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$01@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$03@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$06@FXParticleSystem@@6B@")[];

#define RESET_MODULE_TEMPLATE_VFTABLES(categoryVftable) \
	unsigned char *info = this ? (unsigned char *)this + 8 : 0; \
	*(volatile unsigned int *)info = (unsigned int)__identifier("??_7Snapshot@@6B@"); \
	unsigned char *category = this ? (unsigned char *)this + 4 : 0; \
	*(volatile unsigned int *)category = (unsigned int)__identifier(categoryVftable); \
	*(volatile unsigned int *)this = (unsigned int)__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")

namespace FXParticleSystem
{

template <int Category> class DefaultModuleTag;
template <int Category> class DefaultParticleModule;
template <int Category> class DefaultParticleModuleTemplate;
class RenderObjectParticleUpdateModule;
class RenderObjectParticleUpdateModuleTemplate;
template <int Category, const char (&Key)[1], const char (&Name)[1], class Module,
	class ModuleTemplate, class DefaultModule, class DefaultModuleTemplate>
class ModuleTag;

template <class Tag> class __declspec(novtable) ConcreteModuleTemplate
{
public:
	virtual ~ConcreteModuleTemplate();
};

template <int Category> class __declspec(novtable) CategoryModuleTemplate
{
public:
	virtual ~CategoryModuleTemplate();
};

// ??1?$CategoryModuleTemplate@$06@FXParticleSystem@@UAE@XZ
// 0x005C1AC0
CategoryModuleTemplate<7>::~CategoryModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$06@FXParticleSystem@@6B@");
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DAF30
ConcreteModuleTemplate<DefaultModuleTag<0> >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@");
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DADE0
ConcreteModuleTemplate<DefaultModuleTag<1> >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7BaseY005E7360Secondary@@6B@");
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DB1F0
ConcreteModuleTemplate<DefaultModuleTag<2> >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$01@FXParticleSystem@@6B@");
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DB080
ConcreteModuleTemplate<DefaultModuleTag<3> >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@");
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005D9D80
ConcreteModuleTemplate<DefaultModuleTag<6> >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DB3B0
ConcreteModuleTemplate<DefaultModuleTag<7> >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$06@FXParticleSystem@@6B@");
}

extern const char RENDEROBJECT_UPDATE_MODULE_KEY[1];
extern const char RENDEROBJECT_UPDATE_MODULE_NAME[1];
class RenderObjectUpdateModule;
class RenderObjectUpdateModuleTemplate;

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DB550
ConcreteModuleTemplate<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate,
	RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$01@FXParticleSystem@@6B@");
}

extern const char CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY[1];
extern const char CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME[1];
class CylindricalEmissionVelocityModule;
class CylindricalEmissionVelocityModuleTemplate;

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DBB50
ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate,
	DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$03@FXParticleSystem@@6B@");
}

extern const char OUTWARD_EMISSION_VELOCITY_MODULE_KEY[1];
extern const char OUTWARD_EMISSION_VELOCITY_MODULE_NAME[1];
class OutwardEmissionVelocityModule;
class OutwardEmissionVelocityModuleTemplate;

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DBCF0
ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate,
	DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$03@FXParticleSystem@@6B@");
}

extern const char BOX_EMISSION_VOLUME_MODULE_KEY[1];
extern const char BOX_EMISSION_VOLUME_MODULE_NAME[1];
class BoxEmissionVolumeModule;
class __declspec(novtable) BoxEmissionVolumeModuleTemplate
{
public:
	virtual ~BoxEmissionVolumeModuleTemplate();
};

// ??1BoxEmissionVolumeModuleTemplate@FXParticleSystem@@UAE@XZ
// 0x005D5F80
BoxEmissionVolumeModuleTemplate::~BoxEmissionVolumeModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DC1E0
ConcreteModuleTemplate<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
}

extern const char CYLINDER_EMISSION_VOLUME_MODULE_KEY[1];
extern const char CYLINDER_EMISSION_VOLUME_MODULE_NAME[1];
class CylinderEmissionVolumeModule;
class __declspec(novtable) CylinderEmissionVolumeModuleTemplate
{
public:
	virtual ~CylinderEmissionVolumeModuleTemplate();
};

// ??1CylinderEmissionVolumeModuleTemplate@FXParticleSystem@@UAE@XZ
// 0x005D65B0
CylinderEmissionVolumeModuleTemplate::~CylinderEmissionVolumeModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DC510
ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
}

extern const char LIGHTNING_EMISSION_MODULE_KEY[1];
extern const char LIGHTNING_EMISSION_MODULE_NAME[1];
class LightningEmissionModule;
class LightningEmissionModuleTemplate;

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DC6A0
ConcreteModuleTemplate<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
}

extern const char LINE_EMISSION_VOLUME_MODULE_KEY[1];
extern const char LINE_EMISSION_VOLUME_MODULE_NAME[1];
class LineEmissionVolumeModule;
class __declspec(novtable) LineEmissionVolumeModuleTemplate
{
public:
	virtual ~LineEmissionVolumeModuleTemplate();
};

// ??1LineEmissionVolumeModuleTemplate@FXParticleSystem@@UAE@XZ
// 0x005D5C20
LineEmissionVolumeModuleTemplate::~LineEmissionVolumeModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DC030
ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
}

extern const char SPHERE_EMISSION_VOLUME_MODULE_KEY[1];
extern const char SPHERE_EMISSION_VOLUME_MODULE_NAME[1];
class SphereEmissionVolumeModule;
class SphereEmissionVolumeModuleTemplate;

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DC370
ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
}

extern const char BUTTERFLY_DRAW_MODULE_KEY[1];
extern const char BUTTERFLY_DRAW_MODULE_NAME[1];
class ButterflyDrawModule;
class ButterflyDrawModuleTemplate;

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DA170
ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate,
	DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
}

extern const char LIGHTNING_DRAW_MODULE_KEY[1];
extern const char LIGHTNING_DRAW_MODULE_NAME[1];
class LightningDrawModule;
class LightningDrawModuleTemplate;

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DA300
ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate,
	DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
}

extern const char QUAD_DRAW_MODULE_KEY[1];
extern const char QUAD_DRAW_MODULE_NAME[1];
class QuadDrawModule;
class QuadDrawModuleTemplate;

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005DA020
ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate,
	DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
}

extern const char STREAK_DRAW_MODULE_KEY[1];
extern const char STREAK_DRAW_MODULE_NAME[1];
class StreakDrawModule;
class StreakDrawModuleTemplate;

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
// 0x005D9ED0
ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate,
	DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleTemplate()
{
	RESET_MODULE_TEMPLATE_VFTABLES("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
}

}
