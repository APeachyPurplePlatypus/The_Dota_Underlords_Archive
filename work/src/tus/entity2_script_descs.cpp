// VScript class descriptions of the entity library's script helper objects (client.dll 0xa6ccc0 / 0xa6d230,
// server.dll 0xb3b510 / 0xb3ba80; static-library range, tier1 area recipe).
// src: str "Container to hold keyvalues published to spawn functions in script" / "CScriptKeyValues",
//      str "Container to hold context published to precache functions in script" / "CScriptPrecacheContext"
// The third description of this group (CScriptNativeOutputs, client.dll:0xa6cec0 / server.dll:0xb3b710) is not
// in this file yet.
// The library calls the module's out-of-line operator new and keeps each description pointer in a variable with
// external linkage (see vscript/ivscript.h).
#define SOURCE2_NO_GLOBAL_NEW
#define VSCRIPT_DESC_GLOBAL_POINTER
#include "../../include/source2/vscript/ivscript.h"

class CScriptKeyValues {
public:
    // src: str "GetValue" / "Reads a spawn key"; stored types: variant return, one string parameter
    ScriptVariant_t GetValue(const char* pszKey); // client.dll:0xa6edc0, server.dll:0xb3d650
};

class CScriptPrecacheContext {
public:
    // src: str "GetValue" / "Reads a spawn key", str "AddResource" / "Precaches a specific resource"
    ScriptVariant_t GetValue(const char* pszKey);  // client.dll:0xa6eef0, server.dll:0xb3d780
    void AddResource(const char* pszResource);     // client.dll:0xa6d9f0, server.dll:0xb3c240
};

BEGIN_SCRIPTDESC_ROOT(CScriptKeyValues, "Container to hold keyvalues published to spawn functions in script")
    DEFINE_SCRIPTFUNC(GetValue, "Reads a spawn key")
END_SCRIPTDESC()

BEGIN_SCRIPTDESC_ROOT(CScriptPrecacheContext, "Container to hold context published to precache functions in script")
    DEFINE_SCRIPTFUNC(GetValue, "Reads a spawn key")
    DEFINE_SCRIPTFUNC(AddResource, "Precaches a specific resource")
END_SCRIPTDESC()
