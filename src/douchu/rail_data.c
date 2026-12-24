/*
 * Author: unknown
 */

#include "douchu/rail_data.h"

// clang-format off

// <<<<< data >>>>>
static CamRail rail_0[5] = { { 0 }, { 0 }, { 0 }, { 0 }, { 0xFF } };
static CamRail rail_1[5] = { { 0 }, { 0 }, { 0 }, { 0 }, { 0xFF } };
static CamRail rail_2[5] = { { 0 }, { 0 }, { 0 }, { 0 }, { 0xFF } };
static CamRail end[2] = { { 0 }, { 0 } };

CamRail *g_rails[4] = {
    rail_0,
    rail_1,
    rail_2,
    end,
};
