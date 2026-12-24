#ifndef BOSS3D_WORK_H
#define BOSS3D_WORK_H

#include "common.h"
#include "obj_types.h"

typedef struct Boss3dWork {
    /* 0x00 */ unsigned short part_id;
    /* 0x04 */ unsigned int hit_part;
    /* 0x08 */ int guard_flags;
    /* 0x0C */ unsigned char unk_0c[0x8];
    /* 0x14 */ float vx;
    /* 0x18 */ float vy;
    /* 0x1C */ float vz;
    /* 0x20 */ int timer;
    /* 0x24 */ int timer2;
    /* 0x28 */ WorkBuf slot_0;
    /* 0x2C */ WorkBuf slot_1;
    /* 0x30 */ WorkBuf slot_2;
    /* 0x34 */ WorkBuf buf00;
    /* 0x38 */ WorkBuf buf01;
    /* 0x3C */ WorkBuf buf02;
    /* 0x40 */ WorkBuf buf03;
    /* 0x44 */ WorkBuf buf04;
    /* 0x48 */ WorkBuf buf05;
    /* 0x4C */ WorkBuf buf06;
    /* 0x50 */ WorkBuf buf07;
    /* 0x54 */ WorkBuf buf08;
    /* 0x58 */ WorkBuf buf09;
    /* 0x5C */ WorkBuf buf10;
    /* 0x60 */ WorkBuf buf11;
    /* 0x64 */ WorkBuf buf12;
    /* 0x68 */ WorkBuf buf13;
    /* 0x6C */ WorkBuf buf14;
    /* 0x70 */ WorkBuf buf15;
    /* 0x74 */ WorkBuf buf16;
    /* 0x78 */ WorkBuf buf17;
    /* 0x7C */ WorkBuf buf18;
    /* 0x80 */ WorkBuf buf19;
    /* 0x84 */ WorkBuf buf20;
    /* 0x88 */ WorkBuf buf21;
    /* 0x8C */ WorkBuf buf22;
    /* 0x90 */ WorkBuf buf23;
} Boss3dWork;  // size = 0x94

