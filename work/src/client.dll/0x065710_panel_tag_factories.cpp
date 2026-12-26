// client.dll:0x65710..0x658d0 (59 B each): file-scope registrations of the text tags of panorama labels.
// The constructor client.dll:0xb13bc0 takes the panel type symbol, the tag name (src: str) and a function that returns the symbol.
// guess: all names except the tags
class CPanelTagFactory {
public:
    CPanelTagFactory(const unsigned short* pSymbol, const char* pszTag, int nFlags, void* pUnk, void (*pfnGetSymbol)()); // src: client.dll:0xb13bc0
};

extern const unsigned short g_symTag_a; // src: client.dll:0x104ba74
void GetPanelSymbol_a(); // src: client.dll:0xb0c770
extern const unsigned short g_symTag_b; // src: client.dll:0x104ba78
void GetPanelSymbol_b(); // src: client.dll:0xb0c780
extern const unsigned short g_symTag_em; // src: client.dll:0x104ba80
void GetPanelSymbol_em(); // src: client.dll:0xb0c790
extern const unsigned short g_symTag_h1; // src: client.dll:0x104ba88
void GetPanelSymbol_h1(); // src: client.dll:0xb0c7a0
extern const unsigned short g_symTag_h2; // src: client.dll:0x104ba8c
void GetPanelSymbol_h2(); // src: client.dll:0xb0c7b0
extern const unsigned short g_symTag_i; // src: client.dll:0x104ba7c
void GetPanelSymbol_i(); // src: client.dll:0xb0c7c0
extern const unsigned short g_symTag_pre; // src: client.dll:0x104ba90
void GetPanelSymbol_pre(); // src: client.dll:0xb0c7d0
extern const unsigned short g_symTag_strong; // src: client.dll:0x104ba84
void GetPanelSymbol_strong(); // src: client.dll:0xb0c7e0

static CPanelTagFactory s_PanelTagFactory_a(&g_symTag_a, "a", 0, nullptr, GetPanelSymbol_a); // object client.dll:0x1121950, initializer client.dll:0x65710
static CPanelTagFactory s_PanelTagFactory_b(&g_symTag_b, "b", 0, nullptr, GetPanelSymbol_b); // object client.dll:0x1121960, initializer client.dll:0x65750
static CPanelTagFactory s_PanelTagFactory_em(&g_symTag_em, "em", 0, nullptr, GetPanelSymbol_em); // object client.dll:0x1121980, initializer client.dll:0x65790
static CPanelTagFactory s_PanelTagFactory_h1(&g_symTag_h1, "h1", 0, nullptr, GetPanelSymbol_h1); // object client.dll:0x11219a0, initializer client.dll:0x657d0
static CPanelTagFactory s_PanelTagFactory_h2(&g_symTag_h2, "h2", 0, nullptr, GetPanelSymbol_h2); // object client.dll:0x11219b0, initializer client.dll:0x65810
static CPanelTagFactory s_PanelTagFactory_i(&g_symTag_i, "i", 0, nullptr, GetPanelSymbol_i); // object client.dll:0x1121970, initializer client.dll:0x65850
static CPanelTagFactory s_PanelTagFactory_pre(&g_symTag_pre, "pre", 0, nullptr, GetPanelSymbol_pre); // object client.dll:0x11219c0, initializer client.dll:0x65890
static CPanelTagFactory s_PanelTagFactory_strong(&g_symTag_strong, "strong", 0, nullptr, GetPanelSymbol_strong); // object client.dll:0x1121990, initializer client.dll:0x658d0
