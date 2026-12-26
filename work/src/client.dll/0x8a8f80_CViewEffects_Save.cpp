// src: RTTI .?AVCViewEffects@@ (client.dll vtable 0xe9c868, slot 13); Source SDK 2013 view_effects.cpp CViewEffects::Save
//   Save (0x8a8f80, 228 B): writes the fade list, then the shake list, one save block per entry.
#define CLIENT_DLL
#include "../../include/source2/client_vieweffects.h"
#include "../../include/source2/csave_block_ops.h"

extern datamap_t g_ScreenFadeDataMap;  // src: client.dll:0x109f3e0 guess: name
extern datamap_t g_ScreenShakeDataMap; // src: client.dll:0x109f690 guess: name

// client.dll:0x8a8f80 (228 B)
void CViewEffects::Save(ISaveFull* pSave) {
    int32_t nCount = m_FadeList.Count();
    pSave->WriteIntData(&nCount, 1);
    for (int32_t i = 0; i < nCount; ++i) {
        pSave->StartUnnamedBlock();
        pSave->WriteAll(m_FadeList[i], &g_ScreenFadeDataMap);
        pSave->EndBlock();
    }

    nCount = m_ShakeList.Count();
    pSave->WriteIntData(&nCount, 1);
    for (int32_t i = 0; i < nCount; ++i) {
        pSave->StartUnnamedBlock();
        pSave->WriteAll(m_ShakeList[i], &g_ScreenShakeDataMap);
        pSave->EndBlock();
    }
}
