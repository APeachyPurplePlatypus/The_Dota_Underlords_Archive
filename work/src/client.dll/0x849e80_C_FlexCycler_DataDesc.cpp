// src: str "C_FlexCycler" (datamap_t class name), str member / map names below; FUN_849e80
// client.dll 0x849e80 (1635 B): data-description initializer of C_FlexCycler (base map C_BaseFlex at 0x1090670).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 14 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_BaseFlex : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_FlexCycler : public C_BaseFlex {
public:
    static datamap_t m_DataMap;
    void InputAddSequenceLayer(inputdata_t& inputdata); // src: client.dll:0x84a810
    void InputClearAllSequenceLayers(inputdata_t& inputdata); // src: client.dll:0x84a970
};

datamap_t C_FlexCycler::m_DataMap = { nullptr, 0, "C_FlexCycler", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_FlexCycler>(C_FlexCycler*) {
    typedef C_FlexCycler classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseFlex::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flextime", 0xa58, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_flexnum", 0xa5c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flextarget", 0xa60, 2048, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8192), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_blinktime", 0x2a60, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_looktime", 0x2a64, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_lookTarget", 0x2a68, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_speaktime", 0x2a74, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_istalking", 0x2a78, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_phoneme", 0x2a7c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszSentence", 0x2a88, 1, DataDescFlags(6), "Sentence", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_sentence", 0x2a90, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputAddSequenceLayer", 0, 1, 8, "AddSequenceLayer", nullptr, static_cast<inputfunc_t>(&C_FlexCycler::InputAddSequenceLayer), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputClearAllSequenceLayers", 0, 1, 8, "ClearAllSequenceLayers", nullptr, static_cast<inputfunc_t>(&C_FlexCycler::InputClearAllSequenceLayers), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_hCurrLayerSequence", 0x2a80, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
