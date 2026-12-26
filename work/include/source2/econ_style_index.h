#pragma once
// src: public TF2 econ_item_constants.h style_index_t (a plain byte there); hidden-pointer return server.dll:0x9c7ea0.
#include <stdint.h>

// Style index of an item, 0xff = none. A class with a constructor: it is returned through a hidden pointer (server.dll:0x9c7ea0).
struct style_index_t {
    style_index_t(uint8_t unStyle = 0xff) : m_unStyle(unStyle) {}
    operator uint8_t() const { return m_unStyle; }
    uint8_t m_unStyle;
};

extern const style_index_t INVALID_STYLE_INDEX; // server.dll:0x11fa9d8 public TF2 name