#define BSpart_id     work.BS.part_id
#define BShit_part    work.BS.hit_part
#define BSguard_flags work.BS.guard_flags
#define BSvx          work.BS.vx
#define BSvy          work.BS.vy
#define BSvz          work.BS.vz
#define BStimer       work.BS.timer
#define BStimer2      work.BS.timer2
#define BSslot_0      work.BS.slot_0
#define BSslot_1      work.BS.slot_1
#define BSslot_2      work.BS.slot_2
#define BSbuf00       work.BS.buf00
#define BSbuf00_fl    work.BS.buf00.fl
#define BSbuf00I      work.BS.buf00.i
#define BSbuf00U      work.BS.buf00.u
#define BSbuf00_p     work.BS.buf00.p
#define BSbuf01       work.BS.buf01
#define BSbuf01_fl    work.BS.buf01.fl
#define BSbuf01I      work.BS.buf01.i
#define BSbuf01U      work.BS.buf01.u
#define BSbuf01_p     work.BS.buf01.p
#define BSbuf02       work.BS.buf02
#define BSbuf02_fl    work.BS.buf02.fl
#define BSbuf02I      work.BS.buf02.i
#define BSbuf02U      work.BS.buf02.u
#define BSbuf02_p     work.BS.buf02.p
#define BSbuf03       work.BS.buf03
#define BSbuf03_fl    work.BS.buf03.fl
#define BSbuf03I      work.BS.buf03.i
#define BSbuf03U      work.BS.buf03.u
#define BSbuf03_p     work.BS.buf03.p
#define BSbuf04       work.BS.buf04
#define BSbuf04_fl    work.BS.buf04.fl
#define BSbuf04I      work.BS.buf04.i
#define BSbuf04U      work.BS.buf04.u
#define BSbuf04_p     work.BS.buf04.p
#define BSbuf05       work.BS.buf05
#define BSbuf05_fl    work.BS.buf05.fl
#define BSbuf05I      work.BS.buf05.i
#define BSbuf05U      work.BS.buf05.u
#define BSbuf05_p     work.BS.buf05.p
#define BSbuf06       work.BS.buf06
#define BSbuf06_fl    work.BS.buf06.fl
#define BSbuf06I      work.BS.buf06.i
#define BSbuf06U      work.BS.buf06.u
#define BSbuf06_p     work.BS.buf06.p
#define BSbuf07       work.BS.buf07
#define BSbuf07_fl    work.BS.buf07.fl
#define BSbuf07I      work.BS.buf07.i
#define BSbuf07U      work.BS.buf07.u
#define BSbuf07_p     work.BS.buf07.p
#define BSbuf08       work.BS.buf08
#define BSbuf08_fl    work.BS.buf08.fl
#define BSbuf08I      work.BS.buf08.i
#define BSbuf08U      work.BS.buf08.u
#define BSbuf08_p     work.BS.buf08.p
#define BSbuf09       work.BS.buf09
#define BSbuf09_fl    work.BS.buf09.fl
#define BSbuf09I      work.BS.buf09.i
#define BSbuf09U      work.BS.buf09.u
#define BSbuf09_p     work.BS.buf09.p
#define BSbuf10       work.BS.buf10
#define BSbuf10_fl    work.BS.buf10.fl
#define BSbuf10I      work.BS.buf10.i
#define BSbuf10U      work.BS.buf10.u
#define BSbuf10_p     work.BS.buf10.p
#define BSbuf11       work.BS.buf11
#define BSbuf11_fl    work.BS.buf11.fl
#define BSbuf11I      work.BS.buf11.i
#define BSbuf11U      work.BS.buf11.u
#define BSbuf11_p     work.BS.buf11.p
#define BSbuf12       work.BS.buf12
#define BSbuf12_fl    work.BS.buf12.fl
#define BSbuf12I      work.BS.buf12.i
#define BSbuf12U      work.BS.buf12.u
#define BSbuf12_p     work.BS.buf12.p
#define BSbuf13       work.BS.buf13
#define BSbuf13_fl    work.BS.buf13.fl
#define BSbuf13I      work.BS.buf13.i
#define BSbuf13U      work.BS.buf13.u
#define BSbuf13_p     work.BS.buf13.p
#define BSbuf14       work.BS.buf14
#define BSbuf14_fl    work.BS.buf14.fl
#define BSbuf14I      work.BS.buf14.i
#define BSbuf14U      work.BS.buf14.u
#define BSbuf14_p     work.BS.buf14.p
#define BSbuf15       work.BS.buf15
#define BSbuf15_fl    work.BS.buf15.fl
#define BSbuf15I      work.BS.buf15.i
#define BSbuf15U      work.BS.buf15.u
#define BSbuf15_p     work.BS.buf15.p
#define BSbuf16       work.BS.buf16
#define BSbuf16_fl    work.BS.buf16.fl
#define BSbuf16I      work.BS.buf16.i
#define BSbuf16U      work.BS.buf16.u
#define BSbuf16_p     work.BS.buf16.p
#define BSbuf17       work.BS.buf17
#define BSbuf17_fl    work.BS.buf17.fl
#define BSbuf17I      work.BS.buf17.i
#define BSbuf17U      work.BS.buf17.u
#define BSbuf17_p     work.BS.buf17.p
#define BSbuf18       work.BS.buf18
#define BSbuf18_fl    work.BS.buf18.fl
#define BSbuf18I      work.BS.buf18.i
#define BSbuf18U      work.BS.buf18.u
#define BSbuf18_p     work.BS.buf18.p
#define BSbuf19       work.BS.buf19
#define BSbuf19_fl    work.BS.buf19.fl
#define BSbuf19I      work.BS.buf19.i
#define BSbuf19U      work.BS.buf19.u
#define BSbuf19_p     work.BS.buf19.p
#define BSbuf20       work.BS.buf20
#define BSbuf20_fl    work.BS.buf20.fl
#define BSbuf20I      work.BS.buf20.i
#define BSbuf20U      work.BS.buf20.u
#define BSbuf20_p     work.BS.buf20.p
#define BSbuf21       work.BS.buf21
#define BSbuf21_fl    work.BS.buf21.fl
#define BSbuf21I      work.BS.buf21.i
#define BSbuf21U      work.BS.buf21.u
#define BSbuf21_p     work.BS.buf21.p
#define BSbuf22       work.BS.buf22
#define BSbuf22_fl    work.BS.buf22.fl
#define BSbuf22I      work.BS.buf22.i
#define BSbuf22U      work.BS.buf22.u
#define BSbuf22_p     work.BS.buf22.p
#define BSbuf23       work.BS.buf23
#define BSbuf23_fl    work.BS.buf23.fl
#define BSbuf23I      work.BS.buf23.i
#define BSbuf23U      work.BS.buf23.u
#define BSbuf23_p     work.BS.buf23.p

#endif  // BOSS3D_WORK_H
