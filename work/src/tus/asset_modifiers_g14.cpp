// src: RTTI (.?AVCHeroModelChangeModifier@@, .?AVCIconModifier@@);
//      disasm client.dll:0x8d97c0 (37 B, str "skin"), client.dll:0x8d9fe0 (37 B, str "force_display")
//      (Track B legacy src=None rebinds).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/asset_modifiers_g14.h"

void CHeroModelChangeModifier::ParseKeyValues() { // src: client.dll:0x8d97c0 (37 B)
    m_nSkin = m_pKeyValues->GetInt("skin", 0);
}

void CIconModifier::ParseKeyValues() { // src: client.dll:0x8d9fe0 (37 B)
    m_bForceDisplay = m_pKeyValues->GetInt("force_display", 0);
}
