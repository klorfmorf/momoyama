#ifndef ENEMY_ENE_COMMON_H
#define ENEMY_ENE_COMMON_H

#include "common.h"
#include "task.h"
#include "sys/vram.h"

typedef struct EneKind {
    /* 0x00 */ unsigned short *wave_no;
    /* 0x04 */ void **models;
    /* 0x08 */ struct EneTexAnimFrame **tex_anims;
    /* 0x0C */ ColEntry *cols;
} EneKind;  // size = 0x10

typedef struct EneTexAnimFrame {
    /* 0x0 */ unsigned char *image;
    /* 0x4 */ unsigned char time;
    /* 0x5 */ unsigned char unk_5[3];
} EneTexAnimFrame;  // size = 0x8

#define ENE_TALK_SEQUENCE(task, step, next) \
    (task)->Enext_exec = (next);            \
    tsk_chg(step)

#define ENE_TALK_SEQUENCE_FAR(task, step, next) \
    (task)->Enext_exec = (next);                \
    (*tsk_chg)(step)

#define Eeffect_alpha       work.E.buf[0].b0
#define Eeffect_ring_flags  work.E.buf[0].b0
#define Eeffect_end         work.E.buf[0].fl
#define Eeffect_silent      work.E.buf[1].hu0
#define Eeffect_growth      work.E.buf[1].fl

#define Eitem_sparkle_end   work.E.buf[0].b0
#define Eitem_sparkle_red   work.E.buf[1].b0
#define Eitem_sparkle_step  work.E.buf[1].b1

#define Eshot_silent        work.E.buf[0].hu0

#define Ebounce_start_scale work.E.buf[0].fl
#define Ebounce_effect      work.E.buf[1].task
#define Ebounce_vy          work.E.buf[2].fl

#define Edebris_rx          work.E.buf[0].hu0
#define Edebris_ry          work.E.buf[0].hu1
#define Edebris_rz          work.E.buf[1].hu0
#define Edebris_alpha       work.E.buf[3].b0
#define Edebris_size        work.E.buf[3].b1

#define Eitem_size          work.E.buf[0].b0
#define Eitem_vy            work.E.buf[0].fl

#define Eparts_set          work.E.buf[0].i
#define Eparts_idx          work.E.buf[2].b0
#define Eparts_flip         work.E.buf[2].b1

#define Etree_idx           work.E.buf[0].u
#define Etree_tex_edge      work.E.buf[1].u

#define Eice_block_target   work.E.slot_60[0].task

