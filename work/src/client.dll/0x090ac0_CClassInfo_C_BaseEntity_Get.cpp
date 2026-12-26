// flags: --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: str "C_BaseEntity" / "C_GameEntity", FUN_090ac0 (client.dll 0x090ac0, 301 B, 3 chunks); caller CEntitySpawner<C_BaseEntity>::Spawn family
// guess: lazily built class-info node for C_BaseEntity chained to its C_GameEntity base node; layout/field names unknown
// match depends on /d2OptimizeMagicStatics- (14.16)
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
CSchemaThing* FUN_a550e0();
extern char g_Unk_105f900[];
extern char g_Unk_106a230[];
extern char g_Unk_10908a8[];

struct CGameEntityClassInfo : CClassInfoNode {
    CGameEntityClassInfo() {
        m_pUnk00 = 0;
        m_pName = m_pDisplayName = "C_GameEntity";
        m_pUnk18 = 0;
        m_pUnk20 = FUN_a550e0()->m_pUnk30;
        m_pUnk28 = g_Unk_105f900;
        m_pUnk30 = 0;
    }
};
struct CBaseEntityClassInfo : CClassInfoNode {
    CBaseEntityClassInfo() {
        m_pName = m_pDisplayName = "C_BaseEntity";
        m_pUnk00 = 0;
        m_pUnk18 = 0;
        static CGameEntityClassInfo s_game;
        m_pUnk20 = &s_game;
        m_pUnk28 = g_Unk_106a230;
        m_pUnk30 = g_Unk_10908a8;
    }
};
CClassInfoNode* FUN_090ac0() {
    static CBaseEntityClassInfo s_info;
    return &s_info;
}
