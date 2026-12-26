// src: RTTI (.?AVCEntityInstance@@);
//      str "Activate", "Spawn", "Precache";
//      server.dll:0xb17ad0 (258 B, 3 chunks), 0xb19690 (262 B), 0xb1a440 (241 B);
//      client.dll:0xa66960 (258 B, 3 chunks), 0xa68790 (262 B), 0xa69540 (241 B).
// guess: written as free functions; the shipped ones are members of CEntityInstance, whose shared header does not declare them yet.
// Canonical recipe: engine area (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/server_entities.h"
#include "source2/vscript/script_scope.h"

struct CEntityPrecacheContext;

// Public Source 2 SDK vscript/ivscript.h ScriptVariant_t: destructor frees owned buffer without redundant clear stores.
struct CScriptVariant {
    CScriptVariant() : m_type(0), m_flags(0) { m_u64 = 0; }
    explicit CScriptVariant(int32_t val) : m_type(FIELD_INT32), m_flags(0) { m_u64 = 0; m_nValue = val; }
    ~CScriptVariant() {
        if (m_flags & 1) {
            g_pMemAlloc->Free(m_pData);
        }
    }
    union {
        int32_t m_nValue;
        void* m_pData;
        uint64_t m_u64;
    };
    int16_t m_type;
    uint16_t m_flags;
};
static_assert(sizeof(CScriptVariant) == sizeof(CVariant), "CScriptVariant size");

// RAII script function handle guard (ODL L1945)
struct CAutoScriptFunction {
    HSCRIPT m_hFunc;
    explicit CAutoScriptFunction(HSCRIPT h) : m_hFunc(h) {}
    ~CAutoScriptFunction() {
        if (m_hFunc) {
            g_pScriptVM->ReleaseFunction(m_hFunc);
        }
    }
    operator HSCRIPT() const { return m_hFunc; }
};

// src: server.dll:0xb3be10 (ctor), 0xb3bfc0 (dtor), 0x951a0 (GetScriptInstance)
struct CScriptKeyValues {
    CScriptKeyValues(const CEntityKeyValues* pKV);
    ~CScriptKeyValues();
    HSCRIPT GetScriptInstance();
    void* m_pVTableOrBase;
    const CEntityKeyValues* m_pKeyValues;
};
static_assert(sizeof(CScriptKeyValues) == 0x10, "CScriptKeyValues size");

// src: server.dll:0xb3be60 (ctor), 0xb3bfe0 (dtor), 0xb3d210 (GetScriptInstance)
struct CScriptPrecacheContext {
    CScriptPrecacheContext(CEntityPrecacheContext* pCtx);
    ~CScriptPrecacheContext();
    HSCRIPT GetScriptInstance();
    void* m_pSlots[5];
};
static_assert(sizeof(CScriptPrecacheContext) == 0x28, "CScriptPrecacheContext size");

class CScriptComponent {
public:
    void OnActivate(CEntityInstance* pEnt);                               // server.dll:0xb3c070
    void OnPrecache(CEntityInstance* pEnt, CEntityPrecacheContext* pCtx); // server.dll:0xb3d920
    void OnSpawn(CEntityInstance* pEnt, const CEntityKeyValues* pKV);     // server.dll:0xb3dca0
};

extern bool g_bBaseActivateCalled;
extern bool g_bBasePrecacheCalled;
extern bool g_bBaseSpawnCalled;

static inline bool CallEntityScript1(HSCRIPT hScope, const char* pszName, CScriptVariant* pRet, int32_t nArg) {
    CScriptVariant arg(nArg);
    CAutoScriptFunction hFunc(g_pScriptVM->LookupFunction(pszName, hScope, true));
    if (hFunc) {
        return g_pScriptVM->ExecuteFunction(hFunc, reinterpret_cast<CVariant*>(&arg), 1,
                                            reinterpret_cast<CVariant*>(pRet), nullptr, true) != SCRIPT_ERROR;
    }
    return false;
}

void CEntityInstance_Activate(CEntityInstance* pThis, int32_t nActivateType) {
    g_bBaseActivateCalled = true;
    if (pThis->m_CScriptComponent) {
        pThis->m_CScriptComponent->OnActivate(pThis);
    }
    HSCRIPT hScope = static_cast<HSCRIPT>(pThis->m_pEntityComponentList);
    if (hScope) {
        CScriptVariant retVal;
        CallEntityScript1(hScope, "Activate", &retVal, nActivateType);
    }
}

void CEntityInstance_Precache(CEntityInstance* pThis, CEntityPrecacheContext* pCtx) {
    g_bBasePrecacheCalled = true;
    if (pThis->m_CScriptComponent) {
        pThis->m_CScriptComponent->OnPrecache(pThis, pCtx);
    }
    if (pThis->m_iszPrivateVScripts.m_pString) {
        static_cast<CBaseEntity*>(pThis)->EntSlot24();
        CScriptPrecacheContext scriptCtx(pCtx);
        CScriptVariant arg;
        arg.m_type = FIELD_HSCRIPT;
        arg.m_flags = 0;
        arg.m_pData = scriptCtx.GetScriptInstance();
        CAutoScriptFunction hFunc(g_pScriptVM->LookupFunction("Precache", static_cast<HSCRIPT>(pThis->m_pEntityComponentList), true));
        if (hFunc) {
            g_pScriptVM->ExecuteFunction(hFunc, reinterpret_cast<CVariant*>(&arg), 1, nullptr, nullptr, true);
        }
    }
}

void CEntityInstance_Spawn(CEntityInstance* pThis, const CEntityKeyValues* pKV) {
    g_bBaseSpawnCalled = true;
    if (pThis->m_CScriptComponent) {
        pThis->m_CScriptComponent->OnSpawn(pThis, pKV);
    }
    if (pThis->m_pEntityComponentList) {
        CScriptKeyValues scriptKV(pKV);
        CScriptVariant arg;
        arg.m_type = FIELD_HSCRIPT;
        arg.m_flags = 0;
        arg.m_pData = scriptKV.GetScriptInstance();
        CAutoScriptFunction hFunc(g_pScriptVM->LookupFunction("Spawn", static_cast<HSCRIPT>(pThis->m_pEntityComponentList), true));
        if (hFunc) {
            g_pScriptVM->ExecuteFunction(hFunc, reinterpret_cast<CVariant*>(&arg), 1, nullptr, nullptr, true);
        }
    }
}
