// client.dll: file-scope initializers, each constructing one static panorama::CStylePropertyFactory
// (shipped constructor FUN_bad310, whose log text names panorama::CStylePropertyFactory::CStylePropertyFactory):
// category byte, five callbacks, property name. One static factory object per function; names are shipped addresses.
// guess: callback signatures and the category type; the shipped code copies the category byte to the stack.
typedef void (*PFN)();
namespace panorama {
class CStylePropertyFactory {
public:
    CStylePropertyFactory(const unsigned char& nCategory, PFN pfnA, PFN pfnB, PFN pfnC, PFN pfnD, PFN pfnE, const char* pszName);
};
}
// identical code folded by the linker: the same callback address appears under several names within one registration
extern void FUN_356ca0(); // src: FUN_356ca0
extern void FUN_74100(); // src: FUN_74100
extern void FUN_74100_icf1(); // src: FUN_74100
extern void FUN_b4f370(); // src: FUN_b4f370
extern void FUN_b4f3e0(); // src: FUN_b4f3e0
extern void FUN_b4f5e0(); // src: FUN_b4f5e0
extern void FUN_b4f680(); // src: FUN_b4f680
extern void FUN_b4f770(); // src: FUN_b4f770
extern void FUN_b4f830(); // src: FUN_b4f830
extern void FUN_b4fea0(); // src: FUN_b4fea0
extern void FUN_b50200(); // src: FUN_b50200
extern void FUN_b50590(); // src: FUN_b50590
extern void FUN_b50780(); // src: FUN_b50780
extern void FUN_b51150(); // src: FUN_b51150
extern void FUN_b512a0(); // src: FUN_b512a0
extern void FUN_b51560(); // src: FUN_b51560
extern void FUN_b515a0(); // src: FUN_b515a0
extern void FUN_b51640(); // src: FUN_b51640
extern void FUN_b51690(); // src: FUN_b51690
extern void FUN_b51730(); // src: FUN_b51730
extern void FUN_b517b0(); // src: FUN_b517b0
extern void FUN_b51b90(); // src: FUN_b51b90
extern void FUN_b51d50(); // src: FUN_b51d50
extern void FUN_b51f70(); // src: FUN_b51f70
extern void FUN_b52030(); // src: FUN_b52030
extern void FUN_b526c0(); // src: FUN_b526c0
extern void FUN_b52710(); // src: FUN_b52710
extern char g_data_11221ad;
extern char g_data_1122331;
extern char g_data_1122582;
extern char g_data_1122587;
extern char g_data_11228c6;
extern char g_data_1122b0a;
extern char g_data_1122ba3;
extern char g_data_1122c3f;
extern char g_data_1123018;
extern char g_data_112301a;
extern char g_data_1123145;
extern char g_data_1123147;
// src: str "vertical-align"
static panorama::CStylePropertyFactory g_StyleProperty_11233c8(g_data_1122331, FUN_b51560, FUN_b4f370, FUN_356ca0, FUN_74100, FUN_74100_icf1, "vertical-align");
// src: str "animation-delay"
static panorama::CStylePropertyFactory g_StyleProperty_11231e0(g_data_1122587, FUN_b515a0, FUN_b4f3e0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "animation-delay");
// src: str "animation-direction"
static panorama::CStylePropertyFactory g_StyleProperty_1122050(g_data_1122587, FUN_b515a0, FUN_b4f3e0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "animation-direction");
// src: str "animation-duration"
static panorama::CStylePropertyFactory g_StyleProperty_1122368(g_data_1122587, FUN_b515a0, FUN_b4f3e0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "animation-duration");
// src: str "animation-iteration-count"
static panorama::CStylePropertyFactory g_StyleProperty_11221e0(g_data_1122587, FUN_b515a0, FUN_b4f3e0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "animation-iteration-count");
// src: str "animation-name"
static panorama::CStylePropertyFactory g_StyleProperty_1122428(g_data_1122587, FUN_b515a0, FUN_b4f3e0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "animation-name");
// src: str "animation-timing-function"
static panorama::CStylePropertyFactory g_StyleProperty_1122a78(g_data_1122587, FUN_b515a0, FUN_b4f3e0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "animation-timing-function");
// src: str "background-color-opacity"
static panorama::CStylePropertyFactory g_StyleProperty_1121db0(g_data_1122c3f, FUN_b51640, FUN_b4f5e0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "background-color-opacity");
// src: str "background-position"
static panorama::CStylePropertyFactory g_StyleProperty_1122bd8(g_data_1122b0a, FUN_b51690, FUN_b4f680, FUN_356ca0, FUN_74100, FUN_74100_icf1, "background-position");
// src: str "background-repeat"
static panorama::CStylePropertyFactory g_StyleProperty_1122490(g_data_1122b0a, FUN_b51690, FUN_b4f680, FUN_356ca0, FUN_74100, FUN_74100_icf1, "background-repeat");
// src: str "background-size"
static panorama::CStylePropertyFactory g_StyleProperty_1122550(g_data_1122b0a, FUN_b51690, FUN_b4f680, FUN_356ca0, FUN_74100, FUN_74100_icf1, "background-size");
// src: str "border-bottom-left-radius"
static panorama::CStylePropertyFactory g_StyleProperty_11220b0(g_data_112301a, FUN_b517b0, FUN_b4f830, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-bottom-left-radius");
// src: str "border-bottom-right-radius"
static panorama::CStylePropertyFactory g_StyleProperty_11230e0(g_data_112301a, FUN_b517b0, FUN_b4f830, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-bottom-right-radius");
// src: str "border-top-left-radius"
static panorama::CStylePropertyFactory g_StyleProperty_11226a8(g_data_112301a, FUN_b517b0, FUN_b4f830, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-top-left-radius");
// src: str "border-top-right-radius"
static panorama::CStylePropertyFactory g_StyleProperty_11222d0(g_data_112301a, FUN_b517b0, FUN_b4f830, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-top-right-radius");
// src: str "border-bottom"
static panorama::CStylePropertyFactory g_StyleProperty_1122178(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-bottom");
// src: str "border-bottom-color"
static panorama::CStylePropertyFactory g_StyleProperty_1122520(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-bottom-color");
// src: str "border-bottom-style"
static panorama::CStylePropertyFactory g_StyleProperty_1121d78(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-bottom-style");
// src: str "border-bottom-width"
static panorama::CStylePropertyFactory g_StyleProperty_1123110(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-bottom-width");
// src: str "border-color"
static panorama::CStylePropertyFactory g_StyleProperty_1122dd8(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-color");
// src: str "border-left"
static panorama::CStylePropertyFactory g_StyleProperty_11221b0(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-left");
// src: str "border-left-color"
static panorama::CStylePropertyFactory g_StyleProperty_11225b8(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-left-color");
// src: str "border-left-style"
static panorama::CStylePropertyFactory g_StyleProperty_1122800(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-left-style");
// src: str "border-left-width"
static panorama::CStylePropertyFactory g_StyleProperty_1122ba8(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-left-width");
// src: str "border-right"
static panorama::CStylePropertyFactory g_StyleProperty_1121f30(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-right");
// src: str "border-right-color"
static panorama::CStylePropertyFactory g_StyleProperty_11232d0(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-right-color");
// src: str "border-right-style"
static panorama::CStylePropertyFactory g_StyleProperty_1122d08(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-right-style");
// src: str "border-right-width"
static panorama::CStylePropertyFactory g_StyleProperty_1122740(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-right-width");
// src: str "border-style"
static panorama::CStylePropertyFactory g_StyleProperty_1123178(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-style");
// src: str "border-top"
static panorama::CStylePropertyFactory g_StyleProperty_1122678(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-top");
// src: str "border-top-color"
static panorama::CStylePropertyFactory g_StyleProperty_1122e98(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-top-color");
// src: str "border-top-style"
static panorama::CStylePropertyFactory g_StyleProperty_1122398(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-top-style");
// src: str "border-top-width"
static panorama::CStylePropertyFactory g_StyleProperty_1122ec8(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-top-width");
// src: str "border-width"
static panorama::CStylePropertyFactory g_StyleProperty_11225e8(g_data_1123145, FUN_b51730, FUN_b4f770, FUN_356ca0, FUN_74100, FUN_74100_icf1, "border-width");
// src: str "font-family"
static panorama::CStylePropertyFactory g_StyleProperty_1122fe8(g_data_1122582, FUN_b51b90, FUN_b4fea0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "font-family");
// src: str "font-size"
static panorama::CStylePropertyFactory g_StyleProperty_1122928(g_data_1122582, FUN_b51b90, FUN_b4fea0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "font-size");
// src: str "font-stretch"
static panorama::CStylePropertyFactory g_StyleProperty_1122fb8(g_data_1122582, FUN_b51b90, FUN_b4fea0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "font-stretch");
// src: str "font-style"
static panorama::CStylePropertyFactory g_StyleProperty_1122270(g_data_1122582, FUN_b51b90, FUN_b4fea0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "font-style");
// src: str "font-weight"
static panorama::CStylePropertyFactory g_StyleProperty_11223c8(g_data_1122582, FUN_b51b90, FUN_b4fea0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "font-weight");
// src: str "margin-bottom"
static panorama::CStylePropertyFactory g_StyleProperty_1122080(g_data_1123018, FUN_b51d50, FUN_b50200, FUN_356ca0, FUN_74100, FUN_74100_icf1, "margin-bottom");
// src: str "margin-left"
static panorama::CStylePropertyFactory g_StyleProperty_1123050(g_data_1123018, FUN_b51d50, FUN_b50200, FUN_356ca0, FUN_74100, FUN_74100_icf1, "margin-left");
// src: str "margin-right"
static panorama::CStylePropertyFactory g_StyleProperty_1122338(g_data_1123018, FUN_b51d50, FUN_b50200, FUN_356ca0, FUN_74100, FUN_74100_icf1, "margin-right");
// src: str "margin-top"
static panorama::CStylePropertyFactory g_StyleProperty_1121d18(g_data_1123018, FUN_b51d50, FUN_b50200, FUN_356ca0, FUN_74100, FUN_74100_icf1, "margin-top");
// src: str "opacity-mask-scroll-down"
static panorama::CStylePropertyFactory g_StyleProperty_11223f8(g_data_1122ba3, FUN_b51f70, FUN_b50590, FUN_356ca0, FUN_74100, FUN_74100_icf1, "opacity-mask-scroll-down");
// src: str "opacity-mask-scroll-up"
static panorama::CStylePropertyFactory g_StyleProperty_1122b70(g_data_1122ba3, FUN_b51f70, FUN_b50590, FUN_356ca0, FUN_74100, FUN_74100_icf1, "opacity-mask-scroll-up");
// src: str "opacity-mask-scroll-up-down"
static panorama::CStylePropertyFactory g_StyleProperty_1122ad8(g_data_1122ba3, FUN_b51f70, FUN_b50590, FUN_356ca0, FUN_74100, FUN_74100_icf1, "opacity-mask-scroll-up-down");
// src: str "padding-bottom"
static panorama::CStylePropertyFactory g_StyleProperty_11232a0(g_data_11221ad, FUN_b52030, FUN_b50780, FUN_356ca0, FUN_74100, FUN_74100_icf1, "padding-bottom");
// src: str "padding-left"
static panorama::CStylePropertyFactory g_StyleProperty_1121f60(g_data_11221ad, FUN_b52030, FUN_b50780, FUN_356ca0, FUN_74100, FUN_74100_icf1, "padding-left");
// src: str "padding-right"
static panorama::CStylePropertyFactory g_StyleProperty_1121e70(g_data_11221ad, FUN_b52030, FUN_b50780, FUN_356ca0, FUN_74100, FUN_74100_icf1, "padding-right");
// src: str "padding-top"
static panorama::CStylePropertyFactory g_StyleProperty_11226e0(g_data_11221ad, FUN_b52030, FUN_b50780, FUN_356ca0, FUN_74100, FUN_74100_icf1, "padding-top");
// src: str "transition-delay"
static panorama::CStylePropertyFactory g_StyleProperty_1122890(g_data_11228c6, FUN_b526c0, FUN_b51150, FUN_356ca0, FUN_74100, FUN_74100_icf1, "transition-delay");
// src: str "transition-duration"
static panorama::CStylePropertyFactory g_StyleProperty_1121f00(g_data_11228c6, FUN_b526c0, FUN_b51150, FUN_356ca0, FUN_74100, FUN_74100_icf1, "transition-duration");
// src: str "transition-property"
static panorama::CStylePropertyFactory g_StyleProperty_1121fc0(g_data_11228c6, FUN_b526c0, FUN_b51150, FUN_356ca0, FUN_74100, FUN_74100_icf1, "transition-property");
// src: str "transition-timing-function"
static panorama::CStylePropertyFactory g_StyleProperty_1122e68(g_data_11228c6, FUN_b526c0, FUN_b51150, FUN_356ca0, FUN_74100, FUN_74100_icf1, "transition-timing-function");
// src: str "ui-scale-x"
static panorama::CStylePropertyFactory g_StyleProperty_1122648(g_data_1123147, FUN_b52710, FUN_b512a0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "ui-scale-x");
// src: str "ui-scale-y"
static panorama::CStylePropertyFactory g_StyleProperty_1122210(g_data_1123147, FUN_b52710, FUN_b512a0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "ui-scale-y");
// src: str "ui-scale-z"
static panorama::CStylePropertyFactory g_StyleProperty_1123300(g_data_1123147, FUN_b52710, FUN_b512a0, FUN_356ca0, FUN_74100, FUN_74100_icf1, "ui-scale-z");
