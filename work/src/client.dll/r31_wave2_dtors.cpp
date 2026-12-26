#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlvector.h"
#include "source2/client_ui_canvas_renderer.h"

// src: guess - container destructor releasing six CUtlVector members and a resource strong handle (client.dll:0x289230)
class CResourceVectors_289230 {
public:
    uint64_t m_aProperties[9];
    CUtlVector<uint64_t> m_vecA;
    CUtlVector<uint64_t> m_vecB;
    CUtlVector<uint64_t> m_vecC;
    CUtlVector<uint64_t> m_vecD;
    CUtlVector<uint64_t> m_vecE;
    CUtlVector<uint64_t> m_vecF;
    CCanvasStrongHandle m_hResource;

    ~CResourceVectors_289230();
};
static_assert(offsetof(CResourceVectors_289230, m_vecA) == 0x48, "m_vecA");
static_assert(offsetof(CResourceVectors_289230, m_hResource) == 0xd8, "m_hResource");

CResourceVectors_289230::~CResourceVectors_289230() {
}

// src: schema work/schemas/client.dll.json C_EnvTimeOfDay2 / CTimeOfDayDynamicKeys / CTimeOfDayDynamicValues
// src: RTTI .?AVC_EnvTimeOfDay2@@ .?AVCTimeOfDayDynamicKeys@@ .?AVCTimeOfDayDynamicValues@@ (client.dll:0x27cad0)
class CTimeOfDayVariant {
public:
    void* m_pData;
    uint16_t m_nType;
    uint16_t m_nFlags;
    uint32_t m_nReserved;

    ~CTimeOfDayVariant() {
        if ((m_nFlags & 1) != 0) {
            g_pMemAlloc->Free(m_pData);
            m_nFlags &= 0xfffe;
        }
        m_pData = nullptr;
        m_nType = 0;
    }
};

class CTimeOfDayOutput {
public:
    uint64_t m_aLinks[3];
    CTimeOfDayVariant m_value;
};

class CTimeOfDayDynamicKeys {
public:
    virtual ~CTimeOfDayDynamicKeys() {}
    uint8_t m_FloatIDs[64];
    uint8_t m_VectorIDs[64];
};
static_assert(sizeof(CTimeOfDayDynamicKeys) == 0x88, "CTimeOfDayDynamicKeys size");

class CTimeOfDayDynamicValues {
public:
    virtual ~CTimeOfDayDynamicValues() {}
    uint64_t m_nOwnerKey;
    uint16_t m_nSlotFlags;
    uint16_t m_bUsed;
    uint8_t m_Floats[64];
    uint8_t m_Vectors[196];
};
static_assert(sizeof(CTimeOfDayDynamicValues) == 0x118, "CTimeOfDayDynamicValues size");

class CDynamicValuesArray {
public:
    int32_t m_nCount;
    union {
        CTimeOfDayDynamicValues m_aValues[9];
    };

    ~CDynamicValuesArray() {
        for (ptrdiff_t i = m_nCount - 1; i >= 0; --i) {
            m_aValues[i].~CTimeOfDayDynamicValues();
        }
        m_nCount = 0;
    }
};

extern void FreeBlock_acbeb0(void* pBlock, int nAlign);

struct CTimeOfDayTableHolder {
    void* m_pBlock;
    ~CTimeOfDayTableHolder() {
        FreeBlock_acbeb0(m_pBlock, 0x10);
    }
};

struct CLeanBuf_27cad0 {
    uint64_t m_nCount;
    void* m_pData;
    uint64_t m_nCapacity;

    void Clear_27f300();
    ~CLeanBuf_27cad0() {
        Clear_27f300();
        if (m_pData) {
            g_pMemAlloc->Free(m_pData);
            m_pData = nullptr;
        }
        m_nCount = 0;
    }
};

struct CSubState_27cad0 {
    uint64_t m_aFields[150];
    ~CSubState_27cad0();
};

class ITimeOfDayService {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void ReleaseHandle(void* pHandle); // slot 14 (+0x70)
};

extern ITimeOfDayService* g_pTimeOfDayService;

struct CTimeOfDayServiceHandle {
    void* m_pHandle;
    ~CTimeOfDayServiceHandle() {
        if (m_pHandle) {
            g_pTimeOfDayService->ReleaseHandle(m_pHandle);
            m_pHandle = nullptr;
        }
    }
};

// src: RTTI C_EnvTimeOfDay2 bases (IHandleEntity +0x00, IPredictionCopyable +0x38, IParticlePropertyOuter +0x40)
class IHandleEntity {
public:
    virtual ~IHandleEntity();
    uint64_t m_aEntityPrefix[6];
};

class IPredictionCopyable {
public:
    virtual ~IPredictionCopyable() {}
};

class IParticlePropertyOuter {
public:
    virtual ~IParticlePropertyOuter() {}
};

class C_BaseEntity : public IHandleEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    ~C_BaseEntity() override;
};

class C_EnvTimeOfDay2 : public C_BaseEntity {
public:
    ~C_EnvTimeOfDay2() override;

    uint64_t m_aEntityBody[146];
    CTimeOfDayOutput m_OnSunrise;
    CTimeOfDayOutput m_OnSunset;
    CTimeOfDayOutput m_OnDayBegin;
    CTimeOfDayOutput m_OnDayEnd;
    CTimeOfDayOutput m_OnNightBegin;
    CTimeOfDayOutput m_OnNightEnd;
    CTimeOfDayOutput m_OnDuskBegin;
    CTimeOfDayOutput m_OnDuskEnd;
    CTimeOfDayOutput m_OnDawnBegin;
    CTimeOfDayOutput m_OnDawnEnd;
    CTimeOfDayOutput m_OnMidDay;
    CTimeOfDayOutput m_OnMidNight;
    CTimeOfDayDynamicKeys m_DynamicKeys;
    CDynamicValuesArray m_DynamicValues;
    uint64_t m_nTableFlags;
    CTimeOfDayTableHolder m_tableHolder;
    uint64_t m_aPostLookup[5];
    CLeanBuf_27cad0 m_leanBuf;
    CSubState_27cad0 m_subState;
    CTimeOfDayServiceHandle m_serviceHandle;
    CTimeOfDayDynamicValues m_aCachedValues[9];

    uint8_t m_aUnnamedTail[0x2020 - 0x2000]; // +0x2000; src: size passed to operator delete at client.dll:0x27ca90
};
static_assert(offsetof(C_EnvTimeOfDay2, m_OnSunrise) == 0x4d8, "m_OnSunrise");
static_assert(offsetof(C_EnvTimeOfDay2, m_DynamicKeys) == 0x6b8, "m_DynamicKeys");
static_assert(offsetof(C_EnvTimeOfDay2, m_DynamicValues) == 0x740, "m_DynamicValues");
static_assert(offsetof(C_EnvTimeOfDay2, m_tableHolder) == 0x1128, "m_tableHolder");
static_assert(offsetof(C_EnvTimeOfDay2, m_leanBuf) == 0x1158, "m_leanBuf");
static_assert(offsetof(C_EnvTimeOfDay2, m_subState) == 0x1170, "m_subState");
static_assert(offsetof(C_EnvTimeOfDay2, m_serviceHandle) == 0x1620, "m_serviceHandle");
static_assert(offsetof(C_EnvTimeOfDay2, m_aCachedValues) == 0x1628, "m_aCachedValues");

C_EnvTimeOfDay2::~C_EnvTimeOfDay2() {
}
