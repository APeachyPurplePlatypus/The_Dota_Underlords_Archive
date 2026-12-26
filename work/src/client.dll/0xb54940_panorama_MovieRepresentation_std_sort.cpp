// src: MSVC STL <algorithm> std::sort helpers for the panorama movie representation list:
//   client.dll:0xb54940 std::_Sort_unchecked<MovieRepresentation_t*, bool (*)(const MovieRepresentation_t&, const MovieRepresentation_t&)>
//   client.dll:0xb54740 std::_Guess_median_unchecked (same template arguments)
// The only user is client.dll:0xb5ca60 (CMovieVideoQualityPopup resolution list; str "CenterColumn", "%dp",
// "#Movie_Auto_Resolution", "resolution"), which calls std::sort on its representation array with the comparator
// at client.dll:0xb5cdf0 (height descending, then representation index ascending). That caller is not
// reconstructed yet, so std::sort is instantiated explicitly for its iterator and predicate types (the same
// device as work/src/client.dll/0x090620_std_string_ReallocateGrowBy.cpp); no caller is invented.
// Recipe: panorama (14.29 valve /Ob3 /fp:fast).
#include <algorithm>

// guess: element name; fields from the caller (+0 compared with the selected representation, +4 printed "%dp").
struct MovieRepresentation_t {
    int m_nRepresentation;
    int m_nHeight;
};

typedef bool (*MovieRepresentationLess_t)(const MovieRepresentation_t&, const MovieRepresentation_t&);

template void std::sort<MovieRepresentation_t*, MovieRepresentationLess_t>(
    MovieRepresentation_t*, MovieRepresentation_t*, MovieRepresentationLess_t);
