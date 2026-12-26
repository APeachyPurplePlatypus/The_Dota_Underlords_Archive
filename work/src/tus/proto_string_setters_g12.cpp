// src: real generated work/protos/gen/*.pb.h protobuf string setters (`342 B` paired server+client Track B band);
//      - CAttribute_String::set_value(const char*)              [econ_gcmessages.pb.h]      -> server:0x423080, client:0x196fc0 (called by CSchemaAttributeType_String)
//      - ToolEvent_GetEntityInfoResult::set_cppclass(const char*)  [gametoolevents.pb.h]    -> server:0x75cbd0, client:0x737160 (called by server:0x75e4d7 / client:0x7387b7)
//      - ToolEvent_GetEntityInfoResult::set_classname(const char*) [gametoolevents.pb.h]    -> server:0x75cd30, client:0x7372c0 (called by server:0x75e4d7 / client:0x7387b7)
//      - ToolEvent_GetEntityInfoResult::set_name(const char*)      [gametoolevents.pb.h]    -> server:0x75ce90, client:0x737420 (called by server:0x75e4d7 / client:0x7387b7)
//      - CUserMessageVGUIMenu::set_name(const char*)               [usermessages.pb.h]      -> server:0x90a7b0 (called by CBasePlayer server:0x8e2be0)
//      - CSODACParty_TeamInfo::set_team_name(const char*)          [dac_gcmessages_common.pb.h] -> client:0x196e60 (called by client:0x1a68d0)
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include", "/Iwork/protos/gen"], zero /d2.

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

#include "econ_gcmessages.pb.h"
#include "gametoolevents.pb.h"
#include "usermessages.pb.h"
#include "dac_gcmessages_common.pb.h"

// Emit out-of-line COMDAT definitions of the six generated inline protobuf string setters
// via constant member-function pointers (zero .CRT$XCU dynamic init, zero synthetic wrappers).
extern void (CAttribute_String::* const kAttrStringSetValue)(const char*) = &CAttribute_String::set_value;
extern void (ToolEvent_GetEntityInfoResult::* const kEntityInfoSetCppClass)(const char*) = &ToolEvent_GetEntityInfoResult::set_cppclass;
extern void (ToolEvent_GetEntityInfoResult::* const kEntityInfoSetClassName)(const char*) = &ToolEvent_GetEntityInfoResult::set_classname;
extern void (ToolEvent_GetEntityInfoResult::* const kEntityInfoSetName)(const char*) = &ToolEvent_GetEntityInfoResult::set_name;
extern void (CUserMessageVGUIMenu::* const kVGuiMenuSetName)(const char*) = &CUserMessageVGUIMenu::set_name;
extern void (CSODACParty_TeamInfo::* const kPartyTeamInfoSetTeamName)(const char*) = &CSODACParty_TeamInfo::set_team_name;
