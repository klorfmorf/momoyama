#ifndef ENEMY_TLB_GIMMICKS_2_H
#define ENEMY_TLB_GIMMICKS_2_H

#include "common.h"
#include "task.h"

#define UDON_X            0
#define UDON_X_BACK       1
#define UDON_Z            2
#define UDON_Z_BACK       3

#define Etaimatu_flag     work.E.buf[0].hu0
#define Etaimatu_flame    work.E.buf[0].task

#define Efall_bomb_alpha  work.E.buf[0].b0

#define Eswing_size       work.E.buf[0].hu1
#define Eswing_middle_r   work.E.buf[3].hu0
#define Eswing_middle_h   work.E.buf[3].h1
#define Eswing_angle      work.E.buf[4].hu0

#define Esensu_reverse    work.E.buf[0].u
#define Esensu_prev       work.E.buf[0].task
#define Esensu_blades_0   work.E.buf[1].task
#define Esensu_blades_1   work.E.buf[2].task
#define Esensu_blades_2   work.E.buf[3].task
#define Esensu_state      work.E.buf[4].b0
#define Esensu_index      work.E.buf[4].b1
#define Esensu_step       work.E.buf[5].hu0
#define Esensu_pivot      work.E.buf[6].task

#define Ekoma_reverse     work.E.buf[0].u
#define Ekoma_prev        work.E.buf[0].task
#define Ekoma_rings_0     work.E.buf[1].task
#define Ekoma_rings_1     work.E.buf[2].task
#define Ekoma_rings_2     work.E.buf[3].task
#define Ekoma_index       work.E.buf[4].b1
#define Ekoma_step        work.E.buf[5].hu0
#define Ekoma_top         work.E.buf[6].task

#define Eudon_kind        work.E.buf[0].u
#define Eudon_range       work.E.buf[1].u
#define Eudon_speed       work.E.buf[2].u
#define Eudon_x           work.E.buf[3].fl
#define Eudon_z           work.E.buf[4].fl
#define Eudon_angle       work.E.buf[5].hu0

#define Eturn_reverse     work.E.buf[0].u

#define Esusi_count       work.E.buf[7].b0

#define Esusi_sara_rider  work.E.buf[1].task
#define Esusi_sara_rider2 work.E.buf[2].task
#define Esusi_sara_prev_x work.E.buf[3].fl
#define Esusi_sara_prev_z work.E.buf[4].fl
#define Esusi_sara_move_x work.E.buf[5].fl
#define Esusi_sara_move_z work.E.buf[6].fl
#define Esusi_sara_index  work.E.buf[7].b0
#define Esusi_sara_route  work.E.buf[7].b1
#define Esusi_sara_angle  work.E.buf[7].hu1

#define Esusi_rider_plate work.E.buf[0].task
#define Esusi_rider_vel_y work.E.buf[5].fl
#define Esusi_rider_angle work.E.buf[7].hu0

typedef struct HinaWork {
    /* 0x00 */ unsigned char pad_00[0x74];
    /* 0x74 */ float speed;
    /* 0x78 */ unsigned char pad_78[0x18];
    /* 0x90 */ unsigned char stood;
} HinaWork;  // size = 0x94

#define HINA_WORK(task) ((HinaWork *)&(task)->work.E)

typedef struct HinaDollWork {
    /* 0x00 */ unsigned char pad_00[0x80];
    /* 0x80 */ float top;
    /* 0x84 */ float bottom;
    /* 0x88 */ unsigned char pad_88[4];
    /* 0x8C */ Task *hina;
    /* 0x90 */ unsigned char pad_90[4];
} HinaDollWork;  // size = 0x94

#define HINA_DOLL_WORK(task) ((HinaDollWork *)&(task)->work.E)

#define Euso_asiba_alpha     work.E.buf[0].b0
#define Euso_asiba_state     work.E.buf[3].b0

#define Eappear_asiba_kind   work.E.buf[0].u
#define Eappear_asiba_state  work.E.buf[3].b0
#define Eappear_asiba_alpha  work.E.buf[3].b1

#define ESUSI_OFF_BELT(obj)  ((obj)->tx < -165.0f && (obj)->tz > 0.0f)

