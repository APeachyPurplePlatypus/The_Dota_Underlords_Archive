#pragma once
// src: RTTI (.?AV?$_Func_impl_no_alloc@V?$reference_wrapper@V?$function@$$A6A?AW4NavSearchAreaResult_t@@AEAVCNavArea@@PEAUNavSearchAreaInfo_t@@@Z@std@@@std@@W4NavSearchAreaResult_t@@AEAVCNavArea@@PEAUNavSearchAreaInfo_t@@@std@@,
//            .?AV?$_Func_impl_no_alloc@V?$reference_wrapper@V?$function@$$A6A?AW4NavSearchPosResult_t@@AEBVVector@@AEBVCNavArea@@@Z@std@@@std@@W4NavSearchPosResult_t@@AEBVVector@@AEBVCNavArea@@@std@@);
//      disasm server.dll:0xa52020 (47 B), 0xa52100 (34 B).
// Reconstructed Source 2 header: nav_func_ref.h
// (reads real MSVC <functional> and frozen tier1/kv3.h read-only).

#include <functional>

#include "tier1/kv3.h"

class CNavArea;
struct NavSearchAreaInfo_t;

enum NavSearchPosResult_t : int {
    NAV_SEARCH_POS_STOP = 0,
    NAV_SEARCH_POS_CONTINUE = 1
};

enum NavSearchAreaResult_t : int {
    NAV_SEARCH_AREA_STOP = 0,
    NAV_SEARCH_AREA_CONTINUE = 1
};
