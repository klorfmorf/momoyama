/*
 * Author: unknown
 */

#include "douchu/rail_data.h"

// clang-format off

// <<<<< data >>>>>
CamRail g_rail_data_rail_0[5] = { { 0 }, { 0 }, { 0 }, { 0 }, { 0xFF } };
CamRail g_rail_data_rail_1[5] = { { 0 }, { 0 }, { 0 }, { 0 }, { 0xFF } };
CamRail g_rail_data_rail_2[5] = { { 0 }, { 0 }, { 0 }, { 0 }, { 0xFF } };
CamRail g_rail_data_end[2] = { { 0 }, { 0 } };

CamRail *g_rail_data_rails[4] = {
    g_rail_data_rail_0,
    g_rail_data_rail_1,
    g_rail_data_rail_2,
    g_rail_data_end,
};
