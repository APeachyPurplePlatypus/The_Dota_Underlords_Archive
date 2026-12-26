// Per-instance registration objects of module client.dll: one definition per shipped file-scope dynamic initializer.
// The name is the string the initializer passes (src: str). The constructor is unrecovered (class named for it);
// callbacks are unrecovered .text functions. A callback address passed in two slots is one function folded by
// the linker, so the second slot is declared as a separate function with the suffix _b.

class FUN_00bad1a0_Registration {
public:
    FUN_00bad1a0_Registration(const char* pszName, void (*pfn1)(), void (*pfn2)(), void (*pfn3)(), void (*pfn4)(), void (*pfn5)(), bool bFlag);
};

void FUN_00074100();
void FUN_00074100_b();
void FUN_00356ca0();
void FUN_00b4f3e0();
void FUN_00b4f550();
void FUN_00b4f5e0();
void FUN_00b4f680();
void FUN_00b4f6e0();
void FUN_00b4f770();
void FUN_00b4f830();
void FUN_00b4f8f0();
void FUN_00b4f9d0();
void FUN_00b4fa40();
void FUN_00b4fb30();
void FUN_00b4fbc0();
void FUN_00b4fc50();
void FUN_00b4fce0();
void FUN_00b4fd50();
void FUN_00b4fdc0();
void FUN_00b4fe30();
void FUN_00b4fea0();
void FUN_00b4fff0();
void FUN_00b50060();
void FUN_00b500d0();
void FUN_00b50200();
void FUN_00b502b0();
void FUN_00b50330();
void FUN_00b503b0();
void FUN_00b50430();
void FUN_00b504b0();
void FUN_00b50520();
void FUN_00b50590();
void FUN_00b50700();
void FUN_00b50780();
void FUN_00b50830();
void FUN_00b508a0();
void FUN_00b50930();
void FUN_00b509c0();
void FUN_00b50a30();
void FUN_00b50aa0();
void FUN_00b50b20();
void FUN_00b50b90();
void FUN_00b50c00();
void FUN_00b50c70();
void FUN_00b50ce0();
void FUN_00b50d50();
void FUN_00b50e10();
void FUN_00b50e80();
void FUN_00b50ef0();
void FUN_00b50f80();
void FUN_00b51010();
void FUN_00b510a0();
void FUN_00b510c0();
void FUN_00b51150();
void FUN_00b512a0();
void FUN_00b51320();
void FUN_00b51390();
void FUN_00b51410();
void FUN_00b51480();
void FUN_00b514f0();
void FUN_00b515a0();
void FUN_00b515f0();
void FUN_00b51640();
void FUN_00b51690();
void FUN_00b516e0();
void FUN_00b51730();
void FUN_00b517b0();
void FUN_00b51830();
void FUN_00b518b0();
void FUN_00b518f0();
void FUN_00b51970();
void FUN_00b519c0();
void FUN_00b51a10();
void FUN_00b51a70();
void FUN_00b51ab0();
void FUN_00b51b00();
void FUN_00b51b50();
void FUN_00b51b90();
void FUN_00b51c20();
void FUN_00b51c60();
void FUN_00b51ca0();
void FUN_00b51d50();
void FUN_00b51db0();
void FUN_00b51e00();
void FUN_00b51e50();
void FUN_00b51ea0();
void FUN_00b51ef0();
void FUN_00b51f30();
void FUN_00b51f70();
void FUN_00b51ff0();
void FUN_00b52030();
void FUN_00b52090();
void FUN_00b520d0();
void FUN_00b52120();
void FUN_00b52170();
void FUN_00b521b0();
void FUN_00b521f0();
void FUN_00b52240();
void FUN_00b52280();
void FUN_00b522c0();
void FUN_00b52300();
void FUN_00b52340();
void FUN_00b52380();
void FUN_00b523f0();
void FUN_00b52430();
void FUN_00b52470();
void FUN_00b524c0();
void FUN_00b52510();
void FUN_00b52570();
void FUN_00b52670();
void FUN_00b526c0();
void FUN_00b52710();
void FUN_00b52760();
void FUN_00b527a0();
void FUN_00b527f0();
void FUN_00b52830();
void FUN_00b52870();
void FUN_00b52990();
void FUN_00b529c0();

