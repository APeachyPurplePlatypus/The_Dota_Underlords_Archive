// src: RTTI (.?AVCParticleSystemQuery@@ in client.dll & server.dll)
// Reconstructed Source 2 CParticleSystemQuery methods:
//   DrawDebugLine (0x86ee90, 59 B), GetWorldPosition (0x86ece0, 65 B), GetCurrentViewOrigin (0x86df10, 75 B),
//   InvokeRootCallback (0x86eed0, 80 B), LookupRenderMode (0x86de30, 97 B), and LookupCollisionGroup (0x86dea0, 100 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/interfaces/iworldrenderermgr.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

struct CParticleContext;

class Vector {
public:
    float x, y, z;
    Vector() = default;
    explicit Vector(const CParticleContext* pContext); // src: client.dll:0x847e60
};
static_assert(sizeof(Vector) == 12, "Vector size");

extern Vector g_vecParticleOriginDefault; // src: client.dll:0x111d0b0

class IViewRenderSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58();
    virtual Vector GetViewOrigin(); // slot 59 (+0x1d8)
};
extern IViewRenderSystem* g_pViewRender; // src: client.dll:0x11622d8

class IParticleNode {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void (*GetCallback())(IParticleNode*); // slot 5 (+0x28)
    virtual void v6(); virtual void v7(); virtual void v8();
    virtual IParticleNode* GetParent(); // slot 9 (+0x48)
};

struct NameValuePair_t {
    const char* m_pszName;
    int32_t m_nValue;
};
static_assert(sizeof(NameValuePair_t) == 0x10, "NameValuePair_t size");

extern NameValuePair_t g_ParticleRenderModes[2];    // src: client.dll:0x1099e98
extern NameValuePair_t g_ParticleCollisionGroups[6];// src: client.dll:0x1099ec0

class CParticleSystemQuery {
public:
    virtual ~CParticleSystemQuery();

    // client.dll:0x86ee90 (59 B)
    virtual void DrawDebugLine(const void* pStart, const void* pEnd, float flRadius, void* pExtra, float flDuration) {
        if (m_nMode == 0) {
            g_pWorldRendererMgr->AddLine(pStart, pEnd, flRadius, pExtra, flDuration, false);
        }
    }

    // client.dll:0x86ece0 (65 B)
    virtual Vector GetWorldPosition(const CParticleContext* pContext) {
        if (m_nMode != 0) {
            return g_vecParticleOriginDefault;
        }
        return Vector(pContext);
    }

    // client.dll:0x86df10 (75 B)
    virtual Vector GetCurrentViewOrigin() {
        if (m_nMode == 0 && g_pViewRender) {
            return g_pViewRender->GetViewOrigin();
        }
        return g_vecParticleOriginDefault;
    }

    // client.dll:0x86eed0 (80 B)
    virtual void InvokeRootCallback(IParticleNode* pNode) {
        while (pNode->GetParent()) {
            pNode = pNode->GetParent();
        }
        auto pfn = pNode->GetCallback();
        if (pfn) {
            pfn(pNode);
        }
    }

    // client.dll:0x86de30 (97 B)
    virtual int LookupRenderMode(const char* pszName) {
        for (int i = 0; i < static_cast<size_t>(2); ++i) {
            if (V_stricmp_fast(g_ParticleRenderModes[i].m_pszName, pszName) == 0) {
                return g_ParticleRenderModes[i].m_nValue;
            }
        }
        return 0;
    }

    // client.dll:0x86dea0 (100 B)
    virtual int LookupCollisionGroup(const char* pszName) {
        for (int i = 0; i < static_cast<size_t>(6); ++i) {
            if (V_stricmp_fast(g_ParticleCollisionGroups[i].m_pszName, pszName) == 0) {
                return g_ParticleCollisionGroups[i].m_nValue;
            }
        }
        return 4;
    }

    int32_t m_nMode; // +0x08
};
static_assert(offsetof(CParticleSystemQuery, m_nMode) == 0x08, "m_nMode offset");

CParticleSystemQuery* CreateParticleSystemQuery() {
    return new CParticleSystemQuery();
}
