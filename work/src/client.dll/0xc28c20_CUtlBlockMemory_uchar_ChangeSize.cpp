// src: str "CUtlBlockMemory<unsigned char,int>::ChangeSize" (client.dll 0xc28c20, 401 B, 3-chunk chain),
//      str "CUtlBlockMemory overflow!\n", utlblockmemory.h:0x119. Area recipe: tier1 (14.29.30037 valve, no flags).
#include "include/utlblockmemory.h"

template void CUtlBlockMemory<unsigned char, int>::ChangeSize(int);
