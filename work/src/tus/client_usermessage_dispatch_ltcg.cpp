// src: RTTI CGameMessageDelegateHook<T> slot 5 (client.dll: 0x835790 461 B, 0x8abe00 453 B, 0x8ac060 453 B,
//      0x8b04b0 445 B, 0x8b7e10 453 B, 0x8b8070 453 B, 0x8b82e0 495 B; 7 functions = 3,213 B).
// Built with /GL LTCG linked against prebuilt /GL usermessages.pb.obj so MSVC inlines the protobuf copy
// constructors into Dispatch, matching shipped client.dll.
// Canonical recipe: area=game (14.29.30148, --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast).
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/entity_common.h"
#include "usermessages.pb.h"
#include "source2/gamemessage_delegate_hook.h"

class CUserMessageRumble_t : public CUserMessagePB<116, CUserMessageRumble, true> {};
class CUserMessageShake_t : public CUserMessagePB<120, CUserMessageShake, true> {};
class CUserMessageFade_t : public CUserMessagePB<106, CUserMessageFade, true> {};
class CUserMessageRequestState_t : public CUserMessagePB<114, CUserMessageRequestState, true> {};
class CUserMessageCloseCaption_t : public CUserMessagePB<102, CUserMessageCloseCaption, true> {};
class CUserMessageCloseCaptionDirect_t : public CUserMessagePB<103, CUserMessageCloseCaptionDirect, true> {};
class CUserMessageCloseCaptionPlaceholder_t : public CUserMessagePB<142, CUserMessageCloseCaptionPlaceholder, true> {};

template bool CGameMessageDelegateHook<CUserMessageRumble_t>::Dispatch(const CUserMessageRumble_t&);                                 // client.dll:0x835790
template bool CGameMessageDelegateHook<CUserMessageShake_t>::Dispatch(const CUserMessageShake_t&);                                   // client.dll:0x8abe00
template bool CGameMessageDelegateHook<CUserMessageFade_t>::Dispatch(const CUserMessageFade_t&);                                     // client.dll:0x8ac060
template bool CGameMessageDelegateHook<CUserMessageRequestState_t>::Dispatch(const CUserMessageRequestState_t&);                     // client.dll:0x8b04b0
template bool CGameMessageDelegateHook<CUserMessageCloseCaption_t>::Dispatch(const CUserMessageCloseCaption_t&);                     // client.dll:0x8b7e10
template bool CGameMessageDelegateHook<CUserMessageCloseCaptionDirect_t>::Dispatch(const CUserMessageCloseCaptionDirect_t&);         // client.dll:0x8b8070
template bool CGameMessageDelegateHook<CUserMessageCloseCaptionPlaceholder_t>::Dispatch(const CUserMessageCloseCaptionPlaceholder_t&); // client.dll:0x8b82e0
