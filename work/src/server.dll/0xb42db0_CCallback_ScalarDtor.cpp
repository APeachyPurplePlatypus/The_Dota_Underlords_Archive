// Deleting destructors of Steam callbacks: CCallback<CGCClient, ...> (0x20 bytes) and its base for 4 and 8 byte payloads.
// src: RTTI .?AV?$CCallback@VCGCClient@GCSDK@@USteamServersDisconnected_t@@$0A@@@ (server.dll:0xc6f988); public Steamworks SDK.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/gcsdk_job.h"
#include "source2/steam_callback.h"

template class CCallback<CGCClient, SteamServersDisconnected_t>;
template class CCallback<CGCClient, SteamServerConnectFailure_t>;
