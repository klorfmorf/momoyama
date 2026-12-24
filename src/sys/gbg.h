#ifndef SYS_GBG_H
#define SYS_GBG_H

#include "common.h"
#include "sys/obj.h"

#define GBG_CI       0x0001
#define GBG_IA       0x0002
#define GBG_4B       0x0004
#define GBG_8B       0x0008
#define GBG_XLU      0x0010
#define GBG_CUTOUT   0x0020
#define GBG_RAW_DATA 0x2000
#define GBG_CLIP     0x4000
#define GBG_PANORAMA 0x8000

void gbg_init_render_state(void);
int gbg_set_panorama_rect(int x0, int y0, int x1, int y1);
void gbgDraw(ObjGbg *background);
void gbg_draw_panorama(unsigned char *tex_data, unsigned char *pal_data, float u, float v);
void gbg_draw_panorama_tile(unsigned char *tex_data, float u, float v, int width, int height, int x,
                            int y);
void gbg_draw_clipped(ObjGbg *background);
void gbg_draw_clipped_strip(int x, int y, int u, int v, int width, int height, ObjGbg *background);
void gbg_draw_tile(int x, int y, int u, int v, int width, int height, ObjGbg *background);
void gbg_draw_wrapped(ObjGbg *background);
void gbg_draw_wrapped_strip(int x, int y, int u, int v, int width, int height, ObjGbg *background);
void gbg_set_render_state(ObjGbg *background);

#endif  // SYS_GBG_H
