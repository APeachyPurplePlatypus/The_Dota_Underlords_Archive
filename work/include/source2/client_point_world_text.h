#pragma once
// src: RTTI (.?AVC_PointWorldText@@, .?AVC_BaseModelEntity@@ in client.dll:0x87b700)
//      schema (work/schemas/client.dll.json C_PointWorldText sizeof 2400, 12 fields)
// Canonical Source 2 C_PointWorldText header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
void operator delete(void* pMem, size_t nSize) noexcept;
#include "client_entities.h"
#include "interfaces/iscenesystem.h"

struct CWorldTextSceneObjHandle {
    CSceneObject* m_pObj; // +0x00

    ~CWorldTextSceneObjHandle() {
        CSceneObject* p = m_pObj;
        m_pObj = nullptr;
        if (p) {
            g_pSceneSystem->DeleteSceneObject(p);
        }
    }
};
static_assert(sizeof(CWorldTextSceneObjHandle) == 0x08, "CWorldTextSceneObjHandle size");

class C_PointWorldText : public C_BaseModelEntity {
public:
    // src: script binding name "SetMessage" in the class description builder client.dll:0x87dea0
    void SetMessage(const char* pMessage); // client.dll:0x87b8c0
    // src: datadesc input names "InputSetMessage" and "InputSetIntMessage"
    void InputSetMessage(struct inputdata_t& inputdata);    // client.dll:0x87b7c0
    void InputSetIntMessage(struct inputdata_t& inputdata); // client.dll:0x87b830

    uint64_t m_nModelPointPad6E8;             // +0x6e8
    bool m_bForceRecreateNextUpdate;          // +0x6f0
    CWorldTextSceneObjHandle m_hSceneObject;  // +0x6f8
    char m_messageText[512];                  // +0x700..+0x900
    char m_FontName[64];                      // +0x900..+0x940
    bool m_bEnabled;                          // +0x940
    bool m_bFullbright;                       // +0x941
    float m_flWorldUnitsPerPx;                // +0x944
    float m_flFontSize;                       // +0x948
    float m_flDepthOffset;                    // +0x94c
    uint32_t m_Color;                         // +0x950
    int32_t m_nJustifyHorizontal;             // +0x954
    int32_t m_nJustifyVertical;               // +0x958
    int32_t m_nReorientMode;                  // +0x95c
};
static_assert(offsetof(C_PointWorldText, m_bForceRecreateNextUpdate) == 0x6f0, "m_bForceRecreateNextUpdate");
static_assert(offsetof(C_PointWorldText, m_hSceneObject) == 0x6f8, "m_hSceneObject");
static_assert(offsetof(C_PointWorldText, m_messageText) == 0x700, "m_messageText");
static_assert(offsetof(C_PointWorldText, m_FontName) == 0x900, "m_FontName");
static_assert(offsetof(C_PointWorldText, m_bEnabled) == 0x940, "m_bEnabled");
static_assert(offsetof(C_PointWorldText, m_Color) == 0x950, "m_Color");
static_assert(sizeof(C_PointWorldText) == 2400, "C_PointWorldText size");
