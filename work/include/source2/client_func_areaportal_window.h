#pragma once
// src: RTTI .?AVC_FuncAreaPortalWindow@@; schema (C_FuncAreaPortalWindow sizeof 0x700, 4 fields); inline constructor in the
//      schema class ops client.dll:0x7f6ea0.
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class C_FuncAreaPortalWindow : public C_BaseModelEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    float m_flFadeStartDist = 0.0f;      // +0x06e8
    float m_flFadeDist = 0.0f;           // +0x06ec
    float m_flTranslucencyLimit = 0.0f;  // +0x06f0
    int64_t m_iBackgroundModelIndex = 0; // +0x06f8 (guess: 8-byte store of 0; Source SDK int m_iBackgroundModelIndex)
};
static_assert(offsetof(C_FuncAreaPortalWindow, m_flFadeStartDist) == 0x6e8, "C_FuncAreaPortalWindow::m_flFadeStartDist");
static_assert(offsetof(C_FuncAreaPortalWindow, m_iBackgroundModelIndex) == 0x6f8, "C_FuncAreaPortalWindow::m_iBackgroundModelIndex");
static_assert(sizeof(C_FuncAreaPortalWindow) == 0x700, "C_FuncAreaPortalWindow size");
