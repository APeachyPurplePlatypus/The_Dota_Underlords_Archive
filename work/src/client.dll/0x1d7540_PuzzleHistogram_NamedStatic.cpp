// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: RTTI CDAC_UI_PuzzleHistogram (FUN_1d7540)
struct CNamedStatic { CNamedStatic( const char *pszName ); };
bool GetPuzzleHistogramFlag() { static CNamedStatic s( "test" ); return true; }
