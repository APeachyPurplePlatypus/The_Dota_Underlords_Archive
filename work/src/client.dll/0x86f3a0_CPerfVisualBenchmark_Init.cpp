// src: RTTI (.?AVCPerfVisualBenchmark@@, base .?AVIGameSystem@@, client.dll:0x86f3a0, 1185 B);
//      str "r_drawdetailprops", "detail props", "r_drawworld", "world geometry", ...
//      uses shared source2/client_perf_visual_benchmark.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/client_perf_visual_benchmark.h"

// client.dll:0x86f3a0 (1185 B)
bool CPerfVisualBenchmark::Init() {
    RunInfo_t runInfo;

    runInfo.m_pVarName = "";
    runInfo.m_pOnVal = "";
    runInfo.m_pOffVal = "";
    runInfo.m_pDescription = "Default";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_drawdetailprops";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "detail props";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_drawworld";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "world geometry";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_drawentities";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "entities";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_3dsky";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "3D skybox";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_drawdecals";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "decals";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "mat_stub";
    runInfo.m_pOnVal = "1";
    runInfo.m_pOffVal = "0";
    runInfo.m_pDescription = "material system and below";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "mat_viewportscale";
    runInfo.m_pOnVal = ".2";
    runInfo.m_pOffVal = "1.0";
    runInfo.m_pDescription = "fillrate";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_drawstaticprops";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "fillrate";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_drawbrushmodels";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "brush models";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_renderoverlayfragment";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "overlays";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_drawdisp";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "displacements";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_drawviewmodel";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "viewmodel";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "cl_drawhud";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "hud";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_drawparticles";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "particles";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_drawsprites";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "sprites";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "mat_bumpmap";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "bump mapping";
    runInfo.m_flTime = 10.0f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "mat_specular";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "specularity";
    runInfo.m_flTime = 10.0f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "mat_drawwater";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "water";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_dynamic";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "dynamic lighting";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_shadows";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "shadows";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    runInfo.m_pVarName = "r_drawropes";
    runInfo.m_pOnVal = "0";
    runInfo.m_pOffVal = "1";
    runInfo.m_pDescription = "ropes";
    runInfo.m_flTime = 1.5f;
    m_Samples.AddToTail(runInfo);

    m_bIsOn = false;
    return true;
}
