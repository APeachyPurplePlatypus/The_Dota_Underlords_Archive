// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CResponseDB@rr2 (server.dll 0xbd37e0)
struct CResponseElem { char unk0[0x58]; long long GetSize() const; };
struct CResponseDB {
  char unk0[0x88];
  int m_nCount;
  int unk8c;
  CResponseElem* m_pElems;
  long long CalcSize() const;
};
static_assert(__builtin_offsetof(CResponseDB, m_nCount) == 0x88, "layout");
static_assert(__builtin_offsetof(CResponseDB, m_pElems) == 0x90, "layout");
long long CResponseDB::CalcSize() const {
  long long total = 0xa0;
  int n = m_nCount;
  if (n > 0) {
    unsigned long long k = (unsigned)n;
    unsigned long long off = 0;
    do {
      total += ((const CResponseElem*)((const char*)m_pElems + off))->GetSize();
      off += 0x58;
    } while (--k);
  }
  return total;
}
