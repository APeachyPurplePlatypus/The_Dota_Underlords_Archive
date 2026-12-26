// src: str "Time Of Day Static Key Values" / "CTimeOfDayStaticKeyValues" (server.dll:0x3b95f0, 3003 B chain;
//      client.dll:0x278a90 is the same function)
// VScript class description for CTimeOfDayStaticKeyValues: root description with eight bound lookups.
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/utility_scalar_dtors.h"

BEGIN_SCRIPTDESC_ROOT(CTimeOfDayStaticKeyValues, "Time Of Day Static Key Values")
    DEFINE_SCRIPTFUNC(GetFloat, "Lookup static float data for this key")
    DEFINE_SCRIPTFUNC(GetBoolean, "Lookup static boolean data for this key")
    DEFINE_SCRIPTFUNC(GetInt, "Lookup static int data for this key")
    DEFINE_SCRIPTFUNC(GetNumber, "Lookup static number data for this key")
    DEFINE_SCRIPTFUNC(GetColor, "Lookup static color data for this key")
    DEFINE_SCRIPTFUNC(GetVector, "Lookup static vector data for this key")
    DEFINE_SCRIPTFUNC(GetAngle, "Lookup static angle data for this key")
    DEFINE_SCRIPTFUNC(GetString, "Lookup static string data for this key")
END_SCRIPTDESC()
