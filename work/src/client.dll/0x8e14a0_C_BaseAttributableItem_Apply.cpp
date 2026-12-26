// flags: --profile valve --toolset 14.16 (late-save CHAININFO chain, whole chain verified; also matches 14.0, 14.29.30037 +/-Ob3)
// src: RTTI C_BaseAttributableItem (client.dll 0x8e14a0)
struct C_BaseAttributableItem {
  char unk0[0xba4];
  int m_iState;
  bool m_bActive;
  void Refresh();
  void Apply();
};
static_assert(__builtin_offsetof(C_BaseAttributableItem, m_iState) == 0xba4, "layout");
static_assert(__builtin_offsetof(C_BaseAttributableItem, m_bActive) == 0xba8, "layout");
void C_BaseAttributableItem::Apply() {
  if (m_bActive) {
    int saved = m_iState;
    m_iState = 1;
    Refresh();
    m_iState = saved;
    Refresh();
  }
}
