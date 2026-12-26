// src: RTTI CDAC_GM_Normal (FUN_210090)
#include <initializer_list>
struct Out;
Out* Fill(Out*, std::initializer_list<int>*);
struct M { Out* Get(Out* out); };
Out* M::Get(Out* out) { std::initializer_list<int> il = {0, 1, 2, 7, 22, 42, 67, 102, 142, 187}; Fill(out, &il); return out; }
