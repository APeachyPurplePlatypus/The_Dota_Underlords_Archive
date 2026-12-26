// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CSave (server.dll 0x73c290)
struct CSymbolTable { int Find(const char* p); };
struct CSave {
  virtual void V0();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void V8();
  virtual void V9();
  virtual void V10();
  virtual void V11();
  virtual void WriteHashesNamed(void* pCtx, const int* pHashes, int nCount);
  virtual void WriteHashes(const int* pHashes, int nCount);
  void WriteSymbols(const char** pNames, int nCount);
  void WriteSymbolsNamed(void* pCtx, const char** pNames, int nCount);
};
void CSave::WriteSymbolsNamed(void* pCtx, const char** pNames, int nCount) {
  int hashes[0x400];
  long long n = nCount;
  if (n > 0) {
    long long i = 0;
    do {
      if (i >= 0x400)
        break;
      hashes[i] = (*(CSymbolTable**)((char*)this - 0x28))->Find(pNames[i]);
      i++;
    } while (i < n);
  }
  WriteHashesNamed(pCtx, hashes, nCount);
}
