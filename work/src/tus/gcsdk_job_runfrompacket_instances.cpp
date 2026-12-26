// src: RTTI (all 6 shipped GCSDK::CGCClientProtoJob<T>::BRunFromPacket handlers across
//            client.dll [6] + server.dll [6] = 72 rows: CGCToClientPollConvarJob,
//            CGCSOCacheSubscribedJob, CGCSOCacheSubscribedJobUpToDate,
//            CGCSOCacheUnsubscribedJob, CGCSOUpdateMultipleJob, CGCSOUpdateJob);
//      str "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\msgprotobuf.h" (line 0x161);
//      disasm server.dll:0xb445e0..0xb4478e (430 B, 6 CHAININFO chunks).
// Canonical recipe: area=gcsdk (14.29.30037, --profile valve, /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src; with the generated messages; the pool sizes are the msgpool_*_limit options of each message).

#include "source2/gcsdk_job_runfrompacket.h"
#include "source2/gcsdk_mempool_ctor.h"
#include "gcsdk_gcmessages.pb.h"

namespace GCSDK {

// src: RTTI (client.dll:0xa8c750, server.dll:0xb445e0; CGCToClientPollConvarJob -> CGCClientProtoJob<CMsgGCToClientPollConvarRequest>)
template bool CGCClientProtoJob<CMsgGCToClientPollConvarRequest>::BRunFromPacket(IMsgNetPacket* pPacket);

// src: RTTI (client.dll:0xa8c900, server.dll:0xb44790; CGCSOCacheSubscribedJob -> CGCClientProtoJob<CMsgSOCacheSubscribed>)
template bool CGCClientProtoJob<CMsgSOCacheSubscribed>::BRunFromPacket(IMsgNetPacket* pPacket);

// src: RTTI (client.dll:0xa8cab0, server.dll:0xb44940; CGCSOCacheSubscribedJobUpToDate -> CGCClientProtoJob<CMsgSOCacheSubscribedUpToDate>)
template bool CGCClientProtoJob<CMsgSOCacheSubscribedUpToDate>::BRunFromPacket(IMsgNetPacket* pPacket);

// src: RTTI (client.dll:0xa8cc60, server.dll:0xb44af0; CGCSOCacheUnsubscribedJob -> CGCClientProtoJob<CMsgSOCacheUnsubscribed>)
template bool CGCClientProtoJob<CMsgSOCacheUnsubscribed>::BRunFromPacket(IMsgNetPacket* pPacket);

// src: RTTI (client.dll:0xa8ce10, server.dll:0xb44ca0; CGCSOUpdateMultipleJob -> CGCClientProtoJob<CMsgSOMultipleObjects>)
template bool CGCClientProtoJob<CMsgSOMultipleObjects>::BRunFromPacket(IMsgNetPacket* pPacket);

// src: RTTI (client.dll:0xa8cfc0, server.dll:0xb44e50; CGCSOUpdateJob -> CGCClientProtoJob<CMsgSOSingleObject>)
template bool CGCClientProtoJob<CMsgSOSingleObject>::BRunFromPacket(IMsgNetPacket* pPacket);

} // namespace GCSDK
