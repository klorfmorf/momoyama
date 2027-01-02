#ifndef SYS_SOLID_ATARI_H
#define SYS_SOLID_ATARI_H

#include "common.h"
#include "task.h"
#include "sys/wave_uty.h"

typedef struct ColShape {
    /* 0x00 */ unsigned short size;
    /* 0x02 */ unsigned short x, y, z;
} ColShape;  // size = 0x8

#define SOLID_WAVE_ADDR(solid, v)                                                        \
    (((v) != 0) ? (((v) & K0BASE) ? (v)                                                  \
                   : ((v) > WAVE_SEGMENT_ADDR)                                           \
                       ? (solid)->SegWave[(((v) >> 24) & 0xF) - WAVE_SEGMENT_FIRST].data \
                             + ((v) & WAVE_OFFSET_MASK)                                  \
                       : (solid)->SegWave[0].data + ((v) & WAVE_OFFSET_MASK))            \
                : 0)

int solid_atari_check_se(Task *task, unsigned char *out, float a, float b, int c);
unsigned char solid_atari_check_se_track(unsigned short track, Task *task, unsigned char *out,
                                         float a, float b, int c);
void solid_atari_check_hits(Task *list, Task *other);
void solid_atari_check_targets(ObjSolid *node, Task *self, Task *task);
int solid_atari_can_hit(Task *self, Task *task);
void solid_atari_load_shape(ColShape *shape);
void solid_atari_check_hit(ObjSolid *src_solid, ObjSolid *dst_solid, Task *src, Task *dst);
void solid_atari_rotate(unsigned short rot_x, unsigned short rot_y, unsigned short rot_z, float *x,
                        float *y, float *z);
void solid_atari_rotate_inverse(unsigned short rot_x, unsigned short rot_y, unsigned short rot_z,
                                float *x, float *y, float *z);
int solid_atari_test_cylinder(float width, float height, float x, float y, float z, float radius,
                              float *out, ObjSolid *solid);
void solid_atari_clear_contact(Task *task);
void solid_atari_set_contact(float width, float height, float x, float y, float z, float *out,
                             ObjSolid *solid);
unsigned short solid_atari_get_key_u16(unsigned short track);
short solid_atari_get_key_s16(unsigned short track);
unsigned short solid_atari_decode_key(unsigned short pos, int frame_a, unsigned short *value_a,
                                      int frame_b);
int Adm_morph(Task *task, int index, short delta, short limit);

#endif  // SYS_SOLID_ATARI_H
