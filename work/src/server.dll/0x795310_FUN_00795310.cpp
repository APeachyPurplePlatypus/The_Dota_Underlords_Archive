// src: FUN_00795310 (thin wrapper: unpack a pair argument, forward with defaults)
struct Pair_t { void* a; void* b; };
void* FUN_00795140(void* self, void* a, void* b, int flag, float f);
void* FUN_00795310(void* self, Pair_t* p)
{
	return FUN_00795140(self, p->a, p->b, 1, 0.0f);
}
