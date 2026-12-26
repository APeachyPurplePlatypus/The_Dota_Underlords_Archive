// src: server.dll:0xa024c0, INavObstacle slot 0 at CFuncNavObstruction +0x638.
// QueryEntIndex (0xb18d20) returns the address of the signed entity index.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_func_nav_obstruction.h"

int64_t CFuncNavObstruction::GetNavObstacleEntIndex() {
    int32_t nEntIndex;
    return *QueryEntIndex(&nEntIndex);
}
