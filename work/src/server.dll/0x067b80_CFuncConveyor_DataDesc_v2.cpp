// src: str "CFuncConveyor" (datamap_t class name), str member / map names below; FUN_067b80
// Supersedes 0x067b80_CFuncConveyor_DataDesc.cpp (same code; that file's static table left the later entries as zeros).
// server.dll 0x067b80 (320 B): data-description initializer of CFuncConveyor (base map CFuncWall at 0x1192a00).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class CFuncWall : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CFuncConveyor : public CFuncWall {
public:
    static datamap_t m_DataMap;
    void InputToggleDirection(inputdata_t& inputdata); // src: server.dll:0x7f69e0
    void InputSetSpeed(inputdata_t& inputdata); // src: server.dll:0x7f6a10
};

datamap_t CFuncConveyor::m_DataMap = { nullptr, 0, "CFuncConveyor", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CFuncConveyor>(CFuncConveyor*) {
    typedef CFuncConveyor classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CFuncWall::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggleDirection", 0, 1, 8, "ToggleDirection", nullptr, static_cast<inputfunc_t>(&CFuncConveyor::InputToggleDirection), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetSpeed", 0, 1, 8, "SetSpeed", nullptr, static_cast<inputfunc_t>(&CFuncConveyor::InputSetSpeed), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecMoveDir", 0x640, 1, DataDescFlags(6), "movedir", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flConveyorSpeed", 0x64c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
