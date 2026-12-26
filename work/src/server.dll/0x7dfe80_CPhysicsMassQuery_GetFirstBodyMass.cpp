// src: schema (component chain +0x38->+0x08->vtable+0x48->+0x250->vtable+0x60/+0x70->vtable+0xd8), server.dll:0x7dfe80 (98 B)
#include <cstdint>

class CPhysicsObject_7dfe80
{
public:
    void** m_pVTable;

    float GetMass()
    {
        typedef float (*Fn)(CPhysicsObject_7dfe80*);
        return reinterpret_cast<Fn>(m_pVTable[0xd8 / 8])(this);
    }
};

class CPhysicsBodyList_7dfe80
{
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0a() = 0; virtual void Slot0b() = 0;
    virtual int32_t GetBodyCount() = 0;                         // +0x60
    virtual void Slot0d() = 0;
    virtual CPhysicsObject_7dfe80* GetBody(int32_t nIndex) = 0; // +0x70
};

struct CPhysicsBodyContainer_7dfe80
{
    uint8_t m_aPrefix[0x250];
    CPhysicsBodyList_7dfe80* m_pBodyList; // +0x250
};

class CBodyNode_7dfe80
{
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual CPhysicsBodyContainer_7dfe80* GetContainer() = 0; // +0x48
};

struct CBodyComponent_7dfe80
{
    void* m_pMeta;
    CBodyNode_7dfe80* m_pNode; // +0x08
};

class CPhysicsMassQuery_7dfe80
{
public:
    uint8_t m_aHead[0x38];
    CBodyComponent_7dfe80* m_pComponent; // +0x38

    float GetFirstBodyMass();
};

float CPhysicsMassQuery_7dfe80::GetFirstBodyMass()
{
    if (m_pComponent != nullptr)
    {
        CPhysicsBodyContainer_7dfe80* pContainer = m_pComponent->m_pNode->GetContainer();
        if (pContainer != nullptr)
        {
            CPhysicsBodyList_7dfe80* pList = pContainer->m_pBodyList;
            if (pList != nullptr && pList->GetBodyCount() > 0)
            {
                CPhysicsObject_7dfe80* pBody = pList->GetBody(0);
                if (pBody != nullptr)
                {
                    return pBody->GetMass();
                }
            }
        }
    }
    return 0.0f;
}
