// src: str "CAI_ChangeHintGroup" (datamap_t class name), str member / map names below; FUN_97d040
// server.dll 0x97d040 (809 B): data-description initializer of CAI_ChangeHintGroup (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CAI_ChangeHintGroup : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputActivate(inputdata_t& inputdata); // src: server.dll:0x97d370
};

datamap_t CAI_ChangeHintGroup::m_DataMap = { nullptr, 0, "CAI_ChangeHintGroup", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CAI_ChangeHintGroup>(CAI_ChangeHintGroup*) {
    typedef CAI_ChangeHintGroup classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iSearchType", 0x440, 1, DataDescFlags(6), "SearchType", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_strSearchName", 0x448, 1, DataDescFlags(6), "SearchName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_strNewHintGroup", 0x450, 1, DataDescFlags(6), "NewHintGroup", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRadius", 0x458, 1, DataDescFlags(6), "Radius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHintGroupNavLimiting", 0x45c, 1, DataDescFlags(6), "hintlimiting", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputActivate", 0, 1, 8, "Activate", nullptr, static_cast<inputfunc_t>(&CAI_ChangeHintGroup::InputActivate), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
