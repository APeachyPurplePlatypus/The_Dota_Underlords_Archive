// client.dll:0x76b6c0 (249 B). The text is in the included header.
#include "../tus/include/record_bone_setup_stats_body.h"

struct CCommandContext;

// src: console command "cl_record_bone_setup_stats", "generate bone setup statistics" (client.dll:0x3de60)
void cl_record_bone_setup_stats(const CCommandContext& context, const CCommand& args) {
    RecordBoneSetupStats(args);
}
