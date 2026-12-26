// src: str "CNetworkedQuantizedFloat::QuantizeInPlace", "Field %s tried to quantize an out-of-range value"
//      (server.dll:0x722160, client.dll:0x619ca0, 497 B each)
#include "source2/networked_quantized_float.h"
#include "source2/tier1/utlmemory.h"

CNetworkedQuantizedFloat& CNetworkedQuantizedFloat::QuantizeInPlace() {
    if (m_nEncoder != 0xffff) {
        const CQuantizedFloatEncoder* pEncoder = static_cast<const CQuantizedFloatEncoder*>(GetQuantizedFloatEncoderByIndex(m_nEncoder));
        pEncoder->Quantize(m_pszName, m_flValue, m_flValue);
        return *this;
    }
    UTL_ERROR("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\networksystem\\networkquantizedtypes.h", 0x41,
              "CNetworkedQuantizedFloat::QuantizeInPlace",
              "CNetworkedQuantizedFloat:  called before encoder initialized, use DECLARE_NETWORK_QUANTIZED_FLOAT_NETWORKVAR or DECLARE_NETWORK_QUANTIZED_FLOAT to make sure the encoder is initialized;\n");
}
