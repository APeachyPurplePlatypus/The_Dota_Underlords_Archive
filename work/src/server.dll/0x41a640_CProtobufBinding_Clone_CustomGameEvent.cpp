// src: RTTI - binding slot 10 at server.dll 0x41a640 and client.dll 0x2f4ee0.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "source2/tier1/basecmd_keyvalues.h"
#include "../../protos/gen/clientmessages.pb.cc"

extern template void CBaseCmdKeyValues<CClientMsg_CustomGameEvent>::SetKeyValues(CBaseCmdKeyValuesData*);

template google::protobuf::Message*
CNetMessagePB<280, CBaseCmdKeyValues<CClientMsg_CustomGameEvent>, 14, 1, 1>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
