// client.dll: scalar deleting destructors of the CGameMessageDelegateHook<message> instances: the destructor unregisters the hook
// (FUN_6e6020(this, this)), destroys the delegate list member at +8 (FUN_2598d0) and deletes the object.
// src: RTTI CGameMessageDelegateHook; FUN_6e6020; FUN_2598d0
#include <stddef.h>
#include <stdint.h>
void operator delete(void*, size_t);

extern void FUN_6e6020(void* pHook, void* pKey); // src: FUN_6e6020
struct CDelegateList { ~CDelegateList(); }; // guess: type of the member at +8 (destructor FUN_2598d0)
template <class T> class CGameMessageDelegateHook {
public:
    virtual ~CGameMessageDelegateHook() { FUN_6e6020(this, this); }
    CDelegateList m_Delegates;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};
class CEntityMessageRemoveAllDecals_t;
class CUserMessageCameraTransition_t;
class CUserMessageCloseCaptionDirect_t;
class CUserMessageCloseCaptionPlaceholder_t;
class CUserMessageCloseCaption_t;
class CUserMessageFade_t;
class CUserMessageRequestState_t;
class CUserMessageRumble_t;
class CUserMessageShake_t;
class CUserMessageVoiceMask_t;
template class CGameMessageDelegateHook<CEntityMessageRemoveAllDecals_t>; // FUN_7e3020
template class CGameMessageDelegateHook<CUserMessageCameraTransition_t>; // FUN_835960
template class CGameMessageDelegateHook<CUserMessageRumble_t>; // FUN_8359b0
template class CGameMessageDelegateHook<CUserMessageShake_t>; // FUN_8ac570
template class CGameMessageDelegateHook<CUserMessageFade_t>; // FUN_8ac5c0
template class CGameMessageDelegateHook<CUserMessageRequestState_t>; // FUN_8b08b0
template class CGameMessageDelegateHook<CUserMessageVoiceMask_t>; // FUN_8b0900
template class CGameMessageDelegateHook<CUserMessageCloseCaption_t>; // FUN_8b84d0
template class CGameMessageDelegateHook<CUserMessageCloseCaptionDirect_t>; // FUN_8b8520
template class CGameMessageDelegateHook<CUserMessageCloseCaptionPlaceholder_t>; // FUN_8b8570
