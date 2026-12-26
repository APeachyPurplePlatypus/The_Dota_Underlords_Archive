#pragma once
// src: public Source 2 SDK engine/igameeventsystem.h. RTTI IGameEventSystem; IAppSystem has slots 0..10, the rest follows in SDK order.
//      Global: client.dll:0x118f6e0, server.dll:0x12be0b0.

#include "../appframework/iappsystem.h"
#include "../tier1/splitscreenslot.h"
#include "../tier1/utldelegate.h"

struct INetworkMessageInternal;
struct CUtlSlot;
class IRecipientFilter;

class IGameEventSystem : public IAppSystem {
public:
    virtual void RegisterGameEvent(INetworkMessageInternal* pEvent) = 0; // slot 11 (+0x58)
    // slot 12 (+0x60) and 13 (+0x68): client.dll:0x83dd20 / 0x83de70 pass the CUtlSlot base of the listener.
    virtual void RegisterGameEventHandlerAbstract(CUtlSlot* pSlot, const CUtlAbstractDelegate& handlerDelegate,
                                                  INetworkMessageInternal* pEvent, int nPriority) = 0;
    virtual void UnregisterGameEventHandlerAbstract(CUtlSlot* pSlot, const CUtlAbstractDelegate& handlerDelegate,
                                                    INetworkMessageInternal* pEvent) = 0;
    virtual void PostEventAbstract_Local(CSplitScreenSlot nSlot, INetworkMessageInternal* pEvent, const void* pData, size_t nSize) = 0; // slot 14 (+0x70)
    // slot 15 (+0x78): server.dll:0xa5b4b0. The SDK overload with a client list follows in the vtable; it is not used yet.
    virtual void PostEventAbstract(CSplitScreenSlot nSlot, bool bLocalOnly, IRecipientFilter* pFilter, INetworkMessageInternal* pEvent,
                                   const void* pData, size_t nSize) = 0;
};

extern IGameEventSystem* g_pGameEventSystem;
