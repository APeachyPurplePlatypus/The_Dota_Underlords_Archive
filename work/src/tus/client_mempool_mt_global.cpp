// src: client.dll, a static pool of 0x40-byte blocks, 1000 a blob, with a mutex behind it (public SDK public/mempool.h
//      CMemoryPoolMT). Only the initialiser and the exit destructor use it in this module. Area game.
#include "source2/tier1/mempool_mt.h"

static CMemoryPoolMT g_BlockPool64(0x40, 1000, 8, 2); // client.dll:0x63940, exit destructor 0xc86c60; guess: name
