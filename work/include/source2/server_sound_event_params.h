#pragma once
// Setting a parameter of a running sound event for a set of clients, as server game code expands it.
// src: str "CSoundOpGameSystem::SetSoundEventParam: Failed soundevent param message to: %s\n" (server.dll:0x7b2740 and about 20 others);
//      guess: member names.
#include <stddef.h>
#include <stdint.h>

// A source with the entity headers defines SOURCE2_ENTITY_MATH_TYPES_DEFINED first, as for tier1/kv3.h.
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "color.h"
#include "mathlib/vector.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#endif
#include "interfaces/isoundopsystem.h"
#include "interfaces/isoundsystem.h"
#include "server_sound_op_system.h"
#include "snd_op_event_guid.h"
#include "sound_event_field_value.h"
#include "tier1/utlbuffer.h"
#include "tier1/utlvector.h"
#ifndef SOURCE2_SERVER_CONVAR_DEFINED // server_entities.h
#include "tier1/convar.h"
#endif
#include "server_broadcast_recipient_filter.h"
#include "soundopgamesystem.h"

__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int nChannelID, LoggingSeverity_t severity, Color color, const char* pszFormat, ...);

struct SoundEventHandle_t {
    uint32_t m_nGuid;
    int32_t m_nReserved;
};
static_assert(sizeof(SoundEventHandle_t) == 8, "SoundEventHandle_t size");

class CSosCopyRecipientFilter {
public:
    virtual ~CSosCopyRecipientFilter() {}
    void CopyFrom(const IRecipientFilter* pSrc); // src: server.dll:0x3f5670

    CSosCopyRecipientFilter() : m_Flags(0), m_Recipients() {}

    int32_t m_Flags;                  // +0x08
    CUtlVector<int32_t> m_Recipients; // +0x10..+0x28
};
static_assert(sizeof(CSosCopyRecipientFilter) == 0x28, "CSosCopyRecipientFilter size");

class CSosEventInfo_t {
public:
    virtual ~CSosEventInfo_t() {}

    uint32_t m_nType;     // +0x08
    uint32_t m_nReserved; // +0x0c
};
static_assert(sizeof(CSosEventInfo_t) == 0x10, "CSosEventInfo_t size");

class CSosStopSoundEventInfo_t : public CSosEventInfo_t {
public:
    CSosStopSoundEventInfo_t() {
        m_nSoundEventId = 0;
        m_nType = 1;
    }

    uint32_t m_nSoundEventId; // +0x10
    uint32_t m_nReserved14;   // +0x14
};
static_assert(sizeof(CSosStopSoundEventInfo_t) == 0x18, "CSosStopSoundEventInfo_t size");

class CSosFilterInfo_t {
public:
    CSosCopyRecipientFilter m_Filter; // +0x00..+0x28
};
static_assert(sizeof(CSosFilterInfo_t) == 0x28, "CSosFilterInfo_t size");

class CSosFilterStopSoundEventInfo_t : public CSosStopSoundEventInfo_t, public CSosFilterInfo_t {
public:
    CSosFilterStopSoundEventInfo_t() {}
};
static_assert(sizeof(CSosFilterStopSoundEventInfo_t) == 0x40, "CSosFilterStopSoundEventInfo_t size");
static_assert(offsetof(CSosFilterStopSoundEventInfo_t, m_Filter) == 0x18, "m_Filter offset");

// The parameters that wait to be sent with one event. guess: names
class CSosEventFields {
public:
    CSosEventFields() : m_nCount(0), m_nCapacity(ARRAYSIZE_INLINE_FIELDS), m_Values(0, 0, 0)
    {
        m_Values.SetExternalBuffer(m_InlineValues, sizeof(m_InlineValues), 0, CUtlBuffer::EXTERNAL_GROWABLE);
    }
    void SetField(uint32_t nFieldHash, const SoundEventFieldValue_t* pValue, int16_t nIndex); // src: server.dll:0x420fd0
    int Count() const { return m_nCount; }
    // Takes fields that are already packed in place of the ones collected so far. src: server.dll:0x406032..0x4060bd
    void SetPacked(const void* pPacked, int nPackedSize)
    {
        Reset();
        m_Values.Clear();
        m_Values.EnsureCapacity(nPackedSize);
        m_Values.Put(pPacked, nPackedSize);
    }
    void Reset()
    {
        m_nCount = 0;
        if (m_Values.IsReadOnly())
            m_Values.SetExternalBuffer(m_InlineValues, sizeof(m_InlineValues), 0, CUtlBuffer::EXTERNAL_GROWABLE);
        else
            m_Values.Clear();
    }

    enum { ARRAYSIZE_INLINE_FIELDS = 3 };
    struct Field_t { // src: server.dll:0x42102b..0x42105b (stride 12: hash, then the index)
        uint32_t m_nFieldHash;
        int16_t m_nIndex;
        int16_t m_nValueOffset;
        int32_t m_nValueSize;
    };

