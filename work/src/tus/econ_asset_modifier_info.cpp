// CAssetModifier::AppendInfo (guess: name), server.dll:0x9ad1f0, client.dll:0x9058f0 (289 B).
// src: the caller walks a CUtlVector<CAssetModifier*> and passes each entry with one list (server.dll:0x9ad5eb); the function reads
//      GetTypeName (vtable slot 3), m_sAsset, m_sModifier and m_pKV of CAssetModifier.
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include "source2/server_asset_modifier.h"

void CAssetModifier::AppendInfo(CUtlVector<AssetModifierInfo_t>& vecInfos) {
    AssetModifierInfo_t& info = vecInfos.Element(vecInfos.AddToTail());
    info.m_pszType = GetTypeName();
    info.m_pszAsset = m_sAsset.Get();
    info.m_pszModifier = m_sModifier.Get();
    info.m_pKV = m_pKV;
}
