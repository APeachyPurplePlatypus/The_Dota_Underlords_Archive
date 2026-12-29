// src: dynamic initialiser of a file-static table, see sound_bucket_table.h. guess: the variable name.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/sound_bucket_table.h"

// server.dll:0x57e70, client.dll:0x28750
static SoundBucketTable_t g_OperatorBucketTable(k_nSoundBucketCount);
