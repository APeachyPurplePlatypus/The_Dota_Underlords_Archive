// src: RTTI/caller CHudCloseCaption (client.dll:0x8b29d0 stores callback pointer at +0x48)
// client.dll:0x8b5780 (58 B)
#include <stdint.h>
#include <string>

struct CHudCloseCaptionQueueEntry {
    uint64_t m_uMeta0;        // +0x00
    uint64_t m_uMeta1;        // +0x08
    uint64_t m_uMeta2;        // +0x10
    std::string* m_pToken;    // +0x18
    float m_flDuration;       // +0x20
    uint8_t m_nFlags;         // +0x24
};

class CHudCloseCaptionDispatch {
public:
    uint8_t m_HeaderPrefix[0x111]; // RULE-EXCEPTION: filler-member, local single-function view of CHudCloseCaption
    bool m_bActive;                // +0x111

    void EmitQueuedCaption(const CHudCloseCaptionQueueEntry* pEntry);
};

extern void CHudCloseCaption_EmitToken(CHudCloseCaptionDispatch* pSelf, const char* pszToken,
                                       float flDuration, int32_t nFlags, bool bFromQueue, bool bSilent); // src: client.dll:0x8b3760

static inline const char* UnwrapCaptionStr(const std::string& s) {
    return s.c_str();
}

void CHudCloseCaptionDispatch::EmitQueuedCaption(const CHudCloseCaptionQueueEntry* pEntry) {
    m_bActive = true;
    int32_t nFlags = pEntry->m_nFlags;
    CHudCloseCaption_EmitToken(this, UnwrapCaptionStr(*pEntry->m_pToken), pEntry->m_flDuration,
                               nFlags, true, false);
}
