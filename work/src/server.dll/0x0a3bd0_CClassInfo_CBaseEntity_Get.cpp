// server.dll 0x0a3bd0 (301 B, 3 chunks): the server counterpart of client.dll 0x090ac0 (0x090ac0_CClassInfo_C_BaseEntity_Get.cpp), its own function with its own names.
// src: str "CBaseEntity" @ 0xc90970 / "CGameEntity" @ 0xc90980, FUN_0a3bd0 (server.dll 0x0a3bd0, 301 B, 3 chunks)
// guess: lazily built class-info node for CBaseEntity chained to its CGameEntity base node; layout/field names unknown
// match depends on /d2OptimizeMagicStatics- (game area recipe)
struct CClassInfoNode {
    void* m_pUnk00;
    const char* m_pName;
    const char* m_pDisplayName;
    void* m_pUnk18;
    void* m_pUnk20;
    void* m_pUnk28;
    void* m_pUnk30;
};
struct CSchemaThing { void* unk00; void* unk08; void* unk10; void* unk18; void* unk20; void* unk28; void* m_pUnk30; };
CSchemaThing* FUN_b275f0();
extern char g_Unk_115ccd0[];
extern char g_Unk_1166540[];
extern char g_Unk_118d388[];

struct CGameEntityClassInfo : CClassInfoNode {
    CGameEntityClassInfo() {
        m_pUnk00 = 0;
        m_pName = m_pDisplayName = "CGameEntity";
        m_pUnk18 = 0;
        m_pUnk20 = FUN_b275f0()->m_pUnk30;
        m_pUnk28 = g_Unk_115ccd0;
        m_pUnk30 = 0;
    }
};
struct CBaseEntityClassInfo : CClassInfoNode {
    CBaseEntityClassInfo() {
        m_pName = m_pDisplayName = "CBaseEntity";
        m_pUnk00 = 0;
        m_pUnk18 = 0;
        static CGameEntityClassInfo s_game;
        m_pUnk20 = &s_game;
        m_pUnk28 = g_Unk_1166540;
        m_pUnk30 = g_Unk_118d388;
    }
};
CClassInfoNode* FUN_0a3bd0() {
    static CBaseEntityClassInfo s_info;
    return &s_info;
}
