// src: str "removed reward lock '%s'" in RemoveLock. The atexit stub at 0xc78450 destroys the shared queue.
#include "source2/client_reward_popup_queue.h"

CDACRewardPopupQueue::~CDACRewardPopupQueue() = default;
