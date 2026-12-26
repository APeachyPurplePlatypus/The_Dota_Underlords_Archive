// src: FUN_3d11a0 (per-class ops dispatcher, same shape as FUN_0b5170, object size 0x640)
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
	char m_data[0x638];
};

class CLightEntity : public CBaseThing
{
public:
	CLightEntity() {}
	virtual void* Run();
	virtual ~CLightEntity();
};

enum ClassOp_t
{
	CLASSOP_NEW = 2,
	CLASSOP_DELETE = 3,
	CLASSOP_PLACEMENT_NEW = 4,
	CLASSOP_DESTRUCT = 5,
	CLASSOP_RUN = 6,
};

void* ClassOpsDispatch(int op, CLightEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLightEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLightEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CLightEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Run();
	}
	return 0;
}
