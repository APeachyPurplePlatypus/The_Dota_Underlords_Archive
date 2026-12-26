// src: RTTI (.?AVCBaseClientUIEntity@@ in server.dll);
//      schema (work/schemas/server.dll.json: CBaseClientUIEntity 0x7e8, m_CustomOutput0..9 +0x658..+0x7c0);
//      disasm server.dll:0x09cf70 (320 B); guess: method name (called on EClientUIEvent_FireOutput).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/networkvar.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pStr); // imp:tier0.dll!V_atoi

class CBaseClientUIEntity : public CBaseModelEntity {
public:
    typedef CBaseClientUIEntity ThisClass;

    void FireCustomOutput(CBaseEntity* pActivator, const char* pszOutput, const char* pszData); // server.dll:0x09cf70

    CNetworkVar(bool, m_bEnabled);     // +0x638
    CUtlSymbolLarge m_DialogXMLName;   // +0x640
    CUtlSymbolLarge m_PanelClassName;  // +0x648
    CUtlSymbolLarge m_PanelID;         // +0x650
    CEntityOutput m_CustomOutput0;     // +0x658
    CEntityOutput m_CustomOutput1;     // +0x680
    CEntityOutput m_CustomOutput2;     // +0x6a8
    CEntityOutput m_CustomOutput3;     // +0x6d0
    CEntityOutput m_CustomOutput4;     // +0x6f8
    CEntityOutput m_CustomOutput5;     // +0x720
    CEntityOutput m_CustomOutput6;     // +0x748
    CEntityOutput m_CustomOutput7;     // +0x770
    CEntityOutput m_CustomOutput8;     // +0x798
    CEntityOutput m_CustomOutput9;     // +0x7c0
};
static_assert(offsetof(CBaseClientUIEntity, m_CustomOutput0) == 0x658, "m_CustomOutput0");
static_assert(sizeof(CBaseClientUIEntity) == 0x7e8, "CBaseClientUIEntity size");

// server.dll:0x09cf70 (320 B)
void CBaseClientUIEntity::FireCustomOutput(CBaseEntity* pActivator, const char* pszOutput, const char* pszData) {
    const char* p = pszOutput;
    if (p) {
        while (*p != '\0') {
            if (*p < '0' || *p > '9')
                return;
            ++p;
        }
    }

    auto fire = [&](CEntityOutput& out) {
        CVariant value(pszData);
        out.FireOutputInternal(pActivator, this, &value, 0.0f);
    };
    switch (V_atoi(pszOutput)) {
    case 0: fire(m_CustomOutput0); break;
    case 1: fire(m_CustomOutput1); break;
    case 2: fire(m_CustomOutput2); break;
    case 3: fire(m_CustomOutput3); break;
    case 4: fire(m_CustomOutput4); break;
    case 5: fire(m_CustomOutput5); break;
    case 6: fire(m_CustomOutput6); break;
    case 7: fire(m_CustomOutput7); break;
    case 8: fire(m_CustomOutput8); break;
    case 9: fire(m_CustomOutput9); break;
    default: break;
    }
}
