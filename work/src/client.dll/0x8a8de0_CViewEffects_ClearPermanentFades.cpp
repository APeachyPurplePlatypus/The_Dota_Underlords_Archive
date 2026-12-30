// src: RTTI CViewEffects, client.dll:0x8a8de0 (vtable slot 7), Source SDK 2013 game/client/view_effects.cpp
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_vieweffects.h"

void CViewEffects::ClearPermanentFades()
{
    for (int i = m_FadeList.Count() - 1; i >= 0; --i) {
        screenfade_t* pFade = m_FadeList[i];
        if (pFade->Flags & FFADE_STAYOUT) {
            m_FadeList.FindAndRemove(pFade);
            delete pFade;
        }
    }
}
