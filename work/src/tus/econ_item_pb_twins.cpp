// Authentic PB_INLINE 2-DLL Twin: CEconItem::BParseFromMessage (server:0x9976c0 / client:0x8e3b40, 258 B x2 = 516 B)
// src: RTTI CEconItem, CUtlBuffer (public/tier1/utlbuffer.h: Base() + TellMaxPut() @ +0x20);
//      real generated base_gcmessages.pb.cc.
// Recipe: --ltcg --toolset 14.29.30148 --profile valve
//         --flags "/Iwork/include /Ob3 /fp:fast /d2OptimizeMagicStatics-"
//         --protobuf-obj base_gcmessages@CSOEconItem
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlbuffer.h"
#include "base_gcmessages.pb.h"

void operator delete(void* p, size_t n) noexcept;

class CEconItem {
public:
    void CopyFromProto(const CSOEconItem& msg);
    bool BParseFromMessage(const void* pUnused, const CUtlBuffer* pBuf);
};

bool CEconItem::BParseFromMessage(const void* pUnused, const CUtlBuffer* pBuf)
{
    (void)pUnused;
    CSOEconItem msg;
    if (!msg.ParseFromArray(pBuf->Base(), pBuf->TellMaxPut()))
        return false;
    CopyFromProto(msg);
    return true;
}
