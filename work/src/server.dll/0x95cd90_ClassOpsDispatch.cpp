// src: FUN_95cd90 (per-class ops dispatcher, same shape as FUN_0b5170, object size 0x4f0)
#include <new>

class IMemAlloc
{
public:
	virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
	virtual void* Alloc(size_t nSize) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

inline void* __CRTDECL operator new(size_t nSize)
{
	return g_pMemAlloc->Alloc(nSize);
}

class CBaseThing
{
public:
	CBaseThing();
	virtual void* Run();
	virtual ~CBaseThing();
	char m_data[0x4e8];
};

class CSoundEventEntityAlias_snd_event_point : public CBaseThing
{
public:
	CSoundEventEntityAlias_snd_event_point() {}
	virtual void* Run();
	virtual ~CSoundEventEntityAlias_snd_event_point();
};

enum ClassOp_t
{
	CLASSOP_NEW = 2,
	CLASSOP_DELETE = 3,
	CLASSOP_PLACEMENT_NEW = 4,
	CLASSOP_DESTRUCT = 5,
	CLASSOP_RUN = 6,
};

void* ClassOpsDispatch(int op, CSoundEventEntityAlias_snd_event_point* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CSoundEventEntityAlias_snd_event_point;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CSoundEventEntityAlias_snd_event_point;
	case CLASSOP_DESTRUCT:
		pObj->~CSoundEventEntityAlias_snd_event_point();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Run();
	}
	return 0;
}
