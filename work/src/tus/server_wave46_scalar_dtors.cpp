// src: RTTI (.?AVCSosEventInfo_t@@ 0xe35d68, .?AVIRecipientFilter@@ 0xe36a30,
//      .?AVCInstructorEventEntity@@ 0xf13270)
// Targets (3 server.dll scalar deleting destructors + client.dll twins):
//   0x4060f0 (290 B) — CSosFilterSetSoundEventFieldsInfo_t::??_G (plain .obj, exact-refs)
//   0x405d20 (290 B) — CSosFilterStartSoundEventInfo_t::??_G (plain .obj, exact-refs)
//   0x822990 (245 B) — CInstructorEventEntity::??_G (/GL)
// Recipe: game area, MSVC 14.29.30148 /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <new>
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

// ============================================================================
// 1-2. CSosFilterSetSoundEventFieldsInfo_t (0x4060f0, 290 B) &
//      CSosFilterStartSoundEventInfo_t (0x405d20, 290 B)
// ============================================================================
struct CSosSmallBuf10 {
    CSosSmallBuf10() : m_nCount(0), m_nCapacity(3), m_nBufFlags(0), m_pHeap(nullptr) {}

    void* Base() {
        if (m_nCapacity == 0)
            return nullptr;
        return (static_cast<uint16_t>(m_nCapacity) <= 3u)
            ? static_cast<void*>(m_aInline)
            : m_pHeap;
    }

    ~CSosSmallBuf10() {
        m_nCount = 0;
        if (static_cast<uint16_t>(m_nCapacity) > 3u) {
            g_pMemAlloc->Free(Base());
        }
        m_nCapacity = 3;
    }

    int16_t m_nCount;
    int16_t m_nCapacity;
    uint32_t m_nBufFlags;
    union {
        void* m_pHeap;
        uint64_t m_aInline[8];
    };
};
static_assert(sizeof(CSosSmallBuf10) == 0x48, "CSosSmallBuf10");

class CSosEventInfo_t {
public:
    virtual ~CSosEventInfo_t() {}
};

class IRecipientFilter {
public:
    virtual ~IRecipientFilter() {}
};

class CRecipientFilter : public IRecipientFilter {
public:
    uint64_t m_ullFilterFlags;          // +0x08
    CUtlVector<int32_t> m_Recipients;   // +0x10..+0x27
};
static_assert(sizeof(CRecipientFilter) == 0x28, "CRecipientFilter");

class CSosEventInfoWithFieldData_t : public CSosEventInfo_t {
public:
    uint64_t m_ullEventHeader08;           // +0x08
    CSosSmallBuf10 m_Buf10;                // +0x10..+0x57
    CUtlMemory<uint64_t, int> m_FieldData; // +0x58..+0x67
    uint64_t m_ullField68;                 // +0x68
    uint64_t m_ullField70;                 // +0x70
    uint64_t m_ullField78;                 // +0x78
    uint64_t m_ullField80;                 // +0x80
    uint64_t m_ullField88;                 // +0x88
    uint64_t m_ullField90;                 // +0x90
    uint64_t m_ullField98;                 // +0x98
};
static_assert(sizeof(CSosEventInfoWithFieldData_t) == 0xa0, "CSosEventInfoWithFieldData_t");

class CSosFilterSetSoundEventFieldsInfo_t : public CSosEventInfoWithFieldData_t {
public:
    CRecipientFilter m_Filter; // +0xa0..+0xc7
};
static_assert(sizeof(CSosFilterSetSoundEventFieldsInfo_t) == 0xc8, "CSosFilterSetSoundEventFieldsInfo_t");

class CSosFilterStartSoundEventInfo_t : public CSosEventInfoWithFieldData_t {
public:
    uint64_t m_ullStartA0;     // +0xa0
    uint64_t m_ullStartA8;     // +0xa8
    uint64_t m_ullStartB0;     // +0xb0
    uint64_t m_ullStartB8;     // +0xb8
    uint64_t m_ullStartC0;     // +0xc0
    CRecipientFilter m_Filter; // +0xc8..+0xef
};
static_assert(sizeof(CSosFilterStartSoundEventInfo_t) == 0xf0, "CSosFilterStartSoundEventInfo_t");

