#pragma once
// src: RTTI .?AVC_PointHintUIButtonHighlightModel@@; schema (sizeof 0x898, no fields); inline constructor in the schema
//      class ops client.dll:0x86520 (sets bit 0 of m_nSceneObjectOverrideFlags).
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class C_PointHintUIButtonHighlightModel : public C_BaseAnimating {
public:
    C_PointHintUIButtonHighlightModel() { m_nSceneObjectOverrideFlags |= 1; }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};
static_assert(sizeof(C_PointHintUIButtonHighlightModel) == 0x898, "C_PointHintUIButtonHighlightModel size");
