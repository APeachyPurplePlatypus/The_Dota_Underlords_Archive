// src: RTTI .?AV?$CUIEvent1@AEBVCMsgServerToClientClickMsg@@@panorama@@ (client.dll:0x18c120, 162 B, 5ch)
// Linked with /GL and --protobuf-obj dac_gamemessages@NONE so ~CMsgServerToClientClickMsg inlines naturally.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "dac_gamemessages.pb.h"
#include "source2/panorama_event.h"

namespace panorama {
template <>
struct CUIEventArgTraits<const CMsgServerToClientClickMsg&> {
    using StorageType = CMsgServerToClientClickMsg;
    static const CMsgServerToClientClickMsg& ToArg(const CMsgServerToClientClickMsg& v) { return v; }
    static const CMsgServerToClientClickMsg& ToInit(const CMsgServerToClientClickMsg& v) { return v; }
    static void Clear(CMsgServerToClientClickMsg&) {}
};
} // namespace panorama

panorama::CUIEvent1<const CMsgServerToClientClickMsg&>* NewClickMsgEvent(
    CUIEventType eventType, const panorama::IUIPanel* pTarget, const CMsgServerToClientClickMsg& msg) {
    return new panorama::CUIEvent1<const CMsgServerToClientClickMsg&>(eventType, pTarget, msg);
}
