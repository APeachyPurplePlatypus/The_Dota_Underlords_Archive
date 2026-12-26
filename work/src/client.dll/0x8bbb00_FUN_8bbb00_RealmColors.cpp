// FUN_8bbb00 -- client.dll 0x8bbb00 (492 B, 3-chunk chain). Real name unknown (the frozen
// work/include/source2/interpolated_var.h calls it GetInterpContextColor, without string evidence).
// src: str "Client", "Server" (tier0 logging channel names), RGBtoHSV 0xadc260 / HSVtoRGB 0xad8cd0 callees,
//      callers 0x257e50 / 0x2a2d10 / 0x300030 (CInterpolatedVar* debug spew colouring by context index).
// Returns one of three colours (table entry 0 magenta, 1 = "Client" channel colour, 2 = "Server" channel colour),
// desaturated to 0.3 once on first use. The table is indexed with nContext + 1 (the shipped lea takes the table
// address + 4: client.dll 0x8bbcd0 -> 0x119ef14, table at 0x119ef10; server.dll -> 0x1307cfc, table 0x1307cf8), so
// context -1 is the magenta entry (rf1 2026-11-29, ra1 reference-target audit).
// Area recipe: game (14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast).
#include "include/w210_color.h"

// Colour of a tier0 logging channel, or the given default when the channel does not exist.
static Color GetLoggingChannelColor( const char *pChannelName, Color defaultColor )
{
	LoggingChannelID_t channelID = LoggingSystem_FindChannel( pChannelName );
	if ( channelID == LOGGING_CHANNEL_ID_INVALID )
		return defaultColor;

	Color color;
	color.SetRawColor( LoggingSystem_GetChannelColor( channelID ) );
	return color;
}

Color FUN_8bbb00( int nContext )
{
	static Color s_Colors[3];
	static bool s_bNeedsInit = true;
	if ( s_bNeedsInit )
	{
		s_Colors[0] = Color( 255, 0, 255, 255 );
		s_bNeedsInit = false;
		s_Colors[1] = GetLoggingChannelColor( "Client", Color( 0, 255, 0, 255 ) );
		s_Colors[2] = GetLoggingChannelColor( "Server", Color( 0, 0, 255, 255 ) );

		for ( int i = 0; i < V_ARRAYSIZE( s_Colors ); i++ )
		{
			Vector rgb( s_Colors[i].r() / 255.0f, s_Colors[i].g() / 255.0f, s_Colors[i].b() / 255.0f );
			Vector hsv;
			RGBtoHSV( rgb, hsv );
			hsv.y = 0.3f;
			HSVtoRGB( hsv, rgb );
			s_Colors[i].SetColor( rgb.x * 255.0f, rgb.y * 255.0f, rgb.z * 255.0f, 255 );
		}
	}
	return s_Colors[nContext + 1];
}
