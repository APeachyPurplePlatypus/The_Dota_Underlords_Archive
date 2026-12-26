// src: str server.dll 0xe15410 names the full CUtlRBTree::NewNode specialization.
#include "source2/flex_local_to_global.h"

// src: guess - out-of-line vector append at server.dll 0x20ef90, client.dll 0x12e4b0.
extern template int CUtlVector<int>::AddMultipleToTail(int num);

template unsigned short FlexMap::CTree::NewNode(const FlexMap::Node_t*);
