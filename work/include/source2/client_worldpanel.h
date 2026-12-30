#pragma once
// src: RTTI (.?AVCPanoramaWorldPanel@@, .?AVCBaseWorldPanel@@ in client.dll)
// Canonical Source 2 CPanoramaWorldPanel header.

#include <stddef.h>
#include <stdint.h>

#include "tier1/utlmap.h"
#include "resource_strong_handle.h"

class CSceneObject;

namespace panorama {
class CPanel2D;
class IUIPanel;
}

extern bool* GetWorldPanelReadyFlag(); // src: client.dll:0x0766c0

// Two floats copied one by one (guess: name; the shape of the SDK Vector2D).
class WorldPanelVec2_t {
public:
    WorldPanelVec2_t() {}
    WorldPanelVec2_t& operator=(const WorldPanelVec2_t& src) {
        x = src.x;
        y = src.y;
        return *this;
    }
    float x;
    float y;
};

extern const WorldPanelVec2_t g_vecInvalidPanelPosition; // src: client.dll:0x111d058 guess: name

// guess: names and field meanings; per-slot states kept by the two maps (values from the inlined constructors in
// client.dll:0x7bb90, the pointer capture fields from DispatchButton 0x7b2d3..0x7b301).
struct WorldPanelButtonState_t {
    bool m_bDown = false;                                      // +0x00
    bool m_bWasDown = false;                                   // +0x01
    bool m_bHandled = false;                                   // +0x02
    int32_t m_nCount = 0;                                      // +0x04
    WorldPanelVec2_t m_vecPosition = g_vecInvalidPanelPosition; // +0x08
    float m_flTime = 0.0f;                                     // +0x10
};
static_assert(sizeof(WorldPanelButtonState_t) == 0x14, "WorldPanelButtonState_t size");

struct WorldPanelPointerState_t {
    void* m_pField00 = nullptr;                                        // +0x00
    void* m_pField08 = nullptr;                                        // +0x08
    panorama::IUIPanel* m_pTouchPanel = nullptr;                       // +0x10
    void* m_pCapture = nullptr;                                        // +0x18
    WorldPanelVec2_t m_vecCapturePosition = g_vecInvalidPanelPosition; // +0x20
};
static_assert(sizeof(WorldPanelPointerState_t) == 0x28, "WorldPanelPointerState_t size");

typedef CUtlMap<int32_t, WorldPanelButtonState_t> WorldPanelButtonMap_t;
typedef CUtlMap<int32_t, WorldPanelPointerState_t> WorldPanelPointerMap_t;
template <> WorldPanelButtonMap_t::CTree::~CUtlRBTree();  // src: client.dll:0x087430
template <> WorldPanelPointerMap_t::CTree::~CUtlRBTree(); // src: client.dll:0x0876a0
static_assert(sizeof(WorldPanelPointerMap_t) == 0x28, "WorldPanelPointerMap_t size");

// The out-of-line CUtlRBTree::Insert instantiations of the two maps (the tree is the map's only member).
uint16_t WorldPanelMapInsert(WorldPanelButtonMap_t* pMap, const WorldPanelButtonMap_t::Node_t& node);   // src: client.dll:0x087530
uint16_t WorldPanelMapInsert(WorldPanelPointerMap_t* pMap, const WorldPanelPointerMap_t::Node_t& node); // src: client.dll:0x0877a0

// SDK CUtlMap::Insert(key): a node with a default element (utlmap.h does not declare it yet).
template <class Map>
inline uint16_t WorldPanelMapInsertKey(Map& map, const typename Map::KeyType_t& key) {
    typename Map::Node_t node;
    node.key = key;
    return WorldPanelMapInsert(&map, node);
}

// src: guess - owns the scene object released after the button map at client.dll:0x077aeb.
struct WorldPanelSceneObjectHandle {
    ~WorldPanelSceneObjectHandle();
    CSceneObject* m_pSceneObject;
};

class CBaseWorldPanel {
public:
    virtual ~CBaseWorldPanel();
    void Unregister(); // src: client.dll:0x075550 guess: removes this panel from the active list

    // src: guess - slot 16 constructs a keyed input record (client.dll:0x076800).
    void AddInputState(int32_t slot);
    WorldPanelButtonState_t& GetButtonState(int32_t nSlot); // src: client.dll:0x0766c0; guess: name

    bool m_bActive;               // +0x08
    bool m_bDisabled;             // +0x09
    uint8_t m_OpaqueHead[0x66];   // +0x0a..+0x70 // RULE-EXCEPTION: filler-member, opaque CBaseWorldPanel fields before m_hTexture (+0x70)
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTexture; // +0x70 guess: resource type
    WorldPanelSceneObjectHandle m_hSceneObject; // +0x78
    WorldPanelButtonMap_t m_ButtonStates; // +0x80 guess: name
    int32_t m_nOwnerSlot;         // +0xa8
    bool m_bAutoOwner;            // +0xac guess: name (set to 1 in client.dll:0x07ade8)
};
static_assert(offsetof(CBaseWorldPanel, m_bActive) == 0x08, "CBaseWorldPanel::m_bActive");
static_assert(offsetof(CBaseWorldPanel, m_nOwnerSlot) == 0xa8, "CBaseWorldPanel::m_nOwnerSlot");
static_assert(offsetof(CBaseWorldPanel, m_bAutoOwner) == 0xac, "CBaseWorldPanel::m_bAutoOwner");

