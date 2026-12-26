// src: RTTI (.?AVCDACItemSchema@@ in server.dll)
// Targets:
//   server.dll:0x287990 (115 B) CDACItemSchema::`scalar deleting destructor'
//   server.dll:0x1fdc90 (63 B)  guess - CUtlString owner scalar deleting destructor

#include <stddef.h>
#include <stdint.h>

struct SubObj1dd410_t {
    uint64_t m_nWord0;
    uint64_t m_nWord1;
    uint64_t m_nWord2;
    uint64_t m_nWord3;
    uint64_t m_nWord4;
    uint64_t m_nWord5;
    uint64_t m_nWord6;
    uint64_t m_nWord7;
    uint64_t m_nWord8;
    uint64_t m_nWord9;
    ~SubObj1dd410_t();
};

class CDACItemSchemaBase {
public:
    virtual ~CDACItemSchemaBase();
    uint64_t m_aBase[0x188 / 8];     // +0x08..+0x190
    void* m_pData190;                // +0x190..+0x198
    uint64_t m_aRest[0x4f8 / 8];     // +0x198..+0x690
};

class CDACItemSchema : public CDACItemSchemaBase {
public:
    CDACItemSchema();
    virtual ~CDACItemSchema() override;
    virtual void FreeSchemaData(void* pData);
    void Cleanup();
    SubObj1dd410_t m_sub690;         // +0x690..+0x6e0
    uint64_t m_nSchemaState;         // +0x6e0..+0x6e8
};

CDACItemSchema::CDACItemSchema() {}
CDACItemSchema::~CDACItemSchema() {
    if (m_pData190) {
        FreeSchemaData(m_pData190);
        m_pData190 = nullptr;
    }
    Cleanup();
}

// ---------------------------------------------------------------------------
// 0x1fdc90 (63 B)
// ---------------------------------------------------------------------------
struct CUtlStringLite {
    char* m_pString;
    void Purge();
    ~CUtlStringLite() {
        if (m_pString) {
            Purge();
        }
    }
};

class CStringOwnerBase {
public:
    virtual ~CStringOwnerBase() = default;
    uint64_t m_nField08;
    uint64_t m_nField10;
    uint64_t m_nField18;
    uint64_t m_nField20;
    uint64_t m_nField28;
    uint64_t m_nField30;
    uint64_t m_nField38;
    uint64_t m_nField40;
    CUtlStringLite m_str48;
};
static_assert(offsetof(CStringOwnerBase, m_str48) == 0x48, "m_str48");
static_assert(sizeof(CStringOwnerBase) == 0x50, "CStringOwnerBase size");

class CStringOwner : public CStringOwnerBase {
public:
    CStringOwner();
    virtual ~CStringOwner() override = default;
};
CStringOwner::CStringOwner() {}

// ---------------------------------------------------------------------------
// 0x22d890 (84 B) - GCSDK::GCClientJobLambda<lambda>::`scalar deleting destructor'
// ---------------------------------------------------------------------------
class CGCJobBase {
public:
    virtual ~CGCJobBase();
    uint64_t m_aBase[0x140 / 8];
};
static_assert(sizeof(CGCJobBase) == 0x148, "CGCJobBase size");

class CGCClientJobLambdaSample : public CGCJobBase {
public:
    CGCClientJobLambdaSample();
    virtual ~CGCClientJobLambdaSample() override {}
    CUtlStringLite m_str148;
    uint64_t m_nField150;
    uint64_t m_nField158;
    uint64_t m_nField160;
    uint64_t m_nField168;
};
static_assert(offsetof(CGCClientJobLambdaSample, m_str148) == 0x148, "m_str148");
static_assert(sizeof(CGCClientJobLambdaSample) == 0x170, "CGCClientJobLambdaSample size");

CGCClientJobLambdaSample::CGCClientJobLambdaSample() {}
