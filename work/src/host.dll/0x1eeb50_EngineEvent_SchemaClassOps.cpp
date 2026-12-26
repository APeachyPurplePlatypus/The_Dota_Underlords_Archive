// src: Source 2 Engine Loop / Event schema structs (work/schemas/host.dll.json)
// Reconstructs the 36 SchemaClassBindingOps<T> dispatchers in host.dll (0x1eeb50..0x1f0340) and
// identical engine-event mirrors in server.dll and client.dll. Zero filler arrays, zero /d2 flags.

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/schema_class_ops.h"

// src: work/schemas/host.dll.json (EngineLoopState_t, size 40)
struct EngineLoopState_t {
    void* m_pPlatWindow;          // +0x00
    void* m_pSwapChain;           // +0x08
    void* m_pInputContext;        // +0x10
    int32_t m_nPlatWindowWidth;   // +0x18
    int32_t m_nPlatWindowHeight;  // +0x1c
    int32_t m_nRenderWidth;       // +0x20
    int32_t m_nRenderHeight;      // +0x24
};
static_assert(sizeof(EngineLoopState_t) == 40, "EngineLoopState_t size");
static_assert(offsetof(EngineLoopState_t, m_nPlatWindowWidth) == 24, "m_nPlatWindowWidth");

struct EventModInitialized_t {};
struct EventSplitScreenStateChanged_t {};
struct EventClientSendInput_t {};
struct EventClientProcessNetworking_t {};

struct EventFrameBoundary_t {
    float m_flFrameTime;
};
struct EventProfileStorageAvailable_t {
    int32_t m_nSplitScreenSlot;
};
struct EventClientPollNetworking_t {
    int32_t m_nTickCount;
};
struct EventAppShutdown_t {
    int32_t m_nDummy0;
};
struct EventClientSceneSystemThreadStateChange_t {
    EventClientSceneSystemThreadStateChange_t() : m_bThreadsActive(false) {}
    bool m_bThreadsActive;
};
struct EventPreDataUpdate_t {
    int64_t m_nEntityIndex;
};
struct EventPostDataUpdate_t {
    int32_t m_nCount;
    int32_t m_nFlags;
    void* m_pEntities;
};

struct EventSimpleLoopFrameUpdate_t {
    EngineLoopState_t m_LoopState;
    float m_flRealTime;
    float m_flFrameTime;
};
struct EventSimulate_t {
    EngineLoopState_t m_LoopState;
    bool m_bFirstTick;
    bool m_bLastTick;
    uint16_t m_nFlags;
    int32_t m_nReserved;
};
struct EventClientPollInput_t {
    EngineLoopState_t m_LoopState;
    float m_flRealTime;
    int32_t m_nVRDisplayID;
};
struct EventClientProcessInput_t {
    EngineLoopState_t m_LoopState;
    float m_flRealTime;
    float m_flFrameTime;
};
struct EventClientProcessGameInput_t {
    EngineLoopState_t m_LoopState;
    float m_flRealTime;
    float m_flFrameTime;
};
struct EventClientFrameSimulate_t {
    EngineLoopState_t m_LoopState;
    float m_flRealTime;
    float m_flFrameTime;
};
struct EventClientPreSimulate_t : EventSimulate_t {};
struct EventClientSimulate_t : EventSimulate_t {};
struct EventClientPostSimulate_t : EventSimulate_t {};
struct EventClientPauseSimulate_t : EventSimulate_t {};
struct EventServerPollNetworking_t : EventSimulate_t {};
struct EventServerProcessNetworking_t : EventSimulate_t {};
struct EventServerSimulate_t : EventSimulate_t {};
struct EventServerPostSimulate_t : EventSimulate_t {};

