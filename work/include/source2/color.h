#pragma once
// public/color.h (Source SDK 2013): 4-byte RGBA colour (class Color; KeyValues::GetColor returns it by value).
class Color {
public:
    Color() { *((int*)this) = 0; }
    Color(int _r, int _g, int _b) { SetColor(_r, _g, _b, 0); }
    Color(int _r, int _g, int _b, int _a) { SetColor(_r, _g, _b, _a); }
    void SetColor(int _r, int _g, int _b, int _a = 0) {
        _color[0] = (unsigned char)_r;
        _color[1] = (unsigned char)_g;
        _color[2] = (unsigned char)_b;
        _color[3] = (unsigned char)_a;
    }
    int GetRawColor() const { return *((int*)this); }
    unsigned char& operator[](int index) { return _color[index]; }             // public SDK color.h
    const unsigned char& operator[](int index) const { return _color[index]; }
    int r() const { return _color[0]; }
    int g() const { return _color[1]; }
    int b() const { return _color[2]; }
    int a() const { return _color[3]; }

private:
    unsigned char _color[4];
};
static_assert(sizeof(Color) == 4, "Color size");
