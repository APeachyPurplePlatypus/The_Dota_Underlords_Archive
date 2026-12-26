// src: guess - parse uint16 token via helper and pass to host vcall slot 0x718/8
#include <stdint.h>

struct Token {
    uint16_t m_Value;
};

struct IStyleHost {
    virtual void S0() = 0; virtual void S1() = 0; virtual void S2() = 0; virtual void S3() = 0;
    virtual void S4() = 0; virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0;
    virtual void S8() = 0; virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0;
    virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
    virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
    virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0; virtual void S31() = 0;
    virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0; virtual void S35() = 0;
    virtual void S36() = 0; virtual void S37() = 0; virtual void S38() = 0; virtual void S39() = 0;
    virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0; virtual void S43() = 0;
    virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0; virtual void S47() = 0;
    virtual void S48() = 0; virtual void S49() = 0; virtual void S50() = 0; virtual void S51() = 0;
    virtual void S52() = 0; virtual void S53() = 0; virtual void S54() = 0; virtual void S55() = 0;
    virtual void S56() = 0; virtual void S57() = 0; virtual void S58() = 0; virtual void S59() = 0;
    virtual void S60() = 0; virtual void S61() = 0; virtual void S62() = 0; virtual void S63() = 0;
    virtual void S64() = 0; virtual void S65() = 0; virtual void S66() = 0; virtual void S67() = 0;
    virtual void S68() = 0; virtual void S69() = 0; virtual void S70() = 0; virtual void S71() = 0;
    virtual void S72() = 0; virtual void S73() = 0; virtual void S74() = 0; virtual void S75() = 0;
    virtual void S76() = 0; virtual void S77() = 0; virtual void S78() = 0; virtual void S79() = 0;
    virtual void S80() = 0; virtual void S81() = 0; virtual void S82() = 0; virtual void S83() = 0;
    virtual void S84() = 0; virtual void S85() = 0; virtual void S86() = 0; virtual void S87() = 0;
    virtual void S88() = 0; virtual void S89() = 0; virtual void S90() = 0; virtual void S91() = 0;
    virtual void S92() = 0; virtual void S93() = 0; virtual void S94() = 0; virtual void S95() = 0;
    virtual void S96() = 0; virtual void S97() = 0; virtual void S98() = 0; virtual void S99() = 0;
    virtual void S100() = 0; virtual void S101() = 0; virtual void S102() = 0; virtual void S103() = 0;
    virtual void S104() = 0; virtual void S105() = 0; virtual void S106() = 0; virtual void S107() = 0;
    virtual void S108() = 0; virtual void S109() = 0; virtual void S110() = 0; virtual void S111() = 0;
    virtual void S112() = 0; virtual void S113() = 0; virtual void S114() = 0; virtual void S115() = 0;
    virtual void S116() = 0; virtual void S117() = 0; virtual void S118() = 0; virtual void S119() = 0;
    virtual void S120() = 0; virtual void S121() = 0; virtual void S122() = 0; virtual void S123() = 0;
    virtual void S124() = 0; virtual void S125() = 0; virtual void S126() = 0; virtual void S127() = 0;
    virtual void S128() = 0; virtual void S129() = 0; virtual void S130() = 0; virtual void S131() = 0;
    virtual void S132() = 0; virtual void S133() = 0; virtual void S134() = 0; virtual void S135() = 0;
    virtual void S136() = 0; virtual void S137() = 0; virtual void S138() = 0; virtual void S139() = 0;
    virtual void S140() = 0; virtual void S141() = 0; virtual void S142() = 0; virtual void S143() = 0;
    virtual void S144() = 0; virtual void S145() = 0; virtual void S146() = 0; virtual void S147() = 0;
    virtual void S148() = 0; virtual void S149() = 0; virtual void S150() = 0; virtual void S151() = 0;
    virtual void S152() = 0; virtual void S153() = 0; virtual void S154() = 0; virtual void S155() = 0;
    virtual void S156() = 0; virtual void S157() = 0; virtual void S158() = 0; virtual void S159() = 0;
    virtual void S160() = 0; virtual void S161() = 0; virtual void S162() = 0; virtual void S163() = 0;
    virtual void S164() = 0; virtual void S165() = 0; virtual void S166() = 0; virtual void S167() = 0;
    virtual void S168() = 0; virtual void S169() = 0; virtual void S170() = 0; virtual void S171() = 0;
    virtual void S172() = 0; virtual void S173() = 0; virtual void S174() = 0; virtual void S175() = 0;
    virtual void S176() = 0; virtual void S177() = 0; virtual void S178() = 0; virtual void S179() = 0;
    virtual void S180() = 0; virtual void S181() = 0; virtual void S182() = 0; virtual void S183() = 0;
    virtual void S184() = 0; virtual void S185() = 0; virtual void S186() = 0; virtual void S187() = 0;
    virtual void S188() = 0; virtual void S189() = 0; virtual void S190() = 0; virtual void S191() = 0;
    virtual void S192() = 0; virtual void S193() = 0; virtual void S194() = 0; virtual void S195() = 0;
    virtual void S196() = 0; virtual void S197() = 0; virtual void S198() = 0; virtual void S199() = 0;
    virtual void S200() = 0; virtual void S201() = 0; virtual void S202() = 0; virtual void S203() = 0;
    virtual void S204() = 0; virtual void S205() = 0; virtual void S206() = 0; virtual void S207() = 0;
    virtual void S208() = 0; virtual void S209() = 0; virtual void S210() = 0; virtual void S211() = 0;
    virtual void S212() = 0; virtual void S213() = 0; virtual void S214() = 0; virtual void S215() = 0;
    virtual void S216() = 0; virtual void S217() = 0; virtual void S218() = 0; virtual void S219() = 0;
    virtual void S220() = 0; virtual void S221() = 0; virtual void S222() = 0; virtual void S223() = 0;
    virtual void S224() = 0; virtual void S225() = 0; virtual void S226() = 0;
    virtual void SetToken(const Token* pToken) = 0;
};

Token* ParseStyleToken(Token* pOut, const char* pszText);

struct CStyleSetter {
    uint64_t m_Vtbl;
    IStyleHost* m_pHost;
    bool ApplyToken(void* pUnused, const char* pszText);
};

bool CStyleSetter::ApplyToken(void*, const char* pszText) {
    Token tmp;
    Token tok = *ParseStyleToken(&tmp, pszText);
    m_pHost->SetToken(&tok);
    return true;
}