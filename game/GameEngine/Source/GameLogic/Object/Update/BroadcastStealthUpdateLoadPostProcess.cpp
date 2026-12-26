// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

#define _STLP_NO_EXCEPTIONS 1
#include <list>

class Object {};

class GameLogic
{
public:
	Object *findObjectByID(int id);
};

extern GameLogic *TheGameLogic;

// Retail's base call uses this rowed ILT, which forwards through 0x002B2070
// and 0x0004049E to the empty body 0x001EF410. Keep the receiver ABI while
// naming the actual thunk definition, as Rva00225960ListDrain.cpp does.
extern void j_00015e0b();

class BfmeA987
{
protected:
	int m_base;
};

struct BfmeFormattedText
{
	char *text;
	int tag;
};

class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};

// The XferException throw record at VA 0x011DFE5C is recorded as
// ?g_guardTargetTypeThrowInfo@@3HA. A throw expression would mint the compiler's
// private name for it, so the exception is built in eight bytes of stack
// storage and thrown through the recorded name.
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;
struct XferErrorStorage { char *text; int tag; };
#define THROW_XFER_EXCEPTION(args) do { XferErrorStorage xferErrorStorage; \
	((XferException *)&xferErrorStorage)->XferException::XferException args; \
	_CxxThrowException(&xferErrorStorage, &g_guardTargetTypeThrowInfo); } while (0)

class BroadcastStealthUpdate : public BfmeA987
{
public:
	void loadPostProcess();

private:
	unsigned char m_pad[0x24];
	_STL::list<Object *> m_objects;
	int m_objectCount;
	_STL::list<int> m_ids;
};

// ?loadPostProcess@BroadcastStealthUpdate@@QAEXXZ
void BroadcastStealthUpdate::loadPostProcess()
{
	union { void (*raw)(); void (BfmeA987::*typed)(); } baseCall;
	baseCall.raw = &j_00015e0b;
	(this->*baseCall.typed)();

	if (!m_objects.empty())
	{
		THROW_XFER_EXCEPTION((5, 0));
		__assume(0);
	}

	for (_STL::list<int>::iterator it = m_ids.begin(); it != m_ids.end(); ++it)
	{
		Object *object = TheGameLogic->findObjectByID(*it);
		if (object == 0)
		{
			THROW_XFER_EXCEPTION((5, 0));
			__assume(0);
		}
		m_objects.push_back(object);
	}

	m_ids.clear();
}
