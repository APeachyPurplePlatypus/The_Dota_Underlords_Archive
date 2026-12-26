// FUN_06b7b0 (client.dll): file-scope dynamic initializer. Constructs one static
// registration object named "align" with five .text callbacks and a bool flag clear.
// The class has no destructor, so the initializer just returns.
// src: str "align"
//
//   constructor  FUN_00bad1a0  (this, name, callback, callback2, callback3, callback4,
//                               callback5, flag)

class FUN_00bad1a0_Registration {
public:
    FUN_00bad1a0_Registration(const char* pszName, void (*pfn1)(), void (*pfn2)(),
                              void (*pfn3)(), void (*pfn4)(), void (*pfn5)(), bool bFlag);
};

// .text callbacks (not recovered). The shipped code loads 0x074100 for two different
// argument slots, so the two uses are separate declarations at that address.
void FUN_0b51560();
void FUN_0b4f370();
void FUN_356ca0();
void FUN_074100();
void FUN_074100_b();

static FUN_00bad1a0_Registration g_align_registration("align", FUN_0b51560, FUN_0b4f370,
                                                      FUN_356ca0, FUN_074100, FUN_074100_b, false);
