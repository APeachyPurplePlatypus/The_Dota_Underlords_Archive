#pragma once
// src: RTTI (.?AVCTrackedControllerManager@@);
//      disasm server.dll:0x96dd70 (67 B, sizeof 0x50), client.dll:0x8a07c0 (67 B, sizeof 0x83c0);
//      imp:tier0.dll!??1CThreadMutex@@QEAA@XZ.
// Source 2 CTrackedControllerManager shared header
// (reads frozen entity_common.h CAutoGameSystem & tier0_threadtools.h CThreadMutex read-only).

#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"
#include "tier0_threadtools.h"

#ifdef CLIENT_DLL
// guess: names; one of the four controller records (stride 0x20d8, client.dll:0x8a0810 / 0x8a08e0).
struct TrackedController_t {
    int32_t m_nField00;                // +0x00
    int32_t m_nDeviceIndex;            // +0x04 (-1 = none, compared by 0x8a08e0)
    uint8_t m_OpaqueController[0x5cc]; // +0x08..+0x5d4 // RULE-EXCEPTION: filler-member, opaque controller state before m_nSampleCount (+0x5d4)
    int32_t m_nSampleCount;            // +0x5d4 cleared by GameInit
    uint8_t m_OpaqueHistory[0x1b00];   // +0x5d8..+0x20d8 // RULE-EXCEPTION: filler-member, opaque controller history
};
static_assert(sizeof(TrackedController_t) == 0x20d8, "TrackedController_t size");

// guess: names; the frame event of game system slot 22.
struct TrackedControllerFrameEvent_t {
    float m_flField00; // +0x00
    bool m_bFlag04;    // +0x04
    bool m_bUpdatePoses; // +0x05
};
#endif

#ifdef CLIENT_DLL
// src: public SDK tier0/threadtools.h CAutoLockT<CThreadMutex> (AUTO_LOCK_FM); the frame of client.dll:0x887390 holds the reference.
class CTrackedControllerAutoLock {
public:
    CTrackedControllerAutoLock(CThreadMutex& lock, const char* pFileName, int nLine) : m_lock(lock) { m_lock.Lock(pFileName, nLine); }
    ~CTrackedControllerAutoLock() { m_lock.Unlock(nullptr, -1); }

private:
    CThreadMutex& m_lock;
};
#endif

class CTrackedControllerManager : public CAutoGameSystem {
public:
    void* m_pState;                // +0x10 src: guess - existing state member, zero in server static instance
    CThreadMutex m_Mutex;           // +0x18..+0x48
    uint64_t m_nMutexExtraFlags;    // +0x48..+0x50 (tail of tier0 0x38-byte mutex storage)
#ifdef CLIENT_DLL
    TrackedController_t m_Controllers[4]; // +0x50..+0x83b0
    float m_flScale;                      // +0x83b0 guess: name (GameInit sets 1.0)
    int32_t m_nHardwareType;              // +0x83b4 guess: name (compared with a VR system query by 0x8a0f30)
    bool m_bStandby;                      // +0x83b8 guess: name (follows VR system slot 18)

    void GameInit(const EventGameInit_t& msg) override;                                   // slot 3: client.dll:0x8a0810
    void OnFrame(const TrackedControllerFrameEvent_t& event);   // slot 22: client.dll:0x8a1330 guess: name
    void AssignControllers();                                   // src: client.dll:0x8a08e0 guess: name
    void UpdateHardwareType();                                  // src: client.dll:0x8a0f30 guess: name
    void UpdatePoses();                                         // src: client.dll:0x8a1ee0 guess: name
    void SetScale(float flScale) { // guess: name; expanded at client.dll:0x8874ee
        CTrackedControllerAutoLock lock(m_Mutex, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\tracked_controller_manager.cpp", 0x338);
        m_flScale = flScale;
    }
#endif

    CTrackedControllerManager();
    void GameShutdown(const EventGameShutdown_t& msg) override; // server.dll vtable 0xf91c78, slot 4
    void v25() override; // IGameSystem slot 25, server.dll 0x96e2e0
    void UpdateTrackedControllers(); // src: guess - server.dll 0x96e350, nested update under m_Mutex
    ~CTrackedControllerManager() override = default;
};
static_assert(offsetof(CTrackedControllerManager, m_Mutex) == 0x18, "CTrackedControllerManager::m_Mutex");
#ifdef CLIENT_DLL
static_assert(sizeof(CTrackedControllerManager) == 0x83c0, "CTrackedControllerManager client size");
#else
static_assert(sizeof(CTrackedControllerManager) == 0x50, "CTrackedControllerManager server size");
#endif
