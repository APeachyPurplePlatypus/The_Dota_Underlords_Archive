// FUN_06b810 family (client.dll): file-scope dynamic initializers that construct one static
// panorama style-property registration (default value, five handlers, name).
// src: str "horizontal-align"
typedef void (*PFN)();
class CStylePropertyReg {
public:
    CStylePropertyReg(const unsigned char& nDefault, PFN pfn1, PFN pfn2, PFN pfn3, PFN pfn4, PFN pfn5, const char* pszName);
};
extern char g_nDefault;
extern void FnA(); extern void FnB(); extern void FnC(); extern void FnD(); extern void FnE();
static CStylePropertyReg g_Prop(g_nDefault, FnA, FnB, FnC, FnD, FnE, "horizontal-align");
