#pragma once

#include "panorama_types.h"
#include <stddef.h>

namespace panorama {
// src: guess - client.dll 0x115010, 0x1e1910 and 0x21bea0 iterate symbol/text pairs.
struct ParsedPanelProperty_t {
    CPanoramaSymbol m_Name;
    const char* m_pchValue;
};
static_assert(offsetof(ParsedPanelProperty_t, m_pchValue) == 8, "property text offset");
static_assert(sizeof(ParsedPanelProperty_t) == 16, "property stride");
}