// src: str "animation" (dyninit rva 0x6b8f0)
static FUN_00bad1a0_Registration g_animation("animation", FUN_00b515a0, FUN_00b4f3e0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "background-blur" (dyninit rva 0x6bbf0)
static FUN_00bad1a0_Registration g_background_blur("background-blur", FUN_00b515f0, FUN_00b4f550, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "background-color" (dyninit rva 0x6bc50)
static FUN_00bad1a0_Registration g_background_color("background-color", FUN_00b51640, FUN_00b4f5e0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "background-image" (dyninit rva 0x6bd20)
static FUN_00bad1a0_Registration g_background_image("background-image", FUN_00b51690, FUN_00b4f680, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "blur" (dyninit rva 0x6bed0)
static FUN_00bad1a0_Registration g_blur("blur", FUN_00b516e0, FUN_00b4f6e0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "border-radius" (dyninit rva 0x6bf30)
static FUN_00bad1a0_Registration g_border_radius("border-radius", FUN_00b517b0, FUN_00b4f830, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "border" (dyninit rva 0x6c150)
static FUN_00bad1a0_Registration g_border("border", FUN_00b51730, FUN_00b4f770, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "box-shadow" (dyninit rva 0x6ca00)
static FUN_00bad1a0_Registration g_box_shadow("box-shadow", FUN_00b51830, FUN_00b4f8f0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "brightness" (dyninit rva 0x6ca60)
static FUN_00bad1a0_Registration g_brightness("brightness", FUN_00b518b0, FUN_00b4f9d0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "clip" (dyninit rva 0x6cac0)
static FUN_00bad1a0_Registration g_clip("clip", FUN_00b518f0, FUN_00b4fa40, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "context-menu-arrow-position" (dyninit rva 0x6cb20)
static FUN_00bad1a0_Registration g_context_menu_arrow_position("context-menu-arrow-position", FUN_00b51970, FUN_00b4fb30, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "context-menu-body-position" (dyninit rva 0x6cb80)
static FUN_00bad1a0_Registration g_context_menu_body_position("context-menu-body-position", FUN_00b519c0, FUN_00b4fbc0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "context-menu-position" (dyninit rva 0x6cbe0)
static FUN_00bad1a0_Registration g_context_menu_position("context-menu-position", FUN_00b51a10, FUN_00b4fc50, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "contrast" (dyninit rva 0x6cc40)
static FUN_00bad1a0_Registration g_contrast("contrast", FUN_00b51a70, FUN_00b4fce0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "sound" (dyninit rva 0x6cca0)
static FUN_00bad1a0_Registration g_sound("sound", FUN_00b51ab0, FUN_00b4fd50, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "sound-out" (dyninit rva 0x6cd00)
static FUN_00bad1a0_Registration g_sound_out("sound-out", FUN_00b51b00, FUN_00b4fdc0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "flow-children" (dyninit rva 0x6cd60)
static FUN_00bad1a0_Registration g_flow_children("flow-children", FUN_00b51b50, FUN_00b4fe30, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "font" (dyninit rva 0x6cdc0)
static FUN_00bad1a0_Registration g_font("font", FUN_00b51b90, FUN_00b4fea0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "height" (dyninit rva 0x6d0b0)
static FUN_00bad1a0_Registration g_height("height", FUN_00b51c20, FUN_00b4fff0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "hue-rotation" (dyninit rva 0x6d110)
static FUN_00bad1a0_Registration g_hue_rotation("hue-rotation", FUN_00b51c60, FUN_00b50060, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "img-shadow" (dyninit rva 0x6d170)
static FUN_00bad1a0_Registration g_img_shadow("img-shadow", FUN_00b51ca0, FUN_00b500d0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "margin" (dyninit rva 0x6d230)
static FUN_00bad1a0_Registration g_margin("margin", FUN_00b51d50, FUN_00b50200, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "max-height" (dyninit rva 0x6d450)
static FUN_00bad1a0_Registration g_max_height("max-height", FUN_00b51db0, FUN_00b502b0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "max-width" (dyninit rva 0x6d4b0)
static FUN_00bad1a0_Registration g_max_width("max-width", FUN_00b51e00, FUN_00b50330, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "min-height" (dyninit rva 0x6d510)
static FUN_00bad1a0_Registration g_min_height("min-height", FUN_00b51e50, FUN_00b503b0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "min-width" (dyninit rva 0x6d570)
static FUN_00bad1a0_Registration g_min_width("min-width", FUN_00b51ea0, FUN_00b50430, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "-s2-mix-blend-mode" (dyninit rva 0x6d5d0)
static FUN_00bad1a0_Registration g__s2_mix_blend_mode("-s2-mix-blend-mode", FUN_00b51ef0, FUN_00b504b0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "opacity-mask" (dyninit rva 0x6d630)
static FUN_00bad1a0_Registration g_opacity_mask("opacity-mask", FUN_00b51f70, FUN_00b50590, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "opacity" (dyninit rva 0x6d7e0)
static FUN_00bad1a0_Registration g_opacity("opacity", FUN_00b51f30, FUN_00b50520, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "overflow" (dyninit rva 0x6d840)
static FUN_00bad1a0_Registration g_overflow("overflow", FUN_00b51ff0, FUN_00b50700, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "padding" (dyninit rva 0x6d8a0)
static FUN_00bad1a0_Registration g_padding("padding", FUN_00b52030, FUN_00b50780, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "perspective-origin" (dyninit rva 0x6dac0)
static FUN_00bad1a0_Registration g_perspective_origin("perspective-origin", FUN_00b520d0, FUN_00b508a0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "perspective" (dyninit rva 0x6db20)
static FUN_00bad1a0_Registration g_perspective("perspective", FUN_00b52090, FUN_00b50830, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "position" (dyninit rva 0x6db80)
static FUN_00bad1a0_Registration g_position("position", FUN_00b52120, FUN_00b50930, FUN_00b52990, FUN_00074100, FUN_00074100_b, false);
// src: str "pre-transform-rotate2d" (dyninit rva 0x6dd30)
static FUN_00bad1a0_Registration g_pre_transform_rotate2d("pre-transform-rotate2d", FUN_00b52170, FUN_00b509c0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "saturation" (dyninit rva 0x6dd90)
static FUN_00bad1a0_Registration g_saturation("saturation", FUN_00b521b0, FUN_00b50a30, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "pre-transform-scale2d" (dyninit rva 0x6ddf0)
static FUN_00bad1a0_Registration g_pre_transform_scale2d("pre-transform-scale2d", FUN_00b521f0, FUN_00b50aa0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "text-align" (dyninit rva 0x6de50)
static FUN_00bad1a0_Registration g_text_align("text-align", FUN_00b52240, FUN_00b50b20, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "text-decoration-style" (dyninit rva 0x6deb0)
static FUN_00bad1a0_Registration g_text_decoration_style("text-decoration-style", FUN_00b522c0, FUN_00b50c00, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "text-decoration" (dyninit rva 0x6df10)
static FUN_00bad1a0_Registration g_text_decoration("text-decoration", FUN_00b52280, FUN_00b50b90, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "letter-spacing" (dyninit rva 0x6df70)
static FUN_00bad1a0_Registration g_letter_spacing("letter-spacing", FUN_00b52300, FUN_00b50c70, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "text-overflow" (dyninit rva 0x6dfd0)
static FUN_00bad1a0_Registration g_text_overflow("text-overflow", FUN_00b52340, FUN_00b50ce0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "text-shadow" (dyninit rva 0x6e030)
static FUN_00bad1a0_Registration g_text_shadow("text-shadow", FUN_00b52380, FUN_00b50d50, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "text-transform" (dyninit rva 0x6e090)
static FUN_00bad1a0_Registration g_text_transform("text-transform", FUN_00b523f0, FUN_00b50e10, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "texture-sampling" (dyninit rva 0x6e0f0)
static FUN_00bad1a0_Registration g_texture_sampling("texture-sampling", FUN_00b52430, FUN_00b50e80, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "tooltip-arrow-position" (dyninit rva 0x6e150)
static FUN_00bad1a0_Registration g_tooltip_arrow_position("tooltip-arrow-position", FUN_00b52470, FUN_00b50ef0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "tooltip-body-position" (dyninit rva 0x6e1b0)
static FUN_00bad1a0_Registration g_tooltip_body_position("tooltip-body-position", FUN_00b524c0, FUN_00b50f80, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "tooltip-position" (dyninit rva 0x6e210)
static FUN_00bad1a0_Registration g_tooltip_position("tooltip-position", FUN_00b52510, FUN_00b51010, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "transform" (dyninit rva 0x6e270)
static FUN_00bad1a0_Registration g_transform("transform", FUN_00b52570, FUN_00b510a0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "transform-origin" (dyninit rva 0x6e2d0)
static FUN_00bad1a0_Registration g_transform_origin("transform-origin", FUN_00b52670, FUN_00b510c0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "transition" (dyninit rva 0x6e330)
static FUN_00bad1a0_Registration g_transition("transition", FUN_00b526c0, FUN_00b51150, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "ui-scale" (dyninit rva 0x6e550)
static FUN_00bad1a0_Registration g_ui_scale("ui-scale", FUN_00b52710, FUN_00b512a0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "visibility" (dyninit rva 0x6e700)
static FUN_00bad1a0_Registration g_visibility("visibility", FUN_00b52760, FUN_00b51320, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "wash-color" (dyninit rva 0x6e760)
static FUN_00bad1a0_Registration g_wash_color("wash-color", FUN_00b527a0, FUN_00b51390, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "white-space" (dyninit rva 0x6e7c0)
static FUN_00bad1a0_Registration g_white_space("white-space", FUN_00b527f0, FUN_00b51410, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
// src: str "width" (dyninit rva 0x6e820)
static FUN_00bad1a0_Registration g_width("width", FUN_00b52830, FUN_00b51480, FUN_00b529c0, FUN_00074100, FUN_00074100_b, false);
// src: str "z-index" (dyninit rva 0x6e880)
static FUN_00bad1a0_Registration g_z_index("z-index", FUN_00b52870, FUN_00b514f0, FUN_00356ca0, FUN_00074100, FUN_00074100_b, false);
