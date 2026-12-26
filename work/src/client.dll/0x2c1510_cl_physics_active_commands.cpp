// src: str "cl_physics_highlight_active" (dyninit client.dll:0x027fd0), "cl_physics_report_active" (dyninit 0x028020),
//      "-more", "0"; both console command callbacks queue a leaf command on the client physics command queue
//      (client.dll:0x114c898).
// client.dll:0x2c1510 cl_physics_highlight_active, 0x2c1680 cl_physics_report_active.
#include "source2/tier1/utlvector.h"
#include "source2/client_command_args.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

typedef void (*PhysicsCommandFn_t)();
extern CUtlVector<PhysicsCommandFn_t> g_PhysicsCommandQueue; // src: client.dll:0x114c898 (drained by 0x2b90aa)

// guess: names of the four queued leaf commands (client.dll:0x2c14d0 / 0x2c14e0 / 0x2c14f0 / 0x2c1500)
void PhysicsHighlightActive();   // src: client.dll:0x2c14d0
void PhysicsUnhighlightActive(); // src: client.dll:0x2c14e0
void PhysicsReportActive();      // src: client.dll:0x2c14f0
void PhysicsReportActiveMore();  // src: client.dll:0x2c1500

// src: str "cl_physics_highlight_active" (client.dll:0x2c1510)
void cl_physics_highlight_active_callback(const CCommandContext& context, const CCommand& args) {
    bool bUnhighlight = false;
    for (int i = 1; i < args.ArgC(); ++i) {
        if (!V_stricmp_fast(args[i], "0"))
            bUnhighlight = true;
    }
    g_PhysicsCommandQueue.AddToTail(bUnhighlight ? PhysicsUnhighlightActive : PhysicsHighlightActive);
}

// src: str "cl_physics_report_active" (client.dll:0x2c1680)
void cl_physics_report_active_callback(const CCommandContext& context, const CCommand& args) {
    bool bMore = false;
    for (int i = 1; i < args.ArgC(); ++i) {
        if (!V_stricmp_fast(args[i], "-more"))
            bMore = true;
    }
    g_PhysicsCommandQueue.AddToTail(bMore ? PhysicsReportActiveMore : PhysicsReportActive);
}
