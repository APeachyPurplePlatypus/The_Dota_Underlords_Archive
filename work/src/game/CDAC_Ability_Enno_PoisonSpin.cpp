// src: RTTI CDAC_Ability_Enno_PoisonSpin
class CDAC_Ability_Underlord {};

class CDAC_Ability_Enno_PoisonSpin : public CDAC_Ability_Underlord {
public:
    virtual float GetVFunc1(int nNumTargets);
    virtual float GetVFunc2(int nNumTargets);
    virtual float GetDamage(int nNumTargets);
};

float CDAC_Ability_Enno_PoisonSpin::GetDamage(int nNumTargets) {
    float a = this->GetVFunc1(nNumTargets);
    float b = this->GetVFunc2(nNumTargets);
    return a * b;
}