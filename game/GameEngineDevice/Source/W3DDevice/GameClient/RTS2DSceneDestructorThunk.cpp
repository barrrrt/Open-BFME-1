// cl: /Igame/Libraries/Source/WWVegas/WWLib /DNDEBUG /MD /EHsc
// Open-BFME5: convert the retail RTS2DScene destructor to clean C++.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/refcount.h
class RefCountClass
{
public:
	void Release_Ref(void)
	{
		NumRefs--;
		if (NumRefs == 0)
		{
			Delete_This();
		}
	}

	virtual void Delete_This(void);

protected:
	int NumRefs;
};

class RenderObjClass : public RefCountClass
{
};

#include "ascii_string.h"
#include "rts2dscene_bases.h"

// ??1RTS2DScene@@UAE@XZ
RTS2DScene::~RTS2DScene()
{
	Remove_Render_Object(m_status);
	if (m_status)
	{
		m_status->Release_Ref();
		m_status = 0;
	}
}

// Slots 1, 4 and 5 of the SubsystemInterface table. Zero Hour's are empty as well.

void RTS2DScene::init()
{
}

void RTS2DScene::update()
{
}

void RTS2DScene::reset()
{
}
