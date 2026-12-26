// src: RTTI CDAC_NPC (FUN_2b09f0)
struct M;
struct Vec {
    int m_Size; int m_Alloc; M** m_p;
    int Find(M* e) const { for (int i = 0; i < m_Size; i++) { if (m_p[i] == e) return i; } return -1; }
    void FastRemove(int i) { if (m_Size > 0) { if (i != m_Size - 1) m_p[i] = m_p[m_Size - 1]; --m_Size; } }
    void FindAndFastRemove(M* e) { int i = Find(e); if (i != -1) FastRemove(i); }
};
extern Vec g_vec;
struct B { void Fin(); };
struct M : B { void Dtor(); };
void M::Dtor() { B::Fin(); g_vec.FindAndFastRemove(this); }
