// src: RTTI (.?AVCScriptItem@@ in server.dll:0x874280, 140 B)
//      RTTI base (.?AVCItem@@, server.dll:0x872bf0)
// Canonical Source 2 CScriptItem scalar deleting dtor (size 0x8a8).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct ScriptItemBuffer {
    void* m_pData;     // +0x00
    uint16_t m_nSize;  // +0x08
    uint16_t m_nFlags; // +0x0a

    ~ScriptItemBuffer() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pData);
            m_nFlags &= static_cast<uint16_t>(~1);
        }
        m_pData = nullptr;
        m_nSize = 0;
    }
};

class CDefaultPlayerPickupVPhysics {
public:
    virtual void Placeholder() {}
};

class CItem {
public:
    virtual ~CItem(); // src: server.dll:0x872bf0
    uint8_t m_aBase[0x798]; // +0x08..+0x7a0 // RULE-EXCEPTION: filler-member, opaque CItem prefix
};

class CScriptItem : public CItem, public CDefaultPlayerPickupVPhysics {
public:
    uint8_t m_aMid[0xe8];       // +0x7a8..+0x890 // RULE-EXCEPTION: filler-member, opaque CScriptItem fields
    ScriptItemBuffer m_Buf;     // +0x890
    uint8_t m_aTail[0x08];      // +0x8a0..+0x8a8 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CScriptItem();
    ~CScriptItem() override {}
};
static_assert(offsetof(CScriptItem, m_Buf) == 0x890, "m_Buf");
static_assert(sizeof(CScriptItem) == 0x8a8, "CScriptItem size");

// Emit implicit scalar deleting dtor (server.dll:0x874280, 140 B)
CScriptItem::CScriptItem() {}
