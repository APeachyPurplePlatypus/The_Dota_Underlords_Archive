// FUN_0037e0 (client.dll): file-scope dynamic initializer. Constructs one static
// registration object named "DACPopupCityCrawlChallenges". The class has no
// destructor, so there is no atexit tail, only a return.
// src: str "DACPopupCityCrawlChallenges"
//
//   constructor  FUN_00b13bc0  (this, data, name, flags = 0, value, callback)

class FUN_00b13bc0_Registration {
public:
    FUN_00b13bc0_Registration(const void* pA, const char* pszName, int nFlags,
                              void* pValue, void (*pfnCallback)());
};

// .data object and a .data pointer value, types not recovered.
extern const char g_client_popup_a_data[];
extern void* g_client_popup_value;
// .text callback at 0x092e50 (not recovered).
void FUN_092e50();

static FUN_00b13bc0_Registration g_DACPopupCityCrawlChallenges(
    g_client_popup_a_data, "DACPopupCityCrawlChallenges", 0, g_client_popup_value, FUN_092e50);
