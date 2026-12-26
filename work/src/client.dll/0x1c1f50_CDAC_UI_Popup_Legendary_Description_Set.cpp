// src: RTTI CDAC_UI_Popup_Legendary_Description (FUN_1c1f50)
// guess: name of the function; the class is the RTTI name of the vtable that holds it.
extern const char g_empty[];
class CDAC_UI_Popup_Legendary_Description { public: char unk0[0x58]; const char* desc; const char* title; void Set(const char*, const char*); void SetDescriptionVariables(); };
static_assert(__builtin_offsetof(CDAC_UI_Popup_Legendary_Description, desc) == 0x58, "layout");
static_assert(__builtin_offsetof(CDAC_UI_Popup_Legendary_Description, title) == 0x60, "layout");
void CDAC_UI_Popup_Legendary_Description::SetDescriptionVariables() { Set("legendary_desc", desc ? desc : g_empty); Set("legendary_title", title ? title : g_empty); }
