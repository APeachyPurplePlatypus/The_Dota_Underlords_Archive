// src: schema (pair of factory lookups via g_pRegistry +0x80 stored to +0x4c0/+0x4c8), server.dll:0x9061a0 (76 B)
#include <cstdint>

class IEntryRegistry_9061a0
{
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0a() = 0; virtual void Slot0b() = 0;
    virtual void Slot0c() = 0; virtual void Slot0d() = 0; virtual void Slot0e() = 0; virtual void Slot0f() = 0;
    virtual void* ResolveEntry(const char* pszName) = 0; // +0x80
};

extern IEntryRegistry_9061a0* g_pEntryRegistry9061a0;

class CPairEntryHolder_9061a0
{
public:
    uint8_t m_aHead[0x4c0];
    void* m_pFirstEntry;  // +0x4c0
    void* m_pSecondEntry; // +0x4c8

    void BindEntries(const char* pszFirst, const char* pszSecond);
};

void CPairEntryHolder_9061a0::BindEntries(const char* pszFirst, const char* pszSecond)
{
    m_pFirstEntry = g_pEntryRegistry9061a0->ResolveEntry(pszFirst);
    m_pSecondEntry = g_pEntryRegistry9061a0->ResolveEntry(pszSecond);
}
