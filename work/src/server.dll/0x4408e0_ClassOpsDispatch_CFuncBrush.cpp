// src: RTTI CFuncBrush; FUN_004408e0 (per-class ops dispatcher with the CFuncBrush constructor inlined)
#include <new>

class IMemAlloc
{
public:
	virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
	virtual void* Alloc(size_t nSize) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

inline void* __CRTDECL operator new(size_t nSize)
{
	return g_pMemAlloc->Alloc(nSize);
}

class ISchemaRegistry
{
public:
	virtual void* Slot0() = 0;
	virtual void* Slot1() = 0;
	virtual void* Slot2() = 0;
	virtual void* Slot3() = 0;
	virtual void* Slot4() = 0;
	virtual void* Slot5() = 0;
	virtual void* Slot6() = 0;
	virtual void* Slot7() = 0;
	virtual void* Slot8() = 0;
	virtual void* Slot9() = 0;
	virtual void* Slot10() = 0;
	virtual void* Slot11() = 0;
	virtual void* Slot12() = 0;
	virtual void* Slot13(const char* psz) = 0;
};

struct SchemaScope_t
{
	char m_pad[0x50];
	ISchemaRegistry* m_pRegistry;
};

extern void* g_pTypeDesc;

class CBaseModelEntity
{
public:
	CBaseModelEntity();
	virtual void* Run();
	virtual ~CBaseModelEntity();
	char m_data[0x638 - 8];
};

class CFuncBrush : public CBaseModelEntity
{
public:
	CFuncBrush()
	: m_v651(0)
	{
		m_iszExcludedClass = 0;
	}
	virtual void* Run();
	virtual ~CFuncBrush();
	int m_iSolidity;	// +0x638
	int m_iDisabled;	// +0x63c
	unsigned __int64 m_bSolidBsp;	// +0x640
	__int64 m_iszExcludedClass;	// +0x648
	bool m_bInvertExclusion;	// +0x650
	char m_v651;	// +0x651
	char m_padend[0x6];
};

void* ClassOpsDispatch(int op, void* pArg)
{
	CFuncBrush* pObj = static_cast<CFuncBrush*>(pArg);
	switch (op)
	{
	case 0:
		g_pTypeDesc = static_cast<SchemaScope_t*>(pArg)->m_pRegistry->Slot13("BrushSolidities_e");
		return pArg;
	case 2:
		return new CFuncBrush;
	case 3:
		delete pObj;
		return (void*)1;
	case 4:
		return ::new (pObj) CFuncBrush;
	case 5:
		pObj->~CFuncBrush();
		return (void*)1;
	case 6:
		return pObj->Run();
	}
	return 0;
}
