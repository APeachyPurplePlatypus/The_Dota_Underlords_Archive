#pragma once
// Argument types of the events of panorama.lib that have no shared definition yet; the argument list builders read only their
// names. src: the RTTI type descriptors that the builders pass to type_info::name (addresses: client.dll).
// guess: int as the underlying type of the enumerations.
class CUtlBuffer;
class IVideoPlayer;
class KeyValues;

enum ELanguage : int;                 // 0xbbc520
enum EVideoPlayerEvent : int;         // 0xbb2010
enum EVideoPlayerPlaybackError : int; // 0xb5a0a0

namespace panorama {

class CHTML;
class CVideoPlayerAudioRenderer;
class CVideoPlayerEventDispatcher;
class IDragStartCallbacks;
class IImageSource;
class ILocalizationString;
struct InputMessage_t;

enum EActiveControllerType : int;     // 0xb2be60
enum ELoadLayoutAsyncDetails : int;   // 0xb2c2e0
enum ESoundType : int;                // 0xb2c550
enum GamePadCode : int;               // 0xb2c0c0

} // namespace panorama