void ene_common_nop(Task *task, ObjSolid *nodes);
void ene_common_explosion_init(Task *task, ObjSolid *obj);
void kouka_bmb1_act(Task *task, ObjSolid *obj);
void ene_common_explosion_fade(Task *task, ObjSolid *obj);
void ene_common_explosion_air_init(Task *task, ObjSolid *obj);
void kouka_bmb1_act2(Task *task, ObjSolid *obj);
void ene_common_explosion_air_fade(Task *task, ObjSolid *obj);
void ene_common_big_explosion_init(Task *task, ObjSolid *obj);
void ene_common_big_explosion_start(Task *task, ObjSolid *obj);
void ene_common_big_explosion_fade(Task *task, ObjSolid *obj);
void ene_common_big_explosion_air_init(Task *task, ObjSolid *obj);
void ene_common_big_explosion_air_start(Task *task, ObjSolid *obj);
void ene_common_big_explosion_air_fade(Task *task, ObjSolid *obj);
void ene_common_ring_init(Task *task, ObjSolid *obj);
void ene_common_ring_start(Task *task, ObjSolid *obj);
void ene_common_ring_grow(Task *task, ObjSolid *obj);
void ene_common_sparkle_init(Task *task, ObjSolid *obj);
void ene_common_sparkle_start(Task *task, ObjSolid *obj);
void ene_common_sparkle_rise(Task *task, ObjSolid *obj);
void ene_common_smoke_init(Task *task, ObjSolid *obj);
void ene_common_smoke_start(Task *task, ObjSolid *obj);
void ene_common_smoke_fade(Task *task, ObjSolid *obj);
void ene_common_flame_init(Task *task, ObjSolid *obj);
void ene_common_flame_start(Task *task, ObjSolid *obj);
void ene_common_flame_grow(Task *task, ObjSolid *obj);
void ene_common_debris_init(Task *task, ObjSolid *nodes);
void ene_common_debris_start(Task *task, ObjSolid *obj);
void ene_common_debris_move(Task *task, ObjSolid *obj);
void ene_common_ice_piece_init(Task *task, ObjSolid *nodes);
void ene_common_ice_piece_start(Task *task, ObjSolid *obj);
void ene_common_ice_block_init(Task *task, ObjSolid *obj);
void ene_common_ice_block_wait(Task *task, ObjSolid *obj);
void ene_common_ice_block_thaw(Task *task, ObjSolid *obj);
void ene_common_ice_block_burst(Task *task, ObjSolid *obj);
void ene_common_cut_top_init(Task *task, ObjSolid *obj);
void ene_common_cut_top_fly(Task *task, ObjSolid *obj);
void ene_common_cut_bottom_init(Task *task, ObjSolid *obj);
void ene_common_cut_bottom_fly(Task *task, ObjSolid *obj);
void ene_common_burn_init(Task *task, ObjSolid *obj);
void ene_common_burn_fly(Task *task, ObjSolid *obj);
void ene_common_still_smoke_init(Task *task, ObjSolid *obj);
void ene_common_still_smoke_idle(Task *task, ObjSolid *obj);
void ene_common_item_sparkle_init(Task *task, ObjSolid *obj);
void ene_common_item_sparkle_blink(Task *task, ObjSolid *obj);
void ene_common_burn_flame_init(Task *task, ObjSolid *obj);
void ene_common_burn_flame_wait(Task *task, ObjSolid *obj);
void ene_common_show_for_time(Task *task, ObjSolid *obj);
void ene_common_explosions_idle(Task *task, ObjSolid *nodes);
void ene_common_parent_idle(Task *task, ObjSolid *nodes);
void ene_common_shot_wait(Task *task, ObjSolid *obj);
void ene_common_shot_start(Task *task, ObjSolid *obj);
void ene_common_shot_move(Task *task, ObjSolid *obj);
void ene_common_parts_init(Task *task, ObjSolid *obj);
void ene_common_parts_show(Task *task, ObjSolid *obj);
void ene_common_respawn_idle(Task *task, ObjSolid *obj);
void ene_common_idle(Task *task, ObjSolid *obj);
void ene_common_idle_init(Task *task, ObjSolid *obj);
void ene_common_tree_idle(Task *task, ObjSolid *obj);
void ene_common_tree_init(Task *task, ObjSolid *obj);
void ene_common_bouncing_dango_get(Task *task, ObjSolid *obj);
void ene_common_bouncing_dango_move(Task *task, ObjSolid *obj);
void ene_common_bouncing_dango_init(Task *task, ObjSolid *obj);
void ene_common_koban_init(Task *task, ObjSolid *obj);
void ene_common_koban_move(Task *task, ObjSolid *obj);
void ene_common_koban_get(Task *task, ObjSolid *obj);
void ene_common_large_koban_init(Task *task, ObjSolid *obj);
void ene_common_large_koban_wait(Task *task, ObjSolid *obj);
void ene_common_ride_koban_init(Task *task, ObjSolid *obj);
void ene_common_ride_koban_move(Task *task, ObjSolid *obj);
void ene_common_dango_init(Task *task, ObjSolid *obj);
void ene_common_dango_wait(Task *task, ObjSolid *obj);
void ene_common_dango_end(Task *task, ObjSolid *obj);

extern EneKind *g_ene_common_kinds[1030];

#endif  // ENEMY_ENE_COMMON_H
