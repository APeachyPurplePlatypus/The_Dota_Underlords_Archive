// src: RTTI (.?AVCGameSceneNode@@ in client.dll:0x255540, 101 B)
//      imp:tier0.dll!g_pMemAlloc
// Canonical Source 2 CGameSceneNode scalar deleting dtor (size 0x160). Twin of server.dll:0x0afa30.

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void FreeTagged(uint8_t nTag, void* pMem) = 0; // +0x50
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

class CGameSceneNode {
public:
    virtual ~CGameSceneNode() {
        if (m_pRaw) {
            uintptr_t addr = reinterpret_cast<uintptr_t>(m_pRaw) & ~uintptr_t(7);
            void* pOrig = *reinterpret_cast<void**>(addr - sizeof(void*));
            g_pMemAlloc->FreeTagged(0x37, pOrig);
            m_pRaw = nullptr;
        }
    }
    uint8_t m_aHead[0x58]; // +0x08..+0x60 // RULE-EXCEPTION: filler-member, opaque scene node header
    void* m_pRaw;          // +0x60
    uint8_t m_aTail[0xf8]; // +0x68..+0x160 // RULE-EXCEPTION: filler-member, opaque scene node tail

    CGameSceneNode();
};
static_assert(offsetof(CGameSceneNode, m_pRaw) == 0x60, "m_pRaw");
static_assert(sizeof(CGameSceneNode) == 0x160, "CGameSceneNode size");

// Emit implicit scalar deleting dtor (client.dll:0x255540, 101 B)
CGameSceneNode::CGameSceneNode() {}
