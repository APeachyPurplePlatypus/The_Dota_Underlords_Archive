// src: RTTI (.?AVCDACInput@@) in client.dll (build 552)
// client.dll:0x64ec20 (380 B) CDACInput::~CDACInput
// Note: kept separate from panorama_event.h / tier0_memalloc.h so `delete m_pSub1A8`
//       emits the standard sized operator delete call (client.dll:0xacbeb0) rather
//       than an inlined g_pMemAlloc->Free.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

struct DACInputSub1A8_t {
    uint8_t m_State[0xf0]; // RULE-EXCEPTION: filler-member, opaque input subobject
    ~DACInputSub1A8_t();   // src: client.dll:0x64eda0
};
static_assert(sizeof(DACInputSub1A8_t) == 0xf0, "DACInputSub1A8_t size");

struct DACInputSub428_t {
    uint64_t m_nReserved00;           // +0x00
    CUtlMemory<uint8_t, int> m_Elems; // +0x08..+0x17
    uint8_t m_State18[0x18];          // +0x18..+0x2f // RULE-EXCEPTION: filler-member, opaque subobject tail

    void RemoveAll(); // src: client.dll:0x126d30
    ~DACInputSub428_t() {
        RemoveAll();
    }
};
static_assert(sizeof(DACInputSub428_t) == 0x30, "DACInputSub428_t size");

struct DACInputList_t;
struct DACInputNode_t {
    DACInputNode_t* m_pNext; // +0x00
    DACInputNode_t* m_pPrev; // +0x08
    DACInputList_t* m_pList; // +0x10

    ~DACInputNode_t();
};

struct DACInputList_t {
    uint64_t m_nReserved00;  // +0x00
    DACInputNode_t* m_pHead; // +0x08
};

DACInputNode_t::~DACInputNode_t() {
    if (m_pList) {
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
            if (m_pNext) {
                m_pNext->m_pPrev = m_pPrev;
            }
        } else if (m_pList->m_pHead == this) {
            DACInputNode_t* pNext = m_pNext;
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

struct DACInputSub548_t {
    uint64_t m_nReserved00;
    ~DACInputSub548_t(); // src: client.dll:0x633de0
};

class __declspec(novtable) IInputHandler {
public:
    virtual ~IInputHandler() {}
};

class CClientInput {
public:
    virtual ~CClientInput();
    uint8_t m_BaseState[0x188]; // +0x08..+0x18f // RULE-EXCEPTION: filler-member, opaque CClientInput fields
};

class CDACInput
    : public CClientInput
    , public IInputHandler
{
public:
    uint8_t m_State198[0x10];        // +0x198..+0x1a7 // RULE-EXCEPTION: filler-member, opaque input fields
    DACInputSub1A8_t* m_pSub1A8;     // +0x1a8
    uint8_t m_State1B0[0x278];       // +0x1b0..+0x427 // RULE-EXCEPTION: filler-member, opaque input fields
    DACInputSub428_t m_Sub428;       // +0x428..+0x457
    DACInputNode_t m_Node458;        // +0x458..+0x46f
    uint8_t m_State470[0xc0];        // +0x470..+0x52f // RULE-EXCEPTION: filler-member, opaque input fields
    CUtlVector<void*> m_vecItems530; // +0x530..+0x547
    DACInputSub548_t m_Sub548;       // +0x548..+0x54f

    virtual ~CDACInput();

    uint8_t m_aUnnamedTail[0x560 - 0x550]; // +0x550; src: size passed to operator delete at client.dll:0x64ebe0
};
static_assert(offsetof(CDACInput, m_pSub1A8) == 0x1a8, "m_pSub1A8");
static_assert(offsetof(CDACInput, m_Sub428) == 0x428, "m_Sub428");
static_assert(offsetof(CDACInput, m_Node458) == 0x458, "m_Node458");
static_assert(offsetof(CDACInput, m_vecItems530) == 0x530, "m_vecItems530");
static_assert(offsetof(CDACInput, m_Sub548) == 0x548, "m_Sub548");

CDACInput::~CDACInput() {
    if (m_pSub1A8) {
        delete m_pSub1A8;
    }
    m_pSub1A8 = nullptr;
}
