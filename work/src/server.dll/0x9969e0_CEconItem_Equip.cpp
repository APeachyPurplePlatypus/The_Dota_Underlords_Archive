// src: public Source SDK 2013 econ_item.cpp CEconItem::Equip; RTTI .?AVCEconItem@@.
#include "source2/econ_item_custom_data.h"

// server.dll:0x9969e0 (502 B)
void CEconItem::Equip(uint16_t unClass, uint16_t unSlot) {
    if (m_dirtyBits.m_bHasEquipSingleton) {
        if (m_equipInstanceSingleton.m_unEquippedClass == unClass) {
            m_dirtyBits.m_bHasEquipSingleton = false;
        }
    } else if (m_pCustomData) {
        for (int i = 0; i < m_pCustomData->m_vecEquipped.Count(); i++) {
            if (m_pCustomData->m_vecEquipped[i].m_unEquippedClass == unClass) {
                m_pCustomData->m_vecEquipped.FastRemove(i);
                break;
            }
        }
    }

    if (m_pCustomData) {
        m_pCustomData->m_vecEquipped.AddToTail(EquippedInstance_t(unClass, unSlot));
    } else if (!m_dirtyBits.m_bHasEquipSingleton) {
        m_equipInstanceSingleton = EquippedInstance_t(unClass, unSlot);
        m_dirtyBits.m_bHasEquipSingleton = true;
    } else {
        EnsureCustomDataExists();
        m_pCustomData->m_vecEquipped.AddToTail(EquippedInstance_t(unClass, unSlot));
    }
}
