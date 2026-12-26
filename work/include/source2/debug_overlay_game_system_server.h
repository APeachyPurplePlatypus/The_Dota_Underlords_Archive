#pragma once

#include "entity_common.h"

// src: RTTI - server.dll 0xedf0c0. The server interface has four slots,
// unlike the longer client interface in debug_visualizer.h.
class IDebugVisualizer {
public:
    virtual ~IDebugVisualizer() {}
    virtual void SetEnabled(const void* pContext, bool bEnabled) = 0;
    virtual void OnSetActiveOverlays(const void* pUnused, const void* pContext, float flDuration) = 0;
    virtual void SetTimeRange(float flStart, float flEnd) = 0;
};

// src: RTTI - server.dll 0xedf098. Console message callbacks 0x711220..0x711330.
struct ColorRGBA_t;
class IConsoleDisplayFunc {
public:
    virtual void ColorPrint(const ColorRGBA_t& color, const char* pText) = 0;
    virtual void Print(const char* pText) = 0;
    virtual void DPrint(const char* pText) = 0;
    virtual void v03() = 0;
};

class IDebugOverlaySystem;

// src: RTTI - server.dll 0xedf0e8, secondary bases at +0x10 and +0x18.
class CDebugOverlayGameSystem : public CAutoGameSystem, public IDebugVisualizer, public IConsoleDisplayFunc {
public:
    CDebugOverlayGameSystem()
    {
        m_pChannel = nullptr;
        m_pOverlay = nullptr;
        m_pContext = nullptr;
    }

    ~CDebugOverlayGameSystem() override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void GameDeactivate(const EventGameDeactivate_t& msg) override;
    // Slot 35 at 0xedf200 points to 0x7111c0.
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v37() override;
    void SetEnabled(const void* pContext, bool bEnabled) override;
    void OnSetActiveOverlays(const void* pUnused, const void* pContext, float flDuration) override;
    void SetTimeRange(float flStart, float flEnd) override;
    void ColorPrint(const ColorRGBA_t& color, const char* pText) override;
    void Print(const char* pText) override;
    void DPrint(const char* pText) override;
    void v03() override;

private:
    // src: guess - 0x7113a0 acquires the overlay and context, 0x711510 releases them.
    uint64_t m_unk20;
    IDebugOverlaySystem* m_pOverlay;
    void* m_pChannel;
    void* m_pContext;
    bool m_bOverlayEnabled = true; // 0x7115e0
    bool m_bEnabled = false;       // 0x7115a0
};
static_assert(sizeof(CDebugOverlayGameSystem) == 0x48, "server debug overlay size");
