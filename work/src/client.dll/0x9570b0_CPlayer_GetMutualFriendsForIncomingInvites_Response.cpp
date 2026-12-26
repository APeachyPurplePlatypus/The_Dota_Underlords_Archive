#include "source2/player_incoming_invite_mutual_friend_list.h"

// src: RTTI - response Clear, including the repeated child resets and unknown fields.
void CPlayer_GetMutualFriendsForIncomingInvites_Response::Clear() {
    incoming_invite_mutual_friends_lists_.Clear();
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}
