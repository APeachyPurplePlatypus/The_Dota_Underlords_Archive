// src: RTTI .?AVCItemSocket_Color@@ (base .?AV?$TItemSocket@VCProtoItemSocket_Color@@@@ : .?AVIItemSocket@@);
//      str "Econ_Socket_Color_%s", "Econ_Socket_Color_%s_Legacy", "#UnknownColor", "Name";
//      server.dll:0x9bf180 (1,006 B), client.dll:0x917730 (1,006 B).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include /Iwork/vendor/protobuf-3.5.1/src /Iwork/protos/gen).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/color.h"
#include "source2/econ_attribute_socket.h"
#include "source2/econ_item_schema.h"
#include "source2/econ_item_socket_empty_g10.h"
#include "source2/econ_item_system.h"
#include "source2/econ_schema_map_elements.h"
#include "source2/tier1/utlstring.h"
#include "econ_gcmessages.pb.h"

static inline Color GetColorDefValue(const CEconColorDefinition* pDef) {
    return Color(pDef->GetRed(), pDef->GetGreen(), pDef->GetBlue(), 255);
}

static inline const CEconColorDefinition* FindColorDef(const CEconItemSchema* pSchema, const Color& c) {
    for (int i = 0; i < pSchema->m_vecColors.Count(); ++i) {
        if (GetColorDefValue(pSchema->m_vecColors[i]).GetRawColor() == c.GetRawColor()) {
            return pSchema->m_vecColors[i];
        }
    }
    return nullptr;
}

template <class T>
class TItemSocket : public IItemSocket {
public:
    T m_Proto;
};

class CItemSocket_Color : public TItemSocket<CProtoItemSocket_Color> {
public:
    virtual void GetLocalizedDesc(SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const;
};

// src: server.dll:0x9bf180 (1,006 B), client.dll:0x917730 (1,006 B)
void CItemSocket_Color::GetLocalizedDesc(SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const {
    if (!pLoc) {
        if (!g_pDefaultLocalizeWrapper) {
            g_pDefaultLocalizeWrapper = new LocalizeWrapper(g_pLocalizeView);
        }
        pLoc = g_pDefaultLocalizeWrapper;
    }

    Color c(m_Proto.red(), m_Proto.green(), m_Proto.blue(), 255);
    const CEconColorDefinition* pFound = FindColorDef(ItemSystem()->GetItemSchema(), c);

    char szR[12] = {};
    FormatSocketCount(szR, "%u", m_Proto.red());
    char szG[12] = {};
    FormatSocketCount(szG, "%u", m_Proto.green());
    char szB[12] = {};
    FormatSocketCount(szB, "%u", m_Proto.blue());

    char szBuf[256];
    if (pFound) {
        CUtlString sToken;
        sToken.Format("Econ_Socket_Color_%s", pszToken);
        CUtlString sColor;
        sColor.Format("#%s", pFound->GetColorName());
        if (strcmp(pszToken, "Name") == 0) {
            const char* pszColor = pLoc->FindSafe(sColor.Get());
            pLoc->ConstructString(szBuf, sizeof(szBuf), pLoc->FindSafe(sToken.Get()), 1, pszColor);
        } else {
            const char* pszColor = pLoc->FindSafe(sColor.Get());
            pLoc->ConstructString(szBuf, sizeof(szBuf), pLoc->FindSafe(sToken.Get()), 1, pszColor);
        }
    } else {
        CUtlString sToken;
        sToken.Format("Econ_Socket_Color_%s_Legacy", pszToken);
        const char* pszUnknown = pLoc->FindSafe("#UnknownColor");
        pLoc->ConstructString(szBuf, sizeof(szBuf), pLoc->FindSafe(sToken.Get()), 4, pszUnknown, szR, szG, szB);
    }
    pOut->Set(szBuf);
}
