// src: guess - compares two unit wrappers by integer health percentage (server.dll:0x3365b0, 148 B)
#include <stddef.h>
#include <stdint.h>

class CUnitHealthCompareTarget {
public:
    virtual void Slot000(); virtual void Slot008(); virtual void Slot010(); virtual void Slot018();
    virtual void Slot020(); virtual void Slot028(); virtual void Slot030(); virtual void Slot038();
    virtual void Slot040(); virtual void Slot048(); virtual void Slot050(); virtual void Slot058();
    virtual void Slot060(); virtual void Slot068(); virtual void Slot070(); virtual void Slot078();
    virtual void Slot080(); virtual void Slot088(); virtual void Slot090(); virtual void Slot098();
    virtual void Slot0a0(); virtual void Slot0a8(); virtual void Slot0b0(); virtual void Slot0b8();
    virtual void Slot0c0(); virtual void Slot0c8(); virtual void Slot0d0(); virtual void Slot0d8();
    virtual void Slot0e0(); virtual void Slot0e8(); virtual void Slot0f0(); virtual void Slot0f8();
    virtual void Slot100(); virtual void Slot108(); virtual void Slot110(); virtual void Slot118();
    virtual void Slot120(); virtual void Slot128(); virtual void Slot130(); virtual void Slot138();
    virtual void Slot140(); virtual void Slot148(); virtual void Slot150(); virtual void Slot158();
    virtual void Slot160(); virtual void Slot168(); virtual void Slot170(); virtual void Slot178();
    virtual void Slot180(); virtual void Slot188(); virtual void Slot190(); virtual void Slot198();
    virtual void Slot1a0(); virtual void Slot1a8(); virtual void Slot1b0(); virtual void Slot1b8();
    virtual void Slot1c0(); virtual void Slot1c8(); virtual void Slot1d0(); virtual void Slot1d8();
    virtual void Slot1e0(); virtual void Slot1e8(); virtual void Slot1f0(); virtual void Slot1f8();
    virtual void Slot200(); virtual void Slot208(); virtual void Slot210(); virtual void Slot218();
    virtual void Slot220(); virtual void Slot228(); virtual void Slot230(); virtual void Slot238();
    virtual void Slot240(); virtual void Slot248(); virtual void Slot250(); virtual void Slot258();
    virtual void Slot260(); virtual void Slot268(); virtual void Slot270(); virtual void Slot278();
    virtual void Slot280(); virtual void Slot288(); virtual void Slot290(); virtual void Slot298();
    virtual void Slot2a0(); virtual void Slot2a8(); virtual void Slot2b0(); virtual void Slot2b8();
    virtual void Slot2c0(); virtual void Slot2c8(); virtual void Slot2d0(); virtual void Slot2d8();
    virtual void Slot2e0(); virtual void Slot2e8(); virtual void Slot2f0(); virtual void Slot2f8();
    virtual void Slot300(); virtual void Slot308(); virtual void Slot310(); virtual void Slot318();
    virtual void Slot320(); virtual void Slot328(); virtual void Slot330(); virtual void Slot338();
    virtual void Slot340(); virtual void Slot348(); virtual void Slot350(); virtual void Slot358();
    virtual void Slot360(); virtual void Slot368(); virtual void Slot370(); virtual void Slot378();
    virtual void Slot380(); virtual void Slot388(); virtual void Slot390(); virtual void Slot398();
    virtual void Slot3a0(); virtual void Slot3a8(); virtual void Slot3b0(); virtual void Slot3b8();
    virtual void Slot3c0(); virtual void Slot3c8(); virtual void Slot3d0(); virtual void Slot3d8();
    virtual void Slot3e0(); virtual void Slot3e8(); virtual void Slot3f0(); virtual void Slot3f8();
    virtual void Slot400(); virtual void Slot408(); virtual void Slot410(); virtual void Slot418();
    virtual void Slot420(); virtual void Slot428(); virtual void Slot430(); virtual void Slot438();
    virtual void Slot440(); virtual void Slot448(); virtual void Slot450(); virtual void Slot458();
    virtual void Slot460(); virtual void Slot468(); virtual void Slot470(); virtual void Slot478();
    virtual void Slot480(); virtual void Slot488(); virtual void Slot490(); virtual void Slot498();
    virtual void Slot4a0(); virtual void Slot4a8(); virtual void Slot4b0(); virtual void Slot4b8();
    virtual void Slot4c0(); virtual void Slot4c8(); virtual void Slot4d0(); virtual void Slot4d8();
    virtual void Slot4e0(); virtual void Slot4e8(); virtual void Slot4f0(); virtual void Slot4f8();
    virtual void Slot500(); virtual void Slot508(); virtual void Slot510(); virtual void Slot518();
    virtual int32_t GetMaxHealth(); // +0x520

    uint8_t m_nReserved08[0x1f8];
    int32_t m_nHealth; // +0x200
};
static_assert(offsetof(CUnitHealthCompareTarget, m_nHealth) == 0x200, "m_nHealth");

struct CUnitHealthEntry {
    CUnitHealthCompareTarget* m_pUnit;
};

// src: guess - qsort/CUtlSortVector comparator by floor(health * 100 / max(1, maxHealth))
int CompareUnitsByHealthPercent(const CUnitHealthEntry* pA, const CUnitHealthEntry* pB) {
    CUnitHealthCompareTarget* pUnitA = pA->m_pUnit;
    int32_t nMaxA = pUnitA->GetMaxHealth();
    int32_t nPctA = static_cast<int32_t>((static_cast<int64_t>(pUnitA->m_nHealth) * 100) / static_cast<uint32_t>(nMaxA < 1 ? 1 : nMaxA));
    CUnitHealthCompareTarget* pUnitB = pB->m_pUnit;
    int32_t nMaxB = pUnitB->GetMaxHealth();
    int32_t nPctB = static_cast<int32_t>((static_cast<int64_t>(pUnitB->m_nHealth) * 100) / static_cast<uint32_t>(nMaxB < 1 ? 1 : nMaxB));
    if (nPctA < nPctB) return -1;
    if (nPctA > nPctB) return 1;
    return 0;
}