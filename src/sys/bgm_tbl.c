/*
 * Author: unknown
 */

#include "sys/bgm_tbl.h"

// clang-format off

// <<<<< data >>>>>

unsigned char g_bgm_tbl_group_counts[8] = {
#include "files/bgm_tbl_group_counts.inc"
};

unsigned char g_bgm_tbl_groups[][4] = {
#include "files/bgm_tbl_groups.inc"
};

SdEntry g_bgm_tbl_entries[95] = {
#include "files/bgm_tbl_entries.inc"
};

SdScripts g_bgm_tbl_staff_roll[1] = {
    { 4, 0, { 0, 0 }, NULL },
};

// clang-format on
