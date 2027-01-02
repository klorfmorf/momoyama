#ifndef ENEMY_TLB_DOOR_H
#define ENEMY_TLB_DOOR_H

#include "common.h"
#include "task.h"

#define DOOR_SD(cond)    \
    if (cond)            \
        (*SdSet)(0x224); \
    else                 \
        (*SdSet)(0x15E)

#define DOOR_KEY_USED        0x1
#define DOOR_LOCK_GONE       0x2
#define DOOR_TOUCHED         0x4

#define KEY_SILVER           0
#define KEY_GOLD             1
#define KEY_DIAMOND          2

#define DOOR_EXPLOSION_LARGE 0x1
#define DOOR_EXPLOSION_SMALL 0x2
#define DOOR_EXPLOSION_DMG   0x4
#define DOOR_EXPLOSION_DOOR  0x8

typedef struct EneDoorKeyCam {
    /* 0x00 */ Task *camera;
} EneDoorKeyCam;  // size = 0x4

#define DOOR_KEY_CAM(task)   ((EneDoorKeyCam *)&(task)->work.E.buf[0])

#define Edoor_kind           work.E.buf[0].b0
#define Edoor_lock_kind      work.E.buf[0].b1
#define Edoor_closed         work.E.buf[0].b3
#define Edoor_lock_flag      work.E.buf[1].hu0
#define Edoor_key_flag       work.E.buf[1].hu1
#define Edoor_trigger        work.E.buf[2].hu0
#define Edoor_state          work.E.buf[7].u
#define Eflag_door_condition work.E.buf[0].b1
#define Eflag_door_count     work.E.buf[0].b2
#define Efusuma_flag         work.E.buf[1].i
#define Ekey_dead_count      work.E.buf[0].b0
#define Ekey_kind            work.E.buf[0].b1
#define Ekey_flag            work.E.buf[1].hu0
#define Ekey_effect          work.E.buf[3].task
#define Ekey_glow_flipped    work.E.buf[0].b0
#define Ekey_glow_alpha      work.E.buf[0].b1
#define Ekey_glow_growth     work.E.buf[1].fl
#define Ekey_glow_done       work.E.buf[2].b0
#define Epadlock_door        work.E.buf[3].task
#define Einner_padlock       work.E.buf[3].task
#define Einner_door          work.E.buf[4].task
#define Ebomb_door           work.E.buf[3].task
#define Eblast_flag          work.E.buf[0].hu0
#define Eexplosion_kind      work.E.buf[6].u
#define Eexplosion_alpha     work.E.buf[7].b0
#define Ecol_kind            work.E.buf[0].b0
#define Ecol_flag            work.E.buf[1].hu0

