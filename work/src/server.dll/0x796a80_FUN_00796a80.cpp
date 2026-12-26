// src: FUN_00796a80 (callback trampoline: invoke fn(a, b, c, d))
typedef void* (*Fn_t)(void* a, int b, void* c, void* d);
void* FUN_00796a80(Fn_t fn, void* a, int b, void* c, void* d)
{
	return fn(a, b, c, d);
}
