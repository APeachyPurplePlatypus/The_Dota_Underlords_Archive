// src: server.dll:0x43fee0. The class info getter of CMarkupVolumeWithRef, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CMarkupVolumeTagged has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CMarkupVolumeWithRef;
class CMarkupVolumeTagged;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CMarkupVolumeWithRef_DataDescMap; // src: server.dll:0x11a6f40; guess: name (the class's m_DataMap)
extern datamap_t g_CMarkupVolumeTagged_DataDescMap; // src: server.dll:0x11a6f78; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CMarkupVolume);
IMPLEMENT_ENTITY_CLASS_INFO(CMarkupVolumeTagged, CMarkupVolume, "markup_volume_tagged", "CMarkupVolumeTagged",
                            &SchemaClassBindingStorage<CMarkupVolumeTagged>::s_Binding, &g_CMarkupVolumeTagged_DataDescMap); // info server.dll:0x12ae470
DECLARE_ENTITY_CLASS_INFO(CMarkupVolumeWithRef);

EntClassInfo_t* CMarkupVolumeWithRef_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CMarkupVolumeTagged_ClassInfo> s_info("markup_volume_with_ref", "CMarkupVolumeWithRef", "CMarkupVolumeWithRef",
        &SchemaClassBindingStorage<CMarkupVolumeWithRef>::s_Binding, &g_CMarkupVolumeWithRef_DataDescMap); // server.dll:0x12ae438
    return &s_info;
}

} // namespace ServerEntityClassInit
