#pragma once
// src: public Source SDK studio.h, the number of a flex controller within one model
enum LocalFlexController_t {
    // this isn't really an enum - its just a typed int.
    DUMMY_FLEX_CONTROLLER = 0x7fffffff // make take 32 bits
};
inline LocalFlexController_t& operator++(LocalFlexController_t& a) { return a = LocalFlexController_t(int(a) + 1); }
inline LocalFlexController_t operator++(LocalFlexController_t& a, int) {
    LocalFlexController_t t = a;
    a = LocalFlexController_t(int(a) + 1);
    return t;
}
