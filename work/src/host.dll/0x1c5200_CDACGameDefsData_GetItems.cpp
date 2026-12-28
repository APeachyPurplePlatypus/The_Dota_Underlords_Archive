// src: host.dll:0x1c5200. guess: names; the list behind CDACGameManager::GetItems
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlvector.h"

struct DAC_ItemData_t;

class CDACGameDefsData {
public:
    CUtlVector<DAC_ItemData_t*> GetItems() const;

private:
    uint8_t m_Opaque000[0x650]; // RULE-EXCEPTION: filler-member, the other lists of the resource
    CUtlVector<DAC_ItemData_t*>* m_pvecItems; // +0x650
};
static_assert(sizeof(CDACGameDefsData) == 0x658, "CDACGameDefsData::m_pvecItems");

// host.dll:0x1c5200 (412 B)
CUtlVector<DAC_ItemData_t*> CDACGameDefsData::GetItems() const {
    CUtlVector<DAC_ItemData_t*> vecItems;
    if (!m_pvecItems) {
        return vecItems;
    }
    for (DAC_ItemData_t* pItem : *m_pvecItems) {
        vecItems.AddToTail(pItem);
    }
    return vecItems;
}
