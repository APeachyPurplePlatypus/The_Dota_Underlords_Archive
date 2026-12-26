// src: str ("C_BaseAnimating::InputSetBodyGroup",
//           "%s: unexpected parameter type %s, expected a CString\n",
//           "%s: unexpected parameter format for InputSetBodyGroup. Had %s, expected <bodygroupname,partnumber>\n"),
//      disasm client.dll:0x5e7da0..0x5e7ff0 (592 B, 3 CHAININFO chunks),
//      sibling of server.dll:0x6f4170 (CBaseAnimating::InputSetBodyGroup),
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log, vstdlib.dll!V_SplitString),
//      callees (0x08ea60 FieldTypeToString, 0xaecd20 CStudioHdr::FindBodygroupByName, 0x6008d0 C_BaseModelEntity::SetBodygroup).
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "source2/client_entities.h"
#include "source2/entity_class_init.h"
#include "source2/studio_hdr.h"
#include "source2/variant.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

__declspec(dllimport) void V_SplitString(
    const char* pString, const char* pSeparator, CUtlVector<CUtlString>& outStrings, bool bIncludeEmptyStrings); // src: imp:vstdlib.dll!V_SplitString

extern int g_nLogChannelEntityIO; // src: client.dll:0x111b278; guess: name
extern int g_nBodyComponentIndex; // src: client.dll:0x10a9940; guess: name
const char* FieldTypeToString(uint16_t nFieldType); // src: client.dll:0x08ea60; guess: name

enum { INVALID_COMPONENT_OFFSET = 0xffff };

static inline C_BaseEntity::CBodyComponentPtr* GetBodyComponent(const CEntityIdentity* pIdentity) {
    uint8_t* pInstance = reinterpret_cast<uint8_t*>(pIdentity->m_pInstance);
    if (!pInstance) {
        return nullptr;
    }
    uint16_t nOffset = static_cast<const CEntityClass*>(pIdentity->m_pClass)->m_ComponentOffsets[g_nBodyComponentIndex].m_nOffset;
    return nOffset != INVALID_COMPONENT_OFFSET
        ? *reinterpret_cast<C_BaseEntity::CBodyComponentPtr**>(pInstance + nOffset)
        : nullptr;
}

static inline CStudioHdr* GetSkeletonStudioHdr(const C_BaseAnimating* pEnt) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(
        GetBodyComponent(pEnt->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    if (!pSkeleton)
        return nullptr;
    CStudioHdr** ppModel = static_cast<CStudioHdr**>(pSkeleton->m_modelState.m_hModel);
    return ppModel ? *ppModel : nullptr;
}

static inline int FindEntityBodygroupByName(const C_BaseAnimating* pEnt, const char* pszName) {
    CStudioHdr* pStudioHdr = GetSkeletonStudioHdr(pEnt);
    if (!pStudioHdr)
        return -1;
    return pStudioHdr->FindBodygroupByName(pszName);
}

void C_BaseAnimating::InputSetBodyGroup(
    CEntityInstance* pActivator,
    CEntityInstance* pCaller,
    CEntityInstance* pOther,
    const CVariantBase<CVariantDefaultAllocator>& value) {
    if (value.m_type != FIELD_CSTRING && value.m_type != FIELD_STRING) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelEntityIO, LS_ASSERT)) {
            const char* pszType = FieldTypeToString(static_cast<uint16_t>(value.m_type));
            LoggingSystem_Log(
                g_nLogChannelEntityIO,
                LS_ASSERT,
                "%s: unexpected parameter type %s, expected a CString\n",
                "C_BaseAnimating::InputSetBodyGroup",
                pszType);
        }
    } else {
        const char* pszArg = (value.m_type == FIELD_CSTRING)
            ? value.m_pszString
            : (value.m_pszString ? value.m_pszString : "");

        CUtlVector<CUtlString> parts;
        V_SplitString(pszArg, ",", parts, false);
        if (parts.Count() < 2) {
            if (LoggingSystem_IsChannelEnabled(g_nLogChannelEntityIO, LS_ASSERT)) {
                LoggingSystem_Log(
                    g_nLogChannelEntityIO,
                    LS_ASSERT,
                    "%s: unexpected parameter format for InputSetBodyGroup. Had %s, expected <bodygroupname,partnumber>\n",
                    "C_BaseAnimating::InputSetBodyGroup",
                    pszArg);
            }
            return;
        }

        const char* pszPart = parts[1].Get();
        const char* pszGroup = parts[0].Get();
        int nPart = atoi(pszPart);

        int nGroup = FindEntityBodygroupByName(this, pszGroup);
        if (nGroup >= 0) {
            SetBodygroup(nGroup, nPart);
        }
    }
}
