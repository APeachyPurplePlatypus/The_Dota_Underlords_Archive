// src: RTTI CMotorController; FUN_008a2280 (per-class ops dispatcher, CMotorController constructor inlined)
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

class CMotorController
{
public:
	CMotorController()
	{
	}
	virtual void* Run();
	int m_speed;	// +0x8
	int m_maxTorque;	// +0xc
	int m_v10;	// +0x10
	int m_v14;	// +0x14
	int m_v18;	// +0x18
	int m_inertiaFactor;	// +0x1c
};

void FreeSized(void* p, size_t n);

void* ClassOpsDispatch(int op, void* pArg, const void* pSrc)
{
	CMotorController* pObj = static_cast<CMotorController*>(pArg);
	switch (op)
	{
	case 1:
		*pObj = *static_cast<const CMotorController*>(pSrc);
		return pObj;
	case 2:
		return new CMotorController;
	case 3:
		FreeSized(pArg, sizeof(CMotorController));
		return (void*)1;
	case 4:
		return ::new (pArg) CMotorController;
	case 5:
		return (void*)1;
	case 6:
		return pObj->Run();
	}
	return 0;
}
