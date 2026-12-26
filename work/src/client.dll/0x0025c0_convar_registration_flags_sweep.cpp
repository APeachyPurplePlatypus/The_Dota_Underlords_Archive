// Console-variable/command registration dynamic initializers (FUN_0515d0 / FUN_001ca0 / FUN_0008c840 family).
// Each file-scope registration object compiles to a tiny `??__E` initializer: build the object in .data from
// (name, data, [help], flags), then atexit(dtor). Only the immediate flags differ across ~300 twins, so this
// sweep instantiates one object per observed flags value for the three argument shapes.
//   A: ctor(this, name, data, int flags)               e.g. FUN_00bdaf10
//   B: ctor(this, name, data, int flags, help)         e.g. FUN_00bdad60
//   C: ctor(this, name, data, help, u64 flags, callback)  e.g. FUN_00bda840
// src: str "ent_text_filter"; str "hint_controller_use_hand_origin"; FUN_0515d0; FUN_001ca0
class RegA { public: RegA(const char*, const void*, int); ~RegA(); };
class RegB { public: RegB(const char*, const void*, int, const char*); ~RegB(); };
class RegC { public: RegC(const char*, const void*, const char*, unsigned long long, const void*); ~RegC(); };
extern const char g_data[]; extern const char g_help[];
static RegA a_2("hint_panel_fadein", g_data, 0x2);
static RegA a_4004("hint_panel_fadein", g_data, 0x4004);
static RegA a_8("hint_panel_fadein", g_data, 0x8);
static RegA a_2080("hint_panel_fadein", g_data, 0x2080);
static RegA a_2102("hint_panel_fadein", g_data, 0x2102);
static RegA a_6100("hint_panel_fadein", g_data, 0x6100);
static RegA a_100("hint_panel_fadein", g_data, 0x100);
static RegA a_2002("hint_panel_fadein", g_data, 0x2002);
static RegA a_2180("hint_panel_fadein", g_data, 0x2180);
static RegA a_6002("hint_panel_fadein", g_data, 0x6002);
static RegA a_2088("hint_panel_fadein", g_data, 0x2088);
static RegA a_80000("hint_panel_fadein", g_data, 0x80000);
static RegA a_4002("hint_panel_fadein", g_data, 0x4002);
static RegA a_10("hint_panel_fadein", g_data, 0x10);
static RegA a_4080("hint_panel_fadein", g_data, 0x4080);
static RegA a_1008080("hint_panel_fadein", g_data, 0x1008080);
static RegB b_80("hint_panel_fadein", g_data, 0x80, g_help);
static RegB b_6000("hint_panel_fadein", g_data, 0x6000, g_help);
static RegB b_8("hint_panel_fadein", g_data, 0x8, g_help);
static RegB b_4004("hint_panel_fadein", g_data, 0x4004, g_help);
static RegB b_2100("hint_panel_fadein", g_data, 0x2100, g_help);
static RegB b_4("hint_panel_fadein", g_data, 0x4, g_help);
static RegB b_80000("hint_panel_fadein", g_data, 0x80000, g_help);
static RegB b_2102("hint_panel_fadein", g_data, 0x2102, g_help);
static RegB b_4002("hint_panel_fadein", g_data, 0x4002, g_help);
static RegB b_10("hint_panel_fadein", g_data, 0x10, g_help);
static RegB b_6002("hint_panel_fadein", g_data, 0x6002, g_help);
static RegB b_200("hint_panel_fadein", g_data, 0x200, g_help);
static RegB b_2180("hint_panel_fadein", g_data, 0x2180, g_help);
static RegB b_2080("hint_panel_fadein", g_data, 0x2080, g_help);
static RegB b_280("hint_panel_fadein", g_data, 0x280, g_help);
static RegB b_40("hint_panel_fadein", g_data, 0x40, g_help);
static RegB b_82000("hint_panel_fadein", g_data, 0x82000, g_help);
static RegB b_4100("hint_panel_fadein", g_data, 0x4100, g_help);
static RegB b_1008080("hint_panel_fadein", g_data, 0x1008080, g_help);
static RegB b_88("hint_panel_fadein", g_data, 0x88, g_help);
static RegC c_2("hint_panel_fadein", g_data, g_help, 0x2, nullptr);
static RegC c_4002("hint_panel_fadein", g_data, g_help, 0x4002, nullptr);
static RegC c_10000000("hint_panel_fadein", g_data, g_help, 0x10000000, nullptr);
static RegC c_10004000("hint_panel_fadein", g_data, g_help, 0x10004000, nullptr);
static RegC c_4000000("hint_panel_fadein", g_data, g_help, 0x4000000, nullptr);
static RegC c_4004000("hint_panel_fadein", g_data, g_help, 0x4004000, nullptr);
static RegC c_4("hint_panel_fadein", g_data, g_help, 0x4, nullptr);
static RegC c_2000("hint_panel_fadein", g_data, g_help, 0x2000, nullptr);
