#pragma once
// src: RTTI (.?AVCNetworkSerializerBindingBuildFilter@@ in server.dll & client.dll);
//      str "Component %s illegally specified INT_MIN as its priority!\n";
//      imp:tier0.dll!AssertMsg_ConditionFailed;
//      disasm server.dll:0xb3e160 & client.dll:0xa6f8d0 (155 B, 45 insns, 2-DLL twin).
// Canonical Source 2 entity2 CNetworkSerializerBindingBuildFilter header.

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) bool AssertMsg_ConditionFailed(const void* pAssertInfo, const char* fmt, ...);

struct CNetSerAssertInfo {
    uint64_t m_nMeta0;
    uint64_t m_nMeta1;
};
extern const CNetSerAssertInfo g_NetSerAssertInfo;

struct CNetSerCompPriority {
    uint8_t m_OpaqueHead[0x18]; // +0x00..+0x18 // RULE-EXCEPTION: filler-member, opaque component info prefix before m_nPriority (+0x18)
    int32_t m_nPriority;        // +0x18
};
static_assert(offsetof(CNetSerCompPriority, m_nPriority) == 0x18, "CNetSerCompPriority::m_nPriority offset");

struct CNetSerEntitySys {
    CNetSerCompPriority* FindComponentByName(const char* pszName); // src: server.dll:0xb26370
};
extern CNetSerEntitySys* g_pNetSerEntitySys;

struct CNetSerSchemaDesc;
struct CNetSerBaseLink {
    uint64_t m_nHeader;
    CNetSerSchemaDesc* m_pBase; // +0x08
};

struct CNetSerSchemaDesc {
    uint64_t m_nHeader;          // +0x00
    const char* m_pszName;       // +0x08
    uint8_t m_OpaqueMid[0x13];   // +0x10..+0x23 // RULE-EXCEPTION: filler-member, opaque schema descriptor fields before m_bHasBase (+0x23)
    bool m_bHasBase;             // +0x23
    uint8_t m_OpaqueMid2[0x14];  // +0x24..+0x38 // RULE-EXCEPTION: filler-member, opaque schema descriptor fields before m_pBaseLink (+0x38)
    CNetSerBaseLink* m_pBaseLink; // +0x38
};
static_assert(offsetof(CNetSerSchemaDesc, m_bHasBase) == 0x23, "CNetSerSchemaDesc::m_bHasBase offset");
static_assert(offsetof(CNetSerSchemaDesc, m_pBaseLink) == 0x38, "CNetSerSchemaDesc::m_pBaseLink offset");

class CEntityClass;
struct FieldDesc_t;

// src: RTTI (base of the class below; its vtable server.dll:0xc6ec38 is restored by the destructor 0xb3de40)
class INetworkSerializerBindingBuildFilter {
public:
    virtual ~INetworkSerializerBindingBuildFilter() {}                                 // slot 0
    virtual int32_t GetComponentPriority(CNetSerSchemaDesc* pDesc) = 0;                // slot 1 (+0x08)
    virtual const char* GetModuleName() = 0;                                           // slot 2 (+0x10) guess: name
    virtual void* ResolveBinding(void* pUnused, FieldDesc_t* pDefault) const = 0;      // slot 3 (+0x18)
};

class CNetworkSerializerBindingBuildFilter : public INetworkSerializerBindingBuildFilter {
public:
    explicit CNetworkSerializerBindingBuildFilter(CEntityClass* pClass) : m_pClass(pClass) {} // expanded in server.dll:0xb3dea0
    int32_t GetComponentPriority(CNetSerSchemaDesc* pDesc) override;                   // server.dll:0xb3e160, client.dll:0xa6f8d0
    const char* GetModuleName() override;                                              // server.dll:0xb3e150, returns "Entity2"
    void* ResolveBinding(void* pUnused, FieldDesc_t* pDefault) const override;         // server.dll:0xb3e200, client.dll:0xa6f970

    CEntityClass* m_pClass; // +0x08
};
static_assert(sizeof(CNetworkSerializerBindingBuildFilter) == 0x10, "CNetworkSerializerBindingBuildFilter size");
