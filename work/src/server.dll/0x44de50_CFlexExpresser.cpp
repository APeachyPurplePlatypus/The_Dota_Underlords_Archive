// src: RTTI (.?AVCFlexExpresser@@ in server.dll:0x44de50, 134 B)
//      server.dll:0x7aedd0 (CAI_Expresser dtor), server.dll:0x7e6f40 (base dtor)
// Canonical Source 2 CFlexExpresser scalar deleting dtor (size 0x2890).

#include <stddef.h>
#include <stdint.h>

struct CAI_Expresser {
    uint8_t m_aData[0x68]; // RULE-EXCEPTION: filler-member, opaque expresser state
    ~CAI_Expresser(); // src: server.dll:0x7aedd0
};
static_assert(sizeof(CAI_Expresser) == 0x68, "CAI_Expresser size");

class CFlexExpresserShim {
public:
    virtual ~CFlexExpresserShim(); // src: server.dll:0x7e6f40
    uint8_t m_aBase[0x2870]; // +0x08..+0x2878 // RULE-EXCEPTION: filler-member, opaque base body
    CAI_Expresser* m_pExpresser; // +0x2878
};

class CAI_ExpresserSink {
public:
    virtual void PlaceholderHost() {}
    uint8_t m_aTail[0x08]; // +0x2888..+0x2890 // RULE-EXCEPTION: filler-member, opaque host tail
};

class CFlexExpresser : public CFlexExpresserShim, public CAI_ExpresserSink {
public:
    CFlexExpresser();
    ~CFlexExpresser() override {
        delete m_pExpresser;
        m_pExpresser = nullptr;
    }
};
static_assert(offsetof(CFlexExpresser, m_pExpresser) == 0x2878, "m_pExpresser");
static_assert(sizeof(CFlexExpresser) == 0x2890, "CFlexExpresser size");

// Emit implicit scalar deleting dtor (server.dll:0x44de50, 134 B)
CFlexExpresser::CFlexExpresser() {}
