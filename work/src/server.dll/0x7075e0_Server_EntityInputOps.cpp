// src: RTTI & datamap (CDynamicProp, CFuncBrush, CSoundEventEntity, CSoundOpvarSetEntity,
//                      CInfoGameEventProxy, CEnvMicrophone, CBaseEntity input handlers in server.dll).
// Reconstructed Source 2 server entity Input* symbol handlers (10 functions, 1,208 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "source2/server_entity_input_ops.h"

using ServerEntityInputDetail::EntityInputForwardTargetA;
using ServerEntityInputDetail::EntityInputForwardTargetB;
using ServerEntityInputDetail::EnvMicrophoneUpdateSpeaker;
using ServerEntityInputDetail::g_szInputVariantScratch;

static inline const char* ExtractVariantCString(const CVariant& val) {
    if (val.m_type == 0x1e) {
        return val.m_pszString;
    }
    if (val.m_type == 2) {
        const char* pszRaw = val.m_pszString;
        return pszRaw ? pszRaw : "";
    }
    val.ToString(g_szInputVariantScratch, 512);
    return g_szInputVariantScratch;
}

// server.dll:0x7075e0 (114 B)
void CDynamicPropInputOps::InputSetDefaultAnimation(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCString(inputdata.value);
    CUtlSymbolLarge symOut = AllocPooledString(pszVal);
    m_iszDefaultAnim = symOut;
}

// server.dll:0x8937e0 (114 B)
void CFuncBrushInputOps::InputSetExcludedClass(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCString(inputdata.value);
    CUtlSymbolLarge symOut = AllocPooledString(pszVal);
    m_iszExcludedClass = symOut;
}

// server.dll:0x93e660 (114 B)
void CSoundEventEntityInputOps::InputSetAttachmentName(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCString(inputdata.value);
    CUtlSymbolLarge symOut = AllocPooledString(pszVal);
    m_iszAttachmentName = symOut;
}

// server.dll:0x94ccc0 (114 B)
void CSoundOpvarSetEntityOps::InputSetStackName(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCString(inputdata.value);
    CUtlSymbolLarge symOut = AllocPooledString(pszVal);
    m_iszStackName = symOut;
}

// server.dll:0x94cd40 (114 B)
void CSoundOpvarSetEntityOps::InputSetOperatorName(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCString(inputdata.value);
    CUtlSymbolLarge symOut = AllocPooledString(pszVal);
    m_iszOperatorName = symOut;
}

// server.dll:0x93e5e0 (114 B)
void CSoundOpvarSetEntityOps::InputSetOpvarName(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCString(inputdata.value);
    CUtlSymbolLarge symOut = AllocPooledString(pszVal);
    m_iszOpvarName = symOut;
}

// server.dll:0x8625d0 (114 B)
void CInfoGameEventProxyOps::InputSetEventName(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCString(inputdata.value);
    CUtlSymbolLarge symOut = AllocPooledString(pszVal);
    m_iszEventName = symOut;
}

// server.dll:0x830e60 (132 B)
void CEnvMicrophoneOps::InputSetSpeakerName(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCString(inputdata.value);
    CUtlSymbolLarge symOut = AllocPooledString(pszVal);
    m_iszSpeakerName = symOut;
    m_hSpeaker.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    EnvMicrophoneUpdateSpeaker(this);
}

// server.dll:0x09ec60 (138 B)
void CEntitySymbolInputOps::InputForwardPooledNameA(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCString(inputdata.value);
    CUtlSymbolLarge symOut = AllocPooledString(pszVal);
    EntityInputForwardTargetA(this, symOut.m_pString ? symOut.m_pString : "");
}

// server.dll:0x09ecf0 (138 B)
void CEntitySymbolInputOps::InputForwardPooledNameB(inputdata_t& inputdata) {
    const char* pszVal = ExtractVariantCString(inputdata.value);
    CUtlSymbolLarge symOut = AllocPooledString(pszVal);
    EntityInputForwardTargetB(this, symOut.m_pString ? symOut.m_pString : "");
}
