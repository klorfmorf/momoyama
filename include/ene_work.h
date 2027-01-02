#ifndef ENE_WORK_H
#define ENE_WORK_H

#include "common.h"
#include "obj_types.h"

#define ENE_FLAG_ANIMATE            0x00000001
#define ENE_FLAG_TEX_ANIMATE        0x00000002
#define ENE_FLAG_TEX_LOOP           0x00000004
#define ENE_FLAG_TEX_WAVE_2         0x00000008
#define ENE_FLAG_TEX_WAVE_1         0x00000010
#define ENE_FLAG_VISIBLE            0x00000020
#define ENE_FLAG_ATK                0x00000040
#define ENE_FLAG_UNK_80             0x00000080
#define ENE_FLAG_STAGE_COLLIDE      0x00000100
#define ENE_FLAG_MOVE               0x00000200
#define ENE_FLAG_FALL_OUT           0x00000400
#define ENE_FLAG_BREAK_GROUND       0x00000800
#define ENE_FLAG_BREAK_AIR          0x00001000
#define ENE_FLAG_BREAK_BIG_GROUND   0x00002000
#define ENE_FLAG_BREAK_BIG_AIR      0x00004000
#define ENE_FLAG_BREAK_BY_PLACE     0x00008000
#define ENE_FLAG_BREAK_BIG_BY_PLACE 0x00010000
#define ENE_FLAG_FLAMMABLE          0x00020000
#define ENE_FLAG_CUTTABLE           0x00040000
#define ENE_FLAG_FREEZABLE          0x00080000
#define ENE_FLAG_BREAK_SMOKE        0x00100000
#define ENE_FLAG_HITTABLE           0x00200000
#define ENE_FLAG_NO_DMG             0x00400000
#define ENE_FLAG_GRAVITY            0x00800000
#define ENE_FLAG_ANIMATE_BACKWARDS  0x01000000
#define ENE_FLAG_STAGE_PUSH         0x02000000
#define ENE_FLAG_RIDE_COLLIDE       0x04000000
#define ENE_FLAG_SHADOW             0x08000000
#define ENE_FLAG_SOLID_BODY         0x10000000
#define ENE_FLAG_SUSPENDED          0x20000000
#define ENE_FLAG_END_UNLESS_FALLING 0x40000000
#define ENE_FLAG_RIDEABLE           0x80000000

#define ENE_ATTR_KEEP_RUNNING       0x00000002
#define ENE_ATTR_HIT_SQUASH         0x00000004
#define ENE_ATTR_UNK_8              0x00000008
#define ENE_ATTR_SHADOW_ON_FLOOR    0x00000020
#define ENE_ATTR_WATER_RIPPLE       0x00000040
#define ENE_ATTR_WATER              0x00000080
#define ENE_ATTR_WATER_HURTS        0x00000100
#define ENE_ATTR_UNK_200            0x00000200
#define ENE_ATTR_PROBE_PITCH        0x00000400
#define ENE_ATTR_SMOKE_BLACK        0x00000800
#define ENE_ATTR_FALL_FAST          0x00001000
#define ENE_ATTR_SMOKE_RED          0x00002000
#define ENE_ATTR_CARRY_PL           0x00004000
#define ENE_ATTR_NO_DROP            0x00008000
#define ENE_ATTR_SOUND_FLAT         0x00010000
#define ENE_ATTR_SOUND_106          0x00020000
#define ENE_ATTR_SOUND_10B          0x00040000
#define ENE_ATTR_LEDGE_CHECK        0x00080000
#define ENE_ATTR_FREEZE_ALWAYS      0x00100000
#define ENE_ATTR_FAR_SMOKE          0x00200000
#define ENE_ATTR_STEP_SOUND         0x00400000
#define ENE_ATTR_NO_LOCK_ON         0x00800000

#define ENE_STATE_HIT               0x00000001
#define ENE_STATE_DEAD              0x00000002
#define ENE_STATE_FROZEN            0x00000004
#define ENE_STATE_SPAWNED           0x00000008
#define ENE_STATE_IN_AIR            0x00000020
#define ENE_STATE_WAS_IN_AIR        0x00000040
#define ENE_STATE_GOT_HIT           0x00000080
#define ENE_STATE_TALKING           0x00000100
#define ENE_STATE_TOUCHED           0x00000200
#define ENE_STATE_CAN_TALK          0x00000400
#define ENE_STATE_ON_FLOOR          0x00001000
#define ENE_STATE_AT_WALL           0x00002000
#define ENE_STATE_TALK_ENDED        0x00004000
#define ENE_STATE_HELD              0x00008000
#define ENE_STATE_PUSHED            0x00010000
#define ENE_STATE_CLIMBED           0x00020000
#define ENE_STATE_ICE_BURST         0x00040000
#define ENE_STATE_NO_LIFT           0x00080000

