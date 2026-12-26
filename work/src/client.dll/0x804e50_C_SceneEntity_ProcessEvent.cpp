// src: RTTI .?AVC_SceneEntity@@ (client.dll secondary vtable 0xe799f0 at +0x4d8, slot 2); str "volume_faceposer";
//      imp:tier0.dll!g_pMemAlloc; public Source SDK ichoreoeventcallback.h (StartEvent, EndEvent, ProcessEvent,
//      CheckEvent) and choreoevent.h (EVENTTYPE SPEAK = 5).
// Reconstructed Source 2 client method: C_SceneEntity::ProcessEvent (0x804e50, 202 B): the volume of a running speak
// event follows the event's intensity ramp.
#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>
#include "../../include/source2/client_entities.h"
#include "../../include/source2/tier0_memalloc.h"

class CChoreoScene;

// guess: name; the sound handle a speak event keeps (only the guid is used here).
struct ChoreoEventSound_t {
    SoundEventGuid_t m_hGuid; // +0x00
    int32_t m_nFlags;         // +0x04
};
static_assert(sizeof(ChoreoEventSound_t) == 0x08, "ChoreoEventSound_t size");

class CChoreoEvent {
public:
    enum EVENTTYPE { SPEAK = 5 };

    EVENTTYPE GetType() const;                 // src: client.dll:0xa39190 (byte +0x18), public SDK
    bool HasActiveSound() const;               // src: client.dll:0xa391a0 (bit 0 of +0x1e2) guess: name
    const ChoreoEventSound_t& GetSound() const; // src: client.dll:0xa39150 (+0x150) guess: name
    float GetIntensity(float flScenetime);     // src: client.dll:0xa38d90, public SDK
};

// guess: names. A typed sound event field value: up to 8 bytes in place, larger payloads on the heap.
class CSosFieldValue {
public:
    enum FieldType_t : uint8_t { FIELD_FLOAT = 8 };

    explicit CSosFieldValue(float flValue) : m_pHeap(nullptr) {
        m_nSize = sizeof(flValue);
        m_nType = FIELD_FLOAT;
        m_nCapacity = sizeof(flValue);
        memcpy(m_aInline, &flValue, sizeof(flValue));
    }
    ~CSosFieldValue() {
        if (m_nCapacity > sizeof(m_aInline)) {
            g_pMemAlloc->Free(m_pHeap);
        }
    }

    FieldType_t m_nType;  // +0x00
    uint32_t m_nSize;     // +0x04
    uint32_t m_nCapacity; // +0x08
    union {
        void* m_pHeap;        // +0x10
        uint8_t m_aInline[8]; // +0x10
    };
};
static_assert(sizeof(CSosFieldValue) == 0x18, "CSosFieldValue size");

// The sound event system of client_entities.h's g_pSoundEmitterSystem, with the field setter (slot 27).
class ISceneSoundEventSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void SetSoundEventField(SoundEventGuid_t hGuid, const char* pszField, const CSosFieldValue& value, uint16_t nFlags); // slot 27 (+0xd8) guess: name
};
extern ISceneSoundEventSystem* g_pSceneSoundEventSystem; // src: client.dll:0x111bd40

class IChoreoEventCallback {
public:
    virtual void StartEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) = 0;
    virtual void EndEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) = 0;
    virtual void ProcessEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) = 0;
    virtual bool CheckEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) = 0;
};

class C_SceneEntity : public C_BaseEntity, public IChoreoEventCallback {
public:
    void StartEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) override;   // src: client.dll:0x804f20
    void EndEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) override;     // src: client.dll:0x8059f0
    void ProcessEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) override; // src: client.dll:0x804e50
    bool CheckEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) override;
};

// client.dll:0x804e50 (202 B)
void C_SceneEntity::ProcessEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) {
    if (event->GetType() == CChoreoEvent::SPEAK && event->HasActiveSound()) {
        ChoreoEventSound_t sound = event->GetSound();
        if (sound.m_hGuid.m_nGuid) {
            g_pSceneSoundEventSystem->SetSoundEventField(sound.m_hGuid, "volume_faceposer", CSosFieldValue(event->GetIntensity(currenttime)), 0);
        }
    }
}
