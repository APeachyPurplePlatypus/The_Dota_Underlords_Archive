// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CEconItem (IEconItemInterface predicate, server.dll:0x996d80; client.dll twin 0x8e30e0)
#include <stdint.h>
#include <stddef.h>
struct CEconItemDefinition {
    char unk0[0x28];
    uint32_t m_nCapabilities;
    char unk2c[0x120 - 0x2c];
    uint8_t m_nFlags;
};
static_assert(__builtin_offsetof(CEconItemDefinition, m_nCapabilities) == 0x28, "layout");
static_assert(__builtin_offsetof(CEconItemDefinition, m_nFlags) == 0x120, "layout");
class CEconItem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual const CEconItemDefinition* GetItemDefinition() const;   // slot 11 (+0x58)
    virtual void v12(); virtual void v13();
    virtual int GetQuality() const;                                  // slot 14 (+0x70)
    bool CanBeUsed() const;
};
bool CEconItem::CanBeUsed() const
{
    const CEconItemDefinition* pDef = GetItemDefinition();
    if (!pDef || (pDef->m_nFlags & 0x20))
        return false;
    if (GetQuality() == 7 || GetQuality() == 5 || GetQuality() == 6)
        return false;
    if (!(GetItemDefinition()->m_nCapabilities & 0x100000))
        return false;
    return true;
}
