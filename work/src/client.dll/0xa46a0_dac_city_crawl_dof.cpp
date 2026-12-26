// src: str "dac_city_crawl_dof" (console command registered by client.dll:0x5450)
#include "source2/client_command_args.h"
#include "source2/tier1/convar.h"

extern "C" __declspec(dllimport) double V_atof(const char* pStr); // tier0
__declspec(dllimport) void ConMsg(const char* pMsg, ...);         // tier0

extern ConVar dac_city_crawl_dof_mode; // src: client.dll:0x11450c0
extern ConVar dac_dof_near_blurry;     // src: client.dll:0x1156540
extern ConVar dac_dof_near_crisp;      // src: client.dll:0x11565d0
extern ConVar dac_dof_far_crisp;       // src: client.dll:0x1156660
extern ConVar dac_dof_far_blurry;      // src: client.dll:0x11566f0
extern ConVar dac_dof_tilt_to_ground;  // src: client.dll:0x1156780

// client.dll:0xa46a0; guess: name (from the command)
void CC_dac_city_crawl_dof(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() != 6) {
        ConMsg("Sets these convars all at once: dac_dof_near_blurry, dac_dof_near_crisp, dac_dof_far_crisp, dac_dof_far_blurry, "
               "dac_dof_tilt_to_ground. Note, the first four must be in ascending order to avoid asserts \n");
        return;
    }
    dac_city_crawl_dof_mode.SetValue(1);
    dac_dof_near_blurry.SetValue(static_cast<float>(V_atof(args[1])));
    dac_dof_near_crisp.SetValue(static_cast<float>(V_atof(args[2])));
    dac_dof_far_crisp.SetValue(static_cast<float>(V_atof(args[3])));
    dac_dof_far_blurry.SetValue(static_cast<float>(V_atof(args[4])));
    dac_dof_tilt_to_ground.SetValue(static_cast<float>(V_atof(args[5])));
    ConMsg("dac_dof_near_blurry %.3f, dac_dof_near_crisp %.3f, dac_dof_far_crisp %.3f, dac_dof_far_blurry %.3f, "
           "dac_dof_tilt_to_ground %.3f. \n",
           dac_dof_near_blurry.GetFloat(), dac_dof_near_crisp.GetFloat(), dac_dof_far_crisp.GetFloat(),
           dac_dof_far_blurry.GetFloat(), dac_dof_tilt_to_ground.GetFloat());
}
