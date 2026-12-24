/*
 * Author: unknown
 */

#include "sys/bgm_tbl.h"

// clang-format off

// <<<<< data >>>>>

unsigned char g_bgm_tbl_group_counts[8] = {
#include "data/files/bgm_tbl_group_counts.inc"
};

unsigned char g_bgm_tbl_groups[][4] = {
#include "data/files/bgm_tbl_groups.inc"
};

SdEntry g_bgm_tbl_entries[95] = {
#include "data/files/bgm_tbl_entries.inc"
};

SdScripts g_staff_roll_bgm[1] = {
    { 4, 0, { 0, 0 }, NULL },
};

// clang-format on
