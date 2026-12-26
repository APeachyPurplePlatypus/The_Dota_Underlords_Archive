// src: RTTI (.?AVCDACItemSchema@@ in server.dll:0x287990, 115 B; sibling of client.dll:0x6a81e0)
// Reconstructed CDACItemSchema scalar deleting destructor for server.dll.
// Note: static_cast<CEconItemSchema*>(this)->DestroySubObject(m_pSubObject) matches MSVC 14.29's indirect [vftable+0x200] call.

#include <stddef.h>
#include <stdint.h>

class CDACSchemaMapMember {
public:
    ~CDACSchemaMapMember(); // src: server.dll:0x1dd410 (CUtlHashMapLarge dtor)
    uint8_t m_Opaque00[0x58]; // RULE-EXCEPTION: filler-member, opaque CUtlHashMapLarge layout (sizeof 0x58)
};
static_assert(sizeof(CDACSchemaMapMember) == 0x58, "CDACSchemaMapMember size");

class CEconItemSchema {
public:
    virtual ~CEconItemSchema(); // src: server.dll:0x2981c0
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63();
    virtual void DestroySubObject(void* pObj); // slot 64 (+0x200)

    uint8_t m_Opaque08[0x188];  // +0x08..+0x190 // RULE-EXCEPTION: filler-member, opaque CEconItemSchema fields before +0x190
    void* m_pSubObject;         // +0x190
    uint8_t m_Opaque198[0x4f8]; // +0x198..+0x690 // RULE-EXCEPTION: filler-member, opaque CEconItemSchema fields before +0x690
};
static_assert(offsetof(CEconItemSchema, m_pSubObject) == 0x190, "CEconItemSchema::m_pSubObject");
static_assert(sizeof(CEconItemSchema) == 0x690, "CEconItemSchema size");

class CDACItemSchema : public CEconItemSchema {
public:
    virtual ~CDACItemSchema() override; // src: server.dll:0x287990 (115 B)
    void CleanupSubData();              // src: server.dll:0x296db0

    CDACSchemaMapMember m_MapMember; // +0x690..+0x6e8
};
static_assert(offsetof(CDACItemSchema, m_MapMember) == 0x690, "CDACItemSchema::m_MapMember");
static_assert(sizeof(CDACItemSchema) == 0x6e8, "CDACItemSchema size");

CDACItemSchema::~CDACItemSchema() {
    if (m_pSubObject) {
        static_cast<CEconItemSchema*>(this)->DestroySubObject(m_pSubObject);
        m_pSubObject = nullptr;
    }
    CleanupSubData();
}
