#pragma once

#include "entity_common.h"

#include "tier1/utlhashtable.h"

// src: RTTI - client.dll hierarchy 0xf38b10. The secondary table at
// 0xe531a8 has four slots, as in the server overlay class.
class IDebugVisualizer {
public:
    virtual ~IDebugVisualizer() {}
    virtual void OnUpdate(float flTime, bool bPaused) = 0;
    virtual void OnSetActiveOverlays(const void* pUnused, const void* pContext, float flDuration) = 0;
    virtual void SetTimeRange(float flStart, float flEnd) = 0;
};

// src: RTTI - client.dll 0xe53180. Console message callbacks 0x6d9510..0x6d9620.
struct ColorRGBA_t;
class IConsoleDisplayFunc {
public:
    virtual void ColorPrint(const ColorRGBA_t& color, const char* pText) = 0;
    virtual void Print(const char* pText) = 0;
    virtual void DPrint(const char* pText) = 0;
    virtual void v03() = 0;
};

class IDebugOverlay;

// src: RTTI - client.dll 0xe531d0, secondary bases at +0x10 and +0x18.
class CDebugOverlayGameSystem : public CAutoGameSystem, public IDebugVisualizer, public IConsoleDisplayFunc {
public:
    CDebugOverlayGameSystem()
    {
        m_pChannelB = nullptr;
        m_pChannelA = nullptr;
        m_pFrameTimer = nullptr;
    }

    ~CDebugOverlayGameSystem() override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void GameDeactivate(const EventGameDeactivate_t& msg) override;
    // Slot 35 at 0xe532e8 points to 0x6d9200.
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v37() override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void OnUpdate(float flTime, bool bPaused) override;
    void OnSetActiveOverlays(const void* pUnused, const void* pContext, float flDuration) override;
    void SetTimeRange(float flStart, float flEnd) override;
    void ColorPrint(const ColorRGBA_t& color, const char* pText) override;
    void Print(const char* pText) override;
    void DPrint(const char* pText) override;
    void v03() override;

private:
    uint64_t m_unk20;
    // src: guess - 0x6d9a10 looks up a 32-bit key and increments the
    // counter at +0x20 in a 36-byte table entry. 0x6d9a60 checks the count.
    // Channel pointers at entry +0x0c and +0x14 (0x6d9e4b, 0x6d9e5e).
#pragma pack(push, 4)
    struct OverlayState {
        uint32_t m_unk08;
        IDebugOverlay* m_pChannelA;
        IDebugOverlay* m_pChannelB;
        int32_t m_nScope;
        int m_nReferences;
    };
#pragma pack(pop)
    static_assert(sizeof(UtlHashtableEntry_t<uint32_t, OverlayState>) == 36, "overlay entry size");
    // src: guess - constructor defaults from 0x71d95b..0x71d970.
    struct OverlayTable : CUtlHashtable<uint32_t, OverlayState> {
        OverlayTable()
        {
            m_nCount = 0;
            m_nMinSize = 32;
            m_bSizeLocked = false;
        }
    };
    OverlayTable m_Overlays;
    // src: guess - 0x6d9690 acquires the overlay channels and context.
    IDebugOverlay* m_pChannelA;
    IDebugOverlay* m_pChannelB;
    void* m_pFrameTimer;
    bool m_bOverlayEnabled = true;
    bool m_bOverlayPaused = false;
};
static_assert(sizeof(CDebugOverlayGameSystem) == 0x68, "client debug overlay size");
