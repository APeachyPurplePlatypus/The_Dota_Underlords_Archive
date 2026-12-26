// The global stack of render views, with its first view, and its exit function.
// src: server.dll:0x0579c0 pushes one entry, clears its view set-up and marks it as a 2D view; server.dll:0xc3dc60 is the exit function
//      that it registers.
#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>
#include "source2/render_view_stack.h"

// guess: name; a stack that starts with one 2D view
class CServerRenderViewStack : public CRenderViewStack {
public:
    CServerRenderViewStack() {
        int i = Push();
        memset(&Element(i).m_View, 0, sizeof(CViewSetup));
        Element(i).m_bIs2D = true;
    }
};

static CServerRenderViewStack s_ServerRenderViewStack;
