// flags: --profile valve --toolset 14.16  (chained function, whole chain verified)
// src: RTTI CBaseCameraManager (client.dll 0x817890)
// guess: method and member names are placeholders; slot 14/15/17 roles inferred
struct ICameraParam {
  virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
  virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
  virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
  virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
  virtual float GetValue();
};
class CBaseCameraManager {
public:
  virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
  virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
  virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
  virtual void Slot12(); virtual void Slot13();
  virtual bool IsBlending();
  virtual void Slot15(); virtual void Slot16();
  virtual float GetBlendFraction();
  float GetValue();
  char unk8[0x28 - 8];
  ICameraParam *m_pCurrent;
  ICameraParam *m_pTarget;
};
static_assert(__builtin_offsetof(CBaseCameraManager, m_pCurrent) == 0x28, "layout");
static_assert(__builtin_offsetof(CBaseCameraManager, m_pTarget) == 0x30, "layout");
float CBaseCameraManager::GetValue() {
  if (IsBlending()) {
    float flCur = m_pCurrent->GetValue();
    float flTarget = m_pTarget->GetValue();
    float t = GetBlendFraction();
    return flTarget + (flCur - flTarget) * t;
  }
  if (!m_pCurrent) return 0.0f;
  return m_pCurrent->GetValue();
}
