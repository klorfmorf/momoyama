#ifndef DOUCHU_ATK_EFFECT_H
#define DOUCHU_ATK_EFFECT_H

#include "common.h"
#include "task.h"
#include "douchu/atk_main.h"

typedef struct ObjSetup {
    /* 0x00 */ unsigned int id;
    /* 0x04 */ Gfx *list;
    /* 0x08 */ float scale_x;
    /* 0x0C */ float scale_y;
    /* 0x10 */ float scale_z;
    /* 0x14 */ float x;
    /* 0x18 */ float y;
    /* 0x1C */ float z;
    /* 0x20 */ unsigned short rot_x;
    /* 0x22 */ unsigned short rot_y;
    /* 0x24 */ unsigned short rot_z;
    /* 0x26 */ unsigned short file0;
    /* 0x28 */ unsigned short file1;
    /* 0x2A */ unsigned short file2;
    /* 0x2C */ unsigned char draw_list;
    /* 0x2D */ unsigned char pad_2d[3];
} ObjSetup;  // size = 0x30

#define Oshield_color          work[3].b

#define PAfire_dir_x           work.PA.buf[5].fl
#define PAfire_dir_y           work.PA.buf[6].fl
#define PAfire_dir_z           work.PA.buf[7].fl
#define PAfire_roll            work.PA.buf[8].hu[0]
#define PAfire_alpha           work.PA.buf[12].b[0]
#define PAfire_list            work.PA.buf[13]

#define PAring_parent          work.PA.buf[5].p
#define PAring_alpha           work.PA.buf[6].b

#define PAsixpart_color(i)     work.PA.buf[5 + (i)].b

#define PAwindup_cam_color     work.PA.buf[5].b
#define PAwindup_cam_list      work.PA.buf[7]

#define PAbomb_growth          work.PA.buf[5].fl
#define PAbomb_color           work.PA.buf[6].b
#define PAbomb_list            work.PA.buf[8]

#define PAcharge_sparkle_color work.PA.buf[14].b
#define PAcharge_sparkle_list  work.PA.buf[16]

#define PAshield_list          work.PA.buf[5]

#define PAbackpack_alpha       work.PA.buf[5].b
#define PAbackpack_anim(i)     work.PA.buf[7].b[(i) * 8]

void atk_effect_level_2_kunai_1_start(Task *task, unsigned char kind);
void atk_effect_level_2_kunai_2_start(Task *task, unsigned char kind);
void atk_effect_level_2_kunai_3_start(Task *task, unsigned char kind);
void atk_effect_level_2_kunai_air_start(Task *task, unsigned char kind);
void atk_effect_level_3_kunai_1_start(Task *task, unsigned char kind);
void atk_effect_level_3_kunai_2_start(Task *task, unsigned char kind);
void atk_effect_level_3_kunai_3_start(Task *task, unsigned char kind);
void atk_effect_level_3_kunai_air_start(Task *task, unsigned char kind);
void atk_effect_kunai_slash_start(Task *task, unsigned char kind, int slot);
void atk_effect_kunai_slash_set_part(ObjSolid *obj, Task *task);
void atk_effect_kunai_slash_end(Task *task, int action);
void atk_effect_level_2_kunai_1_main(Task *task, ObjSolid *obj);
void atk_effect_level_2_kunai_2_main(Task *task, ObjSolid *obj);
void atk_effect_level_2_kunai_3_main(Task *task, ObjSolid *obj);
void atk_effect_level_2_kunai_air_main(Task *task, ObjSolid *obj);
void atk_effect_level_3_kunai_1_main(Task *task, ObjSolid *obj);
void atk_effect_level_3_kunai_2_main(Task *task, ObjSolid *obj);
void atk_effect_level_3_kunai_3_main(Task *task, ObjSolid *obj);
void atk_effect_level_3_kunai_air_main(Task *task, ObjSolid *obj);
void atk_effect_kunai_slash_step(Task *task);
void atk_effect_windup_cam_start(Task *task, unsigned char kind);
void atk_effect_windup_cam_prone_start(Task *task, unsigned char kind);
void atk_effect_cam_flash_start(Task *task, unsigned char kind, int unused);
void atk_effect_cam_flash_set_model(Task *attack, Task *player);
void atk_effect_windup_cam_main(Task *task, Obj *obj);
void atk_effect_windup_cam_prone_main(Task *task, ObjSolid *obj);
void atk_effect_cam_flash_step(Task *task, float x, float y, float z, float frame,
                               unsigned short rot_x);
