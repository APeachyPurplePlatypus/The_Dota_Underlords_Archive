// src: str "CGameUI" (datamap_t class name), str member / map names below; FUN_846a40
// server.dll 0x846a40 (3063 B): data-description initializer of CGameUI (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 25 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CGameUI : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputDeactivate(inputdata_t& inputdata); // src: server.dll:0x847640
    void InputActivate(inputdata_t& inputdata); // src: server.dll:0x847a90
};

datamap_t CGameUI::m_DataMap = { nullptr, 0, "CGameUI", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CGameUI>(CGameUI*) {
    typedef CGameUI classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFieldOfView", 0x440, 1, DataDescFlags(6), "FieldOfView", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hSaveWeapon", 0x444, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bForceUpdate", 0x718, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_player", 0x720, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nLastButtonState", 0x71c, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDeactivate", 0, 1, DataDescFlags(8), "Deactivate", nullptr, static_cast<inputfunc_t>(&CGameUI::InputDeactivate), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputActivate", 0, 1, DataDescFlags(8), "Activate", nullptr, static_cast<inputfunc_t>(&CGameUI::InputActivate), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_playerOn", 0x448, 1, DataDescFlags(0x16), "PlayerOn", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_playerOff", 0x470, 1, DataDescFlags(0x16), "PlayerOff", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pressedMoveLeft", 0x498, 1, DataDescFlags(0x16), "PressedMoveLeft", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pressedMoveRight", 0x4c0, 1, DataDescFlags(0x16), "PressedMoveRight", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pressedForward", 0x4e8, 1, DataDescFlags(0x16), "PressedForward", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pressedBack", 0x510, 1, DataDescFlags(0x16), "PressedBack", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pressedAttack", 0x538, 1, DataDescFlags(0x16), "PressedAttack", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pressedAttack2", 0x560, 1, DataDescFlags(0x16), "PressedAttack2", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_unpressedMoveLeft", 0x588, 1, DataDescFlags(0x16), "UnpressedMoveLeft", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_unpressedMoveRight", 0x5b0, 1, DataDescFlags(0x16), "UnpressedMoveRight", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_unpressedForward", 0x5d8, 1, DataDescFlags(0x16), "UnpressedForward", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_unpressedBack", 0x600, 1, DataDescFlags(0x16), "UnpressedBack", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_unpressedAttack", 0x628, 1, DataDescFlags(0x16), "UnpressedAttack", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_unpressedAttack2", 0x650, 1, DataDescFlags(0x16), "UnpressedAttack2", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_xaxis", 0x678, 1, DataDescFlags(0x16), "XAxis", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_yaxis", 0x6a0, 1, DataDescFlags(0x16), "YAxis", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_attackaxis", 0x6c8, 1, DataDescFlags(0x16), "AttackAxis", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_attack2axis", 0x6f0, 1, DataDescFlags(0x16), "Attack2Axis", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
