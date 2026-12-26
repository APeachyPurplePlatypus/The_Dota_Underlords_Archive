// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CEntityDataInstantiator<vphysicsupdateai_t> (server.dll:0x76a740; client.dll twin 0x71cf00): hashtable lookup of per-entity data
#include <stdint.h>
#include <stddef.h>
#pragma pack(push, 4)
struct HashNode_t {
    int32_t m_nNext;
    uint32_t m_uiKey;
    uint32_t m_uiPad;
    void* m_pData;
};
#pragma pack(pop)
class CEntityDataTable {
public:
    int FindHandle(uint32_t nKey) const;
    void* Get(uint32_t nKey) const {
        int h = FindHandle(nKey);
        if ((unsigned)h < (unsigned)m_nAllocated && m_pNodes[h].m_nNext >= 0)
            return m_pNodes[h].m_pData;
        return nullptr;
    }
    HashNode_t* m_pNodes;
    int32_t m_nAllocated;
};
template <class T>
class CEntityDataInstantiator {
public:
    virtual ~CEntityDataInstantiator();
    void* GetDataFor(uint32_t nKey) { return m_Table.Get(nKey); }
    CEntityDataTable m_Table;
};
struct vphysicsupdateai_t;
template class CEntityDataInstantiator<vphysicsupdateai_t>;
