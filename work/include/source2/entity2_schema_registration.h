#pragma once
// src: RTTI (.?AVCSchemaRegistration_entity2@@ in server.dll & client.dll);
//      str "entity2"; disasm server.dll:0xb3e7c0 & client.dll:0xa6fe20 (274 B, 64 insns, 2-DLL twin).
// Canonical Source 2 entity2 CSchemaRegistration_entity2 header (reuses read-only entity2_variant_schema.h).

#include "source2/entity2_variant_schema.h"

// ISchemaSystem registration-phase vtable slots (+0x100..+0x118), matching host_systems.h ISchemaSystemHost.
class ISchemaSystemEntity2 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void RegisterPhase1A(const char* pszMod, const char* pszDomain, void* pTypes, int nTypes, const void* pDesc) = 0; // slot 32 (+0x100)
    virtual void RegisterPhase1B(const char* pszMod, const char* pszDomain, void* pTypes, int nTypes, const void* pDesc) = 0; // slot 33 (+0x108)
    virtual bool RegisterPhase2(const char* pszMod, const char* pszDomain, void* pTypes, int nTypes, const void* pDesc, void* pArg) = 0; // slot 34 (+0x110)
    virtual void RegisterPhase3(const void* pDesc) = 0; // slot 35 (+0x118)
};

extern void* g_aEntity2SchemaTypes[43];
extern const void* g_Entity2DescA;
extern const void* g_Entity2DescB;
extern const void* g_Entity2DescC;
extern int32_t g_nEntity2SchemaPhase;

class CSchemaRegistration_entity2 {
public:
    virtual bool ProcessRegistrationPhase(ISchemaSystemEntity2* pSchema, int nPhase, void* pArg); // src: server.dll:0xb3e7c0, client.dll:0xa6fe20
};
