// src: dynamic initialiser of a file-static table, see sound_bucket_table.h. guess: the variable name.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/sound_bucket_table.h"

// server.dll:0x57b00, client.dll:0x283e0
static SoundBucketTable_t g_OpvarBucketTable(k_nSoundBucketCount);
