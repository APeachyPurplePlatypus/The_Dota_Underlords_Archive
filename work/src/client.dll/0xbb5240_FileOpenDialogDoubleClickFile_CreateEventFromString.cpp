// src: str "FileOpenDialogDoubleClickFile" (event type client.dll:0x104dd58; the event registration stub client.dll:0x072980 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent1@I@panorama@@
// panorama.lib: FileOpenDialogDoubleClickFile(unsigned int) panel event, CreateEventFromString (client.dll:0xbb5240, 436 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.
// Alias note (coordinator ruling 2026-11-29 on linker-folded overloads): the argument parser the shipped code calls,
//      client.dll:0xaf4530, is recorded as `ParseEventArg(int*, ...)`; the `ParseEventArg(unsigned int*, ...)` overload
//      this event uses compiles to the identical 149 bytes and the linker kept one copy (proof: work/cal/p12/foldproof.cpp).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class FileOpenDialogDoubleClickFile {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104dd58

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, unsigned int a0) {
        return new CUIPanelEvent1<unsigned int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xbb5240 (436 B)
IUIEvent* FileOpenDialogDoubleClickFile::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<FileOpenDialogDoubleClickFile, unsigned int>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
