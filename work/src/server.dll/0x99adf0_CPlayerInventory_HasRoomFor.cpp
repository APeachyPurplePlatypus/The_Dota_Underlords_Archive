// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CPlayerInventory (server.dll:0x99adf0)
class CPlayerInventory {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual int GetMaxItemCount() const;  // slot 7 (+0x38)
    bool HasRoomFor(int nCount) const;
private:
    int unk8[4];
    int m_nItemCount;
};
bool CPlayerInventory::HasRoomFor(int nCount) const
{
    return GetMaxItemCount() - m_nItemCount >= nCount;
}
