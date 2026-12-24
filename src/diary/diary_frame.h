#ifndef DIARY_DIARY_FRAME_H
#define DIARY_DIARY_FRAME_H

#include "common.h"

void diary_frame_set_uv(Vtx *vtx, int x, int y, int width, int height);
Gfx *diary_frame_grab_edge(Gfx *gfx, int row, int x, int y, int width, int height);
Gfx *diary_frame_draw(Gfx *gfx, Vtx *vtx, int x, int y, int width, int height,
                      unsigned short *buffer);

#endif  // DIARY_DIARY_FRAME_H
