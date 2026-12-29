// src: ConCommand registration at server.dll:0x056e40 ("save_animgraph_recording",
//      "Saves all active animgraph recordings to disk");
//      str "SAVE\\animgraph", "MOD", "%s\\%s_%s_%i.vanimreplay", "AnimGraph Recording saved to %s\n";
//      server.dll:0x3f1270 (896 B), client.dll:0x2b1650 (896 B).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stdarg.h>
#include "source2/tier0_memalloc.h"
#include "source2/tier0/bufferstring_growable.h"
#include "source2/tier1/utlstring.h"
#include "source2/interfaces/ifilesystem.h"
#include "source2/interfaces/ilocalize.h"
#include "source2/interfaces/ianimationsystem.h"
#include "source2/client_anim_graph_save_restore_ops.h"
#include "source2/server_entity_iteration.h"
#include "source2/server_animating_controller.h"

extern "C" __declspec(dllimport) uint64_t Plat_GetTime(); // src: imp:tier0.dll!Plat_GetTime
extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

template <int N>
void FormatToBuffer(char* pDest, const char* pFormat, ...); // src: server.dll:0x2d8ef0 (matched in 0x3c3180_FormatToBuffer_sweep.cpp)

struct CCommandContext;
struct CCommand;

// src: guess - ConCommand callback name for "save_animgraph_recording"
void SaveAnimGraphRecording(const CCommandContext& context, const CCommand& args) {
    (void)context;
    (void)args;
    if (!g_pFullFileSystem->IsDirectory("SAVE\\animgraph", "MOD")) {
        g_pFullFileSystem->CreateDirHierarchy("SAVE\\animgraph", "MOD");
    }

    char szFullPath[512];
    const char* pFullPath = g_pFullFileSystem->RelativePathToFullPath("SAVE\\animgraph", "MOD", szFullPath, sizeof(szFullPath), 0, nullptr);

    CBaseEntity* pEnt = nullptr;
    while ((pEnt = NextEnt(pEnt)) != nullptr) {
        CBaseAnimating* pAnim = pEnt->GetBaseAnimating();
        if (!pAnim) {
            continue;
        }

        CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(pAnim->m_pGameSceneNode->GetSkeletonForAnim());
        CBaseAnimatingController* pCtrl = pSkel ? reinterpret_cast<CBaseAnimatingController*>(pSkel->m_pAnimationController) : nullptr;
        CAnimGraphSaveableInstance* pGraphRaw = pCtrl->m_pAnimGraphInstance;
        if (!pGraphRaw) {
            continue;
        }

        CAnimGraphInstanceRef pGraph(pGraphRaw);
        CAnimGraphRecorderRef pRecorder = pGraph->GetRecorder();
        if (pRecorder && pRecorder->IsRecording()) {
            CBufferStringGrowable<24> strDate;
            g_pLocalize->FormatDate(strDate, 15, Plat_GetTime(), false);

            char szFileName[260];
            FormatToBuffer<260>(szFileName, "%s\\%s_%s_%i.vanimreplay",
                pFullPath,
                strDate.Get(),
                CUtlSymbolLarge{pEnt->m_pEntity->m_designerName}.String(),
                pEnt->GetEntityIndex().Get());

            g_pAnimationSystem->SaveAnimGraphRecording(pRecorder, CUtlString(szFileName));
            Msg("AnimGraph Recording saved to %s\n", szFileName);
        }
    }
}