void atk_effect_firecracker_bomb_start(Task *task, unsigned char kind);
void atk_effect_firecracker_bomb_air_start(Task *task, unsigned char kind);
void atk_effect_firecracker_bomb_prone_start(Task *task, unsigned char kind);
void atk_effect_bomb_start(Task *task, unsigned char kind, int unused);
void atk_effect_bomb_set_model(Task *attack, Task *player);
void atk_effect_firecracker_bomb_main(Task *task, ObjSolid *obj);
void atk_effect_firecracker_bomb_air_main(Task *task, ObjSolid *obj);
void atk_effect_firecracker_bomb_prone_main(Task *task, ObjSolid *obj);
void atk_effect_bomb_step(Task *task, float x, float y, float z);
void atk_effect_bomb_burst(Task *task);
void atk_effect_charge_sparkle_start(Task *task, unsigned char kind);
void atk_effect_charge_sparkle_set_model(Task *attack, Task *player, int index);
void atk_effect_charge_sparkle_main(Task *task, ObjSolid *obj);
void atk_effect_flame_koban_start(Task *task, unsigned char kind);
void atk_effect_flame_koban_fly(Task *task, ObjSolid *obj);
void atk_effect_flame_koban_burst(Task *attack, Task *player);
void atk_effect_fire_glow_update(Task *attack, Task *player, int mode);
void atk_effect_fire_glow_set_model(Task *attack, Task *player, ObjSolid *glow);
void atk_effect_fire_ring_start(Task *task);
void atk_effect_fire_ring_main(Task *task, ObjSolid *obj);
void atk_effect_fire_ring_fade(Task *task);
void atk_effect_nop_start(Task *task, unsigned char kind);
void atk_effect_nop_main(Task *task, Obj *obj);
void atk_effect_nop(void);
void atk_effect_nop_2(void);
void atk_effect_level_2_sword_shield_start(Task *task, unsigned char kind);
void atk_effect_level_3_sword_shield_start(Task *task, unsigned char kind);
void atk_effect_sword_shield_start(Task *task, unsigned char kind, int tint);
void atk_effect_sword_shield_set_model(Task *attack, Task *player, int index, int tint);
void atk_effect_level_2_sword_shield_main(Task *task, ObjSolid *obj);
void atk_effect_level_3_sword_shield_main(Task *task, ObjSolid *obj);
void atk_effect_sword_shield_step(Task *task);
void atk_effect_sword_shield_side_main(Task *task, ObjSolid *obj);
void atk_effect_sword_shield_check_hit(Task *task);
void atk_effect_backpack_start(Task *task, unsigned char kind);
void atk_effect_backpack_main(Task *task, Obj *obj);
int atk_effect_backpack_step_puffs(Task *task);
void atk_effect_backpack_anim_start(ObjSolid *obj, PlAnim *anim);
void atk_effect_anim_step_seg_10(ObjSolid *obj, PlAnim *anim);
void atk_effect_shadow_set_model(ObjSolid *obj, int draw_list);
void atk_effect_shadow_put(ObjSolid *src, ObjSolid *dst);
void atk_effect_set_col(Task *task, int hit_flags, int hit_ref, int hit_kind, int atk_radius,
                        int atk_offset_y, int atk_offset_z);
void atk_effect_copy_pos(ObjSolid *src, ObjSolid *dst);
void atk_effect_copy_scale(ObjSolid *src, ObjSolid *dst);
void atk_effect_copy_rot(ObjSolid *src, ObjSolid *dst);
int atk_effect_raise_byte(unsigned char *value, unsigned char step, unsigned char target);
int atk_effect_lower_byte(unsigned char *value, unsigned char step, unsigned char target);
void atk_effect_copy_bytes_4(unsigned char *dst, unsigned char *src);
void atk_effect_copy_bytes_7(unsigned char *dst, unsigned char *src);
void atk_effect_nop_3(int unused0, int unused1, int unused2, int unused3);
int atk_effect_trail_objs(Task *task, int unused, float x, float y, float z);
void Adm_atk_init(Task *attack, Task *holder, unsigned char kind);
void atk_effect_face_dir(ObjSolid *obj, float dir_x, float dir_y, float dir_z,
                         unsigned short angle);
void atk_effect_place_offset(ObjSolid *base, ObjSolid *dst, float x, float y, float z);
int atk_effect_advance_anim(ObjSolid *obj, float step);
void atk_effect_setup_obj(ObjSolid *obj, ObjSetup *setup, int mode);
void atk_effect_setup_obj_list(ObjSolid *obj, ObjSetup *setup, int mode, Gfx *list);

extern PlAnimFrame g_atk_effect_ring_anim[];
extern PlAnimFrame g_atk_effect_smoke_anim[];
extern Gfx g_atk_effect_xlu_prim_dl[];

#endif  // DOUCHU_ATK_EFFECT_H
