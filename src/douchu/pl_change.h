#ifndef DOUCHU_PL_CHANGE_H
#define DOUCHU_PL_CHANGE_H

#include "common.h"
#include "task.h"

typedef struct PlFaceFrame {
    /* 0x00 */ unsigned int texture;
    /* 0x04 */ unsigned char end_frame;
    /* 0x05 */ unsigned char unk_05[3];
} PlFaceFrame;  // size = 0x8

typedef struct PlAct {
    /* 0x00 */ unsigned int anim;
    /* 0x04 */ short speed;
    /* 0x06 */ unsigned char mode;
    /* 0x07 */ unsigned char unk_07;
    /* 0x08 */ unsigned int se;
    /* 0x0C */ unsigned int data_start;
    /* 0x10 */ unsigned int data_end;
    /* 0x14 */ unsigned char face_row_1;
    /* 0x15 */ unsigned char face_row_2;
    /* 0x16 */ unsigned char unk_16[2];
    /* 0x18 */ PlFaceFrame *face_frames;
} PlAct;  // size = 0x1C

#define PL_ACT(anim, speed, mode, se, next, face_row_1, face_row_2, faces) \
    { (unsigned int)anim,                                                  \
      speed,                                                               \
      mode,                                                                \
      0,                                                                   \
      (unsigned int)se,                                                    \
      (unsigned int)anim##_keys,                                           \
      (unsigned int)next##_keys,                                           \
      face_row_1,                                                          \
      face_row_2,                                                          \
      { 0, 0 },                                                            \
      faces }

#define PL_ACT_LAST(anim, speed, mode, se, face_row_1, face_row_2, faces) \
    { (unsigned int)anim,                                                 \
      speed,                                                              \
      mode,                                                               \
      0,                                                                  \
      (unsigned int)se,                                                   \
      (unsigned int)anim##_keys,                                          \
      0,                                                                  \
      face_row_1,                                                         \
      face_row_2,                                                         \
      { 0, 0 },                                                           \
      faces }

void pl_change_init_memory(void);
int pl_change_load_act_data(Task *task, unsigned char act);
int pl_change_load_act_file(Task *task, unsigned int file, unsigned char slot);
void pl_change_clear_file_bufs(void);
int pl_change_load_chr_model(Task *task, unsigned char character);
int pl_change_load_model_resources(Task *task, unsigned char count, unsigned char *entry);
int pl_change_add_ryo(short amount);
int pl_change_add_health(signed char count);
int pl_change_read_c_btns(Task *task);
int pl_change_can_use_magic(Task *task);
int pl_change_can_cancel_magic(Task *task);
int pl_change_is_weapon_switch_locked(Task *task);
int pl_change_switch_next_weapon(Task *task);
int pl_change_can_switch_chr(Task *task);
void pl_change_reset_work_flags(Task *task);
void pl_change_replace_models(Task *task);
void pl_change_set_chr(Task *task, unsigned char character);
unsigned char pl_change_is_changing_chr(Task *task);
int pl_change_switch_next_chr(Task *task);
void Pl_chr_change(Task *task, unsigned char character);
void pl_change_start_as_chr(Task *task, unsigned char character);

extern unsigned short g_pl_change_model_file_ids[];
extern int g_pl_change_model_file_addrs[];

#endif  // DOUCHU_PL_CHANGE_H
