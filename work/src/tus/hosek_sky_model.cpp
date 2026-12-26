// src: ArHosekSkyModel.c, version 1.4 (Lukas Hosek and Alexander Wilkie, "An Analytic Model for Full Spectral Sky-Dome
//      Radiance", public reference code); the shipped code is identified by its shape: turbidity table of 10 rows,
//      quintic Bezier weights 1/5/10/10/5/1 over (solar_elevation / (pi / 2)) ^ (1 / 3), early return at turbidity 10.
// server.dll:0xb7ec90 / client.dll:0xacbab0 (715 B).
// server.dll:0xb7e540 / client.dll:0xacb360 (1859 B), server.dll:0xb7ef60 / client.dll:0xacbd80 (290 B, allocation and set-up).
// The reference code keeps the two Cook functions static; they are external here so that each can be bound.
// Recipe: static library, 14.29.30148, /fp:fast.

#include <math.h>
#include <stdlib.h>

#define MATH_PI 3.141592653589793
#define DEGREES *(MATH_PI / 180.0)

typedef double ArHosekSkyModelConfiguration[9];
typedef const double* ArHosekSkyModel_Dataset;
typedef const double* ArHosekSkyModel_Radiance_Dataset;

// src: ArHosekSkyModel.h (spectral model, 11 wavebands); size from the allocation at server.dll:0xb7ef81
struct ArHosekSkyModelState {
    ArHosekSkyModelConfiguration configs[11];  // +0x000
    double radiances[11];                      // +0x318
    double turbidity;                          // +0x370
    double solar_radius;                       // +0x378
    double emission_correction_factor_sky[11]; // +0x380
    double emission_correction_factor_sun[11]; // +0x3d8
    double albedo;                             // +0x430
    double elevation;                          // +0x438
};
static_assert(sizeof(ArHosekSkyModelState) == 0x440, "ArHosekSkyModelState size");

extern ArHosekSkyModel_Dataset datasets[11];             // src: server.dll:0x1134ae0
extern ArHosekSkyModel_Radiance_Dataset datasetsRad[11]; // src: server.dll:0x1134b40

void ArHosekSkyModel_CookConfiguration(
    ArHosekSkyModel_Dataset dataset, ArHosekSkyModelConfiguration config, double turbidity, double albedo, double solar_elevation)
{
    const double* elev_matrix;

    int int_turbidity = (int)turbidity;
    double turbidity_rem = turbidity - (double)int_turbidity;

    solar_elevation = pow(solar_elevation / (MATH_PI / 2.0), (1.0 / 3.0));

    // alb 0 low turb
    elev_matrix = dataset + (9 * 6 * (int_turbidity - 1));
    for (unsigned int i = 0; i < 9; ++i) {
        config[i] = (1.0 - albedo) * (1.0 - turbidity_rem) *
                    (pow(1.0 - solar_elevation, 5.0) * elev_matrix[i] +
                     5.0 * pow(1.0 - solar_elevation, 4.0) * solar_elevation * elev_matrix[i + 9] +
                     10.0 * pow(1.0 - solar_elevation, 3.0) * pow(solar_elevation, 2.0) * elev_matrix[i + 18] +
                     10.0 * pow(1.0 - solar_elevation, 2.0) * pow(solar_elevation, 3.0) * elev_matrix[i + 27] +
                     5.0 * (1.0 - solar_elevation) * pow(solar_elevation, 4.0) * elev_matrix[i + 36] +
                     pow(solar_elevation, 5.0) * elev_matrix[i + 45]);
    }

    // alb 1 low turb
    elev_matrix = dataset + (9 * 6 * 10 + 9 * 6 * (int_turbidity - 1));
    for (unsigned int i = 0; i < 9; ++i) {
        config[i] += (albedo) * (1.0 - turbidity_rem) *
                    (pow(1.0 - solar_elevation, 5.0) * elev_matrix[i] +
                     5.0 * pow(1.0 - solar_elevation, 4.0) * solar_elevation * elev_matrix[i + 9] +
                     10.0 * pow(1.0 - solar_elevation, 3.0) * pow(solar_elevation, 2.0) * elev_matrix[i + 18] +
                     10.0 * pow(1.0 - solar_elevation, 2.0) * pow(solar_elevation, 3.0) * elev_matrix[i + 27] +
                     5.0 * (1.0 - solar_elevation) * pow(solar_elevation, 4.0) * elev_matrix[i + 36] +
                     pow(solar_elevation, 5.0) * elev_matrix[i + 45]);
    }

    if (int_turbidity == 10)
        return;

    // alb 0 high turb
    elev_matrix = dataset + (9 * 6 * (int_turbidity));
    for (unsigned int i = 0; i < 9; ++i) {
        config[i] += (1.0 - albedo) * (turbidity_rem) *
                    (pow(1.0 - solar_elevation, 5.0) * elev_matrix[i] +
                     5.0 * pow(1.0 - solar_elevation, 4.0) * solar_elevation * elev_matrix[i + 9] +
                     10.0 * pow(1.0 - solar_elevation, 3.0) * pow(solar_elevation, 2.0) * elev_matrix[i + 18] +
                     10.0 * pow(1.0 - solar_elevation, 2.0) * pow(solar_elevation, 3.0) * elev_matrix[i + 27] +
                     5.0 * (1.0 - solar_elevation) * pow(solar_elevation, 4.0) * elev_matrix[i + 36] +
                     pow(solar_elevation, 5.0) * elev_matrix[i + 45]);
    }

    // alb 1 high turb
    elev_matrix = dataset + (9 * 6 * 10 + 9 * 6 * (int_turbidity));
    for (unsigned int i = 0; i < 9; ++i) {
        config[i] += (albedo) * (turbidity_rem) *
                    (pow(1.0 - solar_elevation, 5.0) * elev_matrix[i] +
                     5.0 * pow(1.0 - solar_elevation, 4.0) * solar_elevation * elev_matrix[i + 9] +
                     10.0 * pow(1.0 - solar_elevation, 3.0) * pow(solar_elevation, 2.0) * elev_matrix[i + 18] +
                     10.0 * pow(1.0 - solar_elevation, 2.0) * pow(solar_elevation, 3.0) * elev_matrix[i + 27] +
                     5.0 * (1.0 - solar_elevation) * pow(solar_elevation, 4.0) * elev_matrix[i + 36] +
                     pow(solar_elevation, 5.0) * elev_matrix[i + 45]);
    }
}

