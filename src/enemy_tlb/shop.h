#ifndef ENEMY_TLB_SHOP_H
#define ENEMY_TLB_SHOP_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/anime.h"

typedef struct ShopSceneCameraSpawn {
    /* 0x00 */ int value;
    /* 0x04 */ unsigned short at_height;
    /* 0x06 */ unsigned short pair_at_height;
    /* 0x08 */ unsigned short pair_eye_height;
    /* 0x0A */ unsigned short pair_distance;
} ShopSceneCameraSpawn;  // size = 0xC

#define SHOP_SCENE_CAMERA_SPAWN(task) ((ShopSceneCameraSpawn *)&(task)->work.E.buf[0])

typedef struct ShopGymWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
} ShopGymWork;  // size = 0x8

#define SHOP_GYM_WORK(task) ((ShopGymWork *)&(task)->work.E.buf[0])

typedef struct ShopUranaiDancerWork {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ Vec3f *steps;
    /* 0x10 */ int step;
    /* 0x14 */ int anim;
    /* 0x18 */ int frame;
} ShopUranaiDancerWork;  // size = 0x1C

#define SHOP_URANAI_DANCER_WORK(task) ((ShopUranaiDancerWork *)&(task)->work.E.buf[0])

typedef struct ShopDepartureWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ unsigned char unk_08[4];
    /* 0x0C */ Task *fade;
    /* 0x10 */ unsigned char walk_done;
    /* 0x11 */ unsigned char unk_11[3];
} ShopDepartureWork;  // size = 0x14

#define SHOP_DEPARTURE_WORK(task) ((ShopDepartureWork *)&(task)->work.E.buf[0])

typedef struct ShopSceneCamWork {
    /* 0x00 */ Task *cam;
    /* 0x04 */ int value;
    /* 0x08 */ AnimeCamera *key;
    /* 0x0C */ float at_height;
    /* 0x10 */ float pair_at_height;
    /* 0x14 */ float pair_eye_height;
    /* 0x18 */ float pair_distance;
} ShopSceneCamWork;  // size = 0x1C

#define SHOP_SCENE_CAM_WORK(task) ((ShopSceneCamWork *)&(task)->work.E.buf[0])

#define Egoods_model              work.E.buf[0].i
#define Egoods_anim               work.E.buf[1].i
#define Egoods_animated           work.E.buf[2].b1
#define Egoods_small              work.E.buf[2].b2
#define Egoods_id                 work.E.buf[2].b3
#define Egoods_home_x             work.E.buf[3].fl
#define Egoods_home_y             work.E.buf[4].fl
#define Egoods_home_z             work.E.buf[5].fl
#define Egoods_home_rot_x         work.E.buf[6].hu0
#define Egoods_home_rot_y         work.E.buf[6].hu1
#define Egoods_home_rot_z         work.E.buf[7].hu0

#define Ewalk_x                   work.E.step_args[0].fl
#define Ewalk_y                   work.E.step_args[1].fl
#define Ewalk_z                   work.E.step_args[2].fl

#define Euranai_unk_04            work.E.buf[1].fl

#define Etalk_late_delay          work.E.buf[0].i

#define Etable_talking            work.E.buf[4].i
#define Etable_owner              work.E.buf[6].task

#define Epuff_alpha               work.E.buf[0].b0
#define Epuff_scale               work.E.buf[1].fl

#define Escene_camera_wait_delay  work.E.buf[4].i

#define Esound_spot_sound         work.E.buf[0].hu1

#define Estand_anim               work.E.buf[1].i

#define Etree_model               work.E.buf[0].i
#define Etree_arg                 work.E.buf[1].i
#define Etree_speed               work.E.buf[2].u

#define Eglass_prop_arg           work.E.buf[0].i

