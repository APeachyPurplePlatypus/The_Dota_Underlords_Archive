#pragma once
// src: Source SDK public/Color.h (class Color: 4 bytes, user constructors, SetRawColor/GetRawColor, user operator=).
//      "class" per the tier0 import manglings in client.dll (?ConColorMsg@@YAXAEBVColor@@PEBDZZ,
//      ?LoggingSystem_Log@@YA?AW4LoggingResponse_t@@HW4LoggingSeverity_t@@VColor@@PEBDZZ).
//      The frozen work/include/source2/interpolated_var.h declares a struct Color without SetRawColor/operator=;
//      do not include both in one translation unit.
// src: tier0 logging.h: LoggingSystem_FindChannel / LoggingSystem_GetChannelColor are undecorated tier0.dll
//      imports (extern "C"); the channel colour comes back in eax as a raw 32-bit colour (client.dll:0x8bbbc1).
// src: mathlib.h RGBtoHSV (client.dll:0xadc260) / HSVtoRGB (client.dll:0xad8cd0).
#include "w155_mathlib_vector.h"

class Color
{
public:
	// constructors
	Color()
	{
		*( (int *)this ) = 0;
	}
	Color( int _r, int _g, int _b )
	{
		SetColor( _r, _g, _b, 0 );
	}
	Color( int _r, int _g, int _b, int _a )
	{
		SetColor( _r, _g, _b, _a );
	}

	// set the color
	// r - red component (0-255)
	// g - green component (0-255)
	// b - blue component (0-255)
	// a - alpha component, controls transparency (0 - transparent, 255 - opaque);
	void SetColor( int _r, int _g, int _b, int _a = 0 )
	{
		_color[0] = (unsigned char)_r;
		_color[1] = (unsigned char)_g;
		_color[2] = (unsigned char)_b;
		_color[3] = (unsigned char)_a;
	}

	void SetRawColor( int color32 )
	{
		*( (int *)this ) = color32;
	}

	int GetRawColor() const
	{
		return *( (int *)this );
	}

	inline int r() const { return _color[0]; }
	inline int g() const { return _color[1]; }
	inline int b() const { return _color[2]; }
	inline int a() const { return _color[3]; }

	Color &operator=( const Color &rhs )
	{
		SetRawColor( rhs.GetRawColor() );
		return *this;
	}

private:
	unsigned char _color[4];
};

typedef int LoggingChannelID_t;
#define LOGGING_CHANNEL_ID_INVALID -1

extern "C" __declspec(dllimport) LoggingChannelID_t LoggingSystem_FindChannel( const char *pChannelName );
extern "C" __declspec(dllimport) int LoggingSystem_GetChannelColor( LoggingChannelID_t channelID );

void RGBtoHSV( const Vector &rgb, Vector &hsv );
void HSVtoRGB( const Vector &hsv, Vector &rgb );

#ifndef V_ARRAYSIZE
#define V_ARRAYSIZE( p ) ( sizeof( p ) / sizeof( p[0] ) ) // src: tier0 basetypes.h
#endif
