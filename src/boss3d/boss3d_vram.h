#ifndef BOSS3D_BOSS3D_VRAM_H
#define BOSS3D_BOSS3D_VRAM_H

#include "common.h"
#include "sys/vram.h"

void boss3d_vram_clear(void);
void boss3d_vram_set_road0(void);
void boss3d_vram_set_road1(void);
void boss3d_vram_set_sea(void);
void boss3d_vram_set_etoile(void);

extern ColStage g_boss3d_vram_stages[3];

#endif  // BOSS3D_BOSS3D_VRAM_H