void door_nop(Task *task, ObjSolid *obj);
void door_st1_init(Task *task, ObjSolid *obj);
void door_st1_wait(Task *task, ObjSolid *obj);
void door_key_init(Task *task, ObjSolid *obj);
void door_key_set(Task *task, ObjSolid *obj);
void door_key_appear(Task *task, ObjSolid *obj);
void door_key_wait(Task *task, ObjSolid *obj);
void door_key_end(Task *task, ObjSolid *obj);
void kouka_kagi(Task *task, ObjSolid *obj);
void door_key_glow_shrink(Task *task, ObjSolid *obj);
void door_key_glow_fade(Task *task, ObjSolid *obj);
void door_key_glow_end(Task *task, ObjSolid *obj);
void door_nop_2(Task *task, ObjSolid *obj);
void door_locked_init(Task *task, ObjSolid *obj);
void door_locked_wait(Task *task, ObjSolid *obj);
void door_locked_unlock(Task *task, ObjSolid *obj);
void door_locked_open(Task *task, ObjSolid *obj);
void door_diamond_padlock_init(Task *task, ObjSolid *obj);
void door_diamond_padlock_wait(Task *task, ObjSolid *obj);
void door_diamond_inner_init(Task *task, ObjSolid *obj);
void door_diamond_inner_wait(Task *task, ObjSolid *obj);
void door_diamond_inner_blink(Task *task, ObjSolid *obj);
void door_diamond_inner_blink_fast(Task *task, ObjSolid *obj);
void door_diamond_inner_fall(Task *task, ObjSolid *obj);
void door_nop_3(void);
void door_nop_4(void);
void door_gold_padlock_init(Task *task, ObjSolid *obj);
void door_gold_padlock_wait(Task *task, ObjSolid *obj);
void door_silver_padlock_init(Task *task, ObjSolid *obj);
void door_silver_padlock_wait(Task *task, ObjSolid *obj);
void door_padlock_open(Task *task, ObjSolid *obj);
void door_padlock_blink_init(Task *task, ObjSolid *obj);
void door_padlock_blink(Task *task, ObjSolid *obj);
void door_padlock_blink_fast(Task *task, ObjSolid *obj);
void door_padlock_fall(Task *task, ObjSolid *obj);
void door_nop_5(void);
void door_nop_6(void);
void door_nop_7(void);
void door_dotyu_init(Task *task, ObjSolid *obj);
void door_dotyu_wait(Task *task, ObjSolid *obj);
void door_teleport(Task *task, ObjSolid *obj);
void door_nop_8(Task *task, ObjSolid *obj);
void door_blast_init(Task *task, ObjSolid *obj);
void door_blast_wait(Task *task, ObjSolid *obj);
void door_blast_break(Task *task, ObjSolid *obj);
void door_nop_9(Task *task, ObjSolid *obj);
void door_bomb_init(Task *task, ObjSolid *obj);
void door_bomb_wait(Task *task, ObjSolid *obj);
void door_explosion_init(Task *task, ObjSolid *obj);
void door_explosion_main(Task *task, ObjSolid *obj);
void door_bomb_set(Task *task, ObjSolid *obj);
void door_edo_gate_init(Task *task, ObjSolid *obj);
void door_edo_gate_wait(Task *task, ObjSolid *obj);
void door_edo_gate_open(Task *task, ObjSolid *obj);
void door_edo_init(Task *task, ObjSolid *obj);
void door_edo_wait(Task *task, ObjSolid *obj);
void door_flag_init(Task *task, ObjSolid *obj);
void door_flag_check(Task *task, ObjSolid *obj);
void door_flag_open(Task *task, ObjSolid *obj);
void door_flag_wait(Task *task, ObjSolid *obj);
void door_nop_10(Task *task, ObjSolid *obj);
void door_flag_blast_wait(Task *task, ObjSolid *obj);
void door_nop_11(Task *task, ObjSolid *obj);
void door_nop_12(void);
void door_shop_init(Task *task, ObjSolid *obj);
void door_shop_wait(Task *task, ObjSolid *obj);
void door_fusuma_init(Task *task, ObjSolid *obj);
void door_fusuma_near_wait(Task *task, ObjSolid *obj);
void door_fusuma_near_open(Task *task, ObjSolid *obj);
void door_fusuma_flag_wait(Task *task, ObjSolid *obj);
void door_fusuma_nop(Task *task);
void door_fusuma_2_wait(Task *task, ObjSolid *obj);
void door_fusuma_2_open(Task *task, ObjSolid *obj);
void door_fusuma_2_touch_wait(Task *task, ObjSolid *obj);
void door_fusuma_demo_wait(Task *task, ObjSolid *obj);
void door_fusuma_demo_close(Task *task, ObjSolid *obj);
void door_fusuma_demo_flag_wait(Task *task, ObjSolid *obj);
void door_fusuma_demo_open(Task *task, ObjSolid *obj);
void door_fusuma_touch_wait(Task *task, ObjSolid *obj);
void door_st2_init(Task *task, ObjSolid *obj);
void door_st2_wait(Task *task, ObjSolid *obj);
void door_face_wait(Task *task, ObjSolid *obj);
void door_face_open(Task *task, ObjSolid *obj);
void door_nop_13(Task *task, ObjSolid *obj);
void door_nop_14(void);
void door_nop_15(void);
void door_nop_16(Task *task, ObjSolid *obj);
void door_face_touch(Task *task, ObjSolid *obj);
void door_st3_init(Task *task, ObjSolid *obj);
void door_st3_wait(Task *task, ObjSolid *obj);
void door_st4_init(Task *task, ObjSolid *obj);
void door_st4_wait(Task *task, ObjSolid *obj);
void door_st5_init(Task *task, ObjSolid *obj);
void door_st5_wait(Task *task, ObjSolid *obj);
void door_mirror_wait(Task *task, ObjSolid *obj);
void door_mirror_flash_1(Task *task, ObjSolid *obj);
void door_mirror_flash_2(Task *task, ObjSolid *obj);
void door_mirror_flash_3(Task *task, ObjSolid *obj);
void door_mirror_flash_4(Task *task, ObjSolid *obj);
void door_mirror_flash_5(Task *task, ObjSolid *obj);
void door_mirror_teleport(Task *task, ObjSolid *obj);
void door_nop_17(Task *task, ObjSolid *obj);
void door_appearing_torii_init(Task *task, ObjSolid *obj);
void door_appearing_torii_wait(Task *task, ObjSolid *obj);
void door_appearing_torii_teleport(Task *task, ObjSolid *obj);
void door_nop_18(Task *task, ObjSolid *obj);
void door_nop_19(Task *task, ObjSolid *obj);
void door_teleport_torii_init(Task *task, ObjSolid *obj);
void door_teleport_torii_wait(Task *task, ObjSolid *obj);
void door_teleport_torii_teleport(Task *task, ObjSolid *obj);
void door_nop_20(void);
void door_tower_init(Task *task, ObjSolid *obj);
void door_tower_wait(Task *task, ObjSolid *obj);
void door_tower_touch_wait(Task *task, ObjSolid *obj);
void door_houseboat_init(Task *task, ObjSolid *obj);
void door_houseboat_main(Task *task, ObjSolid *obj);
void door_key_cam_init(Task *task, ObjSolid *obj);
void door_key_cam_main(Task *task, ObjSolid *obj);
void door_timer_end(Task *task, ObjSolid *obj);
void door_flag_atari_init(Task *task, ObjSolid *obj);
void door_flag_atari_wait(Task *task, ObjSolid *obj);
void door_garden_init(Task *task, ObjSolid *obj);
void door_garden_wait(Task *task, ObjSolid *obj);
void door_garden_open(Task *task, ObjSolid *obj);
void door_congo_init(Task *task, ObjSolid *obj);
void door_congo_flag_wait(Task *task, ObjSolid *obj);
void door_congo_open(Task *task, ObjSolid *obj);
void door_congo_touch_wait(Task *task, ObjSolid *obj);
void door_congo_open_wait(Task *task, ObjSolid *obj);
void door_congo_teleport(Task *task, ObjSolid *obj);
void door_nop_21(Task *task, ObjSolid *obj);
void door_toy_castle_init(Task *task, ObjSolid *obj);
void door_toy_castle_torch_wait(Task *task, ObjSolid *obj);
void door_toy_castle_open(Task *task, ObjSolid *obj);
void door_toy_castle_wait(Task *task, ObjSolid *obj);
void door_water_gate_init(Task *task, ObjSolid *obj);
void door_water_gate_wait(Task *task, ObjSolid *obj);
void door_water_gate_open(Task *task, ObjSolid *obj);
void door_nop_22(void);
void door_nop_23(Task *task, ObjSolid *obj);
void door_nop_24(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_DOOR_H
