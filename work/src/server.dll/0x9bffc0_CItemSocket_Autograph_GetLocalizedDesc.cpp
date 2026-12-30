// src: RTTI (.?AVCItemSocket_Autograph@@, .?AV?$TItemSocket@VCProtoItemSocket_Autograph@@@@);
//      str "_ClientModifierLevel", "_ClientModifier", "_ClientLevel", "%s%s", "%u";
//      server.dll:0x9bffc0 (709 B), client.dll:0x918570 (709 B).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast
//                   /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/econ_attribute_socket.h"
#include "source2/econ_item_socket_empty_g10.h"
#include "source2/econ_item_system.h"
#include "source2/econ_schema_map_elements.h"
#include "source2/tier1/fmtstr.h"
#include "econ_gcmessages.pb.h"

template <class T>
class TItemSocket : public IItemSocket {
public:
    T m_Proto;
};

class CItemSocket_Autograph : public TItemSocket<CProtoItemSocket_Autograph> {
public:
    virtual void GetLocalizedDesc(SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const;
};

// server.dll:0x9bffc0, client.dll:0x918570 (709 B x2)
void CItemSocket_Autograph::GetLocalizedDesc(SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const {
    if (!pLoc) {
        if (!g_pDefaultLocalizeWrapper) {
            g_pDefaultLocalizeWrapper = new LocalizeWrapper(g_pLocalizeView);
        }
        pLoc = g_pDefaultLocalizeWrapper;
    }

    uint32_t unAutographID = m_Proto.autograph_id();
    const char* pszAutographName = "";
    const char* pszModifier = nullptr;
    if (unAutographID != 0) {
        CEconItemSchema* pSchema = ItemSystem()->GetItemSchema();
        int idx = pSchema->m_mapAutographs.FindKey(unAutographID);
        const autograph_t* pAutograph = pSchema->m_mapAutographs.IsValidIndex(idx)
            ? &pSchema->m_mapAutographs.Element(idx) : nullptr;
        if (pAutograph) {
            pszAutographName = pAutograph->m_sName.String();
            CUtlSymbolLarge sModifier = pAutograph->m_sNameModifier;
            if (pAutograph->m_vecLevels.Count() > 0) {
                for (int i = 0; i < pAutograph->m_vecLevels.Count(); ++i) {
                    if (m_Proto.autograph_score() < static_cast<uint32_t>(pAutograph->m_vecLevels[i].m_nLevel)) {
                        break;
                    }
                    if (pAutograph->m_vecLevels[i].m_sNameModifier.m_pString) {
                        sModifier = pAutograph->m_vecLevels[i].m_sNameModifier;
                    }
                }
            }
            if (sModifier.m_pString) {
                pszModifier = pLoc->FindSafe(sModifier.m_pString);
            }
        }
    } else {
        pszAutographName = m_Proto.autograph().c_str();
    }

    char szScore[12];
    FormatSocketCount(szScore, "%u", m_Proto.autograph_score());

    const char* pszSuffix = "";
    if (pszModifier) {
        pszSuffix = (m_Proto.autograph_score() == 0) ? "_ClientModifier" : "_ClientModifierLevel";
    } else if (m_Proto.autograph_score() != 0) {
        pszSuffix = "_ClientLevel";
    }

    char szBuf[512];
    pLoc->ConstructString(
        szBuf, sizeof(szBuf),
        pLoc->FindSafe(CFmtStr("%s%s", pszToken, pszSuffix).Access()),
        3, pszAutographName, szScore, pszModifier ? pszModifier : "");
    pOut->Set(szBuf);
}
