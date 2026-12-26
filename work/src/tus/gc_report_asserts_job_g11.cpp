// src: RTTI (.?AVCGCClientJobSendGameAsserts@@, .?AVCMsgAnyToGCReportAsserts@@ in server.dll & client.dll);
//      disasm server.dll:0x1a2940 & client.dll:0x6990c0 (67 B x 2 = 134 B legacy src=None scalar deleting dtors);
//      reuses frozen work/include/source2/gcsdk_job.h (CGCClientJob, sizeof 0x140) and generated
//      work/protos/gen/dac_gcmessages_common.pb.h (CMsgAnyToGCReportAsserts, sizeof 0x38) read-only.
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/gcsdk_job.h"
#include "dac_gcmessages_common.pb.h"

class CGCClientJobSendGameAsserts : public CGCClientJob {
public:
    CGCClientJobSendGameAsserts(CGCClient* pGCClient) : CGCClientJob(pGCClient) {}
    CMsgAnyToGCReportAsserts m_msg; // +0x140..+0x178
};
static_assert(offsetof(CGCClientJobSendGameAsserts, m_msg) == 0x140, "CGCClientJobSendGameAsserts::m_msg");
static_assert(sizeof(CGCClientJobSendGameAsserts) == 0x178, "CGCClientJobSendGameAsserts size");

CGCClientJob* CreateGCClientJobSendGameAsserts(CGCClient* pGCClient, void* pMem) {
    return new (pMem) CGCClientJobSendGameAsserts(pGCClient);
}
