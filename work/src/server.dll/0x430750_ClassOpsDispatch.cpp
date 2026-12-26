// src: FUN_430750 (per-class ops dispatcher, same shape as FUN_0b5170, object size 0x638)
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
	char m_data[0x630];
};

class CServerOnlyModelEntity : public CBaseThing
{
public:
	CServerOnlyModelEntity() {}
	virtual void* Run();
	virtual ~CServerOnlyModelEntity();
};

enum ClassOp_t
{
	CLASSOP_NEW = 2,
	CLASSOP_DELETE = 3,
	CLASSOP_PLACEMENT_NEW = 4,
	CLASSOP_DESTRUCT = 5,
	CLASSOP_RUN = 6,
};

void* ClassOpsDispatch(int op, CServerOnlyModelEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CServerOnlyModelEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CServerOnlyModelEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CServerOnlyModelEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Run();
	}
	return 0;
}
