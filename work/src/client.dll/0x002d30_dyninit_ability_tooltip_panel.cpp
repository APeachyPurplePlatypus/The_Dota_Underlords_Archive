// FUN_002d30 (client.dll): file-scope dynamic initializer. Constructs one static
// registration object named "AbilityTooltipPanel" with two .text callbacks and a
// .data pointer value. The class has no destructor, so the initializer just returns.
// src: str "AbilityTooltipPanel"
//
//   constructor  FUN_00b13bc0  (this, data, name, callback, value, callback2)

class FUN_00b13bc0_Registration {
public:
    FUN_00b13bc0_Registration(const void* pA, const char* pszName, void (*pfnCallback)(),
                              void* pValue, void (*pfnCallback2)());
};

// .data object, .data pointer value and .text callbacks (types not recovered).
extern const char g_ability_tooltip_panel_data[];
extern void* g_ability_tooltip_panel_value;
void FUN_091220();
void FUN_0c39b0();

static FUN_00b13bc0_Registration g_ability_tooltip_panel(
    g_ability_tooltip_panel_data, "AbilityTooltipPanel", FUN_091220,
    g_ability_tooltip_panel_value, FUN_0c39b0);
