// src: RTTI (.?AVCTrackedControllerManager@@); str "tracked_controller_manager.cpp" @ 0xe9a070 (client.dll:0x8a235f)
//      disasm client.dll:0x056f50 (92 B) - dynamic initializer for client CTrackedControllerManager singleton

#define CLIENT_DLL
#include "source2/tracked_controller_manager.h"

// TrackedController_t has a non-trivial default constructor in client.dll (0x8969a0).
struct CTrackedControllerEntry : public TrackedController_t {
    CTrackedControllerEntry(); // src: client.dll:0x8969a0
};
static_assert(sizeof(CTrackedControllerEntry) == 0x20d8, "CTrackedControllerEntry size");

class CTrackedControllerManagerClient : public CAutoGameSystem {
public:
    CTrackedControllerManagerClient()
        : m_Mutex(nullptr)
        , m_nHardwareType(0)
        , m_bStandby(false) {}

    ~CTrackedControllerManagerClient() override = default;

    void* m_pState;                             // +0x10
    CThreadMutex m_Mutex;                       // +0x18..+0x48
    uint64_t m_nMutexExtraFlags;                // +0x48..+0x50
    CTrackedControllerEntry m_Controllers[4];   // +0x50..+0x83b0
    float m_flScale;                            // +0x83b0
    int32_t m_nHardwareType;                    // +0x83b4
    bool m_bStandby;                            // +0x83b8
};
static_assert(offsetof(CTrackedControllerManagerClient, m_Mutex) == 0x18, "m_Mutex");
static_assert(offsetof(CTrackedControllerManagerClient, m_Controllers) == 0x50, "m_Controllers");
static_assert(offsetof(CTrackedControllerManagerClient, m_nHardwareType) == 0x83b4, "m_nHardwareType");
static_assert(offsetof(CTrackedControllerManagerClient, m_bStandby) == 0x83b8, "m_bStandby");
static_assert(sizeof(CTrackedControllerManagerClient) == 0x83c0, "CTrackedControllerManagerClient size");

static CTrackedControllerManagerClient g_TrackedControllerManager;