    int16_t m_nCount;                                  // +0x00 CUtlLeanVectorFixedGrowable (str in 0x421085)
    uint16_t m_nCapacity;                              // +0x02
    Field_t m_InlineFields[ARRAYSIZE_INLINE_FIELDS];   // +0x04 (a pointer at +0x08 once it has grown)
    uint8_t m_InlineValues[32];                        // +0x28
    CUtlBuffer m_Values;                               // +0x48
};
static_assert(offsetof(CSosEventFields, m_Values) == 0x48, "CSosEventFields::m_Values");

class CSosEventInfoWithFieldData_t : public CSosEventInfo_t {
public:
    CSosEventFields m_Fields; // +0x10
};

class CSosSetSoundEventFieldsInfo_t : public CSosEventInfoWithFieldData_t {
public:
    CSosSetSoundEventFieldsInfo_t() {
        m_nSoundEventId = 0;
        m_nType = 3;
    }

    uint32_t m_nSoundEventId; // +0x98
};

class CSosFilterSetSoundEventFieldsInfo_t : public CSosSetSoundEventFieldsInfo_t, public CSosFilterInfo_t {
public:
    CSosFilterSetSoundEventFieldsInfo_t() {}
};
static_assert(offsetof(CSosFilterSetSoundEventFieldsInfo_t, m_nSoundEventId) == 0x98, "m_nSoundEventId offset");
static_assert(sizeof(CSosFilterSetSoundEventFieldsInfo_t) == 0xc8, "CSosFilterSetSoundEventFieldsInfo_t size");

// The events of this frame by sound id, in the order in which they are sent.
struct SosEventEntry_t {
    uint32_t m_nSoundEventId;
    CSosEventInfo_t* m_pInfo;
};
class CSosStopSoundEventMap {
public:
    CSosEventInfo_t*& Insert(uint32_t nId, CSosEventInfo_t* pInfo); // src: server.dll:0x410930
    // src: server.dll:0x410130. The entry that takes more fields for this sound; a new empty one if there is none.
    // guess: names, and flTime: the second argument is not read; the body uses r8 freely and takes the flag
    // from r9, which leaves xmm2 for it.
    CSosEventInfo_t*& FindOrAddFieldsEntry(uint32_t nId, float flTime, bool bUnsentOnly);

    CUtlVector<SosEventEntry_t> m_Entries;
};

extern ISoundOpSystem* g_pSoundOpSystem;       // src: server.dll:0x1254440
extern ConVar snd_sos_opvar_debug;             // src: server.dll:0x1279b80
extern int LOG_SOUND_OPERATORS;                // src: server.dll:0x1278cd8 guess: name
extern const Color SOUND_PARAM_WARNING_COLOR;  // src: server.dll:0xfb6ee4 guess: name

// The system with its second interface. The global keeps one name here, because a link knows its address by that name
// (work/src/tus/include/interface_regs_server.h). guess: name
inline CSoundOpSystem* ServerSoundOpSystem() { return static_cast<CSoundOpSystem*>(g_pSoundOpSystem); }

// The members of the server's CSoundOpGameSystem that the shared soundopgamesystem.h does not have. guess: the split
class CServerSoundOpGameSystem : public CSoundOpGameSystem {
public:
    void QueueSoundEventFields(IRecipientFilter* pFilter, uint32_t nSoundEventId, uint32_t nFieldHash, const SoundEventFieldValue_t* pValue,
                               int nIndex, const void* pPacked, int nPackedSize); // src: server.dll:0x405f00 guess: name

    void StopSoundEvent(const SoundEventHandle_t& hGuid) {
        CReliableBroadcastRecipientFilter filter;
        SoundEventHandle_t guidCopy = hGuid;
        CSosFilterStopSoundEventInfo_t* pInfo = new CSosFilterStopSoundEventInfo_t();
        pInfo->m_Filter.CopyFrom(&filter);
        pInfo->m_nSoundEventId = guidCopy.m_nGuid;
        m_StopEvents.Insert(guidCopy.m_nGuid, pInfo);
    }

    // src: str "CSoundOpGameSystem::SetLibraryStackField: ..." (server.dll:0x4067a0). guess: all parameter names
    void SetLibraryStackField(IRecipientFilter& filter, const char* pszStack, const char* pszOperator, const char* pszField,
                              const SoundEventFieldValue_t& value, int nIndex);

    // src: server.dll:0x4065d0 (sends the parameter to the clients of the filter)
    bool SendSoundEventParam(IRecipientFilter* pFilter, SndOpEventGuid_t guid, uint32_t nFieldHash, const SoundEventFieldValue_t* pValue,
                             int nIndex, bool bQuiet);

