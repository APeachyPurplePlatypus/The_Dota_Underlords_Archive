#pragma once
// Minimal CUtlMap / CDefLess declarations (public Source SDK tier1/utlmap.h, tier1/utlrbtree.h form) needed to NAME the
// tree types that the shipped __FUNCTION__ strings spell (CUtlRBTree<CUtlMap<K,T,I,L>::Node_t, I, CUtlMap<K,T,I,L>::CKeyLess, ...>).
// To be replaced by the shared tier1/utlmap.h when its owner lands it.
// The shared header exists now (hs3 2026-11-29): this file only forwards to it.
#include "source2/tier1/utlmap.h"
