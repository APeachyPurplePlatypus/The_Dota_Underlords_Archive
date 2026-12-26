// src: FUN_75aa80 RTTI CGameSceneNode
class CGameSceneNode { public: char unk0[0x78]; char m_x[8]; void F(); };
static_assert(__builtin_offsetof(CGameSceneNode, m_x) == 0x78, "layout");
void* FUN_755e80(void* p);
bool FUN_758540(void* p);
void FUN_75b350(void* p);
void CGameSceneNode::F() { if (FUN_755e80(m_x) && !FUN_758540(this)) FUN_75b350(this); }
