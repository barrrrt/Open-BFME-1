// cl: /DNDEBUG /MD /EHsc

struct TextureStatisticsStruct;

template <class T> class DynamicVectorClass
{
public:
	virtual ~DynamicVectorClass();
};

// Declared only: the destructor body at 0x009380E0 is matched under its
// address-derived name. The construction below keeps the vtable, and with it
// the deleting destructor at 0x00938130, in this object.
template <> DynamicVectorClass<TextureStatisticsStruct>::~DynamicVectorClass();
#pragma comment(linker, "/alternatename:??1?$DynamicVectorClass@UTextureStatisticsStruct@@@@UAE@XZ=??1Gen_009380E0@@QAE@XZ")
inline void *operator new(unsigned int, void *where) { return where; }

// ?Force_DynamicVectorTextureStatistics_Vtable@@YAXPAX@Z absent-from-retail
void Force_DynamicVectorTextureStatistics_Vtable(void *where)
{
	new (where) DynamicVectorClass<TextureStatisticsStruct>;
}

void Force_DynamicVectorTextureStatistics_Deleting_Destructor(DynamicVectorClass<TextureStatisticsStruct> *vector)
{
	delete vector;
}
