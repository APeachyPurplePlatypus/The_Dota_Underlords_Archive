// src: RTTI .?AVCEntityInstance@@, .?AVIHandleEntity@@ (server.dll:0xb17910, 118 B, 2-DLL twin)
#include <stdint.h>

class IHandleEntity {
public:
    virtual ~IHandleEntity() {}
};

class CEntityIdentity;

class CEntityScriptInstance {
public:
    virtual void Slot00() = 0;
};

class CEntityKeyValuesManager {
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
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void ReleaseScriptInstance(CEntityScriptInstance* pScript); // +0x88
};

extern CEntityKeyValuesManager* g_pScriptVM; // src: server.dll:0x125e668

class CEntitySystem {
public:
    void UnregisterEntity(class CEntityInstance* pEnt, void* pIdentity); // src: server.dll:0xb3c630
};

extern CEntitySystem g_EntitySystem; // src: server.dll:0x1253aa0

class CEntityIdentity {
public:
    void* m_pReserved[5];
    void* m_pClassBinding; // +0x28
};

class CEntityInstance : public IHandleEntity {
public:
    virtual ~CEntityInstance();

    void* m_pReserved8;             // +0x08
    CEntityIdentity* m_pEntity;     // +0x10
    CEntityScriptInstance* m_pScript; // +0x18
};

CEntityInstance::~CEntityInstance() {
    if (m_pEntity && m_pEntity->m_pClassBinding) {
        g_EntitySystem.UnregisterEntity(this, m_pEntity->m_pClassBinding);
        m_pEntity->m_pClassBinding = nullptr;
    }
    if (m_pScript && g_pScriptVM) {
        g_pScriptVM->ReleaseScriptInstance(m_pScript);
    }
    m_pScript = nullptr;
}