double ArHosekSkyModel_CookRadianceConfiguration(
    ArHosekSkyModel_Radiance_Dataset dataset, double turbidity, double albedo, double solar_elevation)
{
    const double* elev_matrix;

    int int_turbidity = (int)turbidity;
    double turbidity_rem = turbidity - (double)int_turbidity;
    double res;
    solar_elevation = pow(solar_elevation / (MATH_PI / 2.0), (1.0 / 3.0));

    // alb 0 low turb
    elev_matrix = dataset + (6 * (int_turbidity - 1));
    res = (1.0 - albedo) * (1.0 - turbidity_rem) *
          (pow(1.0 - solar_elevation, 5.0) * elev_matrix[0] +
           5.0 * pow(1.0 - solar_elevation, 4.0) * solar_elevation * elev_matrix[1] +
           10.0 * pow(1.0 - solar_elevation, 3.0) * pow(solar_elevation, 2.0) * elev_matrix[2] +
           10.0 * pow(1.0 - solar_elevation, 2.0) * pow(solar_elevation, 3.0) * elev_matrix[3] +
           5.0 * (1.0 - solar_elevation) * pow(solar_elevation, 4.0) * elev_matrix[4] +
           pow(solar_elevation, 5.0) * elev_matrix[5]);

    // alb 1 low turb
    elev_matrix = dataset + (6 * 10 + 6 * (int_turbidity - 1));
    res += (albedo) * (1.0 - turbidity_rem) *
           (pow(1.0 - solar_elevation, 5.0) * elev_matrix[0] +
            5.0 * pow(1.0 - solar_elevation, 4.0) * solar_elevation * elev_matrix[1] +
            10.0 * pow(1.0 - solar_elevation, 3.0) * pow(solar_elevation, 2.0) * elev_matrix[2] +
            10.0 * pow(1.0 - solar_elevation, 2.0) * pow(solar_elevation, 3.0) * elev_matrix[3] +
            5.0 * (1.0 - solar_elevation) * pow(solar_elevation, 4.0) * elev_matrix[4] +
            pow(solar_elevation, 5.0) * elev_matrix[5]);

    if (int_turbidity == 10)
        return res;

    // alb 0 high turb
    elev_matrix = dataset + (6 * (int_turbidity));
    res += (1.0 - albedo) * (turbidity_rem) *
           (pow(1.0 - solar_elevation, 5.0) * elev_matrix[0] +
            5.0 * pow(1.0 - solar_elevation, 4.0) * solar_elevation * elev_matrix[1] +
            10.0 * pow(1.0 - solar_elevation, 3.0) * pow(solar_elevation, 2.0) * elev_matrix[2] +
            10.0 * pow(1.0 - solar_elevation, 2.0) * pow(solar_elevation, 3.0) * elev_matrix[3] +
            5.0 * (1.0 - solar_elevation) * pow(solar_elevation, 4.0) * elev_matrix[4] +
            pow(solar_elevation, 5.0) * elev_matrix[5]);

    // alb 1 high turb
    elev_matrix = dataset + (6 * 10 + 6 * (int_turbidity));
    res += (albedo) * (turbidity_rem) *
           (pow(1.0 - solar_elevation, 5.0) * elev_matrix[0] +
            5.0 * pow(1.0 - solar_elevation, 4.0) * solar_elevation * elev_matrix[1] +
            10.0 * pow(1.0 - solar_elevation, 3.0) * pow(solar_elevation, 2.0) * elev_matrix[2] +
            10.0 * pow(1.0 - solar_elevation, 2.0) * pow(solar_elevation, 3.0) * elev_matrix[3] +
            5.0 * (1.0 - solar_elevation) * pow(solar_elevation, 4.0) * elev_matrix[4] +
            pow(solar_elevation, 5.0) * elev_matrix[5]);
    return res;
}

ArHosekSkyModelState* arhosekskymodelstate_alloc_init(
    const double solar_elevation, const double atmospheric_turbidity, const double ground_albedo)
{
    ArHosekSkyModelState* state = (ArHosekSkyModelState*)malloc(sizeof(ArHosekSkyModelState));

    state->solar_radius = (0.51 DEGREES) / 2.0;
    state->turbidity = atmospheric_turbidity;
    state->albedo = ground_albedo;
    state->elevation = solar_elevation;

    for (unsigned int wl = 0; wl < 11; ++wl) {
        ArHosekSkyModel_CookConfiguration(
            datasets[wl], state->configs[wl], atmospheric_turbidity, ground_albedo, solar_elevation);

        state->radiances[wl] = ArHosekSkyModel_CookRadianceConfiguration(
            datasetsRad[wl], atmospheric_turbidity, ground_albedo, solar_elevation);

        state->emission_correction_factor_sun[wl] = 1.0;
        state->emission_correction_factor_sky[wl] = 1.0;
    }

    return state;
}
