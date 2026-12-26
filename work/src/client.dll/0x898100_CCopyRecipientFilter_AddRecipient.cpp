// src: RTTI .?AVCCopyRecipientFilter@@ (client.dll vtable 0xe9d738, slot 6); public Source SDK game/shared/soundenvelope.cpp
//      CCopyRecipientFilter::AddRecipient
#include "../../include/source2/entity_common.h"
#include "../../include/source2/entityindex.h"
#include "../../include/source2/tier1/utlvector.h"

// src: public SDK entity2/entityidentity.h CEntityIndex::operator== (operand order as there; entityindex.h lacks it)
inline bool operator==(const CEntityIndex& index, const CEntityIndex& other) { return other.m_Data == index.m_Data; }

class IRecipientFilter {
public:
    virtual void* GetSchemaBinding() const; // slot 0 guess: name
    virtual ~IRecipientFilter() {}          // slot 1
    virtual int GetNetworkBufType() const = 0; // slot 2 guess: name
    virtual bool IsInitMessage() const = 0;    // slot 3
    virtual int GetRecipientCount() const = 0; // slot 4
    virtual CEntityIndex GetRecipientIndex(int slot) const = 0; // slot 5, client.dll:0x8980d0
};

class CCopyRecipientFilter : public IRecipientFilter {
public:
    virtual bool AddRecipient(const CEntityInstance* player); // slot 6 (the SDK parameter is a CBasePlayer*)

private:
    int m_Flags;                  // +0x08
    CUtlVector<CEntityIndex> m_Recipients; // +0x10 src: element copied by 0x8980d0 into the hidden result
};

// client.dll:0x898100 (299 B)
bool CCopyRecipientFilter::AddRecipient(const CEntityInstance* player)
{
    CEntityIndex index = player->GetEntityIndex();
    if (index.Get() < 0)
        return false;

    // Already in list
    if (m_Recipients.Find(index) != m_Recipients.InvalidIndex())
        return false;

    m_Recipients.AddToTail(index);
    return true;
}
