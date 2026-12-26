// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CFilterProximity (server.dll 0x839fe0)
struct CGameSceneNode {
  char unk0[0x108];
  float x, y, z;
  void CalcAbsPosition();
};
static_assert(__builtin_offsetof(CGameSceneNode, x) == 0x108, "layout");
static_assert(__builtin_offsetof(CGameSceneNode, y) == 0x10c, "layout");
static_assert(__builtin_offsetof(CGameSceneNode, z) == 0x110, "layout");
struct CBaseEntityLike {
  char unk0[0x1a0];
  CGameSceneNode* m_pSceneNode;
};
static_assert(__builtin_offsetof(CBaseEntityLike, m_pSceneNode) == 0x1a0, "layout");
struct CFilterProximity : CBaseEntityLike {
  char unk1a8[0x498 - 0x1a8];
  float m_flRadius;
  bool PassesFilter(CBaseEntityLike* pCaller, CBaseEntityLike* pEntity);
};
static_assert(__builtin_offsetof(CFilterProximity, m_flRadius) == 0x498, "layout");
bool CFilterProximity::PassesFilter(CBaseEntityLike* pCaller, CBaseEntityLike* pEntity) {
  float flRadius = m_flRadius;
  if (flRadius > 0.0f) {
    CGameSceneNode* pOther = pEntity->m_pSceneNode;
    pOther->CalcAbsPosition();
    CGameSceneNode* pSelf = m_pSceneNode;
    pSelf->CalcAbsPosition();
    float dx = pSelf->x - pOther->x;
    float dy = pSelf->y - pOther->y;
    float dz = pSelf->z - pOther->z;
    if (dx * dx + dy * dy + dz * dz >= flRadius * flRadius)
      return false;
  }
  return true;
}
