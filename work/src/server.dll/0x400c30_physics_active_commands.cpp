// src: str "physics_highlight_active" (dyninit server.dll:0x057870), "physics_report_active" (dyninit 0x0578c0),
//      "-more", "0"; both console command callbacks queue a leaf command on the server physics command queue
//      (server.dll:0x1278b98). Server-side counterparts of client.dll:0x2c1510 / 0x2c1680.
// server.dll:0x400c30 physics_highlight_active, 0x400da0 physics_report_active.
#include "source2/tier1/utlvector.h"
#include "source2/client_command_args.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

typedef void (*PhysicsCommandFn_t)();
extern CUtlVector<PhysicsCommandFn_t> g_PhysicsCommandQueue; // src: server.dll:0x1278b98

// guess: names of the four queued leaf commands (server.dll:0x400bf0 / 0x400c00 / 0x400c10 / 0x400c20)
void PhysicsHighlightActive();   // src: server.dll:0x400bf0
void PhysicsUnhighlightActive(); // src: server.dll:0x400c00
void PhysicsReportActive();      // src: server.dll:0x400c10
void PhysicsReportActiveMore();  // src: server.dll:0x400c20

// src: str "physics_highlight_active" (server.dll:0x400c30)
void physics_highlight_active_callback(const CCommandContext& context, const CCommand& args) {
    bool bUnhighlight = false;
    for (int i = 1; i < args.ArgC(); ++i) {
        if (!V_stricmp_fast(args[i], "0"))
            bUnhighlight = true;
    }
    g_PhysicsCommandQueue.AddToTail(bUnhighlight ? PhysicsUnhighlightActive : PhysicsHighlightActive);
}

// src: str "physics_report_active" (server.dll:0x400da0)
void physics_report_active_callback(const CCommandContext& context, const CCommand& args) {
    bool bMore = false;
    for (int i = 1; i < args.ArgC(); ++i) {
        if (!V_stricmp_fast(args[i], "-more"))
            bMore = true;
    }
    g_PhysicsCommandQueue.AddToTail(bMore ? PhysicsReportActiveMore : PhysicsReportActive);
}
