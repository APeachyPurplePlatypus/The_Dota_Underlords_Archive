#pragma once
// src: public Source SDK irecipientfilter.h, recipientfilter.h; RTTI .?AVIRecipientFilter@@, .?AVCRecipientFilter@@ (server.dll).
//      Slots and offsets: server.dll:0x742bb0 (slot 2), 0xc8d00 (slot 3), 0x95190 (slot 4), 0x766d30 (slot 5),
//      0x3c6f70 (deleting destructor: 33 recipients in place, size 0xb8).
// OPEN: server_world.h still has its own stand-in CRecipientFilter (users: server.dll:0x7963c0, 0x766f00). With this class
//      0x7963c0 differs in one instruction of the destructor (`or eax,0x80000000`, shipped `bts eax,31`), which is the
//      open item of CUtlMemoryFixedGrowable::Purge in tier1/utlmemory.h. Do not include both headers in one source.
#include <string.h>
#include "source2/server_entities.h"
#include "source2/entity_handle_parts.h" // EntityHandleEntryIndex
#include "source2/entity_spawner.h"      // GetEntityRefEHandle
#include "source2/server_entity_index_lookup.h" // CEntityIndex ==
#include "source2/tier1/utlvector.h"

// src: public Source SDK CBaseEntity::entindex as this file's functions expand it (server.dll:0x766d9e, 0x7670ac, 0x76725e)
inline int EntityIndexOf(const CEntityInstance* pEntity) {
    return EntityHandleEntryIndex(GetEntityRefEHandle(pEntity));
}

// src: server.dll:0x7a8ecf clears two 32-bit words. The exact number of player slots is unknown.
class CPlayerBitVec {
public:
    CPlayerBitVec() { memset(m_Ints, 0, sizeof(m_Ints)); }

private:
    uint32_t m_Ints[2];
};
static_assert(sizeof(CPlayerBitVec) == 8, "CPlayerBitVec size");

class IRecipientFilter {
public:
    virtual void FilterSlot0(); // slot 0 (returns the address of a static object: server.dll:0x422fe0, 0x3c7300)
    virtual ~IRecipientFilter() {}
    virtual int GetNetworkBufType() const = 0; // guess: name (the dword that replaces the public SDK IsReliable)
    virtual bool IsInitMessage() const = 0;
    virtual int GetRecipientCount() const = 0;
    virtual CEntityIndex GetRecipientIndex(int slot) const = 0;
};

class CRecipientFilter : public IRecipientFilter {
public:
    CRecipientFilter(); // server.dll:0x3c7050
    void FilterSlot0() override;
    ~CRecipientFilter() override {}
    int GetNetworkBufType() const override;
    bool IsInitMessage() const override;
    int GetRecipientCount() const override;
    CEntityIndex GetRecipientIndex(int slot) const override; // server.dll:0x766d30

    void CopyFrom(const CRecipientFilter& src);        // server.dll:0x766bd0
    void AddRecipient(const CBasePlayer* pPlayer);     // server.dll:0x766d90
    void AddAllPlayers(); // src: public Source SDK recipientfilter.cpp, inlined at server.dll:0x7a8d90
    void AddPlayersFromBitMask(const CPlayerBitVec& playerBits); // server.dll:0x767330
    void AddRecipientsByPVS(const Vector& origin);
    void AddPlayersOfTeam(int nTeam);                  // server.dll:0x766f00 guess: name
    void RemoveRecipient(const CBasePlayer* pPlayer);  // inline in server.dll:0x766fe0, 0x767180
    void RemovePlayersOfTeam(int nTeam);               // server.dll:0x766fe0 guess: name
    void RemovePlayersNotOnTeamOf(const CBaseEntity* pEntity); // server.dll:0x767180 guess: name

    bool IsUsingPredictionRules() const { return m_bUsingPredictionRules; }
    bool IgnorePredictionCull() const { return m_bIgnorePredictionCull; }

    int m_nNetworkBufType;                                // +0x08 guess: name
    bool m_bInitMessage;                                  // +0x0c
    CUtlVectorFixedGrowable<CEntityIndex, 33> m_Recipients; // +0x10
    bool m_bUsingPredictionRules;                         // +0xb0
    bool m_bIgnorePredictionCull;                         // +0xb1
};
static_assert(offsetof(CRecipientFilter, m_Recipients) == 0x10, "CRecipientFilter::m_Recipients");
static_assert(offsetof(CRecipientFilter, m_bUsingPredictionRules) == 0xb0, "CRecipientFilter::m_bUsingPredictionRules");
static_assert(sizeof(CRecipientFilter) == 0xb8, "CRecipientFilter size");

// src: public Source SDK recipientfilter.cpp, as server.dll:0x766fe0, 0x767180 and 0x7df6c0 expand it
inline void CRecipientFilter::RemoveRecipient(const CBasePlayer* pPlayer) {
    if (pPlayer) {
        CEntityIndex index = EntityIndexOf(pPlayer);
        m_Recipients.FindAndRemove(index);
    }
}

// src: public Source SDK ipredictionsystem.h IPredictionSystem
class IPredictionSystem {
public:
    virtual ~IPredictionSystem();

    const CBaseEntity* GetSuppressHost() const {
        if (m_nStatusPushed > 0)
            return nullptr;
        return m_pSuppressHost;
    }

    IPredictionSystem* m_pNextSystem;   // +0x08
    int m_bSuppressEvent;               // +0x10
    const CBaseEntity* m_pSuppressHost; // +0x18
    int m_nStatusPushed;                // +0x20
};
