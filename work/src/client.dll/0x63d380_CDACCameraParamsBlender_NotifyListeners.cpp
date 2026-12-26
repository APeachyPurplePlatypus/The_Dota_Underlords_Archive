// flags: --profile valve --toolset 14.16  (chained function, whole chain verified)
// src: RTTI CDACCameraParamsBlender (client.dll 0x63d380)
// guess: listener vector layout (count +8, data +0x10) and method names are placeholders
class Vector { public: float x, y, z; };
class ICameraListener {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void OnCameraChanged(int nType, Vector vecA, Vector vecB);
};
class CDACCameraParamsBlender {
public:
  void NotifyListeners(int nType, const Vector &vecA, const Vector &vecB);
  char unk0[8];
  int m_nListeners;
  int unkc;
  ICameraListener **m_pListeners;
};
static_assert(__builtin_offsetof(CDACCameraParamsBlender, m_nListeners) == 0x8, "layout");
static_assert(__builtin_offsetof(CDACCameraParamsBlender, m_pListeners) == 0x10, "layout");
void CDACCameraParamsBlender::NotifyListeners(int nType, const Vector &vecA, const Vector &vecB) {
  for (int i = 0; i < m_nListeners; i++) {
    if (m_pListeners[i])
      m_pListeners[i]->OnCameraChanged(nType, vecA, vecB);
  }
}