    void SetSoundEventParam(IRecipientFilter& filter, const SndOpEventGuid_t& guid, const char* pszName, const SoundEventFieldValue_t& value,
                            int nIndex, bool bFlag)
    {
        uint32_t nFieldHash = g_pSoundOpSystem->HashSoundOpField("public", pszName);
        if (!SendSoundEventParam(&filter, guid, nFieldHash, &value, nIndex, bFlag)) {
            if (snd_sos_opvar_debug.GetInt() && LoggingSystem_IsChannelEnabled(LOG_SOUND_OPERATORS, LS_MESSAGE)) {
                LoggingSystem_Log(LOG_SOUND_OPERATORS, LS_MESSAGE, SOUND_PARAM_WARNING_COLOR,
                                  "CSoundOpGameSystem::SetSoundEventParam: Failed soundevent param message to: %s\n", pszName);
            }
        }
    }

    // src: expanded in server.dll:0x7f87a0, where both values share the stack slot of one parameter and the guid is read before
    // the hash call (a copy). server.dll:0x841c80 reads it after that call, so it calls SetSoundEventParam itself. guess: name
    void SetSoundEventParamFloat(IRecipientFilter& filter, SndOpEventGuid_t guid, const char* pszName, float flValue)
    {
        SoundEventFieldValue_t value(flValue);
        SetSoundEventParam(filter, guid, pszName, value, 0, false);
    }

    // The guid by value: read before the hash call, while the value is a temporary of the caller. src: expanded three times in
    // server.dll:0x952180 (three value slots) and in 0x957740. guess: that it is an overload
    void SetSoundEventParam(IRecipientFilter& filter, SndOpEventGuid_t guid, const char* pszName, const SoundEventFieldValue_t& value)
    {
        SetSoundEventParam(filter, guid, pszName, value, 0, false);
    }

    // src: server.dll:0x4059e0 guess: names of all parameters but the filter, the guid and the hash
    SndOpEventGuid_t StartSoundEventInternal(IRecipientFilter& filter, uint32_t nGuid, uint32_t nSoundEventHash, int nEntIndex,
                                             int16_t nSequence, void* pParams, int nFlags, double flStartTime);

    // src: expanded in server.dll:0x841c80, whose caller has checked the hash before. guess: name
    SndOpEventGuid_t StartSoundEventByHash(IRecipientFilter& filter, uint32_t nSoundEventHash, int nEntIndex, double flStartTime = 0.0)
    {
        uint32_t nGuid = g_pSoundSystem->AllocateSoundGuid().Get();
        return StartSoundEventInternal(filter, nGuid, nSoundEventHash, nEntIndex, g_pSoundOpSystem->AllocateSoundOpSequenceId(), nullptr, 0,
                                       flStartTime);
    }

    // src: expanded in server.dll:0x936b40 and in the other callers of 0x4059e0. guess: name
    SndOpEventGuid_t StartSoundEvent(IRecipientFilter& filter, const char* pszName, int nEntIndex = 0, double flStartTime = 0.0)
    {
        uint32_t nHash = ServerSoundOpSystem()->LookupSoundEventHash(pszName);
        if (!ServerSoundOpSystem()->IsValidSoundEventHash(nHash)) {
            return SndOpEventGuid_t(0, -1); // server.dll:0x3f950d..0x3f9525, 0x9521ee: built in the slot of the result
        }
        return StartSoundEventByHash(filter, nHash, nEntIndex, flStartTime);
    }

    // To every player. src: expanded in server.dll:0x406da0. guess: names
    SndOpEventGuid_t StartSoundEventForAll(const char* pszName)
    {
        CReliableBroadcastRecipientFilter filter;
        return StartSoundEvent(filter, pszName);
    }
    void SetSoundEventParamForAll(SndOpEventGuid_t guid, const char* pszName, const SoundEventFieldValue_t& value)
    {
        CReliableBroadcastRecipientFilter filter;
        SetSoundEventParam(filter, guid, pszName, value, 0, false);
    }

    void TestGenderCommand(const struct CCommandContext& context, const struct CCommand& args); // server.dll:0x406da0 guess: name

    CSosStopSoundEventMap m_StopEvents; // +0x50
};
static_assert(offsetof(CServerSoundOpGameSystem, m_StopEvents) == 0x50, "CServerSoundOpGameSystem::m_StopEvents");
extern CServerSoundOpGameSystem* g_pSoundOpGameSystem; // src: server.dll:0x125e650

// Too large for the value itself, so it goes to the heap. src: server.dll:0x9576cf..0x957738
inline SoundEventFieldValue_t::SoundEventFieldValue_t(const Vector& vecValue)
{
    // Copied first: both places have read the three floats before the call of Alloc (also server.dll:0x9576db..0x957708).
    Vector vecCopy;
    vecCopy = vecValue;
    m_nElementSize = sizeof(Vector);
    m_nType = TYPE_VECTOR;
    m_pHeapData = nullptr;
    m_pHeapData = g_pMemAlloc->Alloc(sizeof(Vector));
    m_nSize = sizeof(Vector);
    *static_cast<Vector*>(m_pHeapData) = vecCopy;
}
