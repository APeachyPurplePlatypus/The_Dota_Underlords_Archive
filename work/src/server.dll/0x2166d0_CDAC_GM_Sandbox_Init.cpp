// src: RTTI CDAC_GM_Sandbox (FUN_2166d0)
#include <initializer_list>
struct Out;
Out* Fill(Out*, std::initializer_list<int>*);
struct M { Out* Get(Out* out); };
Out* M::Get(Out* out) { std::initializer_list<int> il = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}; Fill(out, &il); return out; }
