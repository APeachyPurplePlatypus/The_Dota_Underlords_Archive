// src: str "Time Of Day Entity" / "C_EnvTimeOfDay2" (client.dll:0x27c390, 923 B chain)
// VScript class description for C_EnvTimeOfDay2; base description getter client.dll:0x2fdfc0 (C_BaseEntity).
// C_BaseEntity has several bases, so the bound member function pointers take the two-word conversion path.
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/client_env_time_of_day2.h"

BEGIN_SCRIPTDESC(C_EnvTimeOfDay2, C_BaseEntity, "Time Of Day Entity")
    DEFINE_SCRIPTFUNC(GetFloat, "Lookup dynamic time-of-day float value")
    DEFINE_SCRIPTFUNC(GetVector, "Lookup dynamic time-of-day vector value")
END_SCRIPTDESC()
