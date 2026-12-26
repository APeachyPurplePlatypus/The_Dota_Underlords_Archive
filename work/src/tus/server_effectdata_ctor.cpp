// src: schema CEffectData (server.dll class binding 0x115dd30, sizeof 0x70, 20 fields);
//      public Source SDK game/shared/effect_dispatch_data.h (CEffectData::CEffectData);
//      server.dll:0x3a3400 (649 B).
//      Multi-unit LTCG with mathlib_vec_compare_precise.cpp (server.dll:0x0b4970 Vector/QAngle::operator!=)
//      gives MSVC whole-program read-only IPA across the precise-FP compare leaf, allowing the vtable
//      slot 0 devirtualization (`call [0xe1bbd0]`) after m_vOrigin/m_vStart/m_vNormal/m_vAngles Init().
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define GAME_DLL
#include "source2/effect_dispatch_data.h"

bool operator!=(const QAngle& a, const QAngle& b); // src: server.dll:0x0b4970

// server.dll:0x3a3400 (649 B)
CEffectData::CEffectData()
    : m_vOrigin(0.0f, 0.0f, 0.0f),
      m_vStart(0.0f, 0.0f, 0.0f),
      m_vNormal(0.0f, 0.0f, 0.0f),
      m_vAngles(0.0f, 0.0f, 0.0f),
      m_flScale(1.0f),
      m_flMagnitude(0.0f),
      m_flRadius(0.0f),
      m_nEffectIndex(0),
      m_nDamageType(0),
      m_nMaterial(0),
      m_nHitBox(0),
      m_nColor(0),
      m_fFlags(0),
      m_nAttachmentIndex(0),
      m_iEffectName(0),
      m_nExplosionType(0) {
    m_nSurfaceProp.GetForModify() = 0;
}
