// src: RTTI (.?AVCFlexExpresser@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_flex_expresser.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CFlexExpresser methods (4 RVAs / 482 B):
//   Think (0x44e500, 100 B), SpeakRaw (0x44f570, 253 B),
//   FindResponse (0x44f7c0, 61 B), SpeakConcept (0x44f840, 68 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_flex_expresser.h"

namespace {
inline float FlexExpresser_GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}

inline CBaseHandle FlexExpresser_GetRefEHandle(CBaseEntity* pEntity) {
    CEntityIdentity* pId = pEntity->m_pEntity;
    if (pId) {
        uint32_t nHandle = pId->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                          static_cast<int32_t>(pId->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        return CBaseHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
    }
    return CBaseHandle();
}
} // namespace

// server.dll:0x44e500 (100 B)
void CFlexExpresser::Think() {
    SetNextThink(FlexExpresser_GetCurTime() + 0.1f, nullptr);
    Server_FlexExpresserBaseThink(this);
}

// server.dll:0x44f570 (253 B)
bool CFlexExpresser::SpeakRaw(CFlexConcept* pConcept, const char* pszModifiers, char* pszOutResponseChosen, size_t nBufSize, void* pFilter) {
    CFlexExpresserCore* pExpresser = m_pExpresser;
    pConcept->m_nHandle = static_cast<int32_t>(FlexExpresser_GetRefEHandle(this).m_Index);
    pExpresser->SetModifiers(pszModifiers, pConcept, nullptr);
    CFlexAIResponse response;
    if (!pExpresser->FindResponseRaw(&response, pConcept, pszModifiers)) {
        return false;
    }
    bool bSpoke = pExpresser->SpeakDispatchResponse(pConcept, &response, pszModifiers, pFilter);
    if (pszOutResponseChosen) {
        response.GetResponse(pszOutResponseChosen, nBufSize);
    }
    return bSpoke;
}

// server.dll:0x44f7c0 (61 B)
bool CFlexExpresser::FindResponse(CFlexConcept concept, const char* pszModifiers, bool bFlag, void* pOut, void* pFilter) {
    return m_pExpresser->FindResponse(concept, pszModifiers, bFlag, pOut, pFilter);
}

// server.dll:0x44f840 (68 B)
bool CFlexExpresser::SpeakConcept(const char* pszConcept) {
    return SpeakConceptInternal(CFlexConcept(pszConcept), nullptr, nullptr, 0, nullptr);
}
