#ifndef SYS_PAL_H
#define SYS_PAL_H

#include "common.h"
#include "sys/obj.h"

#define PAL_ENTRY_CLEAR 0xFE
#define PAL_ENTRY_KEEP  0xFF

int pal_copy(unsigned short *src, unsigned short *dst, unsigned short n);
int autoLoadPalW(ObjSprite *sprite, unsigned short *data);
void pal_reload_sprite(ObjSprite *sprite);
void pal_load_sprite_from(ObjSprite *src, ObjSprite *dst);
int autoCpItiPalW(ObjSprite *src, ObjSprite *dst);
int autoDelPalW(ObjSprite *sprite);
void pal_set_all(unsigned short *src);
void pal_set_slot(unsigned short *src, unsigned short idx);
void pal_replace_all(unsigned short *src);
void pal_replace_slot(unsigned short *src, unsigned short idx);
void pal_free_all(void);
void pal_free_slot(unsigned short idx);
void tblPalDefBG(unsigned char bank, unsigned char entry, unsigned char slot, unsigned char range);
void pal_set_slot_entry(unsigned char bank, unsigned char entry, unsigned char slot);
void pal_set_slot_entries(unsigned char *tbl);
void pal_load_sprite_entry(ObjSprite *sprite, unsigned char bank, unsigned char entry);
void pal_set_sprite_entry(ObjSprite *sprite, unsigned char bank, unsigned char entry);
void pal_copy_to_moji(unsigned char idx, unsigned short *src, unsigned short n);
void pal_set_moji_colors(unsigned char moji, unsigned char bank, unsigned char entry,
                         unsigned char row, unsigned char range);
void pal_set_moji_row(unsigned char moji, unsigned char bank, unsigned char entry,
                      unsigned char row);
void pal_set_moji_rows(unsigned char moji, unsigned char *tbl);
void pal_set_moji_rows_from(unsigned char moji, unsigned char bank, unsigned char entry);

#endif  // SYS_PAL_H
