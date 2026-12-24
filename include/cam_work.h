#ifndef CAM_WORK_H
#define CAM_WORK_H

#include "common.h"

typedef struct CamWork {
    /* 0x00 */ unsigned short active;
    /* 0x02 */ unsigned char flags;
    /* 0x03 */ unsigned char unk_03;
    /* 0x04 */ unsigned char unk_04;
    /* 0x05 */ unsigned char freeze_pl;
    /* 0x06 */ unsigned char look_blend_frames;
    /* 0x07 */ unsigned char turn_frames;
    /* 0x08 */ unsigned short last_look_angle;
    /* 0x0A */ unsigned short look_angle;
    /* 0x0C */ unsigned short settled_look_angle;
    /* 0x0E */ unsigned short yaw;
    /* 0x10 */ unsigned char pad_10[2];
    /* 0x12 */ unsigned short pitch;
    /* 0x14 */ unsigned char zoom_level;
    /* 0x15 */ unsigned char zoom_changed;
    /* 0x16 */ unsigned char pad_16;
    /* 0x17 */ unsigned char requested_mode;
    /* 0x18 */ float target_dist;
    /* 0x1C */ unsigned char pad_1c[25];
    /* 0x35 */ unsigned char unk_35;
    /* 0x36 */ unsigned char unk_36;
    /* 0x37 */ unsigned char unk_37;
    /* 0x38 */ unsigned short unk_38;
    /* 0x3A */ unsigned short unk_3a;
    /* 0x3C */ unsigned char mode;
    /* 0x3D */ unsigned char unk_3d;

    /* 0x3E */ unsigned char unk_3e;
    /* 0x3F */ unsigned char unk_3f;
    /* 0x40 */ unsigned short unk_40;
    /* 0x42 */ unsigned short unk_42;
    /* 0x44 */ unsigned char pad_44[2];
    /* 0x46 */ unsigned char pitch_kept;
    /* 0x47 */ unsigned char turn_dir;
    /* 0x48 */ unsigned char pad_48[4];
    /* 0x4C */ unsigned short mode_flags;
    /* 0x4E */ unsigned char blocked_sides;
    /* 0x4F */ unsigned char swing_away;
    /* 0x50 */ float unk_50;
    /* 0x54 */ unsigned short look_scale;
    /* 0x56 */ unsigned short look_scale_target;
    /* 0x58 */ unsigned char pad_58[2];
    /* 0x5A */ unsigned short zoom_speed;
    /* 0x5C */ unsigned short yaw_speed;
    /* 0x5E */ unsigned short pitch_speed;
    /* 0x60 */ unsigned char entry_param;
    /* 0x61 */ unsigned char occluded_sides;
    /* 0x62 */ unsigned char pad_62[2];
    /* 0x64 */ float point_x;
    /* 0x68 */ float point_y;
    /* 0x6C */ float point_z;
    /* 0x70 */ unsigned short yaw_shift;
    /* 0x72 */ unsigned short turn_target_yaw;
    /* 0x74 */ unsigned char target_blend_frames;
    /* 0x75 */ unsigned char cur_mode;
    /* 0x76 */ unsigned char joy_cam_on;
    /* 0x77 */ unsigned char rail_idx;
    /* 0x78 */ unsigned short rail_radius;
    /* 0x7A */ unsigned short rail_max_radius;
    /* 0x7C */ float rail_dist;
    /* 0x80 */ unsigned char pad_80[4];
    /* 0x84 */ unsigned char head_swap_idx;
    /* 0x85 */ unsigned char joy_step;
    /* 0x86 */ unsigned short idle_face_angle;
    /* 0x88 */ float dist_speed;
    /* 0x8C */ unsigned char still_frames;
    /* 0x8D */ unsigned char pad_8d[7];
} CamWork;  // size = 0x94

#define Cactive              work.C.active
#define Cflags               work.C.flags
#define Cunk_03              work.C.unk_03
#define Cfreeze_pl           work.C.freeze_pl
#define Clook_blend_frames   work.C.look_blend_frames
#define Cturn_frames         work.C.turn_frames
#define Clast_look_angle     work.C.last_look_angle
#define Clook_angle          work.C.look_angle
#define Csettled_look_angle  work.C.settled_look_angle
#define Cyaw                 work.C.yaw
#define Cpitch               work.C.pitch
#define Czoom_level          work.C.zoom_level
#define Czoom_changed        work.C.zoom_changed
#define Crequested_mode      work.C.requested_mode
#define Ctarget_dist         work.C.target_dist
#define Cunk_35              work.C.unk_35
#define Cunk_36              work.C.unk_36
#define Cunk_37              work.C.unk_37
#define Cunk_38              work.C.unk_38
#define Cunk_3a              work.C.unk_3a
#define Cmode                work.C.mode
#define Cunk_3d              work.C.unk_3d
#define Cunk_3e              work.C.unk_3e
#define Cunk_3f              work.C.unk_3f
#define Cunk_40              work.C.unk_40
#define Cunk_42              work.C.unk_42
#define Cpitch_kept          work.C.pitch_kept
#define Cturn_dir            work.C.turn_dir
#define Cmode_flags          work.C.mode_flags
#define Cblocked_sides       work.C.blocked_sides
#define Cswing_away          work.C.swing_away
#define Cunk_50              work.C.unk_50
#define Clook_scale          work.C.look_scale
#define Clook_scale_target   work.C.look_scale_target
#define Czoom_speed          work.C.zoom_speed
#define Cdist_speed          work.C.dist_speed
#define Cyaw_speed           work.C.yaw_speed
#define Cpitch_speed         work.C.pitch_speed
#define Centry_param         work.C.entry_param
#define Coccluded_sides      work.C.occluded_sides
#define Cpoint_x             work.C.point_x
#define Cpoint_y             work.C.point_y
#define Cpoint_z             work.C.point_z
#define Cyaw_shift           work.C.yaw_shift
#define Cturn_target_yaw     work.C.turn_target_yaw
#define Ctarget_blend_frames work.C.target_blend_frames
#define Ccur_mode            work.C.cur_mode
#define Cjoy_cam_on          work.C.joy_cam_on
#define Crail_idx            work.C.rail_idx
#define Crail_radius         work.C.rail_radius
#define Crail_max_radius     work.C.rail_max_radius
#define Crail_dist           work.C.rail_dist
#define Chead_swap_idx       work.C.head_swap_idx
#define Cjoy_step            work.C.joy_step
#define Cidle_face_angle     work.C.idle_face_angle
#define Cstill_frames        work.C.still_frames

#endif  // CAM_WORK_H
