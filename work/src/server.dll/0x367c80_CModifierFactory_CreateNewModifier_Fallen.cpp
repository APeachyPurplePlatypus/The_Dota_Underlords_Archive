#include "source2/tier0_memalloc.h"
#include "source2/modifier_factory_isinstance.h"
#include "include/dac_modifier_synergy_fallen.h"

// src: RTTI CModifierFactory<CDAC_Modifier_Synergy_Fallen>, server.dll 0x367c80
template <>
CDAC_Modifier* CModifierFactory<CDAC_Modifier_Synergy_Fallen>::CreateNewModifier() {
    auto* pModifier = new CDAC_Modifier_Synergy_Fallen;
    pModifier->m_pFactory = this;
    return pModifier;
}

template class CModifierFactory<CDAC_Modifier_Synergy_Fallen>;
