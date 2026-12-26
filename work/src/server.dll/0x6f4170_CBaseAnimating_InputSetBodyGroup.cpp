// src: str "CBaseAnimating::InputSetBodyGroup" (server.dll:0xee4048).
// The input signature follows InputSetSequence at 0x6f4050. The first three arguments are unused.
#include <stdlib.h>
#include "source2/server_transmit_state.h"
#include "source2/studio_hdr.h"
#include "source2/variant.h"
#include "source2/tier1/utlstring.h"

extern int LOG_ENTITY_SYSTEM; // src: server.dll:0x1253a4c
const char* FieldTypeName(uint16_t nType); // src: guess - server.dll:0xa3420 maps field types to names
__declspec(dllimport) void V_SplitString(const char* pString, const char* pSeparator,
    CUtlVector<CUtlString>& outStrings, bool bIncludeEmptyStrings); // src: imp vstdlib.dll

void CBaseAnimating::InputSetBodyGroup(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value) {
    if (value.m_type != FIELD_CSTRING && value.m_type != FIELD_STRING) {
        if (LoggingSystem_IsChannelEnabled(LOG_ENTITY_SYSTEM, LS_ASSERT))
            LoggingSystem_Log(LOG_ENTITY_SYSTEM, LS_ASSERT, "%s: unexpected parameter type %s, expected a CString\n",
                              "CBaseAnimating::InputSetBodyGroup", FieldTypeName(static_cast<uint16_t>(value.m_type)));
    } else {
        const char* pszArg = value.m_type == FIELD_CSTRING ? value.m_pszString :
                             (value.m_pszString ? value.m_pszString : "");
        CUtlVector<CUtlString> parts;
        V_SplitString(pszArg, ",", parts, false);
        if (parts.Count() < 2) {
            if (LoggingSystem_IsChannelEnabled(LOG_ENTITY_SYSTEM, LS_ASSERT))
                LoggingSystem_Log(LOG_ENTITY_SYSTEM, LS_ASSERT,
                    "%s: unexpected parameter format for InputSetBodyGroup. Had %s, expected <bodygroupname,partnumber>\n",
                    "CBaseAnimating::InputSetBodyGroup", pszArg);
            return;
        }

        const char* pszPart = parts[1].Get();
        const char* pszGroup = parts[0].Get();
        int nPart = atoi(pszPart);
        CStudioHdr** hModel = static_cast<CStudioHdr**>(GetSkeletonModel(this));
        CStudioHdr* pModel = hModel ? *hModel : nullptr;
        if (pModel) {
            int nGroup = pModel->FindBodygroupByName(pszGroup);
            if (nGroup >= 0)
                SetBodygroup(nGroup, nPart);
        }
    }
}
