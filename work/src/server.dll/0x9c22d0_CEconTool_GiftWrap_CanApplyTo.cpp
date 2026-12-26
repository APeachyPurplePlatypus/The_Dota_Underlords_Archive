// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CEconTool_GiftWrap (server.dll:0x9c22d0)
class IEconItemInterface {
public:
    virtual void v00(); virtual void v01();
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08();
    virtual bool IsTradable() const;           // +0x48
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual int GetItemQuality() const;        // +0x70
    virtual void v15();
    virtual unsigned int GetFlags() const;     // +0x80
};
class CEconTool_GiftWrap {
public:
    virtual void v00();
    bool CanApplyTo(const void* pUnused, const IEconItemInterface* pTargetItem) const;
};
bool CEconTool_GiftWrap::CanApplyTo(const void*, const IEconItemInterface* pTargetItem) const
{
    if (pTargetItem->GetItemQuality() == 7)
        return false;
    if (pTargetItem->GetItemQuality() == 5)
        return false;
    if (pTargetItem->GetFlags() & 8)
        return false;
    if (!pTargetItem->IsTradable())
        return false;
    return true;
}
