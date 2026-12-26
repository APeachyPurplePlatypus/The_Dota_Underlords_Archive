// src: str "In-world UI panel" / "CPointClientUIWorldPanel" (server.dll:0x09f420, 1892 B chain)
// VScript class description for CPointClientUIWorldPanel; base getter server.dll:0x42eef0 (CBaseModelEntity).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_point_clientui_world_panel.h"

BEGIN_SCRIPTDESC(CPointClientUIWorldPanel, CBaseModelEntity, "In-world UI panel")
    DEFINE_SCRIPTFUNC(IsGrabbable, "Returns whether this entity is grabbable.")
    DEFINE_SCRIPTFUNC(IgnoreUserInput, "Tells the panel to ignore user input.")
    DEFINE_SCRIPTFUNC(AcceptUserInput, "Tells the panel to accept user input.")
    DEFINE_SCRIPTFUNC_PARAMS(AddCSSClasses, "AddCSSClasses", "Adds CSS class(es) to the panel", "pszClasses")
    DEFINE_SCRIPTFUNC_PARAMS(RemoveCSSClasses, "RemoveCSSClasses", "Remove CSS class(es) from the panel", "pszClasses")
END_SCRIPTDESC()
