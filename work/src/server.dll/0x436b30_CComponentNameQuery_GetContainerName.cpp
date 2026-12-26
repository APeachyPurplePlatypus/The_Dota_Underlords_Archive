// src: schema (component chain +0x38->+0x08->vtable+0x48->+0x218 string), str "" (0xc8cc32), server.dll:0x436b30 (82 B)
#include <cstdint>

struct CContainerName_436b30
{
    uint8_t m_aPrefix[0x218];
    const char* m_pszName; // +0x218
};

class CComponentNode_436b30
{
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual CContainerName_436b30* GetContainer() = 0; // +0x48
};

struct CComponentRef_436b30
{
    void* m_pMeta;
    CComponentNode_436b30* m_pNode; // +0x08
};

class CComponentNameQuery_436b30
{
public:
    uint8_t m_aHead[0x38];
    CComponentRef_436b30* m_pComponent; // +0x38

    const char* GetContainerName();
};

const char* CComponentNameQuery_436b30::GetContainerName()
{
    if (m_pComponent->m_pNode->GetContainer() != nullptr)
    {
        const char* pszName = m_pComponent->m_pNode->GetContainer()->m_pszName;
        return pszName != nullptr ? pszName : "";
    }
    return "";
}
