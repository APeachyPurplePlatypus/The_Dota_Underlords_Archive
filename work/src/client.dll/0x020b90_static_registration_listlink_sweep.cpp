// Small registration shapes that differ only by an immediate or an offset:
//   D: static object constructed from one string (FUN_016000 shape, "Unknown"), dtor via atexit
//   E: static object with default ctor, dtor via atexit (FUN_001460 shape)
//   F: intrusive-list push: allocate node, link new->next (offset K) = head, head = new (FUN_002080 shape)
// src: FUN_016000; FUN_001460; FUN_002080
class RegD { public: RegD(const char*); ~RegD(); };
class RegE { public: RegE(); ~RegE(); };
static RegD g_d("Unknown");
static RegE g_e;
template <int K> struct Node { char pad[K]; Node* pNext; };
template <int K> Node<K>* AllocNode();
template <int K> struct Registry { static Node<K>* s_pHead; };
template <int K> Node<K>* Registry<K>::s_pHead;
template <int K> void LinkNode() { Node<K>* p = AllocNode<K>(); p->pNext = Registry<K>::s_pHead; Registry<K>::s_pHead = p; }
template void LinkNode<8>();
template void LinkNode<16>();
template void LinkNode<24>();
template void LinkNode<32>();
template void LinkNode<40>();
template void LinkNode<48>();
template void LinkNode<56>();
template void LinkNode<64>();
template void LinkNode<72>();
template void LinkNode<80>();
template void LinkNode<88>();
template void LinkNode<96>();
template void LinkNode<104>();
template void LinkNode<112>();
template void LinkNode<120>();
template void LinkNode<128>();
template void LinkNode<136>();
template void LinkNode<144>();
template void LinkNode<152>();
template void LinkNode<160>();
template void LinkNode<168>();
template void LinkNode<176>();
template void LinkNode<184>();
template void LinkNode<192>();
template void LinkNode<200>();
template void LinkNode<208>();
template void LinkNode<216>();
template void LinkNode<224>();
template void LinkNode<232>();
template void LinkNode<240>();
template void LinkNode<248>();
template void LinkNode<256>();