void shop_goods_init(Task *task, ObjSolid *obj);
void shop_goods_stand(Task *task, ObjSolid *obj);
void shop_goods_come_out(Task *task, ObjSolid *obj);
void shop_goods_go_back(Task *task, ObjSolid *obj);
void shop_goods_wait(Task *task, ObjSolid *obj);
void shop_goods_face_cam(Task *task);
void shop_goods_nop(Task *task);
void shop_talker_init(Task *task, ObjSolid *obj);
void shop_talker_main(Task *task, ObjSolid *obj);
void shop_talker_setup(Task *task, unsigned int flags);
void shop_talker_talk(Task *task, ObjSolid *obj);
void shop_drunk_init(Task *task, ObjSolid *obj);
void shop_hostess_talk(Task *task, ObjSolid *obj);
void shop_hostess_init(Task *task, ObjSolid *obj);
void shop_uranai_dancer(Task *task, ObjSolid *obj);
void shop_kneeling_woman_init(Task *task, ObjSolid *obj);
void shop_fan_woman_init(Task *task, ObjSolid *obj);
void shop_old_woman_init(Task *task, ObjSolid *obj);
void shop_omitchan_init(Task *task, ObjSolid *obj);
void shop_blue_kimono_man_init(Task *task, ObjSolid *obj);
void shop_tourism_woman_init(Task *task, ObjSolid *obj);
void shop_priest_init(Task *task, ObjSolid *obj);
void shop_sleeping_woman_init(Task *task, ObjSolid *obj);
void shop_prop_idle(Task *task, ObjSolid *obj);
void shop_prop_init(Task *task, ObjSolid *obj);
void shop_tensouki_receptionist(Task *task, ObjSolid *obj);
void shop_tensouki_receptionist_talk(Task *task, ObjSolid *obj);
void shop_tensouki_receptionist_end(Task *task, ObjSolid *obj);
void shop_table_people_init(Task *task, TaskFunc func);
void shop_table_people_main(Task *task, ObjSolid *obj);
void shop_yorozuya_init(Task *task, ObjSolid *obj);
void shop_restaurant_init(Task *task, ObjSolid *obj);
void shop_yadoya_oyaji_init(Task *task, ObjSolid *obj);
void shop_yadoya_oyaji(Task *task, ObjSolid *obj);
void shop_yadoya_oyaji_main(Task *task, ObjSolid *obj);
void shop_yadoya_oyaji_late_start(Task *task, ObjSolid *obj);
void shop_yadoya_oyaji_late_talk(Task *task, ObjSolid *obj);
void shop_yadoya_oyaji_talk_end(Task *task, ObjSolid *obj);
void shop_guard_init(Task *task, ObjSolid *obj);
void shop_idle(Task *task, ObjSolid *obj);
void shop_gym_init(Task *task, ObjSolid *obj);
void shop_gym_main(Task *task, ObjSolid *obj);
void shop_gym_scene(Task *task, ObjSolid *obj);
void shop_gym_scene_end(Task *task, ObjSolid *obj);
void shop_uranai_init(Task *task, ObjSolid *obj);
void shop_uranai_wait_pl(Task *task, ObjSolid *obj);
void shop_uranai_approach(Task *task, ObjSolid *obj);
void shop_mokubei_init(Task *task, ObjSolid *obj);
void shop_witch_init(Task *task, ObjSolid *obj);
void shop_eboshi_priest_init(Task *task, ObjSolid *obj);
void shop_table_setup(Task *task);
void shop_yorozuya_table_init(Task *task, ObjSolid *obj);
void shop_table_talk(Task *task, ObjSolid *obj);
void shop_restaurant_table_init(Task *task, ObjSolid *obj);
void shop_table_oyaji_init(Task *task, ObjSolid *obj);
void shop_gym_table_init(Task *task, ObjSolid *obj);
void shop_table_uranai_init(Task *task, ObjSolid *obj);
void shop_mokubei_table_init(Task *task, ObjSolid *obj);
void shop_eboshi_priest_table_init(Task *task, ObjSolid *obj);
void shop_witch_table_init(Task *task, ObjSolid *obj);
void shop_table_6_init(Task *task, ObjSolid *obj);
void shop_tensouki_block_init(Task *task, ObjSolid *obj);
void shop_tensouki_block_main(Task *task, ObjSolid *obj);
void shop_cam_delay(Task *task, ObjSolid *obj);
void shop_camera(Task *task, ObjSolid *obj);
void shop_cam_follow(Task *task, ObjSolid *obj);
void shop_cam_unpair(Task *task, ObjSolid *obj);
void shop_cam_wait(Task *task, ObjSolid *obj);
void shop_cam_move_at(Task *cam, float x, float y, float z);
void set_talk_camera(Task *task, Task *pair, Task *cam);
void shop_cam_before(Task *task, ObjSolid *obj);
void shop_cam_end(Task *task, ObjSolid *obj);
void shop_tensouki_init(Task *task, ObjSolid *obj);
void shop_tensou_watch(Task *task, ObjSolid *obj);
void shop_tensouki_arrival(Task *task, ObjSolid *obj);
void shop_sound_spot(Task *task, ObjSolid *obj);
void shop_glass_init(Task *task, ObjSolid *obj);
void shop_nop(void);
void shop_tensouki_puff_ring(Task *task, float x, float y, float z);
void shop_nop_2(void);
void shop_puff_init(Task *task, ObjSolid *obj);
void shop_puff_appear(Task *task, ObjSolid *obj);
void shop_puff_fade(Task *task, ObjSolid *obj);
void shop_nop_3(void);
void shop_puff_grow_appear(Task *task, ObjSolid *obj);
void shop_puff_grow_fade(Task *task, ObjSolid *obj);
void shop_white_puff_init(Task *task, ObjSolid *obj);
void shop_white_puff_appear(Task *task, ObjSolid *obj);
void shop_white_puff_fade(Task *task, ObjSolid *obj);
void shop_stand_idle(Task *task, ObjSolid *obj);
void shop_stand_init(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_SHOP_H
