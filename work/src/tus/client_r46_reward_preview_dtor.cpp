// src: RTTI (.?AVC_DAC_Reward_Preview@@)
// client.dll r46 (build 552):
//   0x62d8b0 (158 B) - C_DAC_Reward_Preview::??_G

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

struct RewardPreviewListNode;
struct RewardPreviewList {
    uint64_t m_Opaque00;            // +0x00 // RULE-EXCEPTION: filler-member, opaque list header
    RewardPreviewListNode* m_pHead; // +0x08
};

struct RewardPreviewListNode {
    RewardPreviewListNode* m_pNext; // +0x00
    RewardPreviewListNode* m_pPrev; // +0x08
    RewardPreviewList* m_pList;     // +0x10

    ~RewardPreviewListNode() {
        if (m_pList) {
            if (m_pPrev) {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext) {
                    m_pNext->m_pPrev = m_pPrev;
                }
            } else if (m_pList->m_pHead == this) {
                RewardPreviewListNode* pNext = m_pNext;
                m_pList->m_pHead = pNext;
                if (pNext) {
                    pNext->m_pPrev = nullptr;
                }
            }
            m_pPrev = nullptr;
            m_pNext = nullptr;
            m_pList = nullptr;
        }
    }
};
static_assert(sizeof(RewardPreviewListNode) == 0x18, "RewardPreviewListNode size");

struct RewardPreviewResourceHandle {
    void Release(); // src: client.dll:0xaf4d00
    void* m_pBinding;
    ~RewardPreviewResourceHandle() {
        if (m_pBinding) {
            Release();
        }
    }
};

class C_DAC_Reward_PreviewBase {
public:
    virtual ~C_DAC_Reward_PreviewBase(); // src: client.dll:0x081f60
};

class C_DAC_Reward_PreviewBaseFull : public C_DAC_Reward_PreviewBase {
public:
    uint8_t m_Opaque08[0x8b0]; // +0x08..+0x8b8 // RULE-EXCEPTION: filler-member, opaque base body
};
static_assert(sizeof(C_DAC_Reward_PreviewBaseFull) == 0x8b8, "base size");

class C_DAC_Reward_Preview : public C_DAC_Reward_PreviewBaseFull {
public:
    C_DAC_Reward_Preview();
    RewardPreviewResourceHandle m_hResource; // +0x8b8
    RewardPreviewListNode m_ListNode;        // +0x8c0
    uint8_t m_Opaque8d8[0x28];               // +0x8d8..+0x900 // RULE-EXCEPTION: filler-member, opaque tail
};
static_assert(offsetof(C_DAC_Reward_Preview, m_hResource) == 0x8b8, "m_hResource");
static_assert(offsetof(C_DAC_Reward_Preview, m_ListNode) == 0x8c0, "m_ListNode");
static_assert(sizeof(C_DAC_Reward_Preview) == 0x900, "C_DAC_Reward_Preview size");

C_DAC_Reward_Preview::C_DAC_Reward_Preview() {}
