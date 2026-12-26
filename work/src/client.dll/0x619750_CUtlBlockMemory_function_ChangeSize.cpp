// src: str "CUtlBlockMemory<class std::function<void __cdecl(void)>,int>::ChangeSize" (client.dll 0x619750, 401+ B chain),
//      str "CUtlBlockMemory overflow!\n", utlblockmemory.h:0x119. Area recipe: game (14.29.30037 valve /d2OptimizeMagicStatics-).
#include <functional>
#include "include/utlblockmemory.h"

template void CUtlBlockMemory<std::function<void()>, int>::ChangeSize(int);
