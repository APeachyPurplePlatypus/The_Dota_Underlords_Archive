#pragma once
// Standalone Source 2 client particleslib multi-chunk control-point vector append,
// control-point offset setter, and active particle system diagnostic dump declarations.
// src: RTTI (.?AVCParticleProperty@@, .?AVCParticleMgr@@, .?AVCNewParticleEffect@@ in client.dll);
//      str "Particle Effect Systems:\n", "%3d: NumActive: %3d, AutoBBox: %3s \"%s\" \n";
//      imp:tier0.dll!Msg;
//      verified against client.dll:0xbc2400 (325 B, 7ch), 0xbc45f0 (315 B, 3ch),
//      and 0xbc97f0 (251 B, 3ch).
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`;
//                   reads mathlib_types.h, tier1/utlvector.h, particleslib.h, particleslib_p14.h read-only;
//                   0 manual vtable pointers, 0 shadow structs).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"
#include "source2/particleslib_p14.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

extern Vector g_vecParticleOrigin; // src: client.dll:0x104a860 (.data vec3_origin)

// ---- 1) CUtlVector<ParticleControlPointInit_t>::AddToTail (client.dll:0xbc2400, 325 B, 7ch) ----

// src: client.dll:0xbc2400 (0x58-byte default-constructed particle control point entry)
struct ParticleControlPointInit_t {
    ParticleControlPointInit_t() {
        uint32_t uNanBits = 0x7fc00000u;
        float flNan;
        memcpy(&flNan, &uNanBits, sizeof(flNan));
        m_nParentControlPoint = 0;
        m_nControlPoint = 0;
        m_nAttachType = 1;
        m_nAttachment = 0;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 4; ++j) {
                m_matOffset.m_flMatVal[i][j] = flNan;
            }
        }
        m_vControlPointPos.x = g_vecParticleOrigin.x;
        m_vControlPointPos.y = g_vecParticleOrigin.y;
        m_vControlPointPos.z = g_vecParticleOrigin.z;
        m_nFlags |= 1;
        m_pEntity = nullptr;
    }

    int16_t m_nControlPoint;         // +0x00
    uint8_t m_nFlags;                // +0x02
    uint8_t m_nSubFlags;             // +0x03
    int32_t m_nAttachType;           // +0x04
    uint8_t m_nAttachment;           // +0x08
    uint8_t m_nAttachmentFlags;      // +0x09
    uint16_t m_nSubAttachment;       // +0x0a
    int32_t m_nParentControlPoint;   // +0x0c
    Vector m_vControlPointPos;       // +0x10..+0x1c
    matrix3x4_t m_matOffset;         // +0x1c..+0x4c
    uint32_t m_hAttachmentHandle;    // +0x4c
    void* m_pEntity;                 // +0x50
};
static_assert(sizeof(ParticleControlPointInit_t) == 0x58, "ParticleControlPointInit_t size");
static_assert(offsetof(ParticleControlPointInit_t, m_matOffset) == 0x1c, "ParticleControlPointInit_t::m_matOffset");
static_assert(offsetof(ParticleControlPointInit_t, m_pEntity) == 0x50, "ParticleControlPointInit_t::m_pEntity");

// ---- 2) CParticlePropertyOffset::SetControlPointOffset (client.dll:0xbc45f0, 315 B, 3ch) ----

// src: client.dll:0xbc64f0 (CNewParticleEffect::SetControlPoint fallback when CP is untracked)
class CNewParticleEffectSetCP : public CNewParticleEffect {
public:
    void SetControlPoint(int nControlPoint, const Vector& vPos);
};

// src: client.dll:0xbc45f0 (315 B, 3ch: 0xbc45f0, 0xbc4618, 0xbc471f)
class CParticlePropertyOffset : public CParticleProperty {
public:
    void UpdateControlPoint(ParticleEffectList_t* pEntry, bool bFlag, int nIndex); // src: client.dll:0xbc5080
    void SetControlPointOffset(
        CNewParticleEffect* pEffect,
        int nControlPoint,
        const Vector& vecOffset
    ); // src: client.dll:0xbc45f0 (315 B, 3ch)

    inline void ApplyControlPointOffset(ParticleEffectList_t& entry, int nControlPoint, Vector vOffset) {
        bool bFound = false;
        for (int j = 0; j < entry.m_ControlPoints.m_Size; ++j) {
            if (entry.m_ControlPoints.m_Memory.m_pMemory[j].m_nControlPoint == nControlPoint) {
                Vector& dst = entry.m_ControlPoints.m_Memory.m_pMemory[j].m_vControlPointPos;
                dst.x = vOffset.x;
                dst.y = vOffset.y;
                dst.z = vOffset.z;
                UpdateControlPoint(&entry, false, j);
                bFound = true;
            }
        }
        if (!bFound && entry.m_pParticleEffect) {
            static_cast<CNewParticleEffectSetCP*>(entry.m_pParticleEffect)->SetControlPoint(nControlPoint, vOffset);
        }
    }
};
static_assert(offsetof(CParticlePropertyOffset, m_ParticleEffects) == 0x10, "CParticlePropertyOffset::m_ParticleEffects");

// ---- 3) CParticleMgrDiagnostics::DumpParticleEffectSystems (client.dll:0xbc97f0, 251 B, 3ch) ----

// src: client.dll:0xbc9853 (non-POD handle returned via hidden rdx pointer in MSVC x64 ABI)
struct ParticleResourceHandle_t {
    uint64_t m_hResource;
    ParticleResourceHandle_t() : m_hResource(0) {}
};
static_assert(sizeof(ParticleResourceHandle_t) == 8, "ParticleResourceHandle_t size");

// src: client.dll:0xbc985b (+0x40 GetResourceHandle) & 0xbc989a (+0x1f8 GetNumActiveParticles)
class IParticleCollectionDump {
public:
    virtual ~IParticleCollectionDump() = 0;
    virtual void DumpCollSlot01() = 0; virtual void DumpCollSlot02() = 0; virtual void DumpCollSlot03() = 0;
    virtual void DumpCollSlot04() = 0; virtual void DumpCollSlot05() = 0; virtual void DumpCollSlot06() = 0;
    virtual void DumpCollSlot07() = 0;
    virtual ParticleResourceHandle_t GetResourceHandle() = 0; // slot 8 (+0x40)
    virtual void DumpCollSlot09() = 0; virtual void DumpCollSlot10() = 0; virtual void DumpCollSlot11() = 0;
    virtual void DumpCollSlot12() = 0; virtual void DumpCollSlot13() = 0; virtual void DumpCollSlot14() = 0;
    virtual void DumpCollSlot15() = 0; virtual void DumpCollSlot16() = 0; virtual void DumpCollSlot17() = 0;
    virtual void DumpCollSlot18() = 0; virtual void DumpCollSlot19() = 0; virtual void DumpCollSlot20() = 0;
    virtual void DumpCollSlot21() = 0; virtual void DumpCollSlot22() = 0; virtual void DumpCollSlot23() = 0;
    virtual void DumpCollSlot24() = 0; virtual void DumpCollSlot25() = 0; virtual void DumpCollSlot26() = 0;
    virtual void DumpCollSlot27() = 0; virtual void DumpCollSlot28() = 0; virtual void DumpCollSlot29() = 0;
    virtual void DumpCollSlot30() = 0; virtual void DumpCollSlot31() = 0; virtual void DumpCollSlot32() = 0;
    virtual void DumpCollSlot33() = 0; virtual void DumpCollSlot34() = 0; virtual void DumpCollSlot35() = 0;
    virtual void DumpCollSlot36() = 0; virtual void DumpCollSlot37() = 0; virtual void DumpCollSlot38() = 0;
    virtual void DumpCollSlot39() = 0; virtual void DumpCollSlot40() = 0; virtual void DumpCollSlot41() = 0;
    virtual void DumpCollSlot42() = 0; virtual void DumpCollSlot43() = 0; virtual void DumpCollSlot44() = 0;
    virtual void DumpCollSlot45() = 0; virtual void DumpCollSlot46() = 0; virtual void DumpCollSlot47() = 0;
    virtual void DumpCollSlot48() = 0; virtual void DumpCollSlot49() = 0; virtual void DumpCollSlot50() = 0;
    virtual void DumpCollSlot51() = 0; virtual void DumpCollSlot52() = 0; virtual void DumpCollSlot53() = 0;
    virtual void DumpCollSlot54() = 0; virtual void DumpCollSlot55() = 0; virtual void DumpCollSlot56() = 0;
    virtual void DumpCollSlot57() = 0; virtual void DumpCollSlot58() = 0; virtual void DumpCollSlot59() = 0;
    virtual void DumpCollSlot60() = 0; virtual void DumpCollSlot61() = 0; virtual void DumpCollSlot62() = 0;
    virtual int GetNumActiveParticles(int nFlag) = 0;         // slot 63 (+0x1f8)
};

// src: client.dll:0xbc9876 (IResourceSystem::GetResourceName at vtable slot 42, +0x150)
class IParticleResourceSystem {
public:
    virtual void ResSlot00() = 0; virtual void ResSlot01() = 0; virtual void ResSlot02() = 0; virtual void ResSlot03() = 0;
    virtual void ResSlot04() = 0; virtual void ResSlot05() = 0; virtual void ResSlot06() = 0; virtual void ResSlot07() = 0;
    virtual void ResSlot08() = 0; virtual void ResSlot09() = 0; virtual void ResSlot10() = 0; virtual void ResSlot11() = 0;
    virtual void ResSlot12() = 0; virtual void ResSlot13() = 0; virtual void ResSlot14() = 0; virtual void ResSlot15() = 0;
    virtual void ResSlot16() = 0; virtual void ResSlot17() = 0; virtual void ResSlot18() = 0; virtual void ResSlot19() = 0;
    virtual void ResSlot20() = 0; virtual void ResSlot21() = 0; virtual void ResSlot22() = 0; virtual void ResSlot23() = 0;
    virtual void ResSlot24() = 0; virtual void ResSlot25() = 0; virtual void ResSlot26() = 0; virtual void ResSlot27() = 0;
    virtual void ResSlot28() = 0; virtual void ResSlot29() = 0; virtual void ResSlot30() = 0; virtual void ResSlot31() = 0;
    virtual void ResSlot32() = 0; virtual void ResSlot33() = 0; virtual void ResSlot34() = 0; virtual void ResSlot35() = 0;
    virtual void ResSlot36() = 0; virtual void ResSlot37() = 0; virtual void ResSlot38() = 0; virtual void ResSlot39() = 0;
    virtual void ResSlot40() = 0; virtual void ResSlot41() = 0;
    virtual void GetResourceName(uint64_t hRes, char* pBuf, int nBufLen) = 0; // slot 42 (+0x150)
};
extern IParticleResourceSystem* g_pParticleResourceSystem; // src: client.dll:0x111bc60

// src: client.dll:0xbc97f0 (251 B, 3ch: 0xbc97f0, 0xbc9819, 0xbc98e1;
//      derives directly from particleslib.h CParticleMgr and iterates m_pEffectList as CNewParticleEffect)
class CParticleMgrDiagnostics : public CParticleMgr {
public:
    void DumpParticleEffectSystems(); // src: client.dll:0xbc97f0 (251 B, 3ch)
};
static_assert(offsetof(CParticleMgrDiagnostics, m_pEffectList) == 0x18, "CParticleMgrDiagnostics::m_pEffectList");
