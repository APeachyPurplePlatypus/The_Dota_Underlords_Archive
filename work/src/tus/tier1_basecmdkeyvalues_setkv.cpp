// src: public/tier1/netmessages.h (CBaseCmdKeyValues<T>::SetKeyValues, 254 B x4);
//      server.dll:0x4105f0 & client.dll:0x2cf8f0 (CClientMsg_CustomGameEvent);
//      server.dll:0x41d1d0 & client.dll:0x2cf7f0 (CClientMsg_CustomGameEventBounce);
//      server.dll:0x3da3d0 & client.dll:0x2967b0 (CSVCMsg_GameSessionConfiguration, the base of GameSessionConfiguration_t in the RTTI).
#include "source2/tier1/basecmd_keyvalues.h"
#include "netmessages.pb.h"

template void CBaseCmdKeyValues<CClientMsg_CustomGameEvent>::SetKeyValues(CBaseCmdKeyValuesData*);
template void CBaseCmdKeyValues<CClientMsg_CustomGameEventBounce>::SetKeyValues(CBaseCmdKeyValuesData*);
template void CBaseCmdKeyValues<CSVCMsg_GameSessionConfiguration>::SetKeyValues(CBaseCmdKeyValuesData*);
