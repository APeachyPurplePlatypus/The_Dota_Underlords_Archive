// src: guess - checks whether handle resolves to same object as owner (client.dll:0x93b740, 241 B)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <cstdint>

class ITargetObj {
public:
    bool IsValid() {
        using Fn = bool (*)(ITargetObj*);
        return (*reinterpret_cast<Fn* const*>(this))[0x1c8 / 8](this);
    }
};

class ITargetHolder {
public:
    ITargetObj* GetObj() {
        using Fn = ITargetObj* (*)(ITargetHolder*);
        return (*reinterpret_cast<Fn* const*>(this))[0xe0 / 8](this);
    }
};

struct TargetHandle {
    uint32_t m_Lo;
    uint32_t m_Hi;

    bool operator==(const TargetHandle& rhs) const {
        return m_Lo == rhs.m_Lo && m_Hi == rhs.m_Hi;
    }
};

class ITargetManager {
public:
    ITargetHolder* Lookup(const TargetHandle* pHandle) {
        using Fn = ITargetHolder* (*)(ITargetManager*, const TargetHandle*);
        return (*reinterpret_cast<Fn* const*>(this))[0x118 / 8](this, pHandle);
    }
};

extern TargetHandle g_InvalidTargetHandle; // src: client.dll:0x1052a50
extern ITargetManager* g_pTargetManager;   // src: client.dll:0x1121670

inline ITargetHolder* ResolveHandle(TargetHandle* pHandle) {
    if (*pHandle == g_InvalidTargetHandle) {
        return nullptr;
    }
    if (!g_pTargetManager) {
        return nullptr;
    }
    ITargetHolder* pHolder = g_pTargetManager->Lookup(pHandle);
    if (!pHolder) {
        *pHandle = g_InvalidTargetHandle;
        return nullptr;
    }
    return pHolder;
}

class CTargetComparator {
public:
    void* m_pVtable;         // +0x00
    ITargetHolder* m_pOwner; // +0x08

    // src: guess - returns true if owner is valid and handle is unset or matches owner (client.dll:0x93b740, 241 B)
    bool MatchesTarget(TargetHandle* pHandle);
};

bool CTargetComparator::MatchesTarget(TargetHandle* pHandle) {
    ITargetObj* pSelf = m_pOwner->GetObj();
    if (!pSelf || !pSelf->IsValid()) {
        return false;
    }

    return !ResolveHandle(pHandle) || pSelf == ResolveHandle(pHandle)->GetObj();
}
