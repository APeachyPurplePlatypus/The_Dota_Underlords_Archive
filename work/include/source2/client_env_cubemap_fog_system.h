#pragma once
// src: RTTI (.?AVCEnvCubemapFogSystem@@, .?AVCAutoGameSystem@@, .?AVCGameEventListener@@ in client.dll)
//      client.dll:0x272650
// Canonical Source 2 CEnvCubemapFogSystem header (reads client_flexscene.h & gameeventlistener.h read-only).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "client_flexscene.h"
#include "gameeventlistener.h"
#include "tier1/utlvector.h"

class C_EnvCubemapFog;
struct VMatrix;

struct CCubemapFogResourceBinding {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t prefix before flags (+0x10)
    uint8_t m_nFlags;         // +0x10
    uint8_t m_Opaque11[7];    // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t flags padding before refcount (+0x18)
    // volatile: atomic refcount read after lock dec in CStrongHandle release (client.dll:0x2726be)
    volatile long m_nRefCount; // +0x18
};
static_assert(offsetof(CCubemapFogResourceBinding, m_nFlags) == 0x10, "CCubemapFogResourceBinding::m_nFlags");
static_assert(offsetof(CCubemapFogResourceBinding, m_nRefCount) == 0x18, "CCubemapFogResourceBinding::m_nRefCount");

class ICubemapFogResourceSystem {
public:
    virtual void v00(); virtual void v01();
    virtual void OnResourceZeroRef(CCubemapFogResourceBinding* pBinding); // slot 2 (+0x10)
    virtual void NotifyResourceBind(CCubemapFogResourceBinding* pBinding, int32_t nReason, CCubemapFogResourceBinding** ppSlot); // slot 3 (+0x18)
    virtual void NotifyResourceUnbind(CCubemapFogResourceBinding* pBinding, int32_t nReason, CCubemapFogResourceBinding** ppSlot); // slot 4 (+0x20)
};

extern ICubemapFogResourceSystem* g_pCubemapFogResourceSystem; // src: client.dll:0x111bc68

struct CCubemapFogStrongHandle {
    CCubemapFogResourceBinding* m_pBinding; // +0x00

    void Clear() {
        CCubemapFogResourceBinding* pBinding = m_pBinding;
        if (!pBinding) {
            return;
        }
        ICubemapFogResourceSystem* pSys = g_pCubemapFogResourceSystem;
        if (!pSys) {
            return;
        }
        if ((pBinding->m_nFlags & 0x20) != 0) {
            pSys->NotifyResourceUnbind(pBinding, 2, &m_pBinding);
            pBinding = m_pBinding;
        }
        _InterlockedDecrement(&pBinding->m_nRefCount);
        if (g_pCubemapFogResourceSystem) {
            if (m_pBinding->m_nRefCount == 0) {
                g_pCubemapFogResourceSystem->OnResourceZeroRef(m_pBinding);
            }
        }
        m_pBinding = nullptr;
    }

    CCubemapFogStrongHandle& operator=(const CCubemapFogStrongHandle& other) {
        if (m_pBinding && g_pCubemapFogResourceSystem) {
            if ((m_pBinding->m_nFlags & 0x20) != 0) {
                g_pCubemapFogResourceSystem->NotifyResourceUnbind(m_pBinding, 2, &m_pBinding);
            }
            _InterlockedDecrement(&m_pBinding->m_nRefCount);
            if (g_pCubemapFogResourceSystem && m_pBinding->m_nRefCount == 0) {
                g_pCubemapFogResourceSystem->OnResourceZeroRef(m_pBinding);
            }
            m_pBinding = nullptr;
        }
        m_pBinding = other.m_pBinding;
        if (m_pBinding) {
            if ((m_pBinding->m_nFlags & 0x20) != 0) {
                g_pCubemapFogResourceSystem->NotifyResourceBind(m_pBinding, 2, &m_pBinding);
            }
            _InterlockedIncrement(&m_pBinding->m_nRefCount);
        }
        return *this;
    }
};
static_assert(sizeof(CCubemapFogStrongHandle) == 0x08, "CCubemapFogStrongHandle size");

struct Vector;
struct QAngle;
extern void SetupMatrixOrgAngles(float (*pMatrix)[4], const Vector& origin, const QAngle& angles); // src: client.dll:0xadf130

class CEnvCubemapFogSystem : public CAutoGameSystem, public CGameEventListener {
public:
    void* m_pSystemContext;                   // +0x20
    CUtlVector<C_EnvCubemapFog*> m_Fogs;      // +0x28..+0x40
    float m_flLODBias;                        // +0x40
    float m_flStartDistance;                  // +0x44
    float m_flEndDistance;                    // +0x48
    float m_flFogFalloffExponent;             // +0x4c
    float m_flFogHeightWidth;                 // +0x50
    float m_flFogHeightStart;                 // +0x54
    float m_flFogHeightExponent;              // +0x58
    bool m_bActive;                           // +0x5c
    void* m_pFogData;                         // +0x60
    CCubemapFogStrongHandle m_hCubemap;       // +0x68
    float m_matFogTransform[4][4];            // +0x70..+0xb0

    void Shutdown() override;                 // src: client.dll:0x272650
    void v20() override;                      // slot 20 (+0xa0), src: client.dll:0x272470
};
static_assert(offsetof(CEnvCubemapFogSystem, m_Fogs) == 0x28, "CEnvCubemapFogSystem::m_Fogs");
static_assert(offsetof(CEnvCubemapFogSystem, m_flLODBias) == 0x40, "CEnvCubemapFogSystem::m_flLODBias");
static_assert(offsetof(CEnvCubemapFogSystem, m_bActive) == 0x5c, "CEnvCubemapFogSystem::m_bActive");
static_assert(offsetof(CEnvCubemapFogSystem, m_hCubemap) == 0x68, "CEnvCubemapFogSystem::m_hCubemap");
static_assert(offsetof(CEnvCubemapFogSystem, m_matFogTransform) == 0x70, "CEnvCubemapFogSystem::m_matFogTransform");
