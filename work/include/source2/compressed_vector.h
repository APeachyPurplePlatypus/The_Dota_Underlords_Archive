#pragma once
// src: public Source SDK mathlib/compressed_vector.h (float16 / float16_with_assign); only what the response-rules
//      value structs need. client.dll:0x5d7d00 / server.dll:0x6e3dd0 is the out-of-line copy of
//      `float16_with_assign::operator=(const float&)` (clamps to +-65504, packs sign / biased exponent / mantissa into
//      16 bits); the schema class ops of ResponseParams call it eight times per construction.
#include <stdint.h>

const int float32bias = 127;
const int float16bias = 15;
const float maxfloat16bits = 65504.0f;

class float16 {
public:
    void Init() { m_storage.rawWord = 0; }
    uint16_t GetBits() const { return m_storage.rawWord; }
    void SetFloat(float in) { m_storage.rawWord = ConvertFloatTo16bits(in); }
    float GetFloat() const { return Convert16bitToFloat(m_storage.rawWord); }

protected:
    union float32bits {
        float rawFloat;
        struct {
            unsigned int mantissa : 23;
            unsigned int biased_exponent : 8;
            unsigned int sign : 1;
        } bits;
    };

    union float16bits {
        uint16_t rawWord;
        struct {
            uint16_t mantissa : 10;
            uint16_t biased_exponent : 5;
            uint16_t sign : 1;
        } bits;
    };

    static bool IsNaN(float16bits in) { return in.bits.biased_exponent == 31 && in.bits.mantissa != 0; }
    static bool IsInfinity(float16bits in) { return in.bits.biased_exponent == 31 && in.bits.mantissa == 0; }

    // src: public Source SDK mathlib/compressed_vector.h; expanded twice in client.dll:0xbf4800
    static float Convert16bitToFloat(unsigned short input) {
        float32bits output;
        const float16bits& inFloat = *reinterpret_cast<const float16bits*>(&input);

        if (IsInfinity(inFloat))
            return maxfloat16bits * ((inFloat.bits.sign == 1) ? -1.0f : 1.0f);
        if (IsNaN(inFloat))
            return 0.0f;

        if (inFloat.bits.biased_exponent == 0 && inFloat.bits.mantissa != 0) {
            // denorm
            const float half_denorm = (1.0f / 16384.0f); // 2^-14
            float mantissa = ((float)(inFloat.bits.mantissa)) / 1024.0f;
            float sgn = (inFloat.bits.sign) ? -1.0f : 1.0f;
            output.rawFloat = sgn * mantissa * half_denorm;
        } else {
            // regular number
            unsigned mantissa = inFloat.bits.mantissa;
            unsigned biased_exponent = inFloat.bits.biased_exponent;
            unsigned sign = ((unsigned)inFloat.bits.sign) << 31;
            biased_exponent = ((biased_exponent - float16bias + float32bias) * (biased_exponent != 0)) << 23;
            mantissa <<= (23 - 10);

            *reinterpret_cast<unsigned*>(&output) = (mantissa | biased_exponent | sign);
        }
        return output.rawFloat;
    }

    static uint16_t ConvertFloatTo16bits(float input) {
        if (input > maxfloat16bits)
            input = maxfloat16bits;
        else if (input < -maxfloat16bits)
            input = -maxfloat16bits;

        float16bits output;
        float32bits inFloat;

        inFloat.rawFloat = input;

        output.bits.sign = inFloat.bits.sign;

        if ((inFloat.bits.biased_exponent == 0) && (inFloat.bits.mantissa == 0)) {
            // zero
            output.bits.mantissa = 0;
            output.bits.biased_exponent = 0;
        } else if ((inFloat.bits.biased_exponent == 0) && (inFloat.bits.mantissa != 0)) {
            // denorm -- denorm float maps to 0 half
            output.bits.mantissa = 0;
            output.bits.biased_exponent = 0;
        } else if ((inFloat.bits.biased_exponent == 0xff) && (inFloat.bits.mantissa == 0)) {
            // infinity maps to maxfloat
            output.bits.mantissa = 0x3ff;
            output.bits.biased_exponent = 0x1e;
        } else if ((inFloat.bits.biased_exponent == 0xff) && (inFloat.bits.mantissa != 0)) {
            // NaN maps to zero
            output.bits.mantissa = 0;
            output.bits.biased_exponent = 0;
        } else {
            // regular number
            int new_exp = inFloat.bits.biased_exponent - float32bias;

            if (new_exp < -24) {
                // this maps to 0
                output.bits.mantissa = 0;
                output.bits.biased_exponent = 0;
            }

            if (new_exp < -14) {
                // this maps to a denorm
                output.bits.biased_exponent = 0;
                unsigned int exp_val = (unsigned int)(-14 - (inFloat.bits.biased_exponent - float32bias));
                if (exp_val > 0 && exp_val < 11) {
                    output.bits.mantissa = (1 << (10 - exp_val)) + (inFloat.bits.mantissa >> (13 + exp_val));
                }
            } else if (new_exp > 15) {
                // too big, maps to maxfloat
                output.bits.mantissa = 0x3ff;
                output.bits.biased_exponent = 0x1e;
            } else {
                output.bits.biased_exponent = new_exp + 15;
                output.bits.mantissa = (inFloat.bits.mantissa >> 13);
            }
        }
        return output.rawWord;
    }

    float16bits m_storage;
};
static_assert(sizeof(float16) == 2, "float16 size");

class float16_with_assign : public float16 {
public:
    float16_with_assign& operator=(const float& other) {
        SetFloat(other);
        return *this;
    }
    operator float() const { return GetFloat(); }
};
static_assert(sizeof(float16_with_assign) == 2, "float16_with_assign size");
