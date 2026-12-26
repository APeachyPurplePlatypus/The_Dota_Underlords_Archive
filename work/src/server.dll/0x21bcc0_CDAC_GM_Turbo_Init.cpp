// src: RTTI CDAC_GM_Turbo (FUN_21bcc0)
#include <initializer_list>
struct Out;
Out* Fill(Out*, std::initializer_list<int>*);
struct M { Out* Get(Out* out); };
Out* M::Get(Out* out) { std::initializer_list<int> il = {0, 0, 0, 0, 0, 2, 4, 6, 8, 10}; Fill(out, &il); return out; }
