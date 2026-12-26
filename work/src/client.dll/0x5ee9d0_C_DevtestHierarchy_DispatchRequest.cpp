// src: RTTI C_DevtestHierarchy - forwards call to refcounted sub-object via scene node (client.dll:0x5ee9d0, 163 B)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <cstdint>
#include <intrin.h>

class CRefCountBase {
public:
    virtual ~CRefCountBase() = 0; // +0x00
    int32_t m_nRefCount;          // +0x08

    void AddRef() {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_nRefCount));
    }

    void Release() {
        if (_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_nRefCount), -1) == 1) {
            if (this) {
                delete this;
            }
        }
    }
};

struct DevtestRequestData {
    void* m_pReserved00;   // +0x00
    void* m_pPayload;      // +0x08
};

struct DevtestRequest {
    void* m_pReserved00;         // +0x00
    DevtestRequestData* m_pData; // +0x08
    int32_t m_nParam;            // +0x10
};

class IDevtestTarget {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual void Slot2B() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot2D() = 0;
    virtual void Slot2E() = 0;
    virtual void Slot2F() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual bool Dispatch(void* pPayload, int32_t nParam, void* pContext) = 0; // +0x1a0
};

class CDevtestRefObject : public IDevtestTarget, public CRefCountBase {
};

template <typename T>
class CDevtestSmartPtr {
public:
    T* m_pObject;

    CDevtestSmartPtr() : m_pObject(nullptr) {}

    CDevtestSmartPtr(T* pObj) : m_pObject(pObj) {
        if (m_pObject) {
            m_pObject->AddRef();
        }
    }

    CDevtestSmartPtr& operator=(T* pObj) {
        if (pObj) {
            pObj->AddRef();
        }
        if (m_pObject) {
            static_cast<CRefCountBase*>(m_pObject)->Release();
        }
        m_pObject = pObj;
        return *this;
    }

    ~CDevtestSmartPtr() {
        if (m_pObject) {
            static_cast<CRefCountBase*>(m_pObject)->Release();
        }
    }

    T* operator->() const { return m_pObject; }
    explicit operator bool() const { return m_pObject != nullptr; }
};

class CDevtestModelHolder {
public:
    uint8_t m_BaseFields[0x360];
    CDevtestRefObject* m_pTarget; // +0x360
};

class CDevtestNode {
public:
    uint8_t m_BaseFields[0x3c0];
    CDevtestModelHolder* m_pHolder; // +0x3c0
};

class IDevtestBodyComponent {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual CDevtestNode* GetSceneNode() = 0; // +0x48
};

class C_DevtestHierarchy {
public:
    uint8_t m_BaseFields[0x288];
    IDevtestBodyComponent* m_pBodyComponent; // +0x288

    // src: guess - dispatches request to refcounted target resolved via body component (client.dll:0x5ee9d0, 163 B)
    bool DispatchRequest(const DevtestRequest* pRequest, void* pContext);
};

// client.dll:0x5ee9d0 (163 B)
bool C_DevtestHierarchy::DispatchRequest(const DevtestRequest* pRequest, void* pContext) {
    CDevtestNode* pNode = m_pBodyComponent->GetSceneNode();
    CDevtestModelHolder* pHolder = pNode ? pNode->m_pHolder : nullptr;
    CDevtestSmartPtr<CDevtestRefObject> pTarget(nullptr);
    CDevtestRefObject* pRaw = pHolder->m_pTarget;
    if (pRaw) {
        pTarget = pRaw;
    }
    if (pTarget && pTarget->Dispatch(pRequest->m_pData->m_pPayload, pRequest->m_nParam, pContext)) {
        return true;
    }
    return false;
}
