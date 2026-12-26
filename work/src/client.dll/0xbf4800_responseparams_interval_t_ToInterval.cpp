// src: public Source SDK responserules/response_types.h responseparams_interval_t::ToInterval
#include "source2/response_types.h"

// client.dll:0xbf4800
interval_t& responseparams_interval_t::ToInterval(interval_t& dest) const {
    dest.start = start;
    dest.range = range;
    return dest;
}
