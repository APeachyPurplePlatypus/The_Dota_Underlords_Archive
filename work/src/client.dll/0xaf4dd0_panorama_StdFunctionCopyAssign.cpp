// src: guess - std::function copy-assignment operator instantiation in panorama.lib
//      (client.dll:0xaf4dd0, 366 B, MSVC 14.29 <functional> _Func_class::operator=).
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <functional>

namespace panorama {

// client.dll:0xaf4dd0 (366 B)
// Force instantiation of std::function<void()>& operator=(const std::function<void()>&)
std::function<void()>& PanoramaStdFunctionCopyAssign(std::function<void()>& dst, const std::function<void()>& src)
{
    return (dst = src);
}

} // namespace panorama
