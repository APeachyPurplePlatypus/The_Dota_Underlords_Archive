// src: called for the optimized map of a data map before its memory goes back to the pool (client.dll:0x31b7ff); public Source SDK
//      datamap.h optimized_datamap_t (two datamapinfo_t, here followed by the custom fields)
#include "source2/predictioncopy.h"

// client.dll:0x3244d0 (256 B)
optimized_datamap_t::~optimized_datamap_t() {
}
