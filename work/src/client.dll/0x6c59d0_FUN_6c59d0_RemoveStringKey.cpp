// FUN_6c59d0
typedef unsigned int uint32;
typedef unsigned char uint8;

class CUtlString {
public:
  const char* Get() const { return m_pString ? m_pString : ""; }
  CUtlString(const CUtlString& other);
  ~CUtlString() { if (m_pString) Purge(); }
  void Purge();
  char* m_pString;
};

static inline uint32 HashFNV1a(const char* psz) {
  uint32 h = 0x811c9dc5;
  while (*psz) {
    h = (h ^ (uint8)*psz++) * 0x1000193;
  }
  return (h ^ (h << 17)) + (h >> 21);
}

class CStringTable {
public:
  int Find(const CUtlString& key, uint32 hash, int flags);
  void Remove(const CUtlString& key, uint32 hash);
};

class CStringOwner {
public:
  void FUN_6c59d0(CUtlString key);
  char unk0[0x18];
  CStringTable m_Table;
};
static_assert(__builtin_offsetof(CStringOwner, m_Table) == 0x18, "layout");

void CStringOwner::FUN_6c59d0(CUtlString key) {
  if (m_Table.Find(key, HashFNV1a(key.Get()), 0) != -1) {
    m_Table.Remove(key, HashFNV1a(key.Get()));
  }
}