// guess: names. The input event a world panel forwards for a tracked controller pose (built in client.dll:0x7b3c0, 0x07ad90).
struct WorldPanelPointerEvent_t {
    WorldPanelPointerEvent_t() {}
    int32_t m_nCode;           // +0x00 (15 in OnPointerEvent, 10 in OnPointerHover, 4/5 in DispatchButton)
    uint32_t m_nReserved04;    // +0x04
    uint8_t m_nSource;         // +0x08 (3 here and in DispatchButton 0x7b31a)
    bool m_bAnalog;            // +0x09
    uint16_t m_nReserved0A;    // +0x0a
    int32_t m_nButtons;        // +0x0c
    union {
        struct {
            bool m_bTouched;                // +0x10
            uint8_t m_nReserved11[3];       // +0x11
            float m_flValue;                // +0x14
            WorldPanelVec2_t m_vecPosition; // +0x18
            WorldPanelVec2_t m_vecDelta;    // +0x20
        };
        struct {
            int32_t m_nMouseFlags;          // +0x10
            bool m_bMouseShift;             // +0x14
            int32_t m_nMouseWheel;          // +0x18
            float m_flMouseX;               // +0x1c
            float m_flMouseY;               // +0x20
        };
    };
    uint64_t m_nReserved28[2];      // +0x28 guess: extent (the shipped frames reserve 0x38..0x40 bytes for the event)
};
static_assert(offsetof(WorldPanelPointerEvent_t, m_vecDelta) == 0x20, "WorldPanelPointerEvent_t::m_vecDelta");
static_assert(offsetof(WorldPanelPointerEvent_t, m_flMouseX) == 0x1c, "WorldPanelPointerEvent_t::m_flMouseX");
static_assert(offsetof(WorldPanelPointerEvent_t, m_flMouseY) == 0x20, "WorldPanelPointerEvent_t::m_flMouseY");
static_assert(sizeof(WorldPanelPointerEvent_t) == 0x38, "WorldPanelPointerEvent_t size");

// guess: names; the window at +0x118 and the input sink its slot 5 returns.
class IWorldPanelInputSink {
public:
    virtual void OnInputEvent(const WorldPanelPointerEvent_t& event, bool bHandle); // slot 0 (+0x00)
};

class IWorldPanelWindow {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Destroy(); // slot 4 (+0x20) guess: name
    virtual IWorldPanelInputSink* GetInputSink(); // slot 5 (+0x28)
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual uint32_t GetWidth();  // slot 11 (+0x58) guess: name (client.dll:0x07ae99, 0x07b329)
    virtual uint32_t GetHeight(); // slot 12 (+0x60) guess: name (client.dll:0x07aec5, 0x07b355)
    virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37();
    // guess: names. client.dll:0x77fa2 sets "FocusOnEnable" with slot 38, 0x77fc4 takes it away with slot 39; 0x7a000 does the same
    // with the names of the controllers.
    virtual void AddClass(const char* pszClass);    // slot 38 (+0x130)
    virtual void RemoveClass(const char* pszClass); // slot 39 (+0x138)
};

class CPanoramaWorldPanel : public CBaseWorldPanel {
public:
    ~CPanoramaWorldPanel() override;
    virtual void SetVisible(bool bVisible); // slot 1 (+0x08): client.dll:0x7ba30, passed on to the window; guess: name
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual uint32_t GetWidth();  // slot 11 (+0x58) guess: name (client.dll:0x07ae99, 0x07b329)
    virtual uint32_t GetHeight(); // slot 12 (+0x60) guess: name (client.dll:0x07aec5, 0x07b355)
    virtual void v13(); virtual void v14(); virtual void v15();
    virtual void InitSlotState(int32_t nSlot); // slot 16 (+0x80): client.dll:0x7bb90 guess: name
    uint8_t m_OpaqueB0[0x40];     // +0xb0..+0xf0 // RULE-EXCEPTION: filler-member, opaque panel state before m_PointerStates (+0xf0)
    WorldPanelPointerMap_t m_PointerStates; // +0xf0 guess: name
    IWorldPanelWindow* m_pWindow; // +0x118 guess: name
    panorama::CPanel2D* m_pPanelRoot; // +0x120 guess: name (client.dll:0x07adf5 -> UIPanel() -> SetAttribute("OwnerContext", nSlot); was C_PointClientUIWorldPanel::m_pWorldPanelRoot at +0x880)

    void DispatchButton(int32_t nSlot, int32_t nButton, int32_t nDown); // src: client.dll:0x07b260

    void OnButtonEventA(int32_t nSlot, int32_t nState);
    void OnButtonEventB(int32_t nSlot, int32_t nState);
    WorldPanelPointerState_t& GetPointerState(int32_t nSlot);  // src: client.dll:0x7ba50 guess: name
    void UpdateControllerClass();                              // src: client.dll:0x7a000 guess: name
    // vtable slot 7: client.dll:0x07ad90 guess: name
    void OnPointerHover(int32_t nSlot);
    // vtable slot 8: client.dll:0x07af30 guess: name
    void OnPointerUnhover(int32_t nSlot);
    // vtable slot 9: client.dll:0x7b3c0 guess: names of the method and its parameters
    void OnPointerEvent(int32_t nSlot, int32_t nButtons, bool bTouched, float flValue, const WorldPanelVec2_t& vecPosition,
                        float flUnused, const WorldPanelVec2_t& vecDelta);
};
static_assert(offsetof(CPanoramaWorldPanel, m_pWindow) == 0x118, "CPanoramaWorldPanel::m_pWindow");
static_assert(offsetof(CPanoramaWorldPanel, m_pPanelRoot) == 0x120, "CPanoramaWorldPanel::m_pPanelRoot");
