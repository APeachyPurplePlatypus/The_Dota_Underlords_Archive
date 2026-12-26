// Deleting destructors of the Steam callbacks of panorama's web page panel. They have 0x28 bytes, not 0x20: CHTML has more than one
// base class, so a pointer to its member function takes 16 bytes.
// src: RTTI .?AV?$CCallback@VCHTML@panorama@@UHTML_CloseBrowser_t@@$0A@@@ (client.dll:0xcd47f0), HTML_SetCursor_t (0xcd4a98),
//      HTML_SearchResults_t (0xcd4958); public Steamworks SDK steam/isteamhtmlsurface.h (payloads).
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_panorama_html.h"
#include "source2/steam_callback.h"

struct HTML_CloseBrowser_t {
    enum { k_iCallback = 4504 };
    uint32_t unBrowserHandle;
};
struct HTML_SearchResults_t {
    enum { k_iCallback = 4509 };
    uint32_t unBrowserHandle;
    uint32_t unResults;
    uint32_t unCurrentMatch;
};
struct HTML_SetCursor_t {
    enum { k_iCallback = 4522 };
    uint32_t unBrowserHandle;
    uint32_t eMouseCursor;
};

template class CCallback<panorama::CHTML, HTML_CloseBrowser_t>;
template class CCallback<panorama::CHTML, HTML_SetCursor_t>;
template class CCallback<panorama::CHTML, HTML_SearchResults_t>;
