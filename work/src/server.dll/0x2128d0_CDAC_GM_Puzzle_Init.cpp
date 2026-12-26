// src: RTTI CDAC_GM_Puzzle (FUN_2128d0)
#include <initializer_list>
struct Out;
Out* Fill(Out*, std::initializer_list<int>*);
struct M { Out* Get(Out* out); };
Out* M::Get(Out* out) { std::initializer_list<int> il = {0}; Fill(out, &il); return out; }
