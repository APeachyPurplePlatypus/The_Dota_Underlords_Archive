// src: RTTI (all 8 unbound CNetMessagePB<ID, T, G, R, U> scalar deleting dtors from E3b+E3c across
//            client.dll [4] + server.dll [4], 62 B each; 100% real work/protos/gen/*.pb.h layouts, 0 filler);
//      disasm client.dll:0x778870/0x81dc30/0x8b7480/0x70cdc0, server.dll:0x84ab90/0x851350/0x74e560/0x906b40.
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src;
//      keeps protobuf_binding.h untouched -> 0 consumer churn).

#include "gametoolevents.pb.h"
#include "gameevents.pb.h"
#include "usermessages.pb.h"
#include "netmessages.pb.h"

template <int ID, class T, int G, int R, int U>
class CNetMessagePB : public T {
public:
    virtual ~CNetMessagePB() override {}
};

static_assert(sizeof(CNetMessagePB<-1, ToolEvent_GetEntityInputsResult, 11, 1, 0>) == 0x30, "ToolEvent_GetEntityInputsResult size");
static_assert(sizeof(CNetMessagePB<205, CMsgSource1LegacyGameEventList, 10, 1, 1>) == 0x30, "CMsgSource1LegacyGameEventList size");
static_assert(sizeof(CNetMessagePB<142, CUserMessageCloseCaptionPlaceholder, 13, 1, 1>) == 0x30, "CUserMessageCloseCaptionPlaceholder size");
static_assert(sizeof(CNetMessagePB<62, CSVCMsg_HLTVStatus, 0, 1, 1>) == 0x30, "CSVCMsg_HLTVStatus size");
static_assert(sizeof(CNetMessagePB<207, CMsgSource1LegacyGameEvent, 5, 1, 1>) == 0x40, "CMsgSource1LegacyGameEvent size");
static_assert(sizeof(CNetMessagePB<127, CUserMessageVGUIMenu, 13, 1, 1>) == 0x40, "CUserMessageVGUIMenu size");

// Explicit scalar deleting dtor instantiations via virtual destructor
template class CNetMessagePB<-1, ToolEvent_GetEntityInputsResult, 11, 1, 0>;          // client:0x778870 (0x30 B)
template class CNetMessagePB<205, CMsgSource1LegacyGameEventList, 10, 1, 1>;          // client:0x81dc30, server:0x84ab90 (0x30 B)
template class CNetMessagePB<142, CUserMessageCloseCaptionPlaceholder, 13, 1, 1>;     // client:0x8b7480 (0x30 B)
template class CNetMessagePB<62, CSVCMsg_HLTVStatus, 0, 1, 1>;                        // server:0x851350 (0x30 B)
template class CNetMessagePB<207, CMsgSource1LegacyGameEvent, 5, 1, 1>;               // client:0x70cdc0, server:0x74e560 (0x40 B)
template class CNetMessagePB<127, CUserMessageVGUIMenu, 13, 1, 1>;                    // server:0x906b40 (0x40 B)
