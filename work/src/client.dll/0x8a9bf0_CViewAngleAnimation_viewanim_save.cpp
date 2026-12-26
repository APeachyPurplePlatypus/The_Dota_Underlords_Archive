// src: str "viewanim_save" / "Save current animation to file" (ConCommand registered at client.dll:0x057b80),
//      schema CViewAngleAnimation / CViewAngleKeyFrame.
// client.dll 0x8a9bf0 (494 B): viewanim_save console command callback with CViewAngleAnimation::SaveAsAnimFile
// inlined (the leaked "keyframe" KeyValues is in the shipped code too).
// Canonical recipe: area=game (14.29.30037, --profile valve, /d2OptimizeMagicStatics- /fp:fast).

#include "include/w206_view_angle_animation.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int maxLen, const char* pFormat, ...);
extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

void CViewAngleAnimation::SaveAsAnimFile(const char* pKeyFrameFileName) {
    // save all of our keyframes into the file
    KeyValues* pData = new KeyValues(pKeyFrameFileName);

    pData->SetInt("flags", m_iFlags);

    KeyValues* pKey = new KeyValues("keyframe");
    char szAngles[64];
    int i;
    int c = m_KeyFrames.Count();
    for (i = 0; i < c; i++) {
        pKey = pData->CreateNewKey();

        V_snprintf(szAngles, sizeof(szAngles), "%f %f %f", m_KeyFrames[i]->m_vecAngles.x, m_KeyFrames[i]->m_vecAngles.y,
                   m_KeyFrames[i]->m_vecAngles.z);
        pKey->SetString("angles", szAngles);
        pKey->SetFloat("time", m_KeyFrames[i]->m_flTime);
        pKey->SetInt("flags", m_KeyFrames[i]->m_iFlags);
    }

    pData->SaveToFile(filesystem, pKeyFrameFileName, nullptr);
    pData->deleteThis();
}

// src: str "viewanim_save"
void FUN_008a9bf0(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 2)
        return;

    if (g_pTestAnimation) {
        g_pTestAnimation->SaveAsAnimFile(args.Arg(1));
    } else {
        Msg("No view anim created\n");
    }
}
