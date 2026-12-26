// src: str "CGameWeaponManager" (datamap_t class name), str member / map names below; FUN_863cf0
// server.dll 0x863cf0 (1236 B): data-description initializer of CGameWeaponManager (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 9 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

#include "include/w170_utlvector_dataops.h"
// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CGameWeaponManager : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void Think(); // src: server.dll:0x2098dc (function-table entry; guess: no-argument think signature)
    void InputSetMaxPieces(inputdata_t& inputdata); // src: server.dll:0x864940
    void InputSetAmmoModifier(inputdata_t& inputdata); // src: server.dll:0x3d0cc0
};

datamap_t CGameWeaponManager::m_DataMap = { nullptr, 0, "CGameWeaponManager", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CGameWeaponManager>(CGameWeaponManager*) {
    typedef CGameWeaponManager classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszWeaponName", 0x440, 1, DataDescFlags(6), "weaponname", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iMaxPieces", 0x450, 1, DataDescFlags(6), "maxpieces", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAmmoMod", 0x454, 1, DataDescFlags(6), "ammomod", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bExpectingWeapon", 0x458, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CGameWeaponManager", "Think"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CGameWeaponManager::Think)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetMaxPieces", 0, 1, 8, "SetMaxPieces", nullptr, static_cast<inputfunc_t>(&CGameWeaponManager::InputSetMaxPieces), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetAmmoModifier", 0, 1, 8, "SetAmmoModifier", nullptr, static_cast<inputfunc_t>(&CGameWeaponManager::InputSetAmmoModifier), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_ManagedNonWeapons", 0x460, 1, 2, nullptr, CUtlVectorDataopsInstantiator<13>::GetDataOps(static_cast<CUtlVector<CHandle<CBaseEntity>, CUtlMemory<CHandle<CBaseEntity>, int>>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_pWeaponClass", 0x448, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