typedef struct EneWork {
    /* 0x00 */ unsigned short type;
    /* 0x02 */ unsigned short type2;
    /* 0x04 */ unsigned int flags_04;
    /* 0x08 */ unsigned int flags_08;
    /* 0x0C */ unsigned int flags_0c;
    /* 0x10 */ unsigned char col_entry;
    /* 0x11 */ unsigned char atk_power;
    /* 0x12 */ unsigned char shadow_size;
    /* 0x13 */ unsigned char shadow_height;
    /* 0x14 */ struct EneSpawn *spawn;
    /* 0x18 */ unsigned char id;
    /* 0x19 */ unsigned char gravity;
    /* 0x1A */ unsigned char respawn_delay;
    /* 0x1B */ unsigned char category;
    /* 0x1C */ float v[3];
    /* 0x28 */ ObjSolid *player[1];
    /* 0x2C */ unsigned short heading;
    /* 0x2E */ unsigned short timer;
    /* 0x30 */ unsigned char hit_timer;
    /* 0x31 */ unsigned char health;
    /* 0x32 */ unsigned char cut_top_model;
    /* 0x33 */ unsigned char cut_bottom_model;

    /* 0x34 */ WorkBuf slots_34[5];
    /* 0x48 */ unsigned short message;
    /* 0x4A */ unsigned short ocs_time;

    /* 0x4C */ WorkBuf slots_4c[4];
    /* 0x5C */ unsigned int start_flags;
    /* 0x60 */ WorkBuf slot_60[1];

    /* 0x64 */ WorkBuf step_args[4];

    /* 0x74 */ WorkBuf buf[8];
} EneWork;  // size = 0x94

#define Etype             work.E.type
#define Etype2            work.E.type2
#define Eflags_04         work.E.flags_04
#define Eflags_08         work.E.flags_08
#define Eflags_0c         work.E.flags_0c
#define Ecol_entry        work.E.col_entry
#define Eatk_power        work.E.atk_power
#define Eshadow_size      work.E.shadow_size
#define Eshadow_height    work.E.shadow_height
#define Espawn            work.E.spawn
#define Eid               work.E.id
#define Egravity          work.E.gravity
#define Erespawn_delay    work.E.respawn_delay
#define Ecategory         work.E.category
#define Evx               work.E.v[0]
#define Evy               work.E.v[1]
#define Evz               work.E.v[2]
#define Eplayer           work.E.player[0]
#define Eheading          work.E.heading
#define Etimer            work.E.timer
#define Ehit_timer        work.E.hit_timer
#define Ehealth           work.E.health
#define Ecut_top_model    work.E.cut_top_model
#define Ecut_bottom_model work.E.cut_bottom_model
#define Ehit_exec         work.E.slots_34[0].p
#define Ecol_hits         work.E.slots_34[1].hu0
#define Ecol_mask         work.E.slots_34[1].hu1
#define Ecol_height       work.E.slots_34[2].b0
#define Ecol_width        work.E.slots_34[2].b1
#define Ecol_depth        work.E.slots_34[2].b2
#define Ecol_offset_y     work.E.slots_34[2].sb3
#define Eranges           work.E.slots_34[3].p

#define Ehome_x           work.E.slots_34[4].h0
#define Ehome_z           work.E.slots_34[4].h1
#define Ehome_y           work.E.slots_4c[3].h0
#define Emessage          work.E.message
#define Ehome_anim        work.E.slots_4c[0].b0
#define Erange_idx        work.E.slots_4c[0].b1
#define Estart_flags      work.E.start_flags

#define Ewater_move_x     work.E.slots_34[2].fl
#define Ewater_move_y     work.E.slots_34[3].fl
#define Ewater_move_z     work.E.slots_34[4].fl