struct EventClientOutput_t {
    EngineLoopState_t m_LoopState;
    float m_flRenderTime;
    float m_flRealTime;
    double m_flRenderFrameTimeUnbounded;
};
struct EventClientPostOutput_t {
    EngineLoopState_t m_LoopState;
    double m_flRenderTime;
    float m_flRenderFrameTime;
    float m_flRenderFrameTimeUnbounded;
};
struct EventClientPreOutput_t {
    EngineLoopState_t m_LoopState;
    double m_flRenderTime;
    double m_flRenderFrameTime;
    double m_flRenderFrameTimeUnbounded;
};
struct EventAdvanceTick_t : EventSimulate_t {
    int32_t m_nCurrentTick;
    int32_t m_nTotalTicksThisFrame;
    int64_t m_nTotalTicks;
};
struct EventPostAdvanceTick_t : EventSimulate_t {
    int32_t m_nCurrentTick;
    int32_t m_nTotalTicksThisFrame;
    int64_t m_nTotalTicks;
};
struct EventServerAdvanceTick_t : EventAdvanceTick_t {};
struct EventServerPostAdvanceTick_t : EventPostAdvanceTick_t {};
struct EventClientAdvanceTick_t : EventAdvanceTick_t {};
struct EventClientPostAdvanceTick_t : EventPostAdvanceTick_t {};

struct EventSetTime_t {
    EngineLoopState_t m_LoopState;
    int64_t m_nClientOutputFrames;
    double m_flRealTime;
    double m_flRenderTime;
    double m_flRenderFrameTime;
    double m_flRenderFrameTimeUnbounded;
    double m_flRenderFrameTimeUnscaled;
    double m_flTickRemainder;
};

static_assert(sizeof(EventClientPollInput_t) == 48, "EventClientPollInput_t");
static_assert(sizeof(EventClientOutput_t) == 56, "EventClientOutput_t");
static_assert(sizeof(EventClientPreOutput_t) == 64, "EventClientPreOutput_t");
static_assert(sizeof(EventAdvanceTick_t) == 64, "EventAdvanceTick_t");
static_assert(sizeof(EventSetTime_t) == 96, "EventSetTime_t");
static_assert(sizeof(EventPostDataUpdate_t) == 16, "EventPostDataUpdate_t");

#define INST_EVENT_OPS(T) \
    template void* SchemaClassBindingOps<T>(int, void*, const void*)

INST_EVENT_OPS(EngineLoopState_t);
INST_EVENT_OPS(EventModInitialized_t);
INST_EVENT_OPS(EventFrameBoundary_t);
INST_EVENT_OPS(EventProfileStorageAvailable_t);
INST_EVENT_OPS(EventSplitScreenStateChanged_t);
INST_EVENT_OPS(EventSetTime_t);
INST_EVENT_OPS(EventClientPollInput_t);
INST_EVENT_OPS(EventClientProcessInput_t);
INST_EVENT_OPS(EventClientProcessGameInput_t);
INST_EVENT_OPS(EventClientPreOutput_t);
INST_EVENT_OPS(EventClientSceneSystemThreadStateChange_t);
INST_EVENT_OPS(EventClientOutput_t);
INST_EVENT_OPS(EventClientPostOutput_t);
INST_EVENT_OPS(EventClientFrameSimulate_t);
INST_EVENT_OPS(EventSimpleLoopFrameUpdate_t);
INST_EVENT_OPS(EventSimulate_t);
INST_EVENT_OPS(EventAdvanceTick_t);
INST_EVENT_OPS(EventPostAdvanceTick_t);
INST_EVENT_OPS(EventServerAdvanceTick_t);
INST_EVENT_OPS(EventServerPostAdvanceTick_t);
INST_EVENT_OPS(EventClientAdvanceTick_t);
INST_EVENT_OPS(EventClientPostAdvanceTick_t);
INST_EVENT_OPS(EventClientSendInput_t);
INST_EVENT_OPS(EventClientPollNetworking_t);
INST_EVENT_OPS(EventClientProcessNetworking_t);
INST_EVENT_OPS(EventClientPreSimulate_t);
INST_EVENT_OPS(EventClientSimulate_t);
INST_EVENT_OPS(EventServerPollNetworking_t);
INST_EVENT_OPS(EventServerProcessNetworking_t);
INST_EVENT_OPS(EventServerSimulate_t);
INST_EVENT_OPS(EventServerPostSimulate_t);
INST_EVENT_OPS(EventClientPostSimulate_t);
INST_EVENT_OPS(EventClientPauseSimulate_t);
INST_EVENT_OPS(EventPostDataUpdate_t);
INST_EVENT_OPS(EventPreDataUpdate_t);
INST_EVENT_OPS(EventAppShutdown_t);
