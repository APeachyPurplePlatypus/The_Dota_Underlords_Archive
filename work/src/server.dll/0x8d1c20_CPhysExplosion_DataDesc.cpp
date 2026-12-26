// src: str "CPhysExplosion" (datamap_t class name), str member / map names below; FUN_8d1c20
// server.dll 0x8d1c20 (1165 B): data-description initializer of CPhysExplosion (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 9 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPhysExplosion : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputExplode(inputdata_t& inputdata); // src: server.dll:0x8d21d0
};

datamap_t CPhysExplosion::m_DataMap = { nullptr, 0, "CPhysExplosion", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPhysExplosion>(CPhysExplosion*) {
    typedef CPhysExplosion classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_damage", 0x444, 1, DataDescFlags(6), "magnitude", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_radius", 0x448, 1, DataDescFlags(6), "radius", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_targetEntityName", 0x450, 1, DataDescFlags(6), "targetentityname", nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flInnerRadius", 0x458, 1, DataDescFlags(6), "inner_radius", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bExplodeOnSpawn", 0x440, 1, DataDescFlags(6), "explodeonspawn", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPushScale", 0x45c, 1, DataDescFlags(6), "pushscale", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bConvertToDebrisWhenPossible", 0x460, 1, DataDescFlags(6), "ConvertToDebrisWhenPossible", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputExplode", 0, 1, DataDescFlags(8), "Explode", nullptr, static_cast<inputfunc_t>(&CPhysExplosion::InputExplode), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPushedPlayer", 0x468, 1, DataDescFlags(0x16), "OnPushedPlayer", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
