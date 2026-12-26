// src: str "CFlexCycler" (datamap_t class name), str member / map names below; FUN_83ab20
// server.dll 0x83ab20 (1635 B): data-description initializer of CFlexCycler (base map CBaseFlex at 0x1194d40).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 14 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseFlex : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CFlexCycler : public CBaseFlex {
public:
    static datamap_t m_DataMap;
    void InputAddSequenceLayer(inputdata_t& inputdata); // src: server.dll:0x83b590
    void InputClearAllSequenceLayers(inputdata_t& inputdata); // src: server.dll:0x83b760
};

datamap_t CFlexCycler::m_DataMap = { nullptr, 0, "CFlexCycler", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CFlexCycler>(CFlexCycler*) {
    typedef CFlexCycler classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseFlex::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flextime", 0x838, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_flexnum", 0x83c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flextarget", 0x840, 2048, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8192), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_blinktime", 0x2840, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_looktime", 0x2844, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_lookTarget", 0x2848, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_speaktime", 0x2854, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_istalking", 0x2858, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_phoneme", 0x285c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszSentence", 0x2868, 1, DataDescFlags(6), "Sentence", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_sentence", 0x2870, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputAddSequenceLayer", 0, 1, 8, "AddSequenceLayer", nullptr, static_cast<inputfunc_t>(&CFlexCycler::InputAddSequenceLayer), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputClearAllSequenceLayers", 0, 1, 8, "ClearAllSequenceLayers", nullptr, static_cast<inputfunc_t>(&CFlexCycler::InputClearAllSequenceLayers), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_hCurrLayerSequence", 0x2860, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
