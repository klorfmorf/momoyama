#ifndef PAUSE_STATUS_H
#define PAUSE_STATUS_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct StatusWork {
    /* 0x00 */ int sprite_screen;
    /* 0x04 */ unsigned char unk_04[0x4];
    /* 0x08 */ Gfx *gfx;
    /* 0x0C */ int fade_frames;
    /* 0x10 */ int fade_alpha;
    /* 0x14 */ int fade_step;
    /* 0x18 */ int closing;
    /* 0x1C */ Task *hata;
    /* 0x20 */ ObjSolid *text_obj;
    /* 0x24 */ ObjSolid *shade_obj;
} StatusWork;  // size = 0x28

#define STATUS_WORK(task) ((StatusWork *)(task)->work.words)

void status_load_tex(void);
void status_free_tex(void);
void status_put_fish_count(int index, int x, int y, int frame);
void status_put_healing(int index, int x, int y, int frame);
void status_put_helmet(int index, int x, int y, int frame);
void status_put_armor(int index, int x, int y, int frame);
void status_put_goe_weapon(int index, int x, int y, int frame);
void status_put_ebi_weapon(int index, int x, int y, int frame);
void status_put_sas_weapon(int index, int x, int y, int frame);
void status_put_yae_weapon(int index, int x, int y, int frame);
void status_put_lucky_cats(int index, int x, int y, int frame);
void status_put_pl_frame(int index, int x, int y);
void status_put_supply_frame(int index, int x, int y);
void status_put_item_frame(int index, int x, int y);
void status_put_miracle_item_frame(int index, int x, int y);
void status_put_goe(int index, int x, int y);
void status_put_ebi(int index, int x, int y);
void status_put_sas(int index, int x, int y);
void status_put_yae(int index, int x, int y);
void status_put_supplies(int index, int x, int y);
void status_put_items(int index, int x, int y);
void status_put_miracle_items(int index, int x, int y);
void status_put_all(int index);
void status_nop(void);
void status_update_hata(Task *task);
void Yripple_hata(Task *task, ObjSolid *obj);
void status_main(Task *status, ObjSolid *obj);
void status_delete(Task *status);
int status_close(Task *status);
Task *status_create(Task *task);

#endif  // PAUSE_STATUS_H
