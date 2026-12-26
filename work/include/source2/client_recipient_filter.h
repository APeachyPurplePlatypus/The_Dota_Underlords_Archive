#pragma once
// src: RTTI .?AVCRecipientFilter@@ : .?AVIRecipientFilter@@ (client.dll); public Source SDK irecipientfilter.h, c_recipientfilter.h, ipredictionsystem.h; client twin of server_recipient_filter.h
//      (same layout: client.dll:0x743600 slot 5, 0x743660..0x743a71).
#include "source2/client_entities.h"
#ifndef CLIENT_DLL
#define CLIENT_DLL // entity_spawner.h: client sources
#endif
#include "source2/entity_handle_parts.h" // EntityHandleEntryIndex
#include "source2/entity_spawner.h"      // GetEntityRefEHandle
#include "source2/tier1/utlvector.h"

// src: public Source 2 SDK CEntityIndex::operator== (`return other._Data == _Data;`), as in server_entity_index_lookup.h
inline bool operator==(const CEntityIndex& index, const CEntityIndex& other) { return other.m_Data == index.m_Data; }

// src: public Source SDK C_BaseEntity::entindex as this file's functions expand it (client.dll:0x743673, 0x743864, 0x7439c0)
inline int EntityIndexOf(const CEntityInstance* pEntity) {
    return EntityHandleEntryIndex(GetEntityRefEHandle(pEntity));
}

class IRecipientFilter {
public:
    virtual void FilterSlot0(); // slot 0
    virtual ~IRecipientFilter() {}
    virtual int GetNetworkBufType() const = 0; // guess: name (the dword that replaces the public SDK IsReliable)
    virtual bool IsInitMessage() const = 0;
    virtual int GetRecipientCount() const = 0;
    virtual CEntityIndex GetRecipientIndex(int slot) const = 0;
};

class CRecipientFilter : public IRecipientFilter {
public:
    int GetNetworkBufType() const override;
    bool IsInitMessage() const override;
    int GetRecipientCount() const override;
    CEntityIndex GetRecipientIndex(int slot) const override; // client.dll:0x743600

    void AddRecipient(C_BasePlayer* pPlayer);                 // client.dll:0x743660
    void RemoveRecipient(const C_BasePlayer* pPlayer);        // inline in client.dll:0x743810, 0x743930
    void RemoveRecipientOrSpectator(const C_BasePlayer* pPlayer); // client.dll:0x743810 guess: name
    void UsePredictionRules();                                // client.dll:0x743930

    int m_nNetworkBufType;                                // +0x08 guess: name
    bool m_bInitMessage;                                  // +0x0c
    CUtlVectorFixedGrowable<CEntityIndex, 33> m_Recipients; // +0x10
    bool m_bUsingPredictionRules;                         // +0xb0
    bool m_bIgnorePredictionCull;                         // +0xb1
};
static_assert(offsetof(CRecipientFilter, m_Recipients) == 0x10, "CRecipientFilter::m_Recipients");
static_assert(offsetof(CRecipientFilter, m_bUsingPredictionRules) == 0xb0, "CRecipientFilter::m_bUsingPredictionRules");
static_assert(sizeof(CRecipientFilter) == 0xb8, "CRecipientFilter size");

// src: public Source SDK ipredictionsystem.h IPredictionSystem
class IPredictionSystem {
public:
    virtual ~IPredictionSystem();

    bool CanPredict() const {
        if (m_nStatusPushed > 0)
            return false;
        return !m_bSuppressEvent;
    }

    IPredictionSystem* m_pNextSystem;     // +0x08
    bool m_bSuppressEvent;                // +0x10
    const C_BaseEntity* m_pSuppressHost;  // +0x18
    int m_nStatusPushed;                  // +0x20
};

// src: public Source SDK c_recipientfilter.cpp, as client.dll:0x743864 and 0x7439c0 expand it
inline void CRecipientFilter::RemoveRecipient(const C_BasePlayer* pPlayer) {
    if (!pPlayer)
        return;
    CEntityIndex index = EntityIndexOf(pPlayer);
    m_Recipients.FindAndRemove(index);
}
