// src: str "CGameGibManager" (datamap_t class name), str member / map names below; FUN_6e50f0
// server.dll 0x6e50f0 (682 B): data-description initializer of CGameGibManager (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 7 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CGameGibManager : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetMaxPieces(inputdata_t& inputdata); // src: server.dll:0x6e54c0
    void InputSetMaxPiecesDX8(inputdata_t& inputdata); // src: server.dll:0x6e5510
};

datamap_t CGameGibManager::m_DataMap = { nullptr, 0, "CGameGibManager", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CGameGibManager>(CGameGibManager*) {
    typedef CGameGibManager classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_iCurrentMaxPieces", 0x46c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_iLastFrame", 0x474, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iMaxPieces", 0x470, 1, DataDescFlags(6), "maxpieces", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAllowNewGibs", 0x468, 1, DataDescFlags(6), "allownewgibs", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetMaxPieces", 0, 1, 8, "SetMaxPieces", nullptr, static_cast<inputfunc_t>(&CGameGibManager::InputSetMaxPieces), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetMaxPiecesDX8", 0, 1, 8, "SetMaxPiecesDX8", nullptr, static_cast<inputfunc_t>(&CGameGibManager::InputSetMaxPiecesDX8), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_LRU", 0x440, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