void gimmicks_2_idle(Task *task, ObjSolid *obj);
void taimatu_init(Task *task, ObjSolid *obj);
void taimatu_wait_hit(Task *task, ObjSolid *obj);
void taimatu_lit(Task *task, ObjSolid *obj);
void taimatu_flame_init(Task *task, ObjSolid *obj);
void taimatu_flame_grow(Task *task, ObjSolid *obj);
void fall_bomb_init(Task *task, ObjSolid *obj);
void fall_bomb_wait_approach(Task *task, ObjSolid *obj);
void fall_bomb_wait_touch(Task *task, ObjSolid *obj);
void fall_bomb_glow(Task *task, ObjSolid *obj);
void fall_bomb_burst(Task *task, ObjSolid *obj);
void fall_bomb_on_hit(Task *task, ObjSolid *obj);
void fall_bomb_piece_init(Task *task, ObjSolid *obj);
void fall_bomb_piece_spread(Task *task, ObjSolid *obj);
void fall_bomb_debris_init(Task *task, ObjSolid *obj);
void fall_bomb_debris_fade(Task *task, ObjSolid *obj);
void koi_init(Task *task, ObjSolid *obj);
void koi_swing(Task *task, ObjSolid *obj);
void gimmicks_2_idle_2(Task *task, ObjSolid *obj);
void gimmicks_2_idle_3(Task *task, ObjSolid *obj);
void sensu_parent_init(Task *task, ObjSolid *obj);
void sensu_parent_idle(Task *task, ObjSolid *obj);
void sensu_blade_init(Task *task, ObjSolid *obj);
void sensu_blade_main(Task *task, ObjSolid *obj);
void koma_init(Task *task, ObjSolid *obj);
void koma_wobble(Task *task, ObjSolid *obj);
void koma_ring_init(Task *task, ObjSolid *obj);
void koma_ring_main(Task *task, ObjSolid *obj);
void udon_init(Task *task, ObjSolid *obj);
void udon_swing(Task *task, ObjSolid *obj);
void taketonbo_init(Task *task, ObjSolid *obj);
void taketonbo_swing(Task *task, ObjSolid *obj);
void turner_init(Task *task, ObjSolid *obj);
void turner_turn(Task *task, ObjSolid *obj);
void hina_init(Task *task, ObjSolid *obj);
void hina_idle(Task *task, ObjSolid *obj);
void hina_a_init(Task *task, ObjSolid *obj);
void hina_a_main(Task *task, ObjSolid *obj);
void hina_b_init(Task *task, ObjSolid *obj);
void hina_b_main(Task *task, ObjSolid *obj);
void hina_c_init(Task *task, ObjSolid *obj);
void hina_c_main(Task *task, ObjSolid *obj);
void hina_d_init(Task *task, ObjSolid *obj);
void hina_d_main(Task *task, ObjSolid *obj);
void hina_e_init(Task *task, ObjSolid *obj);
void hina_e_main(Task *task, ObjSolid *obj);
void hina_f_init(Task *task, ObjSolid *obj);
void hina_f_main(Task *task, ObjSolid *obj);
void st4_susi_init(Task *task, ObjSolid *obj);
void st4_susi_spawn_plates(Task *task, ObjSolid *obj);
void susi_sara_init(Task *task, ObjSolid *obj);
void susi_sara_slide_in(Task *task, ObjSolid *obj);
void susi_sara_circle(Task *task, ObjSolid *obj);
void susi_sara_slide_out(Task *task, ObjSolid *obj);
void susi_sara_after(Task *task, ObjSolid *obj);
void susi_neta_init(Task *task, ObjSolid *obj);
void susi_neta_ride(Task *task, ObjSolid *obj);
void jtoro_init(Task *task, ObjSolid *obj);
void jtoro_ride(Task *task, ObjSolid *obj);
void jtoro_jump(Task *task, ObjSolid *obj);
void jtoro_walk(Task *task, ObjSolid *obj);
void jtoro_turn_walk(Task *task, ObjSolid *obj);
void jgyoku_init(Task *task, ObjSolid *obj);
void jgyoku_ride(Task *task, ObjSolid *obj);
void jgyoku_jump(Task *task, ObjSolid *obj);
void jgyoku_walk(Task *task, ObjSolid *obj);
void jgyoku_turn_walk(Task *task, ObjSolid *obj);
void jebi_init(Task *task, ObjSolid *obj);
void jebi_ride(Task *task, ObjSolid *obj);
void jebi_jump(Task *task, ObjSolid *obj);
void jebi_walk(Task *task, ObjSolid *obj);
void jebi_turn_walk(Task *task, ObjSolid *obj);
void uso_asiba_init(Task *task, ObjSolid *obj);
void uso_asiba_reveal(Task *task, ObjSolid *obj);
void appear_asiba_init(Task *task, ObjSolid *obj);
void appear_asiba_appear(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_GIMMICKS_2_H
