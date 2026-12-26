#pragma once
// src: RTTI (.?AVCPointWorldTextPreviewer@@ in client.dll:0x87dc30)
#include "tool_object_factory.h"
#include "color.h"

#include <stddef.h>
#include <stdint.h>

extern void* PointWorldText_CreateSceneObj(void* pWorld, void* pDesc);       // src: client.dll:0x87c7a0
extern void PointWorldText_InitSceneObj(void* pObj, void* pEnt, bool bFlag); // src: client.dll:0x87cf00

// src: guess - descriptor fields from client.dll:0x87c7a0, preview key reads at 0x87d3e0 and C_PointWorldText schema.
struct PointWorldTextDesc {
    bool m_bFullbright;
    char m_messageText[512];
    float m_flWorldUnitsPerPx;
    Color m_Color;
    int32_t m_nFont; // +0x20c, font_name lookup at 0x87d64f
    int32_t m_nJustifyHorizontal;
    int32_t m_nJustifyVertical;
    int32_t m_nReorientMode;
    float m_flDepthOffset;
};

class CPointWorldTextPreviewer : public IToolObject {
public:
    explicit CPointWorldTextPreviewer(void* pEntity) {
        m_DescData14.m_Color = Color(255, 255, 255, 255);
        m_pEntity = pEntity;
        m_bFlag10 = true;
        m_DescData14.m_bFullbright = false;
        m_DescData14.m_messageText[0] = 0;
        m_DescData14.m_flWorldUnitsPerPx = 1.0f;
        m_DescData14.m_flDepthOffset = 0.125f;
        m_DescData14.m_nFont = 0;
        m_DescData14.m_nJustifyHorizontal = 0;
        m_DescData14.m_nJustifyVertical = 0;
        m_DescData14.m_nReorientMode = 0;
    }
    bool m_bFlag10;
    PointWorldTextDesc m_DescData14;

    void* CreatePreview(void* pEnt, void* pWorld); // src: client.dll:0x87dc30
};
static_assert(offsetof(CPointWorldTextPreviewer, m_bFlag10) == 0x10, "m_bFlag10");
static_assert(offsetof(CPointWorldTextPreviewer, m_DescData14) == 0x14, "m_DescData14");
static_assert(sizeof(CPointWorldTextPreviewer) == 0x238, "previewer size");
