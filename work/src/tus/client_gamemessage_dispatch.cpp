// src: RTTI CGameMessageDelegateHook<CEntityMessageRemoveAllDecals_t> slot 5, client.dll:0x7e2510.
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/entity_common.h"
#include "usermessages.pb.h"
#include "source2/gamemessage_delegate_hook.h"

class CEntityMessageRemoveAllDecals_t : public CEntityMessagePB<138, CEntityMessageRemoveAllDecals, true> {};

template bool CGameMessageDelegateHook<CEntityMessageRemoveAllDecals_t>::Dispatch(const CEntityMessageRemoveAllDecals_t&);
