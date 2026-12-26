// src: RTTI CEnvSpark; str "InputToggleSpark", "ToggleSpark" (datadesc at server.dll:0x834a65); Source SDK env_spark.cpp
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w165_env_spark.h"

// server.dll:0x8355b0
void CEnvSpark::InputToggleSpark(inputdata_t& inputdata) {
    if (GetNextThink() == TICK_NEVER_THINK)
        StartSpark();
    else
        StopSpark();
}
