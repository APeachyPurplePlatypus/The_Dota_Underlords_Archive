// src: RTTI (.?AVC_CEnvWindShared@@) in client.dll (build 552)
// client.dll:0x847420 (656 B) C_CEnvWindShared::~C_CEnvWindShared

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utllinkedlist.h"

struct WindEntry8_t {
    uint32_t m_nA;
    uint32_t m_nB;
};
static_assert(sizeof(WindEntry8_t) == 8, "WindEntry8_t size");

struct IWindControllerMgrVtbl {
    void* m_Slots[5];
    void (__fastcall *RemoveController)(void* pThis, void* pController); // +0x28
};

struct CWindControllerMgr {
    IWindControllerMgrVtbl* m_pVtbl;

    void RemoveController(void* pController) {
        m_pVtbl->RemoveController(this, pController);
    }
};

class C_CEnvWindShared;

struct WindSharedGlobalList_t {
    CUtlMemory<UtlLinkedListElem_t<C_CEnvWindShared*, unsigned short>, unsigned short> m_Memory; // +0x00
    unsigned short m_Head;                                                                       // +0x10
    unsigned short m_Tail;                                                                       // +0x12
    unsigned short m_FirstFree;                                                                  // +0x14
    unsigned short m_ElementCount;                                                               // +0x16
    unsigned short m_NumAlloced;                                                                 // +0x18
    unsigned short m_LastAlloc;                                                                  // +0x1a

    static unsigned short InvalidIndex() { return static_cast<unsigned short>(~0); }

    void Remove(unsigned short elem) {
        if (m_Memory.IsIdxValid(elem) && elem <= m_LastAlloc) {
            auto& node = m_Memory[elem];
            if (node.m_Previous != elem) {
                if (node.m_Previous != InvalidIndex()) {
                    m_Memory[node.m_Previous].m_Next = node.m_Next;
                } else {
                    m_Head = node.m_Next;
                }
                if (node.m_Next != InvalidIndex()) {
                    m_Memory[node.m_Next].m_Previous = node.m_Previous;
                } else {
                    m_Tail = node.m_Previous;
                }
                node.m_Next = elem;
                node.m_Previous = elem;
                --m_ElementCount;
            }
        }
        m_Memory[elem].m_Next = m_FirstFree;
        m_FirstFree = elem;
    }

    void FindAndRemove(C_CEnvWindShared* pElem) {
        unsigned short idx = m_Head;
        while (idx != InvalidIndex()) {
            if (m_Memory[idx].m_Element == pElem) {
                Remove(idx);
                break;
            }
            idx = m_Memory[idx].m_Next;
        }
    }
};

extern CWindControllerMgr g_WindControllerMgr;
extern WindSharedGlobalList_t g_WindSharedList;

class C_CEnvWindShared {
public:
    virtual ~C_CEnvWindShared();

    uint8_t m_State08[0x1d0];                                  // +0x008..+0x1d7 // RULE-EXCEPTION: filler-member, opaque wind state
    void* m_pWindController;                                   // +0x1d8
    uint64_t m_nReserved1e0;                                   // +0x1e0
    CUtlLinkedList<WindEntry8_t, unsigned short> m_List1e8;    // +0x1e8..+0x20f
    uint64_t m_nReserved210;                                   // +0x210
    CUtlLinkedList<WindEntry8_t, unsigned short> m_List218;    // +0x218..+0x23f
};
static_assert(offsetof(C_CEnvWindShared, m_pWindController) == 0x1d8, "m_pWindController");
static_assert(offsetof(C_CEnvWindShared, m_List1e8) == 0x1e8, "m_List1e8");
static_assert(offsetof(C_CEnvWindShared, m_List218) == 0x218, "m_List218");

C_CEnvWindShared::~C_CEnvWindShared() {
    if (m_pWindController) {
        g_WindControllerMgr.RemoveController(m_pWindController);
    }
    g_WindSharedList.FindAndRemove(this);
}
