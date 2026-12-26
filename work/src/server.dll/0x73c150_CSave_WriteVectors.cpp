// flags: --profile valve --toolset 14.16 (late-save CHAININFO chain, whole chain verified; also matches 14.0, 14.29.30037 +/-Ob3)
// src: RTTI CSave (server.dll 0x73c150, client.dll 0x6fb7a0)
struct CSave {
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual int WriteData(const void* pData, int nBytes);
  void WriteVectors(const float* pData, int nCount);
};
void CSave::WriteVectors(const float* pData, int nCount) {
  for (int i = 0; i < nCount; i++) {
    WriteData(pData, 12);
    pData += 3;
  }
}
