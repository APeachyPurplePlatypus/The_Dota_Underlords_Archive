// src: FUN_0b5170 (per-class ops dispatcher, 82 twins)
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
	char m_data[0x530];
};

class CDAC_Ability_Underlord : public CBaseThing
{
public:
	CDAC_Ability_Underlord() {}
	virtual void* Run();
	virtual ~CDAC_Ability_Underlord();
};

enum ClassOp_t
{
	CLASSOP_NEW = 2,
	CLASSOP_DELETE = 3,
	CLASSOP_PLACEMENT_NEW = 4,
	CLASSOP_DESTRUCT = 5,
	CLASSOP_RUN = 6,
};

void* ClassOpsDispatch(int op, CDAC_Ability_Underlord* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Underlord;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Underlord;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Underlord();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Run();
	}
	return 0;
}
