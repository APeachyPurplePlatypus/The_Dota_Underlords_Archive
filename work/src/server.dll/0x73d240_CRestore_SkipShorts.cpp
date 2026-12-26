// flags: --profile valve --toolset 14.16 (chain)
// src: RTTI CRestore (server.dll 0x73d240)
struct RestoreStats { long long unk0; unsigned long long nBytes; unsigned int nTotal; };
static_assert(__builtin_offsetof(RestoreStats, nBytes) == 0x8, "layout");
static_assert(__builtin_offsetof(RestoreStats, nTotal) == 0x10, "layout");
struct CRestore {
  virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
  virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
  virtual void S10();
  virtual void ReadShort(unsigned short* p);
  virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16();
  virtual int GetCount();
  void SkipShorts();
};
void CRestore::SkipShorts() {
  int n = GetCount();
  if (n > 0) {
    unsigned long long i = (unsigned)n;
    do {
      unsigned short v;
      ReadShort(&v);
      unsigned int w = v;
      RestoreStats* s = *(RestoreStats**)((char*)this - 0x30);
      s->nBytes += w;
      s->nTotal += w;
    } while (--i);
  }
}
