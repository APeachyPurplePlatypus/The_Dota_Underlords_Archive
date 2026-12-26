// src: RTTI (.?AVCDamageComponent@@), schema CDamageComponent (sizeof 0x30, base CEntityComponent, rva 0x115dde0);
//      server.dll:0x3dc340 (616 B, 3 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlsortvector.h"
#include "source2/schemasystem/schema_class_binding.h"

struct DamageComponentEntry_t {
    uint64_t m_nKey;   // +0x00
    uint64_t m_nValue; // +0x08
};
static_assert(sizeof(DamageComponentEntry_t) == 0x10, "DamageComponentEntry_t size");

struct DamageComponentLess_t {
    bool Less(const DamageComponentEntry_t& a, const DamageComponentEntry_t& b, void*) const {
        return a.m_nKey < b.m_nKey;
    }
};

template <> int CUtlVector<DamageComponentEntry_t>::InsertMultipleBefore(int elem, int num); // src: server.dll:0x3df0f0

class CEntityComponent {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0 (+0x00)
};

class CDamageComponent : public CEntityComponent {
public:
    CDamageComponent() { m_vecEntries.RemoveAll(); }
    ~CDamageComponent() {}

    CUtlSortVector<DamageComponentEntry_t, DamageComponentLess_t> m_vecEntries; // +0x08
};
static_assert(offsetof(CDamageComponent, m_vecEntries) == 0x08, "m_vecEntries");
static_assert(sizeof(CDamageComponent) == 0x30, "CDamageComponent size");

template void* SchemaVirtualValueClassDeleteOps<CDamageComponent>(int, void*, const void*);