#define Etalk_speed       work.E.slots_4c[0].hu0
#define Etalk_resume      work.E.slots_4c[3].p
#define Enext_exec        work.E.slot_60[0].p
#define Estep_speed       work.E.step_args[0].fl
#define Estep_count       work.E.step_args[0].i
#define Estep_angle       work.E.step_args[0].u
#define Estep_x           work.E.step_args[1].fl
#define Estep_message     work.E.step_args[1].hu0
#define Estep_y           work.E.step_args[2].fl
#define Estep_z           work.E.step_args[3].fl
#define Ehit_attack       work.E.slots_4c[1].task
#define Etarget_x         work.E.step_args[2].h0
#define Etarget_y         work.E.step_args[2].h1
#define Etarget_z         work.E.step_args[3].h0
#define Ebuf00FL          work.E.buf[0].fl
#define Ebuf00I           work.E.buf[0].i
#define Ebuf00U           work.E.buf[0].u
#define Ebuf00P           work.E.buf[0].p
#define Ebuf00H           work.E.buf[0].hu
#define Ebuf00SH          work.E.buf[0].h
#define Ebuf00B           work.E.buf[0].b
#define Ebuf00SB          work.E.buf[0].sb
#define Ebuf01FL          work.E.buf[1].fl
#define Ebuf01I           work.E.buf[1].i
#define Ebuf01U           work.E.buf[1].u
#define Ebuf01P           work.E.buf[1].p
#define Ebuf01H           work.E.buf[1].hu
#define Ebuf01SH          work.E.buf[1].h
#define Ebuf01B           work.E.buf[1].b
#define Ebuf01SB          work.E.buf[1].sb
#define Ebuf02FL          work.E.buf[2].fl
#define Ebuf02I           work.E.buf[2].i
#define Ebuf02U           work.E.buf[2].u
#define Ebuf02P           work.E.buf[2].p
#define Ebuf02H           work.E.buf[2].hu
#define Ebuf02SH          work.E.buf[2].h
#define Ebuf02B           work.E.buf[2].b
#define Ebuf02SB          work.E.buf[2].sb
#define Ebuf03            work.E.buf[3]
#define Ebuf03FL          work.E.buf[3].fl
#define Ebuf03I           work.E.buf[3].i
#define Ebuf03U           work.E.buf[3].u
#define Ebuf03P           work.E.buf[3].p
#define Ebuf03H           work.E.buf[3].hu
#define Ebuf03SH          work.E.buf[3].h
#define Ebuf03B           work.E.buf[3].b
#define Ebuf03SB          work.E.buf[3].sb
#define Ebuf04FL          work.E.buf[4].fl
#define Ebuf04I           work.E.buf[4].i
#define Ebuf04U           work.E.buf[4].u
#define Ebuf04P           work.E.buf[4].p
#define Ebuf04H           work.E.buf[4].hu
#define Ebuf04SH          work.E.buf[4].h
#define Ebuf04B           work.E.buf[4].b
#define Ebuf04SB          work.E.buf[4].sb
#define Ebuf05FL          work.E.buf[5].fl
#define Ebuf05I           work.E.buf[5].i
#define Ebuf05U           work.E.buf[5].u
#define Ebuf05P           work.E.buf[5].p
#define Ebuf05H           work.E.buf[5].hu
#define Ebuf05SH          work.E.buf[5].h
#define Ebuf05B           work.E.buf[5].b
#define Ebuf05SB          work.E.buf[5].sb
#define Ebuf06FL          work.E.buf[6].fl
#define Ebuf06I           work.E.buf[6].i
#define Ebuf06U           work.E.buf[6].u
#define Ebuf06P           work.E.buf[6].p
#define Ebuf06H           work.E.buf[6].hu
#define Ebuf06SH          work.E.buf[6].h
#define Ebuf06B           work.E.buf[6].b
#define Ebuf06SB          work.E.buf[6].sb
#define Ebuf07FL          work.E.buf[7].fl
#define Ebuf07I           work.E.buf[7].i
#define Ebuf07U           work.E.buf[7].u
#define Ebuf07P           work.E.buf[7].p
#define Ebuf07H           work.E.buf[7].hu
#define Ebuf07SH          work.E.buf[7].h
#define Ebuf07B           work.E.buf[7].b
#define Ebuf07SB          work.E.buf[7].sb
#define Earg00I           work.E.buf[0].i
#define Earg00U           work.E.buf[0].u
#define Earg01I           work.E.buf[1].i
#define Earg01U           work.E.buf[1].u
#define Earg02I           work.E.buf[2].i
#define Earg02U           work.E.buf[2].u

#endif  // ENE_WORK_H
