// src: RTTI (.?AV?$GCClientJobLambda@...@GCSDK@@, .?AVCHudElement@@, .?AVCGameEventListener@@,
//            .?AVIGameEventListener2@@, .?AVCClientInput@@, .?AVIGameSystem@@)
//      in client.dll (build 552)
// Wave 1: clean client.dll destructors & scalar deleting destructors.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlrbtree.h"

void operator delete(void* pMem, size_t nSize) noexcept;

// --- client.dll:0x0eba30 (192 B) ---
// src: RTTI (.?AV?$GCClientJobLambda@V<lambda_40a227edefa35a378010015abc712bc4>@@@GCSDK@@)
namespace GCSDK {

class CGCClientJob {
public:
    virtual ~CGCClientJob(); // src: client.dll:0xa89f80 (non-inline base dtor)
    uint8_t m_BaseState[0x138]; // RULE-EXCEPTION: filler-member, opaque CGCClientJob state before +0x140
};
static_assert(sizeof(CGCClientJob) == 0x140, "CGCClientJob size");

struct GCClientJobLambdaFnR19 {};

template <class F>
class GCClientJobLambda : public CGCClientJob { // src: RTTI template GCClientJobLambda<lambda>
public:
    virtual ~GCClientJobLambda(); // scalar deleting dtor @ client.dll:0x0eba30
    CUtlVector<void*> m_vecItems; // +0x140..+0x157
};
static_assert(offsetof(GCClientJobLambda<GCClientJobLambdaFnR19>, m_vecItems) == 0x140, "m_vecItems offset");
static_assert(sizeof(GCClientJobLambda<GCClientJobLambdaFnR19>) == 0x158, "GCClientJobLambda size");

template <class F>
GCClientJobLambda<F>::~GCClientJobLambda() {}

template class GCClientJobLambda<GCClientJobLambdaFnR19>;

} // namespace GCSDK

// --- client.dll:0x8b1110 (218 B) ---
// src: RTTI (.?AVIGameEventListener2@@, .?AVCGameEventListener@@, .?AVCHudElement@@)
class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class IGameEventManager2R19 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void RemoveListener(IGameEventListener2* pListener) = 0; // slot 5 (+0x28)
};

extern IGameEventManager2R19* g_pGameEventManager2; // src: client.dll:0x118d6a0

class CGameEventListener : public IGameEventListener2 {
public:
    bool m_bRegisteredForEvents; // +0x08
    int32_t m_nDebugID;          // +0x0c

    ~CGameEventListener() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager2) {
                g_pGameEventManager2->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
};

struct CHudElementHelper {
    uint8_t m_Data[0x20]; // RULE-EXCEPTION: filler-member, opaque 0x20 B helper destroyed at client.dll:0x70d160
    ~CHudElementHelper(); // src: client.dll:0x70d160
};
static_assert(sizeof(CHudElementHelper) == 0x20, "CHudElementHelper size");

template <class T>
class CHudOwnedPtr { // src: guess - owning pointer wrapper destroying pointee in reverse member order
public:
    T* m_pObj;
    ~CHudOwnedPtr() {
        T* p = m_pObj;
        m_pObj = nullptr;
        delete p;
    }
};

class CHudElement : public CGameEventListener {
public:
    uint8_t m_State[0x10];                  // +0x10..+0x1f // RULE-EXCEPTION: filler-member, opaque CHudElement state
    CHudOwnedPtr<CHudElementHelper> m_pHelper; // +0x20
    uint64_t m_nReserved28;                 // +0x28
    CUtlVector<void*> m_vecChildren;        // +0x30..+0x47

    ~CHudElement(); // src: client.dll:0x8b1110
};
static_assert(offsetof(CHudElement, m_pHelper) == 0x20, "CHudElement::m_pHelper");
static_assert(offsetof(CHudElement, m_vecChildren) == 0x30, "CHudElement::m_vecChildren");

CHudElement::~CHudElement() {}

// --- client.dll:0x826b70 (224 B) ---
// src: RTTI (.?AVCClientInput@@)
struct ClientInputTreeNode {
    int32_t m_nLeft;
    int32_t m_nRight;
    int32_t m_nParent;
    int32_t m_nTag;
    uint8_t m_Payload[0x10]; // RULE-EXCEPTION: filler-member, opaque 0x20-byte RBTree node payload
};
static_assert(sizeof(ClientInputTreeNode) == 0x20, "ClientInputTreeNode size");

struct ClientInputRBTree {
    void* m_pLessFunc;                                    // +0x00
    CUtlMemory<ClientInputTreeNode, int32_t> m_Elements;  // +0x08..+0x17
    int32_t m_nRoot;                                      // +0x18
    int32_t m_nNumElements;                               // +0x1c
    int32_t m_nFirstFree;                                 // +0x20
    int32_t m_nLastAlloc;                                 // +0x24

    void DestroyTree(); // src: client.dll:0x6b0b70
    void RemoveAll();   // src: client.dll:0x126d30

    ~ClientInputRBTree() {
        DestroyTree();
        RemoveAll();
    }
};
static_assert(offsetof(ClientInputRBTree, m_Elements) == 0x08, "m_Elements offset");

class CClientInput {
public:
    uint8_t m_State[0xc8];           // +0x08..+0xcf // RULE-EXCEPTION: filler-member, opaque CClientInput state
    CUtlVector<void*> m_vecEntries;  // +0xd0..+0xe7
    uint8_t m_StateE8[0x60];         // +0xe8..+0x147 // RULE-EXCEPTION: filler-member, opaque CClientInput state
    ClientInputRBTree m_Tree;        // +0x148..+0x16f

    virtual ~CClientInput(); // src: client.dll:0x826b70
};
static_assert(offsetof(CClientInput, m_vecEntries) == 0xd0, "CClientInput::m_vecEntries");
static_assert(offsetof(CClientInput, m_Tree) == 0x148, "CClientInput::m_Tree");

CClientInput::~CClientInput() {}

void ForceEmitWave1R19(
    GCSDK::GCClientJobLambda<GCSDK::GCClientJobLambdaFnR19>* pJob,
    CHudElement* pHud,
    CClientInput* pInput) {
    delete pJob;
    pHud->~CHudElement();
    pInput->~CClientInput();
}
