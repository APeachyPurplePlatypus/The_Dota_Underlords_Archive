// src: str (class name strings of the class info getters that these client.dll initialisers call; each comment names both).
// Entity class registrations (source2/entity_class_init.h) whose class info getter is out of line in the shipped module: the
// getter of the class is expanded in its cache pointer's initialiser.
// Recipe: game area, 14.29.30148 valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/entity_class_init.h"

class C_BaseEntity;
class C_BaseFlex;
class C_BaseModelEntity;

namespace ClientEntityClassInit {

using namespace EntityClassInit;

DECLARE_ENTITY_CLASS_INFO(C_BaseClientUIEntity); // client.dll:0x74150
DECLARE_ENTITY_CLASS(C_BaseClientUIEntity);
IMPLEMENT_ENTITY_CLASS(C_BaseClientUIEntity, C_BaseModelEntity); // client.dll:0x1340

DECLARE_ENTITY_CLASS_INFO(C_Sprite); // client.dll:0x29e3a0
DECLARE_ENTITY_CLASS(C_Sprite);
IMPLEMENT_ENTITY_CLASS(C_Sprite, C_BaseModelEntity); // client.dll:0x262d0

DECLARE_ENTITY_CLASS_INFO(C_BaseFlex); // client.dll:0x2fbfa0
DECLARE_ENTITY_CLASS(C_BaseFlex);
IMPLEMENT_ENTITY_CLASS(C_BaseFlex, C_BaseFlex); // client.dll:0x29bf0

DECLARE_ENTITY_CLASS_INFO(C_BaseToggle); // client.dll:0x290930
DECLARE_ENTITY_CLASS(C_BaseToggle);
IMPLEMENT_ENTITY_CLASS(C_BaseToggle, C_BaseModelEntity); // client.dll:0x29f00

DECLARE_ENTITY_CLASS_INFO(C_FuncBrush); // client.dll:0x304c80
DECLARE_ENTITY_CLASS(C_FuncBrush);
IMPLEMENT_ENTITY_CLASS(C_FuncBrush, C_BaseModelEntity); // client.dll:0x2abb0

DECLARE_ENTITY_CLASS_INFO(C_Breakable); // client.dll:0x3059a0
DECLARE_ENTITY_CLASS(C_Breakable);
IMPLEMENT_ENTITY_CLASS(C_Breakable, C_BaseModelEntity); // client.dll:0x2b340

DECLARE_ENTITY_CLASS_INFO(C_GenericFlexCycler); // client.dll:0x30e730
DECLARE_ENTITY_CLASS(C_GenericFlexCycler);
IMPLEMENT_ENTITY_CLASS(C_GenericFlexCycler, C_BaseFlex); // client.dll:0x2c9d0

DECLARE_ENTITY_CLASS_INFO(CInfoDynamicShadowHint); // client.dll:0x3131b0
DECLARE_ENTITY_CLASS(CInfoDynamicShadowHint);
IMPLEMENT_ENTITY_CLASS(CInfoDynamicShadowHint, C_BaseEntity); // client.dll:0x2d5b0

DECLARE_ENTITY_CLASS_INFO(C_SoundOpvarSetAABBEntity); // client.dll:0x896fa0
DECLARE_ENTITY_CLASS(C_SoundOpvarSetAABBEntity);
IMPLEMENT_ENTITY_CLASS(C_SoundOpvarSetAABBEntity, C_BaseEntity); // client.dll:0x55f20

DECLARE_ENTITY_CLASS_INFO(C_EconWearable); // client.dll:0x61c3a0
DECLARE_ENTITY_CLASS(C_EconWearable);
IMPLEMENT_ENTITY_CLASS(C_EconWearable, C_BaseFlex); // client.dll:0x5fb50

} // namespace ClientEntityClassInit
