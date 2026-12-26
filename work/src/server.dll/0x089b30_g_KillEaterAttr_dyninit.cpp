// src: str "kill eater" .. "kill eater user score type 3" -- dynamic initializer of g_KillEaterAttr, server.dll:0x089b30 (701 B)
//      (econ kill-eater attribute table: score / type attribute handles + user-customizable flag), atexit destructor
//      ??__Fg_KillEaterAttr server.dll:0xc45fa0 (106 B); client.dll twins 0x05f2b0 / 0xc854a0.
//      game area recipe: 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.
#include "../client.dll/include/w180_econ_item_schema.h" // CSchemaAttributeDefHandle (CSchemaFieldHandle), ItemSystem()

struct kill_eater_attr_pair_t {
    kill_eater_attr_pair_t(const char* pScoreAttrName, const char* pTypeAttrName, bool bIsUserCustomizable)
        : m_attrScore(pScoreAttrName)
        , m_attrType(pTypeAttrName)
        , m_bIsUserCustomizable(bIsUserCustomizable) {
    }

    CSchemaAttributeDefHandle m_attrScore;
    CSchemaAttributeDefHandle m_attrType;
    bool m_bIsUserCustomizable;
};

kill_eater_attr_pair_t g_KillEaterAttr[] = {
    kill_eater_attr_pair_t("kill eater", "kill eater score type", false),
    kill_eater_attr_pair_t("kill eater 2", "kill eater score type 2", false),

    // all of the user-customizable attributes follow all of the schema-specified attributes
    kill_eater_attr_pair_t("kill eater user 1", "kill eater user score type 1", true),
    kill_eater_attr_pair_t("kill eater user 2", "kill eater user score type 2", true),
    kill_eater_attr_pair_t("kill eater user 3", "kill eater user score type 3", true),
};
