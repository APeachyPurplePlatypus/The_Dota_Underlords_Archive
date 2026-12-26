// src: RTTI (.?AVC_EntityFlame@@)
// client.dll r46 (build 552):
//   0x7f3930 (140 B) - C_EntityFlame::??_G

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

struct EntityFlameListNode;
struct EntityFlameList {
    uint64_t m_Opaque00;          // +0x00 // RULE-EXCEPTION: filler-member, opaque list header
    EntityFlameListNode* m_pHead; // +0x08
};

struct EntityFlameListNode {
    EntityFlameListNode* m_pNext; // +0x00
    EntityFlameListNode* m_pPrev; // +0x08
    EntityFlameList* m_pList;     // +0x10

    ~EntityFlameListNode() {
        if (m_pList) {
            if (m_pPrev) {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext) {
                    m_pNext->m_pPrev = m_pPrev;
                }
            } else if (m_pList->m_pHead == this) {
                EntityFlameListNode* pNext = m_pNext;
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
static_assert(sizeof(EntityFlameListNode) == 0x18, "EntityFlameListNode size");

class C_BaseEntity {
public:
    virtual ~C_BaseEntity(); // src: client.dll:0x7c4ba0
};

class C_BaseEntityFlameBase : public C_BaseEntity {
public:
    uint8_t m_Opaque08[0x4d8]; // +0x08..+0x4e0 // RULE-EXCEPTION: filler-member, opaque base body
};
static_assert(sizeof(C_BaseEntityFlameBase) == 0x4e0, "C_BaseEntityFlameBase size");

class C_EntityFlame : public C_BaseEntityFlameBase {
public:
    C_EntityFlame();
    EntityFlameListNode m_ListNode; // +0x4e0
    uint64_t m_Opaque4f8[2];        // +0x4f8..+0x508 // RULE-EXCEPTION: filler-member, opaque tail
};
static_assert(offsetof(C_EntityFlame, m_ListNode) == 0x4e0, "C_EntityFlame::m_ListNode");
static_assert(sizeof(C_EntityFlame) == 0x508, "C_EntityFlame size");

C_EntityFlame::C_EntityFlame() {}
