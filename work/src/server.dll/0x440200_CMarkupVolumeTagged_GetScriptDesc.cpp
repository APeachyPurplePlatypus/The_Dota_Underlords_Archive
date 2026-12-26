// src: str "Volume to add tags to the world" / "CMarkupVolumeTagged" (server.dll:0x440200)
// VScript class description for CMarkupVolumeTagged (BEGIN_SCRIPTDESC block with its script-bound methods; base CBaseEntity).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_markup_volume_tagged.h"

BEGIN_SCRIPTDESC(CMarkupVolumeTagged, CBaseEntity, "Volume to add tags to the world")
    DEFINE_SCRIPTFUNC_PARAMS(HasTag, "HasTag", "Does this volume have the given tag.", "pszTagName")
END_SCRIPTDESC()
