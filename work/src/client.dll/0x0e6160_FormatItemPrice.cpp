#include "source2/client_dac_gcsystem.h"
#include "source2/interfaces/ilocalize.h"
#include "source2/tier0/bufferstring_growable.h"

// src: guess - shared by the dac_item_price and dac_item_base_price text callbacks.
const char* FormatItemPrice(uint32_t unAmount) {
    static CBufferStringGrowable<32> s_price;
    if (unAmount)
        g_pLocalize->FormatCurrencyToBuffer(&s_price, unAmount, g_DACClientGCSystem.m_eWalletCurrency, -1, false);
    else
        s_price.Clear();
    return s_price.Get();
}
