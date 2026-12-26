// src: RTTI .?AV?$TSocketIterator@VCItemSocket_Effect@@@@ (client.dll:0x938260, 164 B)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <cstdint>

class CItemSocket_Effect {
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
    virtual bool IsEmpty() = 0;   // +0x50
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual int GetKind() = 0;    // +0x98
};

struct ItemSocketEntry {
    uint64_t m_Reserved00;
    uint64_t m_Reserved08;
    uint64_t m_Reserved10;
    uint64_t m_Reserved18;
    uint32_t m_nReserved20;
    uint32_t m_nFlags;            // +0x24
};

struct SocketEffectSlot {
    CItemSocket_Effect** m_ppEffect; // +0x00
    ItemSocketEntry* m_pEntry;       // +0x08
};

template <typename T>
class TSocketIterator {
public:
    static constexpr uint32_t kMaxSlots = 32;

    virtual ~TSocketIterator() = default;

    SocketEffectSlot m_Slots[kMaxSlots]; // +0x08
    int32_t m_nCount;                    // +0x208
    int32_t m_nActiveCount;              // +0x20c
    uint32_t m_nFilterMask;              // +0x210

    // src: guess - appends matching non-empty socket effect entry (client.dll:0x938260, 164 B)
    bool Visit(ItemSocketEntry* pEntry, T** ppEffect);
};

template <typename T>
bool TSocketIterator<T>::Visit(ItemSocketEntry* pEntry, T** ppEffect) {
    T* pEffect = *ppEffect;
    if (!pEffect->IsEmpty() && pEffect->GetKind() == 1 && (pEntry->m_nFlags & m_nFilterMask) != 0) {
        if (static_cast<uint32_t>(m_nCount) < kMaxSlots) {
            m_Slots[m_nCount].m_ppEffect = ppEffect;
            m_Slots[m_nCount].m_pEntry = pEntry;
            ++m_nCount;
            if (!(*ppEffect)->IsEmpty()) {
                ++m_nActiveCount;
            }
        }
    }
    return true;
}

template bool TSocketIterator<CItemSocket_Effect>::Visit(ItemSocketEntry*, CItemSocket_Effect**);
