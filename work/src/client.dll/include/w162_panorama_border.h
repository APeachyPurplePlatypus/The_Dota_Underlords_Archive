#pragma once

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/panorama_style_border.h"
#include "w162_fmtstr.h"

namespace panorama {

// Style value -> text helpers (names unknown).
extern void FUN_00b337d0(CFmtStr1024* pOut, const CStyleLength& len); // src: client.dll:0xb337d0
extern void FUN_00b325a0(CFmtStr1024* pOut, CStyleColor color);       // src: client.dll:0xb325a0

} // namespace panorama
