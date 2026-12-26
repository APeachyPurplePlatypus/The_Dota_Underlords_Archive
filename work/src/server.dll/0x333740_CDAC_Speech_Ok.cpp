// src: RTTI CDAC_Speech (FUN_333740)
struct X { char pad[1]; bool c; };
bool Fn(X*);
struct M { char pad[0x5e0]; int a; int b; X* Find(int, int, int); bool Ok(int, int, int); };
bool M::Ok(int, int, int c) { int bb = b; int aa = a; X* x = Find(aa, c, bb); if (x && x->c && Fn(x)) return false; return true; }
