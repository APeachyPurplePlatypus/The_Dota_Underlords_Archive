// src: RTTI (.?AVC_FuncAreaPortalWindow@@) (client.dll:0x7f6c20)
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

extern int32_t g_nSchemaSlotIndex; // src: client.dll:0x10a9940
extern float g_flAreaPortalFade;   // src: client.dll:0x1142320

struct CPortalRenderable {
    uint8_t m_Header[0x210]; // +0x000..+0x210 // RULE-EXCEPTION: filler-member, opaque renderable header
    void* m_pHandle;         // +0x210
};

class CPortalSubObject {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual CPortalRenderable* GetRenderable() = 0; // slot 9 (+0x48)
};

struct CPortalEntityWrapper {
    uint64_t m_Reserved00;       // +0x00
    CPortalSubObject* m_pSubObj; // +0x08
};

struct CPortalEntityTable {
    uint8_t m_Header[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque table header
    uint16_t* m_pIndexMap;  // +0x58
};

struct CPortalEntityBinding {
    CPortalEntityWrapper** m_ppEntries; // +0x00
    CPortalEntityTable* m_pTable;       // +0x08

    CPortalEntityWrapper* Resolve() const {
        if (!m_ppEntries) {
            return nullptr;
        }
        int nSlot = g_nSchemaSlotIndex;
        uint16_t* pMap = m_pTable->m_pIndexMap;
        uint16_t idx = pMap[nSlot];
        return (idx != 0xFFFFu)
            ? *reinterpret_cast<CPortalEntityWrapper**>(reinterpret_cast<char*>(m_ppEntries) + idx)
            : nullptr;
    }
};

class C_FuncAreaPortalWindow {
public:
    uint8_t m_Header[0x10];        // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque entity header
    CPortalEntityBinding* m_pBind; // +0x10

    float GetPortalFadeScale(); // src: client.dll:0x7f6ca0
    int UpdatePortalFade();
};
static_assert(offsetof(C_FuncAreaPortalWindow, m_pBind) == 0x10, "m_pBind offset");

int C_FuncAreaPortalWindow::UpdatePortalFade() {
    CPortalEntityWrapper* pEnt = m_pBind->Resolve();
    CPortalRenderable* pRend = pEnt->m_pSubObj->GetRenderable();
    if (!pRend || !pRend->m_pHandle) {
        return 0;
    }
    float flFade = GetPortalFadeScale();
    if (flFade == 0.0f) {
        return 0;
    }
    g_flAreaPortalFade = flFade;
    return 1;
}