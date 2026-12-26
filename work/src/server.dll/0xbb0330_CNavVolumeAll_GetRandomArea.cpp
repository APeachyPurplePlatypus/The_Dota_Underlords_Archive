#include <stdint.h>
// src: RTTI CNavVolumeAll (random area pick: bounded retries over the area list, then rebuild and retry)
class CNavArea;
template <class T> struct AreaVec { int m_Size; T* m_pMemory; };
extern "C" __declspec(dllimport) int RandomInt(int nMin, int nMax);

class CNavVolumeAll {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual CNavArea* GetRandomArea();
    uint64_t unk8; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70;
    AreaVec<CNavArea*>* m_pAllAreas;
    bool m_bUseCachedList;
    AreaVec<CNavArea*> m_Cached;
    bool IsAreaUsable(CNavArea* pArea);
    void Rebuild();
};
CNavArea* CNavVolumeAll::GetRandomArea()
{
    if (!m_pAllAreas)
        return 0;
    if (m_bUseCachedList) {
        if (m_Cached.m_Size == 0)
            return 0;
        return m_Cached.m_pMemory[RandomInt(0, m_Cached.m_Size - 1)];
    }
    for (int i = 0; i < 20; i++) {
        AreaVec<CNavArea*>* pList = m_pAllAreas;
        CNavArea* pArea = pList->m_pMemory[RandomInt(0, pList->m_Size - 1)];
        if (pArea && IsAreaUsable(pArea))
            return pArea;
    }
    Rebuild();
    return GetRandomArea();
}
