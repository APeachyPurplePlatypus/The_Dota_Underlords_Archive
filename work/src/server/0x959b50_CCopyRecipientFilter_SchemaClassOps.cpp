// src: RTTI (.?AVCCopyRecipientFilter@@, vtable server.dll:0xf7c3f8); schema CCopyRecipientFilter (sizeof 0x28:
//      m_Flags +0x08, m_Recipients +0x10); server.dll:0x959b50..0x959cc4 (372 B, 5 CHAININFO chunks)
//      + client.dll:0x89b510 twin (372 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlvector.h"

class CBaseEntity;

extern template int CUtlVector<CHandle<CBaseEntity>>::InsertMultipleBefore(int, int);

class CCopyRecipientFilter {
public:
    CCopyRecipientFilter() : m_Flags(0) {}
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0
    virtual ~CCopyRecipientFilter() {}                    // slot 1

    int m_Flags;                                   // +0x08
    CUtlVector<CHandle<CBaseEntity>> m_Recipients; // +0x10
};
static_assert(offsetof(CCopyRecipientFilter, m_Flags) == 0x08, "CCopyRecipientFilter::m_Flags");
static_assert(offsetof(CCopyRecipientFilter, m_Recipients) == 0x10, "CCopyRecipientFilter::m_Recipients");
static_assert(sizeof(CCopyRecipientFilter) == 0x28, "CCopyRecipientFilter size");

// server.dll:0x959b50 (372 B)
template void* SchemaVirtualValueClassDeleteOps<CCopyRecipientFilter>(int, void*, const void*);
