// src: RTTI .?AVCCopyRecipientFilter@@ / .?AVIRecipientFilter@@ (server.dll);
//      schema CCopyRecipientFilter (sizeof 0x28, m_Flags +0x08, m_Recipients +0x10);
//      neighbor of CCopyRecipientFilter::AddRecipient (server.dll:0x3f5830).
//      server.dll:0x3f5670 (362 B, 3 chunks): copies flags and valid recipient indices from an IRecipientFilter.
#include <stddef.h>
#include <stdint.h>

#include "source2/entityindex.h"
#include "source2/tier1/utlvector.h"

class IRecipientFilter {
public:
    virtual void* GetSchemaBinding() const;                     // slot 0 guess: name
    virtual ~IRecipientFilter() {}                              // slot 1
    virtual int GetNetworkBufType() const = 0;                  // slot 2 guess: name
    virtual bool IsInitMessage() const = 0;                     // slot 3
    virtual int GetRecipientCount() const = 0;                  // slot 4
    virtual CEntityIndex GetRecipientIndex(int slot) const = 0; // slot 5
};

class CCopyRecipientFilter : public IRecipientFilter {
public:
    void CopyFrom(const IRecipientFilter* pSource); // src: guess - copies flags and recipients from source filter

    int m_Flags;                           // +0x08
    CUtlVector<CEntityIndex> m_Recipients; // +0x10
};
static_assert(offsetof(CCopyRecipientFilter, m_Flags) == 0x08, "CCopyRecipientFilter::m_Flags");
static_assert(offsetof(CCopyRecipientFilter, m_Recipients) == 0x10, "CCopyRecipientFilter::m_Recipients");
static_assert(sizeof(CCopyRecipientFilter) == 0x28, "CCopyRecipientFilter size");

void CCopyRecipientFilter::CopyFrom(const IRecipientFilter* pSource)
{
    int flags = 1;
    if (pSource->GetNetworkBufType() == 1) {
        flags |= 2;
    } else if (pSource->GetNetworkBufType() == 0) {
        flags |= 8;
    }
    if (pSource->IsInitMessage()) {
        flags |= 4;
    }
    m_Flags = flags;

    for (int i = 0; i < pSource->GetRecipientCount(); ++i) {
        CEntityIndex index = pSource->GetRecipientIndex(i);
        if (index.Get() >= 0) {
            m_Recipients.AddToTail(index);
        }
    }
}
