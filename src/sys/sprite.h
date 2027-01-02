#ifndef SYS_SPRITE_H
#define SYS_SPRITE_H

#include "common.h"
#include "sys/obj.h"

typedef struct ObjSpriteFrame {
    /* 0x00 */ int unk_00;
    /* 0x04 */ ObjSpritePart *parts;
} ObjSpriteFrame;  // size = 0x8

void sprite_init_textures(void);
void sprite_set_unk_c5f7c(int value);
void sprite_set_frame(ObjSprite *sprite, unsigned short index, ObjSpriteFrame *table);
void sprite_set_parts_and_textures(ObjSprite *sprite, ObjSpritePart *frame, ObjSpriteTex *textures);
void sprite_set_parts(ObjSprite *sprite, ObjSpritePart *data);

extern ObjSpriteTex g_sprite_status_textures[];

#endif  // SYS_SPRITE_H