// ============================================================================
// 3. server.dll:0x822990 (245 B) — CInstructorEventEntity::??_G (sizeof 0x458)
// ============================================================================
class IGameEvent {
public:
    virtual void EvSlot00() = 0; virtual void EvSlot08() = 0;
    virtual void EvSlot10() = 0; virtual void EvSlot18() = 0;
    virtual void EvSlot20() = 0; virtual void EvSlot28() = 0;
    virtual void EvSlot30() = 0; virtual void EvSlot38() = 0;
    virtual void EvSlot40() = 0; virtual void EvSlot48() = 0;
    virtual void EvSlot50() = 0; virtual void EvSlot58() = 0;
    virtual void EvSlot60() = 0;
    virtual void SetInt(const char* pszKey, int32_t nVal) = 0;         // +0x68
    virtual void EvSlot70() = 0; virtual void EvSlot78() = 0;
    virtual void SetString(const char* pszKey, const char* pszVal) = 0; // +0x80
};

class IGameEventManager2 {
public:
    virtual void MgrSlot00() = 0; virtual void MgrSlot08() = 0;
    virtual void MgrSlot10() = 0; virtual void MgrSlot18() = 0;
    virtual void MgrSlot20() = 0;
    virtual void RemoveListener(void* pListener) = 0;                                         // +0x28
    virtual IGameEvent* CreateEvent(const char* pszName, bool bForce, int* pCookie) = 0;      // +0x30
    virtual bool FireEvent(IGameEvent* pEvent, bool bDontBroadcast) = 0;                      // +0x38
};
extern IGameEventManager2* g_pGameEventManager; // src: server.dll:0x12b3870

struct CInstructorInputData {
    void* m_pActivator;      // +0x00
    void* m_pCaller;         // +0x08
    uint64_t m_ullValue;     // +0x10
    int32_t m_nOutputId;     // +0x18
    int32_t m_nExtra1c;      // +0x1c
    uint64_t m_ullVariant20; // +0x20
    uint64_t m_ullVariant28; // +0x28
};
static_assert(sizeof(CInstructorInputData) == 0x30, "CInstructorInputData");

struct CInstructorHelper {
    static void PopulateEvent(void* pSelf, IGameEvent* pEvent, CInstructorInputData* pData); // src: server.dll:0x822d10
    static int32_t* GetEntIndex(void* pSelf, int32_t* pOut);                                 // src: server.dll:0xb18d20
};
extern int32_t g_InstructorCookie; // src: server.dll:0x12b5718

class CBaseEntityInstructor {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseEntityInstructor(); // src: server.dll:0x7d01c0

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntityInstructor) == 0x440, "CBaseEntityInstructor");

class CInstructorEventEntity : public CBaseEntityInstructor {
public:
    virtual ~CInstructorEventEntity();

    const char* m_iszHintName; // +0x440
    uint64_t m_ullHintMeta448; // +0x448
    uint64_t m_ullHintMeta450; // +0x450
};
static_assert(sizeof(CInstructorEventEntity) == 0x458, "CInstructorEventEntity");

CInstructorEventEntity::~CInstructorEventEntity()
{
    CInstructorInputData inputData;
    inputData.m_pActivator = this;
    inputData.m_pCaller = this;
    inputData.m_nOutputId = 0;
    inputData.m_ullValue = 0;
    IGameEvent* pEvent = g_pGameEventManager->CreateEvent("instructor_close_lesson", false, &g_InstructorCookie);
    if (pEvent) {
        CInstructorHelper::PopulateEvent(this, pEvent, &inputData);
        const char* pszName = m_iszHintName ? m_iszHintName : "";
        pEvent->SetString("hint_name", pszName);
        int32_t nEntIdx;
        CInstructorHelper::GetEntIndex(this, &nEntIdx);
        pEvent->SetInt("hint_entindex", nEntIdx);
        g_pGameEventManager->FireEvent(pEvent, false);
    }
}

void ConstructWave46Dtors(void* pMem)
{
    new (pMem) CSosFilterSetSoundEventFieldsInfo_t();
    new (pMem) CSosFilterStartSoundEventInfo_t();
    new (pMem) CInstructorEventEntity();
}
