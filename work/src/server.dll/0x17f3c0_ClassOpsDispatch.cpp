// flags: compile with --toolset 14.29 -- /Ob3 /d2inlS400
// src: FUN_0017f3c0 (per-class ops dispatcher variant; sibling of FUN_0b5170 / FUN_231670, constructor inlines 5 zeroed slot lists)
#include <new>

class IMemAlloc
{
public:
	virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
	virtual void* Alloc(size_t nSize) = 0;
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

inline void* __CRTDECL operator new(size_t nSize)
{
	return g_pMemAlloc->Alloc(nSize);
}

// Counted pointer pair, 0x18 bytes.
struct SlotList_t
{
	SlotList_t() : m_nCount(0), m_pFirst(0), m_pLast(0) {}
	int m_nCount;
	void* m_pFirst;
	void* m_pLast;
};

class CBaseThing
{
public:
	CBaseThing();
	virtual void* Run();
	virtual ~CBaseThing();
	char m_data[0x530];
};

class CPlaceholderThing : public CBaseThing
{
public:
	CPlaceholderThing() {}
	virtual void* Run();
	virtual ~CPlaceholderThing();

	SlotList_t m_listA;  // +0x538
	SlotList_t m_listB;  // +0x550
	SlotList_t m_listC;  // +0x568
	SlotList_t m_listD;  // +0x580
	SlotList_t m_listE;  // +0x598
};

enum ClassOp_t
{
	CLASSOP_NEW = 2,
	CLASSOP_DELETE = 3,
	CLASSOP_PLACEMENT_NEW = 4,
	CLASSOP_DESTRUCT = 5,
	CLASSOP_RUN = 6,
};

void* ClassOpsDispatch(int op, CPlaceholderThing* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CPlaceholderThing;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CPlaceholderThing;
	case CLASSOP_DESTRUCT:
		pObj->~CPlaceholderThing();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Run();
	}
	return 0;
}
