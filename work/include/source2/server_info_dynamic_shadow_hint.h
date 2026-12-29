#pragma once
// src: RTTI (.?AVCInfoDynamicShadowHintBox@@ in server.dll);
//      schema (work/schemas/server.dll_schemas.h: CInfoDynamicShadowHintBox sizeof 0x470, base CInfoDynamicShadowHint;
//      m_vBoxMins +0x458, m_vBoxMaxs +0x464).
// Canonical Source 2 server CInfoDynamicShadowHintBox header (reads server_entities.h read-only).

#include <stddef.h>
#include "server_entities.h"

class CInfoDynamicShadowHintBox : public CInfoDynamicShadowHint {
public:
    // src: RTTI CInfoDynamicShadowHintBox slot 210 (server.dll:0x0aaaf0, 253 B); guess: name
    virtual bool IsPointInBox(const Vector& vPos) const;

    Vector m_vBoxMins; // +0x458
    Vector m_vBoxMaxs; // +0x464
};
static_assert(offsetof(CInfoDynamicShadowHintBox, m_vBoxMins) == 0x458, "CInfoDynamicShadowHintBox::m_vBoxMins");
static_assert(offsetof(CInfoDynamicShadowHintBox, m_vBoxMaxs) == 0x464, "CInfoDynamicShadowHintBox::m_vBoxMaxs");
static_assert(sizeof(CInfoDynamicShadowHintBox) == 0x470, "CInfoDynamicShadowHintBox size");
