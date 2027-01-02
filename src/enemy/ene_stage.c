/*
 * Author: Osamu Maruyama (likely)
 */

#include "enemy/ene_stage.h"
#include "task.h"
#include "enemy/ene_spawn.h"
#include "sys/wave_uty.h"
#include "data/objects.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
EneDef g_ene_stage_elevator_15 = { 508, { 15 } };
EneDef g_ene_stage_elevator_16 = { 508, { 16 } };
#if !defined(JAPAN_0) && !defined(JAPAN_1)
EneDef g_ene_stage_otukitai_present_22 = { 254, { 22 } };
EneDef g_ene_stage_otukitai_normal_21 = { 252, { 21 } };
#endif

EneSpawn g_ene_stage_spawns_0[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_1[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_2[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_3[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_4[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_5[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_6[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_7[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_8[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_9[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_10[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_11[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_12[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_13[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_14[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_15[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_16[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_17[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_18[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_19[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_20[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_21[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_22[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_23[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_24[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_25[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_26[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_27[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_28[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_29[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_30[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_31[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_32[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_33[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_34[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_35[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_36[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_37[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_38[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_39[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_40[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_41[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_42[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_43[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_44[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_45[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_46[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_47[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_48[3] = {
    { 0, 0, 0, 0, 0x100, 0, &g_ene_stage_elevator_15, 0 },
    { 0, 0, 0, 0, 0x200, 0, &g_ene_stage_elevator_16, 0 },
    { 0 },
};
EneSpawn g_ene_stage_spawns_49[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_50[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_51[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_52[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_53[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_54[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_55[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_56[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_57[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_58[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_59[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_60[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_61[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_62[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_63[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_64[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_65[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_66[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_67[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_68[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_69[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_70[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_71[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_72[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_73[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_74[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_75[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_76[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_77[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_78[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_79[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_80[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_81[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_82[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_83[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_84[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_85[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_86[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_87[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_88[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_89[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_90[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_91[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_92[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_93[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_94[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_95[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_96[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_97[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_98[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_99[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_100[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_101[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_102[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_103[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_104[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_105[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_106[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_107[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_108[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_109[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_110[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_111[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_112[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_113[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_114[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_115[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_116[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_117[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_118[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_119[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_120[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_121[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_122[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_123[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_124[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_125[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_126[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_127[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_128[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_129[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_130[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_131[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_132[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_133[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_134[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_135[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_136[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_137[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_138[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_139[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_140[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_141[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_142[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_143[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_144[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_145[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_146[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_147[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_148[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_149[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_150[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_151[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_152[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_153[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_154[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_155[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_156[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_157[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_158[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_159[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_160[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_161[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_162[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_163[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_164[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_165[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_166[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_167[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_168[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_169[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_170[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_171[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_172[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_173[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_174[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_175[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_176[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_177[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_178[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_179[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_180[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_181[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_182[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_183[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_184[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_185[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_186[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_187[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_188[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_189[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_190[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_191[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_192[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_193[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_194[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_195[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_196[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_197[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_198[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_199[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_200[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_300[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_301[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_302[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_303[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_304[1] = { { 0 } };
#if defined(JAPAN_0) || defined(JAPAN_1)
EneSpawn g_ene_stage_spawns_305[1] = { { 0 } };
#else
EneSpawn g_ene_stage_spawns_305[6] = {
    { 145, -40, 450, 0, 0, 0, &g_ene_stage_otukitai_present_22, 0 },
    { 135, -40, 190, 0, 0, 0, &g_ene_stage_otukitai_normal_21, 0 },
    { 145, -40, -30, 0, 0x100, 0, &g_ene_stage_otukitai_present_22, 0 },
    { -125, -40, -30, 0, 0x200, 0, &g_ene_stage_otukitai_normal_21, 0 },
    { -370, -40, -50, 0, 0x300, 0, &g_ene_stage_otukitai_present_22, 0 },
    { 0 },
};
#endif
EneSpawn g_ene_stage_spawns_306[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_307[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_308[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_309[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_310[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_311[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_312[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_313[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_314[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_315[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_316[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_317[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_318[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_319[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_320[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_321[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_322[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_323[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_324[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_325[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_326[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_327[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_328[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_329[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_330[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_331[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_332[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_333[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_334[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_335[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_336[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_337[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_338[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_339[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_340[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_341[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_342[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_343[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_344[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_345[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_346[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_347[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_348[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_350[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_351[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_352[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_353[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_354[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_355[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_356[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_357[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_358[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_359[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_360[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_361[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_362[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_363[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_364[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_365[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_366[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_367[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_368[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_369[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_370[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_371[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_372[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_373[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_374[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_375[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_376[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_377[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_378[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_379[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_380[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_381[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_382[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_383[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_384[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_385[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_386[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_387[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_388[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_389[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_400[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_401[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_402[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_403[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_404[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_405[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_406[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_407[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_408[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_409[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_410[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_411[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_412[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_413[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_414[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_415[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_416[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_417[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_418[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_419[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_420[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_421[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_422[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_423[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_424[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_425[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_426[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_427[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_428[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_429[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_430[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_431[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_432[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_433[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_434[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_435[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_436[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_437[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_438[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_439[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_440[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_441[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_442[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_443[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_444[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_445[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_446[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_447[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_448[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_449[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_450[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_451[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_452[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_453[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_454[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_455[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_456[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_457[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_458[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_459[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_460[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_461[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_462[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_463[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_464[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_465[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_466[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_467[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_468[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_469[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_470[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_471[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_472[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_473[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_474[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_475[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_476[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_477[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_478[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_479[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_480[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_481[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_482[1] = { { 0 } };
EneSpawn g_ene_stage_spawns_483[1] = { { 0 } };

char *g_ene_stage_spawn_source_text_26[] = {
    "def_camera_vset ((0<<16)|(0&0xffff)) ((0<<16)|(0&0xffff)) 0",
    "Kirikae_point ((22<<16)|(60&0xffff)) ((-70<<16)|(171&0xffff)) ((0x200<<16)|(((0x20>>4)&0xf)<<12)|((1&0xf)<<8)|(0x10&0xff))",
    "husuma mxb(2,0,0,0) 0 mxw(1,0)",
    "Kirikae_point 0 0 0",
    "Normal_tobira mxb(0,0,0,0) 0 mxw(2,0)",
    "Kirikae_point 0 0 0",
    "bom_tobira mxw(game1_1st26_Bdoor,1) 0 mxw(3,0)",
    "Kirikae_point ((16<<16)|(195&0xffff)) ((-75<<16)|(-151&0xffff)) ((0x0<<16)|(((0x20>>4)&0xf)<<12)|((4&0xf)<<8)|(0x10&0xff))",
    "Normal_tobira mxb(0,0,0,0) 0 mxw(4,0)",
    "Enemy_ginneko mxw(game1_neko_s04,0) 0 0",
    "husuma mxb(0,0,0,0) 0 0",
    "husuma mxb(0,0,0,0) 0 0",
    "husuma mxb(0,0,0,0) 0 0",
    "sirobaron 0 0 0",
    "elevator_footing 0 0 0",
    "Enemy_dango1 0 0 0",
    "Enemy_dango1 0 0 0",
    "end of obj",
};
char *g_ene_stage_spawn_source_text_31[] = {
    "end of obj",
};

unsigned short g_ene_stage_waves_0[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_0, WAVE_OCS_0, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT,
    WAVE_OTUKITAI_UNI_TEX, WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_KAGI, WAVE_ENEMIES_3_TLB, WAVE_TATAMI, WAVE_TATAMI_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_1[] = {
    WAVE_OBJECTS_1, WAVE_OCS_1, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_DOOR_TLB,
    WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_2[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_2, WAVE_OCS_2, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI,
    WAVE_OTUKITAI_UNI_TEX, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_DEMO_TEST_TLB, WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_3[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_3, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX,
    WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_KAGI, WAVE_HANATABA_OTUKITAI_TLB, WAVE_HANATABA_OTUKITAI, 0,
};
unsigned short g_ene_stage_waves_4[] = {
    WAVE_OBJECTS_4, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_POT_TLB, WAVE_TUBO,
    WAVE_PICKUPS_TLB, WAVE_DANGO2, 0,
};
unsigned short g_ene_stage_waves_5[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_5, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX,
    WAVE_OTUKITAI, WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_GIMMICKS_1_TLB, WAVE_MANJI_BLOCK, 0,
};
unsigned short g_ene_stage_waves_6[] = {
    WAVE_OBJECTS_6, WAVE_OCS_3, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_OTUKITAI_PRESENT,
    WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_7[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_7, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX,
    WAVE_OTUKITAI_PRESENT, WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_KAGI, WAVE_GIMMICKS_1_TLB, WAVE_MANJI_BLOCK, 0,
};
unsigned short g_ene_stage_waves_8[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_8, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX,
    WAVE_KAGI, WAVE_HANATABA_OTUKITAI_TLB, WAVE_HANATABA_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_JUMP, 0,
};
unsigned short g_ene_stage_waves_9[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_9, WAVE_OCS_4, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA,
    WAVE_KABUTOGANI_UNI_TEX, WAVE_ZYOUMAE, WAVE_WATER_9, WAVE_WATER_ST1_TEX, WAVE_WATER_9_2, WAVE_WATER_ST1_2_TEX, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX,
    WAVE_KAKASI, WAVE_PICKUPS_TLB, WAVE_KOREZOU, WAVE_GIMMICKS_1_TLB, WAVE_KABUTOGANI, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_10[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_10, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_NORMAL_TOBIRA,
    WAVE_KABUTOGANI_UNI_TEX, WAVE_KAGI, WAVE_GIMMICKS_1_TLB, WAVE_HANGING_CEILING, WAVE_TOGE_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_11[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_11, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX,
    WAVE_ENEMIES_4_TLB, WAVE_SIKAODORI, WAVE_PICKUPS_TLB, 0,
};
unsigned short g_ene_stage_waves_12[] = {
    WAVE_OBJECTS_12, WAVE_OCS_5, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_TRAP_TLB, WAVE_SANSYOKU_DANGO, WAVE_PLATFORMS_TLB, WAVE_LIFT,
    WAVE_LIFT_UNI_TEX, WAVE_WATER_12, WAVE_WATER_ST1_TEX, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_STAGE_EFFECTS_TLB,
    0,
};
unsigned short g_ene_stage_waves_13[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_13, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX,
    WAVE_ZYOUMAE, WAVE_WATER_9, WAVE_WATER_ST1_TEX, WAVE_ENEMIES_4_TLB, WAVE_KAKASI, WAVE_GIMMICKS_1_TLB, WAVE_KABUTOGANI, WAVE_TRAP_TLB, WAVE_TOGE, WAVE_TOGE_UNI_TEX,
    WAVE_PICKUPS_TLB, WAVE_YAJIRUSHI, WAVE_DANGO2, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_14[] = {
    WAVE_OBJECTS_14, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_9, WAVE_WATER_ST1_TEX, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX,
    WAVE_ENEMIES_3_TLB, WAVE_TENJOU_NINJA, WAVE_TRAP_TLB, WAVE_SANSYOKU_DANGO, 0,
};
unsigned short g_ene_stage_waves_15[] = {
    WAVE_OBJECTS_15, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_POT_TLB, WAVE_TUBO,
    WAVE_ENEMIES_3_TLB, WAVE_TENJOU_NINJA, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_16[] = {
    WAVE_OBJECTS_16, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_POT_TLB, WAVE_TUBO,
    WAVE_GIMMICKS_1_TLB, WAVE_HANGING_CEILING, WAVE_TOGE_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_17[] = {
    WAVE_OBJECTS_17, WAVE_OCS_6, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_OTUKITAI_PRESENT,
    WAVE_WATER_9, WAVE_WATER_ST1_TEX, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_MANJI_BLOCK, 0,
};
unsigned short g_ene_stage_waves_18[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_18, WAVE_ITEM_EFFECT, WAVE_BAKUHATU, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX,
    WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, WAVE_OTUKITAI_JUMP, WAVE_SIKAODORI, WAVE_KAGI, 0,
};
unsigned short g_ene_stage_waves_19[] = {
    WAVE_OBJECTS_19, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_20[] = {
    WAVE_OBJECTS_20, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_GIMMICKS_1_TLB, WAVE_DAIBUTU_HAND,
    WAVE_NIOU_TEX, WAVE_ENEMIES_3_TLB, WAVE_TENJOU_NINJA, WAVE_ENEMIES_4_TLB, WAVE_SIKAODORI, WAVE_MANJI_BLOCK, 0,
};
unsigned short g_ene_stage_waves_21[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_21, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX,
    WAVE_PICKUPS_TLB, 0,
};
unsigned short g_ene_stage_waves_22[] = {
    WAVE_SC_BOSSNAME_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_22, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB,
    WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_SHOW_ATARI, WAVE_MIRACLE_ITEM, WAVE_HUSUMA, WAVE_HUSUMA_TEX, WAVE_GIMMICKS_1_TLB, WAVE_CONGO_TSURAMI_TLB, WAVE_NIOU,
    WAVE_NIOU_TEX, 0,
};
unsigned short g_ene_stage_waves_23[] = {
    WAVE_OBJECTS_23, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_24[] = {
    WAVE_OBJECTS_24, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ZYOUMAE, 0,
};
unsigned short g_ene_stage_waves_25[] = {
    WAVE_OBJECTS_25, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_BOMB, 0,
};
unsigned short g_ene_stage_waves_26[] = {
    WAVE_SC_AGITO_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_26, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB,
    WAVE_BOMB, WAVE_MONOSHIRI_HOUSE_DEMO_TLB, WAVE_BARON, WAVE_BARON_TEX, WAVE_PLATFORMS_TLB, WAVE_LIFT, WAVE_LIFT_UNI_TEX, WAVE_SC_FACE_BARON, WAVE_SC_FACE_PLAYER,
    WAVE_HUSUMA, WAVE_HUSUMA_TEX, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_CONGO_TSURAMI_TLB, 0,
};
unsigned short g_ene_stage_waves_27[] = {
    WAVE_OBJECTS_27, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_28[] = {
    WAVE_OBJECTS_28, WAVE_ITEM_EFFECT, WAVE_BAKUHATU, WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_29[] = {
    WAVE_OBJECTS_29, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ZYOUMAE, 0,
};
unsigned short g_ene_stage_waves_30[] = {
    WAVE_OBJECTS_30, WAVE_ITEM_EFFECT, WAVE_BAKUHATU, WAVE_DOOR_TLB, WAVE_ZYOUMAE, 0,
};
unsigned short g_ene_stage_waves_31[] = {
    WAVE_OBJECTS_31, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ZYOUMAE, 0,
};
unsigned short g_ene_stage_waves_32[] = {
    WAVE_OBJECTS_32, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_33[] = {
    WAVE_OBJECTS_33, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_34[] = {
    WAVE_OBJECTS_34, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_35[] = {
    WAVE_OBJECTS_35, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_36[] = {
    WAVE_OBJECTS_36, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_37[] = {
    WAVE_OBJECTS_37, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_38[] = {
    WAVE_OBJECTS_38, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_39[] = {
    WAVE_OBJECTS_39, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_40[] = {
    WAVE_SC_AGITO_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_40, WAVE_OCS_7, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_TONOSAMA, WAVE_TONOSAMA_UNI_TEX, WAVE_YUKIHIME, WAVE_TRAP_TLB, WAVE_TEGATA, WAVE_SC_FACE_PLAYER, WAVE_DOOR_TLB, WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX, WAVE_TONOSAMA_DEMO_TLB,
    0,
};
unsigned short g_ene_stage_waves_41[] = {
    WAVE_OBJECTS_41, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_42[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_43[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_44[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_45[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_46[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_47[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_AGITO_TLB, WAVE_OBJECTS_47, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB,
    WAVE_ST2_DOOR, WAVE_SHOW_ATARI, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_GIMMICKS_2_TLB, WAVE_TAIMATU, WAVE_TAIMATU_UNI_TEX, WAVE_ENEMIES_1_TLB, WAVE_OBA, 0,
};
unsigned short g_ene_stage_waves_48[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_48, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_48, WAVE_WATER_ST2_TEX, WAVE_WATER_EF_48,
    WAVE_WATER_EF_TEX, WAVE_PLATFORMS_TLB, WAVE_LIFT, WAVE_LIFT_UNI_TEX, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_SYOUGI, WAVE_TAIMATU_UNI_TEX, WAVE_POT_TLB,
    WAVE_TUBO, WAVE_PICKUPS_TLB, 0,
};
unsigned short g_ene_stage_waves_49[] = {
#ifdef JAPAN_0
    WAVE_SC_KYOTU_TLB, WAVE_SC_AGITO_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_49, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_GIMMICKS_1_TLB, WAVE_EBISU_CAMERA,
    WAVE_CAMERA_TEX, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_UFO_GAME, WAVE_UFO_TEX, WAVE_UFO_POWER, WAVE_UFO_PANEL, WAVE_KAGI,
    WAVE_PICKUPS_TLB, WAVE_POT_TLB, WAVE_TUBO, 0,
#else
    WAVE_SC_KYOTU_TLB, WAVE_SC_AGITO_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_49, WAVE_BAKUHATU,
    WAVE_ITEM_EFFECT, WAVE_GIMMICKS_1_TLB, WAVE_EBISU_CAMERA, WAVE_CAMERA_TEX, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_UFO_GAME, WAVE_UFO_TEX, WAVE_UFO_POWER,
    WAVE_UFO_PANEL, WAVE_KAGI, WAVE_PICKUPS_TLB, 0,
#endif
};
unsigned short g_ene_stage_waves_50[] = {
    WAVE_OBJECTS_50, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_TRAP_TLB, WAVE_YARI, 0,
};
unsigned short g_ene_stage_waves_51[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_51, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_51,
    WAVE_WATER_ST2_TEX, WAVE_WATER_EF_51, WAVE_WATER_EF_TEX, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, WAVE_ENEMIES_4_TLB, WAVE_KUBIDEKO, 0,
};
unsigned short g_ene_stage_waves_52[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_52, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_52, WAVE_WATER_ST2_TEX, WAVE_WATER_EF_52,
    WAVE_WATER_EF_TEX, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_ENEMIES_4_TLB, WAVE_KUBIDEKO, WAVE_TRAP_TLB, WAVE_YARI, WAVE_GIMMICKS_1_TLB, WAVE_YUSOU_ASIBA,
    WAVE_PICKUPS_TLB, WAVE_KOREZOU, 0,
};
unsigned short g_ene_stage_waves_53[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_53, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_ZYOUMAE,
    WAVE_GIMMICKS_1_TLB, WAVE_UFO_SEED, WAVE_UFO_TEX, WAVE_PLATFORMS_TLB, WAVE_LIFT, WAVE_LIFT_UNI_TEX, WAVE_KAGI, WAVE_ENEMIES_1_TLB, WAVE_DARUMA_SAN, 0,
};
unsigned short g_ene_stage_waves_54[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_54, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_54, WAVE_WATER_ST2_TEX, WAVE_WATER_EF_54,
    WAVE_WATER_EF_TEX, WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_ST2_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_PLATFORMS_TLB, WAVE_SYOUGI, WAVE_TAIMATU_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_ENEMIES_4_TLB,
    WAVE_KUBIDEKO, 0,
};
unsigned short g_ene_stage_waves_55[] = {
    WAVE_OBJECTS_55, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST2_DOOR, 0,
};
unsigned short g_ene_stage_waves_56[] = {
    WAVE_OBJECTS_56, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST2_DOOR, 0,
};
unsigned short g_ene_stage_waves_57[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_57, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_57, WAVE_WATER_ST2_2_TEX, WAVE_WATER_EF_57,
    WAVE_WATER_EF_TEX, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, WAVE_YAJIRUSHI, WAVE_ENEMIES_1_TLB, WAVE_OBA, 0,
};
unsigned short g_ene_stage_waves_58[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_58, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_ZYOUMAE,
    WAVE_WATER_58, WAVE_WATER_ST2_2_TEX, WAVE_WATER_EF_58, WAVE_WATER_EF_TEX, WAVE_TRAP_TLB, WAVE_STAGE_EFFECTS_TLB, WAVE_YARI, WAVE_ENEMIES_1_TLB, WAVE_DARUMA_SAN, 0,
};
unsigned short g_ene_stage_waves_59[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_59, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_59, WAVE_WATER_ST2_2_TEX, WAVE_WATER_EF_59,
    WAVE_WATER_EF_TEX, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_ENEMIES_1_TLB, WAVE_OBA, WAVE_KAGI, 0,
};
unsigned short g_ene_stage_waves_60[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_60, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_PLATFORMS_TLB, WAVE_LIFT, WAVE_LIFT_UNI_TEX,
    WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_ST2_DOOR, WAVE_ENEMIES_2_TLB, WAVE_HANAFUDA, WAVE_ENEMIES_1_TLB, WAVE_DARUMA_SAN, 0,
};
unsigned short g_ene_stage_waves_61[] = {
    WAVE_OBJECTS_61, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST2_DOOR, 0,
};
unsigned short g_ene_stage_waves_62[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_62, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_62, WAVE_WATER_ST2_2_TEX, WAVE_WATER_EF_62,
    WAVE_WATER_EF_TEX, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_KAGI, WAVE_GIMMICKS_2_TLB, WAVE_UDON, WAVE_TAIMATU_UNI_TEX, WAVE_ENEMIES_1_TLB, WAVE_DARUMA_SAN,
    WAVE_ENEMIES_2_TLB, WAVE_HANAFUDA, 0,
};
unsigned short g_ene_stage_waves_63[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_63, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB,
    WAVE_ST2_DOOR, WAVE_ZYOUMAE, WAVE_WATER_63, WAVE_WATER_ST2_2_TEX, WAVE_WATER_EF_63, WAVE_WATER_EF_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_GIMMICKS_2_TLB, WAVE_UDON,
    WAVE_TAIMATU_UNI_TEX, WAVE_TURNER, WAVE_PICKUPS_TLB, WAVE_TRAP_TLB, WAVE_TOGE, WAVE_TOGE_UNI_TEX, WAVE_DANGO2, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, 0,
};
unsigned short g_ene_stage_waves_64[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_64, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_ENEMIES_1_TLB,
    WAVE_OBA, WAVE_DARUMA_SAN, WAVE_KAGI, 0,
};
unsigned short g_ene_stage_waves_65[] = {
    WAVE_OBJECTS_65, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_ZYOUMAE, WAVE_TRAP_TLB, WAVE_SKIPPING, 0,
};
unsigned short g_ene_stage_waves_66[] = {
    WAVE_OBJECTS_66, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_67[] = {
    WAVE_SC_AGITO_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_67, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_67,
    WAVE_WATER_ST2_2_TEX, WAVE_WATER_EF_67, WAVE_WATER_EF_TEX, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_ENEMIES_1_TLB, WAVE_OBA, WAVE_GIMMICKS_2_TLB, WAVE_USO_ASIBA,
    WAVE_KAGI, WAVE_PICKUPS_TLB, WAVE_OOIRI, 0,
};
unsigned short g_ene_stage_waves_68[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_68, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_ZYOUMAE,
    WAVE_ENEMIES_1_TLB, WAVE_DARUMA_SAN, WAVE_ENEMIES_2_TLB, WAVE_HANAFUDA, 0,
};
unsigned short g_ene_stage_waves_69[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_69, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENE_WACT31_TLB, WAVE_BIRRIYARD_BALL, WAVE_DOOR_TLB,
    WAVE_ZYOUMAE, WAVE_ST2_DOOR, WAVE_KAGI, 0,
};
unsigned short g_ene_stage_waves_70[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_70, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_70, WAVE_WATER_ST2_2_TEX, WAVE_WATER_EF_70,
    WAVE_WATER_EF_TEX, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_TRAP_TLB, WAVE_TOGE, WAVE_TOGE_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_ENEMIES_1_TLB,
    WAVE_OBA, WAVE_ENEMIES_4_TLB, WAVE_KUBIDEKO, WAVE_KAGI, 0,
};
unsigned short g_ene_stage_waves_71[] = {
    WAVE_OBJECTS_71, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_72[] = {
    WAVE_OBJECTS_72, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_PLATFORMS_TLB, WAVE_LIFT, WAVE_LIFT_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_73[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_AGITO_TLB, WAVE_SC_BOSSNAME_TLB, WAVE_SC_FACE_COLON, WAVE_SC_FACE_DANSHIN, WAVE_SC_FACE_PLAYER,
    WAVE_OBJECTS_73, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_PLATFORMS_TLB, WAVE_LIFT, WAVE_LIFT_UNI_TEX, WAVE_MIRACLE_ITEM, WAVE_COLON,
    WAVE_DANSHIN, WAVE_DANSHIN_RANKO_TEX, WAVE_WATER_EF_73, WAVE_WATER_EF_TEX, WAVE_WATER_73, WAVE_WATER_ST2_2_TEX, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_SIGNBOARD,
    WAVE_DARUMA_TLB, WAVE_DARUMA, WAVE_MIRACLE_FLOWER_DEMO_TLB, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_74[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_75[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_76[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_77[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_78[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_79[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_80[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_81[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_82[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_CONGO_TSURAMI_TLB, WAVE_YUUREI, WAVE_TONOSAMA_UNI_TEX, WAVE_MIRACLE_ITEM, WAVE_COLON, 0,
};
unsigned short g_ene_stage_waves_83[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_84[] = {
    WAVE_OBJECTS_84, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_OTUKITAI_PRESENT, WAVE_GIMMICKS_1_TLB,
    WAVE_MANJI_BLOCK, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_85[] = {
    WAVE_OBJECTS_85, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST2_DOOR, WAVE_SHOW_ATARI, WAVE_GIMMICKS_2_TLB, WAVE_TAIMATU,
    WAVE_TAIMATU_UNI_TEX, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_86[] = {
    WAVE_OBJECTS_86, WAVE_OCS_5, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_TRAP_TLB, WAVE_SANSYOKU_DANGO, WAVE_PLATFORMS_TLB, WAVE_LIFT,
    WAVE_LIFT_UNI_TEX, WAVE_WATER_12, WAVE_WATER_ST1_TEX, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, WAVE_OTUKITAI, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_87[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_88[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_89[] = {
    WAVE_OBJECTS_89, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENE_WACT31_TLB, WAVE_BIRRIYARD_BALL, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_90[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_90, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ST3_ASIBA, WAVE_ST3_TEX, WAVE_GIMMICKS_2_TLB,
    WAVE_CYOUTIN, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_SIKAODORI, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_GIMMICKS_1_TLB, WAVE_HANGING_CEILING, WAVE_TOGE_UNI_TEX,
    WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_91[] = {
    WAVE_OTUKITAI, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_91, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_GIMMICKS_2_TLB, WAVE_CYOUTIN,
    WAVE_ST3_TEX, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_POT_TLB, WAVE_TUBO,
    WAVE_ROLLING_OBJECTS_TLB, WAVE_ENEMIES_3_TLB, WAVE_KADOMATU, 0,
};
unsigned short g_ene_stage_waves_92[] = {
    WAVE_SC_AGITO_TLB, WAVE_OBJECTS_92, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_GIMMICKS_2_TLB, WAVE_CYOUTIN, WAVE_ST3_TEX,
    WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_ST3_ASIBA, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_SIGNBOARD, WAVE_ENEMIES_3_TLB, WAVE_KITUNE_OMEN, WAVE_PLATFORMS_TLB,
    WAVE_SIKAODORI, 0,
};
unsigned short g_ene_stage_waves_93[] = {
    WAVE_OBJECTS_93, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ST3_ASIBA, WAVE_ST3_TEX, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_PLATFORMS_TLB,
    WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_ENEMIES_2_TLB, WAVE_YOROI, 0,
};
unsigned short g_ene_stage_waves_94[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_94, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ST3_ASIBA, WAVE_ST3_TEX, WAVE_DOOR_TLB,
    WAVE_ST3_DOOR, WAVE_KAGI, WAVE_POT_TLB, WAVE_TUBO, WAVE_PLATFORMS_TLB, WAVE_ENEMIES_1_TLB, WAVE_HIKESHI, 0,
};
unsigned short g_ene_stage_waves_95[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_95, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_95, WAVE_WATER_ST3_TEX, WAVE_WATER_95_2,
    WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ST3_TEX, WAVE_TRAP_TLB, WAVE_TOGE, WAVE_TOGE_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_KOREZOU,
    WAVE_POT_TLB, WAVE_TUBO, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_96[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_96, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ST3_TEX,
    WAVE_ZYOUMAE, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_OOIRI, WAVE_SENSHA_TLB, WAVE_SENSHA, WAVE_ENEMIES_3_TLB, WAVE_KADOMATU,
    0,
};
unsigned short g_ene_stage_waves_97[] = {
    WAVE_OBJECTS_97, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_97, WAVE_WATER_ST3_TEX, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ST3_TEX,
    WAVE_STAGE_EFFECTS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_MANJI_BLOCK, WAVE_SENSHA_TLB, WAVE_SENSHA, WAVE_ENEMIES_3_TLB, WAVE_KADOMATU, WAVE_ENEMIES_5_TLB, WAVE_TATUNOOTOSIGO, 0,
};
unsigned short g_ene_stage_waves_98[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_98, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_98, WAVE_WATER_ST3_TEX, WAVE_ST3_ASIBA,
    WAVE_ST3_TEX, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_PLATFORMS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_MEAT_HAMMER, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_99[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_99, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_GIMMICKS_2_TLB, WAVE_CYOUTIN, WAVE_ST3_TEX,
    WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ROLLING_OBJECTS_TLB, WAVE_ENEMIES_2_TLB, WAVE_YOROI, WAVE_PICKUPS_TLB, WAVE_YAJIRUSHI, WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_100[] = {
    WAVE_SC_AGITO_TLB, WAVE_OBJECTS_100, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_100, WAVE_WATER_ST3_TEX, WAVE_DOOR_TLB,
    WAVE_ST3_DOOR, WAVE_ST3_TEX, WAVE_SIGNBOARD, WAVE_PLATFORMS_TLB, WAVE_DRUM, WAVE_ASIBA5_UNI_TEX, WAVE_ENEMIES_1_TLB, WAVE_HIKESHI, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_101[] = {
    WAVE_OBJECTS_101, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ST3_TEX, WAVE_GIMMICKS_2_TLB, WAVE_FALL_BOMB,
    WAVE_ENEMIES_2_TLB, WAVE_YOROI, 0,
};
unsigned short g_ene_stage_waves_102[] = {
    WAVE_OBJECTS_102, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ST3_TEX, WAVE_PICKUPS_TLB, WAVE_DANGO2,
    WAVE_ENEMIES_3_TLB, WAVE_KADOMATU, WAVE_GIMMICKS_2_TLB, WAVE_FALL_BOMB, 0,
};
unsigned short g_ene_stage_waves_103[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_103, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB,
    WAVE_ZYOUMAE, WAVE_ST3_DOOR, WAVE_ST3_TEX, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_LONG, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_POT_TLB, WAVE_TUBO, WAVE_DANGO2,
    0,
};
unsigned short g_ene_stage_waves_104[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_104, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ST3_TEX,
    WAVE_ZYOUMAE, WAVE_ENEMIES_1_TLB, WAVE_HIKESHI, WAVE_ENEMIES_2_TLB, WAVE_YOROI, 0,
};
unsigned short g_ene_stage_waves_105[] = {
    WAVE_OBJECTS_105, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_105, WAVE_WATER_ST3_TEX, WAVE_ST3_ASIBA, WAVE_ST3_TEX, WAVE_DOOR_TLB,
    WAVE_ST3_DOOR, WAVE_ENEMIES_3_TLB, WAVE_KITUNE_OMEN, WAVE_SENSHA_TLB, WAVE_SENSHA, WAVE_ENEMIES_1_TLB, WAVE_HIKESHI, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_106[] = {
    WAVE_OBJECTS_106, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ST3_TEX, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID,
    WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MANJI_BLOCK, WAVE_ENEMIES_3_TLB, WAVE_KADOMATU, WAVE_ENEMIES_2_TLB, WAVE_YOROI, WAVE_SENSHA_TLB, WAVE_SENSHA, 0,
};
unsigned short g_ene_stage_waves_107[] = {
    WAVE_OBJECTS_107, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ST3_TEX, WAVE_ENEMIES_3_TLB, WAVE_KADOMATU,
    WAVE_GIMMICKS_2_TLB, WAVE_HINA, 0,
};
unsigned short g_ene_stage_waves_108[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_108, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ST3_ASIBA,
    WAVE_ST3_TEX, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_KAGI, WAVE_POT_TLB,
    WAVE_TUBO, WAVE_PICKUPS_TLB, 0,
};
unsigned short g_ene_stage_waves_109[] = {
    WAVE_OBJECTS_109, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ST3_TEX,
    WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_ENEMIES_2_TLB, WAVE_YOROI, WAVE_ENEMIES_3_TLB, WAVE_KADOMATU, WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_110[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_110, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_110,
    WAVE_WATER_ST3_TEX, WAVE_WATER_110_2, WAVE_ST3_ASIBA, WAVE_ST3_TEX, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_GIMMICKS_1_TLB, WAVE_ICE_KUNAI, WAVE_KUNAI_TEX,
    WAVE_LADDER_LONG, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_ENEMIES_1_TLB, WAVE_HIKESHI, WAVE_ENEMIES_3_TLB, WAVE_KADOMATU, WAVE_POT_TLB, WAVE_TUBO, WAVE_PICKUPS_TLB, WAVE_STAGE_EFFECTS_TLB,
    0,
};
unsigned short g_ene_stage_waves_111[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_111, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_111, WAVE_WATER_ST3_TEX, WAVE_WATER_111_2,
    WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_STAGE_EFFECTS_TLB, WAVE_WATER_RING, WAVE_WATER_RING_UNI_TEX, WAVE_SHOW_ATARI, WAVE_DOOR_TLB,
    WAVE_ST3_DOOR, WAVE_ST3_TEX, WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_LONG, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_LADDER_MID, WAVE_GIMMICKS_2_TLB, WAVE_KOI,
    WAVE_ENEMIES_1_TLB, WAVE_HIKESHI, WAVE_ENEMIES_3_TLB, WAVE_KADOMATU, 0,
};
unsigned short g_ene_stage_waves_112[] = {
    WAVE_OBJECTS_112, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_112, WAVE_WATER_ST3_TEX, WAVE_SHOW_ATARI, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI,
    WAVE_OTUKITAI_UNI_TEX, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ST3_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_ENEMIES_3_TLB, WAVE_KADOMATU, WAVE_ENEMIES_1_TLB, WAVE_HIKESHI, 0,
};
unsigned short g_ene_stage_waves_113[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_AGITO_TLB, WAVE_SC_BOSSNAME_TLB, WAVE_SC_IGA_TLB, WAVE_SC_FACE_SHALON, WAVE_SC_FACE_PLAYER,
    WAVE_SC_FACE_RANKO, WAVE_OBJECTS_113, WAVE_OCS_8, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_MIRACLE_ITEM, WAVE_SHALON, WAVE_RANKO,
    WAVE_DANSHIN_RANKO_TEX, WAVE_DOOR_TLB, WAVE_ST3_DOOR, WAVE_ST3_TEX, WAVE_SIGNBOARD, WAVE_CONGO_TSURAMI_TLB, WAVE_YUUREI, WAVE_TONOSAMA_UNI_TEX, WAVE_MIRACLE_STAR_DEMO_TLB, 0,
};
unsigned short g_ene_stage_waves_114[] = {
    WAVE_OBJECTS_114, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_115[] = {
    WAVE_OBJECTS_115, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_116[] = {
    WAVE_OBJECTS_116, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_117[] = {
    WAVE_OBJECTS_117, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_118[] = {
    WAVE_OBJECTS_118, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_119[] = {
    WAVE_OBJECTS_119, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_120[] = {
    WAVE_OBJECTS_120, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_121[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_122[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_123[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_124[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_125[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_126[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_127[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_128[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_128, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_129[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_129, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_KAGI,
    WAVE_STEAM_TLB, WAVE_GIMMICKS_1_TLB, WAVE_ST4_SHADE, WAVE_YAE_BAZOOKA, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_130[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_130, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_ENEMIES_4_TLB,
    WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_ST4_DOOR, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_ST4_SHADE, WAVE_PICKUPS_TLB, WAVE_OOIRI,
    WAVE_KAGI, WAVE_ENEMIES_2_TLB, WAVE_KANI, WAVE_POWER_OTUKITAI_TLB, WAVE_ENTRANCE_SIGN, WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_131[] = {
    WAVE_OBJECTS_131, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_131, WAVE_WATER_ST4_TEX, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_STAGE_EFFECTS_TLB,
    WAVE_ENEMIES_5_TLB, WAVE_TATUNOOTOSIGO, WAVE_GIMMICKS_1_TLB, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_132[] = {
    WAVE_OBJECTS_132, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_GIMMICKS_1_TLB, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_133[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_133, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_ST3_ASIBA,
    WAVE_ST3_TEX, WAVE_ST4_DOOR, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_ENEMIES_3_TLB, WAVE_KITUNE_OMEN, WAVE_BELCON4, WAVE_STEAM_TLB, WAVE_KAGI,
    WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_ENTRANCE_SIGN, WAVE_PLATFORMS_TLB, 0,
};
unsigned short g_ene_stage_waves_134[] = {
    WAVE_OBJECTS_134, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_134, WAVE_WATER_ST4_TEX, WAVE_GIMMICKS_1_TLB, WAVE_TOFU, WAVE_DOOR_TLB,
    WAVE_ST4_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_ST4_SHADE, WAVE_ENEMIES_4_TLB, WAVE_KUBIDEKO, WAVE_ENEMIES_5_TLB, WAVE_TATUNOOTOSIGO, WAVE_MANJI_BLOCK,
    WAVE_ENTRANCE_SIGN, WAVE_ENEMIES_1_TLB, 0,
};
unsigned short g_ene_stage_waves_135[] = {
    WAVE_OBJECTS_135, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SOUP_135, WAVE_SOUP_TEX, WAVE_GIMMICKS_1_TLB, WAVE_TOFU, WAVE_DOOR_TLB,
    WAVE_ST4_DOOR, WAVE_ENEMIES_1_TLB, WAVE_STAGE_EFFECTS_TLB, WAVE_ENEMIES_5_TLB, WAVE_D_UNI, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_136[] = {
    WAVE_OBJECTS_136, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SOUP_136, WAVE_SOUP_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_137[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_137, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_WATER_137,
    WAVE_WATER_ST4_TEX, WAVE_ST4_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_KAGI, WAVE_ENEMIES_3_TLB, WAVE_SYOUYU_UO, WAVE_ENEMIES_5_TLB, WAVE_D_UNI, WAVE_GIMMICKS_1_TLB, WAVE_ENTRANCE_SIGN,
    0,
};
unsigned short g_ene_stage_waves_138[] = {
    WAVE_OBJECTS_138, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ST4_ASIBA, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_STEAM_TLB, WAVE_PLATFORMS_TLB,
    WAVE_LIFT, WAVE_LIFT_UNI_TEX, WAVE_ENEMIES_4_TLB, WAVE_KUBIDEKO, WAVE_GIMMICKS_1_TLB, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_139[] = {
    WAVE_SC_AJITO2_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_139, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_GIMMICKS_2_TLB,
    WAVE_APPEAR_ASIBA, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_STEAM_TLB, WAVE_KAGI, WAVE_GIMMICKS_1_TLB, WAVE_ENTRANCE_SIGN, WAVE_SIGNBOARD, 0,
};
unsigned short g_ene_stage_waves_140[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_140, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_GIMMICKS_2_TLB,
    WAVE_APPEAR_ASIBA, WAVE_ST4_DOOR, WAVE_ENEMIES_2_TLB, WAVE_KANI, WAVE_GIMMICKS_1_TLB, WAVE_ST4_SHADE, WAVE_LADDER_LONG, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_ENEMIES_3_TLB, WAVE_KITUNE_OMEN,
    WAVE_ST3_TEX, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_141[] = {
    WAVE_OBJECTS_141, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_SIKAODORI, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_POT_TLB,
    WAVE_TUBO, WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_GIMMICKS_1_TLB, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_142[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_142, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_ENEMIES_2_TLB,
    WAVE_WAGASHI, WAVE_KAGI, WAVE_GIMMICKS_1_TLB, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_143[] = {
    WAVE_OBJECTS_143, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_144[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_144, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX,
    WAVE_HANATABA_OTUKITAI_TLB, WAVE_D_KTE_B_BOMB, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_PICKUPS_TLB, WAVE_OOIRI, WAVE_POT_TLB, WAVE_TUBO, WAVE_GIMMICKS_1_TLB, WAVE_ST4_SHADE,
    WAVE_ENEMIES_2_TLB, WAVE_KANI, WAVE_POWER_OTUKITAI_TLB, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_145[] = {
    WAVE_SC_AJITO2_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_145, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_145,
    WAVE_WATER_ST4_TEX, WAVE_WATER_145_2, WAVE_SOUP_145, WAVE_SOUP_TEX, WAVE_GIMMICKS_2_TLB, WAVE_APPEAR_ASIBA, WAVE_ST4_ASIBA, WAVE_ENEMIES_5_TLB, WAVE_D_UNI,
    WAVE_SHOW_ATARI, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_SIGNBOARD, WAVE_GIMMICKS_1_TLB, WAVE_ST4_SHADE, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, WAVE_KOREZOU, WAVE_DANGO2,
    WAVE_PLATFORMS_TLB, WAVE_LIFT, WAVE_LIFT_UNI_TEX, WAVE_PROPELLER, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_146[] = {
    WAVE_OBJECTS_146, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_147[] = {
    WAVE_OBJECTS_147, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_148[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_148, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_148, WAVE_WATER_ST4_TEX, WAVE_GIMMICKS_2_TLB,
    WAVE_JTORO, WAVE_SUSI_TEX, WAVE_ENEMIES_2_TLB, WAVE_JGYOKU, WAVE_JEBI, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_STAGE_EFFECTS_TLB, WAVE_KAGI, WAVE_ST4_SUSI,
    WAVE_GIMMICKS_1_TLB, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_149[] = {
    WAVE_OBJECTS_149, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_STEAM_TLB, WAVE_ENEMIES_4_TLB, WAVE_SISIGASIRA,
    WAVE_GIMMICKS_1_TLB, WAVE_MANJI_BLOCK, WAVE_POT_TLB, WAVE_TUBO, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_150[] = {
    WAVE_OBJECTS_150, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, WAVE_HANATABA_OTUKITAI_TLB, WAVE_D_KTE_B_BOMB,
    WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_ENEMIES_2_TLB, WAVE_WAGASHI, WAVE_POWER_OTUKITAI_TLB, WAVE_GIMMICKS_1_TLB, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_151[] = {
    WAVE_OBJECTS_151, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ST3_ASIBA, WAVE_ST3_TEX, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_STEAM_TLB,
    WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MANJI_BLOCK, WAVE_ENTRANCE_SIGN, WAVE_PLATFORMS_TLB, 0,
};
unsigned short g_ene_stage_waves_152[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_152, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SOUP_152, WAVE_SOUP_TEX, WAVE_SOUP_136,
    WAVE_GIMMICKS_1_TLB, WAVE_TOFU, WAVE_ST4_ASIBA, WAVE_PLATFORMS_TLB, WAVE_DOOR_TLB, WAVE_ST4_DOOR, WAVE_LIFT, WAVE_LIFT_UNI_TEX, WAVE_ENTRANCE_SIGN, WAVE_STAGE_EFFECTS_TLB,
    WAVE_PICKUPS_TLB, WAVE_YAJIRUSHI, WAVE_ENEMIES_1_TLB, 0,
};
unsigned short g_ene_stage_waves_153[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_153, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_153, WAVE_WATER_ST4_TEX, WAVE_DOOR_TLB,
    WAVE_ZYOUMAE, WAVE_ENEMIES_4_TLB, WAVE_SIKAODORI, WAVE_GIMMICKS_1_TLB, WAVE_TOFU, WAVE_ST4_DOOR, WAVE_LADDER_LONG, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_ST4_SHADE, WAVE_STAGE_EFFECTS_TLB,
    WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_KAKASI, WAVE_PLATFORMS_TLB, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_154[] = {
    WAVE_OBJECTS_154, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_155[] = {
    WAVE_OBJECTS_155, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_156[] = {
    WAVE_OBJECTS_156, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_157[] = {
    WAVE_SC_AJITO2_TLB, WAVE_SC_IGA_TLB, WAVE_OBJECTS_157, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DANSHIN,
    WAVE_DANSHIN_RANKO_TEX, WAVE_RANKO, WAVE_POLON, WAVE_SC_FACE_DANSHIN, WAVE_SC_FACE_RANKO, WAVE_SC_FACE_PLAYER, WAVE_SC_FACE_POLON, WAVE_SC_FACE_KOREZOU, WAVE_DOOR_TLB,
    WAVE_ST4_DOOR, WAVE_DEMO_WACT7_TLB, WAVE_GIMMICKS_1_TLB, WAVE_ENTRANCE_SIGN, 0,
};
unsigned short g_ene_stage_waves_158[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_159[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_160[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_161[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_162[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_163[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_164[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_165[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_166[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_167[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_168[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_168, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX,
    WAVE_ZYOUMAE, WAVE_ENEMIES_2_TLB, WAVE_HANNYA, 0,
};
unsigned short g_ene_stage_waves_169[] = {
    WAVE_OBJECTS_169, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, WAVE_HANATABA_OTUKITAI_TLB, WAVE_D_KTE_B_BOMB,
    WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_ENEMIES_3_TLB, WAVE_KABUKIMONO, 0,
};
unsigned short g_ene_stage_waves_170[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_170, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX,
    WAVE_ZYOUMAE, WAVE_WATER_170, WAVE_WATER_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_KAGI, WAVE_POT_TLB, WAVE_TUBO, WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_ENEMIES_4_TLB,
    WAVE_KUBIDEKO, 0,
};
unsigned short g_ene_stage_waves_171[] = {
    WAVE_OBJECTS_171, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_GIMMICKS_1_TLB, WAVE_BLADE, WAVE_METAL_TEX, WAVE_DOOR_TLB, WAVE_TOBIRA5,
    WAVE_TOBIRA5_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_172[] = {
    WAVE_OBJECTS_172, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_GIMMICKS_1_TLB, WAVE_BLADE, WAVE_METAL_TEX, WAVE_DOOR_TLB, WAVE_TOBIRA5,
    WAVE_TOBIRA5_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_173[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_173, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_MAGMA_173, WAVE_MAGMA5_TEX, WAVE_GIMMICKS_2_TLB,
    WAVE_SENSU, WAVE_ASIBA5_UNI_TEX, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_LONG, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB,
    WAVE_DANGO2, WAVE_KAGI, 0,
};
unsigned short g_ene_stage_waves_174[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_174, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ZABUTON, WAVE_ASIBA5_UNI_TEX, WAVE_WAVE_174,
    WAVE_WAVE_TEX, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_ENEMIES_4_TLB, WAVE_KUBIDEKO, WAVE_STAGE_EFFECTS_TLB, WAVE_PLATFORMS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_IRON_BOX,
    WAVE_BOX_TEX, WAVE_KAGI, WAVE_MANJI_BLOCK, WAVE_PICKUPS_TLB, WAVE_KOREZOU, 0,
};
unsigned short g_ene_stage_waves_175[] = {
    WAVE_OBJECTS_175, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WAVE_175, WAVE_WAVE_TEX, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX,
    WAVE_STAGE_EFFECTS_TLB, WAVE_PLATFORMS_TLB, WAVE_DRUM, WAVE_ASIBA5_UNI_TEX, WAVE_ENEMIES_4_TLB, WAVE_KUBIDEKO, 0,
};
unsigned short g_ene_stage_waves_176[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_176, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX,
    WAVE_ZYOUMAE, WAVE_MAGMA_173, WAVE_MAGMA5_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_LONG, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_GIMMICKS_2_TLB, WAVE_SENSU, WAVE_ASIBA5_UNI_TEX,
    WAVE_PICKUPS_TLB, 0,
};
unsigned short g_ene_stage_waves_177[] = {
    WAVE_OBJECTS_177, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WAVE_177, WAVE_WAVE_TEX, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX,
    WAVE_STAGE_EFFECTS_TLB, WAVE_ENEMIES_4_TLB, WAVE_KUBIDEKO, 0,
};
unsigned short g_ene_stage_waves_178[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_178, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB,
    WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_ZYOUMAE, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_ASIBA5, WAVE_ASIBA5_UNI_TEX, WAVE_GIMMICKS_1_TLB,
    WAVE_LADDER_LONG, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_SWITCHES_TLB, WAVE_SWITCH, WAVE_PICKUPS_TLB, 0,
};
unsigned short g_ene_stage_waves_179[] = {
    WAVE_OBJECTS_179, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_179, WAVE_WATER_TEX, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX,
    WAVE_ENEMIES_2_TLB, WAVE_HANNYA, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_180[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_180, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_GIMMICKS_1_TLB, WAVE_DOOR_TLB, WAVE_TOBIRA5,
    WAVE_TOBIRA5_UNI_TEX, WAVE_ASIBA5, WAVE_ASIBA5_UNI_TEX, WAVE_KAGI, WAVE_PLATFORMS_TLB, 0,
};
unsigned short g_ene_stage_waves_181[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_181, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ASIBA5_UNI_TEX, WAVE_WAVE_181, WAVE_WAVE_TEX,
    WAVE_WAVE_181_2, WAVE_WAVE5, WAVE_ASIBA5_UNI_TEX, WAVE_WAVE_181_3, WAVE_ASIBA5, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_DOOR_TLB, WAVE_TOBIRA5,
    WAVE_TOBIRA5_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_KAGI, 0,
};
unsigned short g_ene_stage_waves_182[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_182, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_TOBIRA5,
    WAVE_TOBIRA5_UNI_TEX, WAVE_ASIBA5, WAVE_ASIBA5_UNI_TEX, WAVE_WATER_182, WAVE_WATER_TEX, WAVE_ENEMIES_5_TLB, WAVE_TATUNOOTOSIGO, WAVE_SWITCHES_TLB, WAVE_SWITCH, WAVE_GIMMICKS_1_TLB,
    WAVE_STAGE_EFFECTS_TLB, WAVE_GLASS5, WAVE_PICKUPS_TLB, WAVE_OOIRI, WAVE_YAJIRUSHI, WAVE_DANGO2, WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_183[] = {
#if defined(JAPAN_0) || defined(JAPAN_1)
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_183, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_ST5_BOMB_DOOR,
    WAVE_ASIBA5_UNI_TEX, WAVE_HANATABA_OTUKITAI_TLB, WAVE_HANATABA_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_D_KTE_C_SHADOW, WAVE_ENEMIES_3_TLB, WAVE_MUSICAL, WAVE_POWER_OTUKITAI_TLB, 0,
#else
    WAVE_SC_KYOTU_TLB, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_ST5_BOMB_DOOR, WAVE_ASIBA5_UNI_TEX,
    WAVE_HANATABA_OTUKITAI_TLB, WAVE_HANATABA_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_D_KTE_C_SHADOW, WAVE_ENEMIES_3_TLB, WAVE_MUSICAL, WAVE_POWER_OTUKITAI_TLB, WAVE_OBJECTS_183, 0,
#endif
};
unsigned short g_ene_stage_waves_184[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_184, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_ZYOUMAE, WAVE_TOBIRA5,
    WAVE_TOBIRA5_UNI_TEX, WAVE_MIRROR, WAVE_ASIBA5_UNI_TEX, WAVE_ENEMIES_1_TLB, WAVE_DANSER_LEGS, 0,
};
unsigned short g_ene_stage_waves_185[] = {
    WAVE_OBJECTS_185, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ASIBA5, WAVE_ASIBA5_UNI_TEX, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX,
    WAVE_GIMMICKS_1_TLB, WAVE_LADDER_LONG, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_PLATFORMS_TLB, WAVE_GLASS5, 0,
};
unsigned short g_ene_stage_waves_186[] = {
    WAVE_OBJECTS_186, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ASIBA5, WAVE_ASIBA5_UNI_TEX, WAVE_SHOW_ATARI, WAVE_DOOR_TLB, WAVE_TOBIRA5,
    WAVE_TOBIRA5_UNI_TEX, WAVE_PLATFORMS_TLB, WAVE_BELCON5, WAVE_SWITCHES_TLB, WAVE_SWITCH, WAVE_GIMMICKS_1_TLB, WAVE_MANJI_BLOCK, WAVE_GLASS5, WAVE_PICKUPS_TLB, WAVE_DANGO2,
    WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_187[] = {
    WAVE_OBJECTS_187, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ASIBA5, WAVE_ASIBA5_UNI_TEX, WAVE_GIMMICKS_1_TLB, WAVE_IRON_BOX, WAVE_BOX_TEX,
    WAVE_MAGMA_173, WAVE_MAGMA5_TEX, WAVE_SHOW_ATARI, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_GLASS5, WAVE_ENEMIES_5_TLB, WAVE_SWITCHES_TLB,
    WAVE_SWITCH, 0,
};
unsigned short g_ene_stage_waves_188[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_188, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX,
    WAVE_OTUKITAI_JUMP, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_MIRROR, WAVE_ASIBA5_UNI_TEX, WAVE_POWER_OTUKITAI_TLB, WAVE_PICKUPS_TLB, WAVE_POT_TLB, WAVE_TUBO,
    WAVE_GIMMICKS_1_TLB, WAVE_GLASS5, 0,
};
unsigned short g_ene_stage_waves_189[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_189, WAVE_OCS_0, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ASIBA5, WAVE_ASIBA5_UNI_TEX,
    WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, WAVE_HANATABA_OTUKITAI_TLB, WAVE_D_KTE_B_BOMB, WAVE_SHOW_ATARI, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_POWER_OTUKITAI_TLB,
    WAVE_SWITCHES_TLB, WAVE_SWITCH, WAVE_GIMMICKS_1_TLB, WAVE_PILLAR5, WAVE_KAGI, 0,
};
unsigned short g_ene_stage_waves_190[] = {
    WAVE_OBJECTS_190, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_GIMMICKS_1_TLB, WAVE_GLASS5,
    WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_ENEMIES_3_TLB, WAVE_MUSICAL, WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_191[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_191, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX,
    WAVE_HANATABA_OTUKITAI_TLB, WAVE_D_KTE_B_BOMB, WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_POWER_OTUKITAI_TLB, WAVE_ENEMIES_3_TLB, WAVE_MUSICAL, 0,
};
unsigned short g_ene_stage_waves_192[] = {
    WAVE_HAIKEI_SPACE, WAVE_SC_KYOTU_TLB, WAVE_SC_AJITO2_TLB, WAVE_OBJECTS_192, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_DOOR_TLB, WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX, WAVE_SIGNBOARD, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_ROTATING_ROOM, WAVE_ROTATING_ROOM_UNI_TEX, WAVE_ENEMIES_4_TLB,
    WAVE_SYANSYAN, 0,
};
unsigned short g_ene_stage_waves_193[] = {
    WAVE_SC_AJITO2_TLB, WAVE_SC_DANSHIN_TLB, WAVE_SC_IGA_TLB, WAVE_SC_FACE_DANSHIN, WAVE_SC_FACE_RANKO, WAVE_SC_FACE_PLAYER,
    WAVE_OBJECTS_193, WAVE_OCS_9, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_KUNAI_TEX, WAVE_CAMERA_TEX, WAVE_DOOR_TLB, WAVE_TOBIRA5,
    WAVE_TOBIRA5_UNI_TEX, WAVE_SONG_DEMO_TLB, WAVE_DEMO_WACT6_TLB, 0,
};
unsigned short g_ene_stage_waves_194[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_195[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_196[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_197[] = {
    WAVE_HAIKEI_SPACE, WAVE_OBJECTS_197, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SIGNBOARD, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_ROTATING_ROOM, WAVE_ROTATING_ROOM_UNI_TEX, WAVE_ENEMIES_4_TLB, WAVE_SYANSYAN, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_198[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_199[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_200[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_300[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_0, WAVE_SC_KAI_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_300, WAVE_BAKUHATU,
    WAVE_ITEM_EFFECT, WAVE_WATER_300, WAVE_WATER_TEX, WAVE_WATER_300_2, WAVE_MINIMAP_300, WAVE_SAKURA, WAVE_SAKURA_UNI_TEX, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU,
    WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, WAVE_OTUKITAI, WAVE_SISIGASIRA, WAVE_POT_TLB, WAVE_TUBO,
    0,
};
unsigned short g_ene_stage_waves_301[] = {
    WAVE_SC_FUJI_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_301, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ROLLING_OBJECTS_TLB,
    WAVE_ROLLING_ROCK, WAVE_MINIMAP_301, WAVE_LOG_ASIBA, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_ENEMIES_4_TLB, WAVE_SISIGASIRA, WAVE_GIMMICKS_1_TLB,
    WAVE_LADDER_MID, WAVE_LADDER_LONG, WAVE_PLATFORMS_TLB, WAVE_KAKASI, WAVE_DANGO2, WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_302[] = {
    WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_302, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_MINIMAP_302, WAVE_LOG_ASIBA, WAVE_PLATFORMS_TLB,
    WAVE_ROLLING_OBJECTS_TLB, WAVE_SYAKU, 0,
};
unsigned short g_ene_stage_waves_303[] = {
    WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_303, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_MINIMAP_303, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU,
    WAVE_DOOR_DOTYU_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_304[] = {
#ifdef JAPAN_0
    WAVE_OCS_0, WAVE_SC_MUSASHI_TLB, WAVE_SC_KUNIMEI_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_304, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_WATER_304, WAVE_WATER_TEX, WAVE_WATER_304_2, WAVE_MINIMAP_304, WAVE_DOOR_TLB,
    WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_SC_FACE_PLAYER, WAVE_SIGNBOARD, WAVE_PICKUPS_TLB, WAVE_STAGE_EFFECTS_TLB,
    WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_IRON_BOX, WAVE_BOX_TEX, 0,
#else
    WAVE_OCS_0, WAVE_SC_MUSASHI_TLB, WAVE_SC_KUNIMEI_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB,
    WAVE_OBJECTS_304, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_WATER_304, WAVE_WATER_TEX,
    WAVE_WATER_304_2, WAVE_MINIMAP_304, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_SHOW_ATARI, WAVE_SC_FACE_PLAYER,
    WAVE_SIGNBOARD, WAVE_PICKUPS_TLB, WAVE_STAGE_EFFECTS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_IRON_BOX, WAVE_BOX_TEX, 0,
#endif
};
unsigned short g_ene_stage_waves_305[] = {
#if defined(JAPAN_0) || defined(JAPAN_1)
    WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_305, WAVE_OCS_EMPTY, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX,
    WAVE_OTUKITAI_PRESENT, WAVE_MINIMAP_305, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, 0,
#else
    WAVE_SC_KUNIMEI_TLB, WAVE_OCS_EMPTY, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX,
    WAVE_OTUKITAI_PRESENT, WAVE_MINIMAP_305, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_OBJECTS_305, 0,
#endif
};
unsigned short g_ene_stage_waves_306[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_6, WAVE_SC_IGA_TLB, WAVE_SC_FACE_PLAYER, WAVE_SC_FACE_BARON, WAVE_SC_FACE_IMPACT, WAVE_OBJECTS_306,
    WAVE_OCS_10, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_MINIMAP_306, WAVE_COMEBACK_DEMO_TLB, WAVE_MONOSHIRI_HOUSE_DEMO_TLB, WAVE_DEBRIS, WAVE_BARON_TEX,
    WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_307[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_7, WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_307, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_WATER_307, WAVE_WATER_TEX, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_307, WAVE_SHOW_ATARI, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_LONG,
    WAVE_SIGNBOARD, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_308[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_308, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_MINIMAP_308,
    WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_LONG, WAVE_LADDER_MID, WAVE_PICKUPS_TLB, WAVE_OOIRI, 0,
};
unsigned short g_ene_stage_waves_309[] = {
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_309, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_309, WAVE_WATER_TEX, WAVE_MINIMAP_309,
    WAVE_PICKUPS_TLB, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_310[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_10, WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_310, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_MINIMAP_310, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_OTUKITAI_PRESENT, WAVE_SYANSYAN, 0,
};
unsigned short g_ene_stage_waves_311[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_11, WAVE_SC_KUNIMEI_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_311,
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_VRAM_STONE, WAVE_MINIMAP_311, WAVE_SIGNBOARD, WAVE_KAMEISI_TLB, 0,
};
unsigned short g_ene_stage_waves_312[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_12, WAVE_SC_KUNIMEI_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB,
    WAVE_OBJECTS_312, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_312, WAVE_WATER_TEX, WAVE_VRAM_TELEPO, WAVE_MINIMAP_312, WAVE_DOOR_TLB,
    WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_OOIRI, WAVE_STONE_PILLAR, WAVE_STAGE_EFFECTS_TLB, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, WAVE_SISIGASIRA,
    0,
};
unsigned short g_ene_stage_waves_313[] = {
    WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_313, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_MINIMAP_313, WAVE_VRAM_TELEPO, WAVE_WATER_313,
    WAVE_WATER_TEX, WAVE_ENEMIES_5_TLB, WAVE_D_UNI, WAVE_SIGNBOARD, WAVE_STAGE_EFFECTS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_RIPPLE_SAMPLE_TLB,
    WAVE_DOOR_TLB, WAVE_TRAP_TLB, WAVE_ENEMIES_4_TLB, WAVE_SISIGASIRA, 0,
};
unsigned short g_ene_stage_waves_314[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_14, WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_314, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_WATER_314, WAVE_WATER_TEX, WAVE_MINIMAP_314, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_POT_TLB, WAVE_TUBO, WAVE_GIMMICKS_1_TLB,
    WAVE_LADDER_MID, WAVE_ENEMIES_4_TLB, WAVE_KAKASI, 0,
};
unsigned short g_ene_stage_waves_315[] = {
#if defined(JAPAN_0) || defined(JAPAN_1)
    WAVE_TREE, WAVE_TREE_DOUCHU_15, WAVE_SC_KAZURA_TLB, WAVE_SC_MEOTO_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_315, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_BRIDGE_ASIBA, WAVE_WATER_315, WAVE_WATER_TEX, WAVE_MINIMAP_315, WAVE_SC_FACE_KOREZOU, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_SIGNBOARD, WAVE_PLATFORMS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, WAVE_POT_TLB, WAVE_TUBO,
    WAVE_ENEMIES_2_TLB, WAVE_BURIKIN, WAVE_ENEMIES_4_TLB, WAVE_SYANSYAN, WAVE_SIKAODORI, 0,
#else
    WAVE_TREE, WAVE_TREE_DOUCHU_15, WAVE_SC_KAZURA_TLB, WAVE_SC_MEOTO_TLB, WAVE_SC_KYOTU_TLB,
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_BRIDGE_ASIBA, WAVE_WATER_315, WAVE_WATER_TEX, WAVE_MINIMAP_315, WAVE_SC_FACE_KOREZOU, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU,
    WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_SIGNBOARD, WAVE_PLATFORMS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_PICKUPS_TLB, WAVE_POT_TLB, WAVE_TUBO, WAVE_ENEMIES_4_TLB,
    WAVE_SYANSYAN, WAVE_SIKAODORI, WAVE_ENEMIES_2_TLB, WAVE_BURIKIN, WAVE_OBJECTS_315, 0,
#endif
};
unsigned short g_ene_stage_waves_316[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_16, WAVE_SC_KUNIMEI_TLB, WAVE_SC_DOUTYU_TLB, WAVE_OBJECTS_316,
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_KORYUUTA_FLUTE, WAVE_SC_FACE_PLAYER, WAVE_SC_FACE_KORYUTA, WAVE_SC_FACE_KOREZOU, WAVE_MINIMAP_316, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_JUMP,
    WAVE_OTUKITAI_UNI_TEX, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STONE_PILLAR, WAVE_RYU_OCHI_DEMO_TLB, WAVE_KORYUUTA, WAVE_CHARA_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_317[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_17, WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_317, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_ENEMIES_4_TLB, WAVE_SYANSYAN, WAVE_MINIMAP_317, WAVE_ROLLING_OBJECTS_TLB, WAVE_ROLLING_ROCK, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_ENE_WACT31_TLB, 0,
};
unsigned short g_ene_stage_waves_318[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_18, WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_318, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_318, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_ENEMIES_4_TLB, WAVE_KUBIDEKO, 0,
};
unsigned short g_ene_stage_waves_319[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_19, WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_319, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_ENEMIES_4_TLB, WAVE_SYANSYAN, WAVE_MINIMAP_319, WAVE_ROLLING_OBJECTS_TLB, WAVE_ROLLING_ROCK, WAVE_ENE_WACT31_TLB, WAVE_KUBIDEKO,
    0,
};
unsigned short g_ene_stage_waves_320[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_20, WAVE_SC_KUNIMEI_TLB, WAVE_SC_DOUTYU_TLB, WAVE_SC_KYOTU_TLB,
    WAVE_OBJECTS_320, WAVE_OCS_11, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_TOWNSFOLK_TLB, WAVE_DOG, WAVE_MINIMAP_320, WAVE_DOOR_TLB,
    WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_SIGNBOARD, WAVE_KOBAN_ATARI_TLB, 0,
};
unsigned short g_ene_stage_waves_321[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_21, WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_321, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_MINIMAP_321, WAVE_SHOW_ATARI, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_SIGNBOARD, WAVE_ENEMIES_4_TLB, WAVE_SIKAODORI, WAVE_SISIGASIRA, 0,
};
unsigned short g_ene_stage_waves_322[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_22, WAVE_SC_IYO2_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB,
    WAVE_OBJECTS_322, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_322, WAVE_WATER_MACHI_TEX, WAVE_MINIMAP_322, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU,
    WAVE_DOOR_DOTYU_UNI_TEX, WAVE_SIGNBOARD, WAVE_STAGE_EFFECTS_TLB, WAVE_STEAM_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_PICKUPS_TLB, WAVE_ENEMIES_3_TLB, WAVE_KABUKIMONO, WAVE_MANJI_BLOCK,
    WAVE_ENEMIES_4_TLB, WAVE_KAKASI, 0,
};
unsigned short g_ene_stage_waves_323[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_23, WAVE_SC_KUNIMEI_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_KURASHIKI_TLB,
    WAVE_OBJECTS_323, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_323, WAVE_WATER_TEX, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_ZYOUMAE, WAVE_MINIMAP_323, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, WAVE_POT_TLB, WAVE_TUBO, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, WAVE_KAKASI,
    WAVE_SISIGASIRA, 0,
};
unsigned short g_ene_stage_waves_324[] = {
    WAVE_SC_AKI_TLB, WAVE_SC_MEOTO_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_324, WAVE_BAKUHATU,
    WAVE_ITEM_EFFECT, WAVE_WATER_312, WAVE_WATER_TEX, WAVE_MINIMAP_324, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_STAGE_EFFECTS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_POT_TLB, WAVE_TUBO, WAVE_PICKUPS_TLB, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_SIKAODORI,
    0,
};
unsigned short g_ene_stage_waves_325[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_25, WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_325, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_MINIMAP_325, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STONE_PILLAR, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_OTUKITAI_JUMP, WAVE_HANATABA_OTUKITAI_TLB,
    WAVE_HANATABA_OTUKITAI, WAVE_SYANSYAN, 0,
};
unsigned short g_ene_stage_waves_326[] = {
    WAVE_SC_AKIYOSHI_TLB, WAVE_OBJECTS_326, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_MINIMAP_326, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU,
    WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STONE_PILLAR, WAVE_ENEMIES_5_TLB, WAVE_TAKOSANBA, WAVE_ENEMIES_1_TLB, WAVE_SUMOTAKO, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_JUMP, WAVE_OTUKITAI_UNI_TEX, WAVE_OTUKITAI_PRESENT,
    0,
};
unsigned short g_ene_stage_waves_327[] = {
    WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_327, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_MINIMAP_327, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_SIGNBOARD, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_328[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_28, WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_328, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_MINIMAP_328, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_SIGNBOARD, WAVE_ENEMIES_4_TLB, WAVE_SYANSYAN, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_HANATABA_OTUKITAI_TLB,
    WAVE_HANATABA_OTUKITAI, 0,
};
unsigned short g_ene_stage_waves_329[] = {
    WAVE_SC_KUNIMEI_TLB, WAVE_SC_DOUTYU_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_329, WAVE_OCS_12,
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_329, WAVE_WATER_TEX, WAVE_KUNAI_TEX, WAVE_MINIMAP_329, WAVE_SC_FACE_KOREZOU, WAVE_SC_FACE_PLAYER, WAVE_DOOR_TLB,
    WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_SASUKE_JOIN_DEMO_TLB, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_330[] = {
#if defined(JAPAN_0) || defined(JAPAN_1)
    WAVE_SC_INABA_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_330, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_330, WAVE_WATER_TEX,
    WAVE_SASUKE_BATTERY, WAVE_MINIMAP_330, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, WAVE_DANGO2,
    WAVE_SASUKE_JOIN_DEMO_TLB, WAVE_ENEMIES_5_TLB, WAVE_TAKOSANBA, WAVE_ENEMIES_1_TLB, WAVE_SUMOTAKO, 0,
#else
    WAVE_SC_INABA_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_330,
    WAVE_WATER_TEX, WAVE_SASUKE_BATTERY, WAVE_MINIMAP_330, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_SASUKE_JOIN_DEMO_TLB,
    WAVE_ENEMIES_5_TLB, WAVE_TAKOSANBA, WAVE_ENEMIES_1_TLB, WAVE_SUMOTAKO, WAVE_OBJECTS_330, 0,
#endif
};
unsigned short g_ene_stage_waves_331[] = {
#ifdef EUROPE
    WAVE_TREE, WAVE_TREE_DOUCHU_31, WAVE_SC_OSORE_TLB, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
#else
    WAVE_TREE, WAVE_TREE_DOUCHU_31, WAVE_SC_OSORE_TLB, WAVE_OBJECTS_331, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
#endif
    WAVE_SNOW, WAVE_SNOW_UNI_TEX, WAVE_VRAM_STONE, WAVE_MINIMAP_331, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_LONG,
#ifdef EUROPE
    WAVE_LADDER_MID, WAVE_STONE_PILLAR, WAVE_KYOSEKI_TLB, WAVE_ENEMIES_1_TLB, WAVE_OBA, WAVE_OBJECTS_331, 0,
#else
    WAVE_LADDER_MID, WAVE_STONE_PILLAR, WAVE_KYOSEKI_TLB, WAVE_ENEMIES_1_TLB, WAVE_OBA, 0,
#endif
};
unsigned short g_ene_stage_waves_332[] = {
    WAVE_KIRAKIRA, WAVE_TREE, WAVE_TREE_DOUCHU_32, WAVE_SC_KUNIMEI_TLB, WAVE_SC_DOUTYU_TLB, WAVE_SC_FACE_PLAYER,
    WAVE_OBJECTS_332, WAVE_OCS_13, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SNOW, WAVE_SNOW_UNI_TEX, WAVE_DOGU_DEMO_TLB, WAVE_DOGU,
    WAVE_STAGE_EFFECTS_TLB, WAVE_WATER_RING, WAVE_WATER_RING_UNI_TEX, WAVE_MINIMAP_332, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_333[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_33, WAVE_SC_KAIGAN_TLB, WAVE_SC_FACE_IMPACT, WAVE_SC_DOUTYU_TLB,
#ifdef EUROPE
    WAVE_SC_IGA_TLB, WAVE_OCS_14, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_333, WAVE_WATER_TEX,
#else
    WAVE_SC_IGA_TLB, WAVE_OBJECTS_333, WAVE_OCS_14, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_333, WAVE_WATER_TEX,
#endif
    WAVE_SNOW, WAVE_SNOW_UNI_TEX, WAVE_MINIMAP_333, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_SIGNBOARD_TWO_LEGS, WAVE_STAGE_EFFECTS_TLB, WAVE_SWITCHES_TLB, WAVE_SWITCH,
#ifdef EUROPE
    WAVE_SUIMON, WAVE_COMEBACK_DEMO_TLB, WAVE_ENEMIES_2_TLB, WAVE_TURU_BOMBER, WAVE_OBJECTS_333, 0,
#else
    WAVE_SUIMON, WAVE_COMEBACK_DEMO_TLB, WAVE_ENEMIES_2_TLB, WAVE_TURU_BOMBER, 0,
#endif
};
unsigned short g_ene_stage_waves_334[] = {
    WAVE_SC_KUNIMEI_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_334, WAVE_BAKUHATU,
    WAVE_ITEM_EFFECT, WAVE_MINIMAP_334, WAVE_SHOW_ATARI, WAVE_WATER_334, WAVE_WATER_TEX, WAVE_VRAM_STONE, WAVE_DOOR_TLB, WAVE_ENEMIES_5_TLB, WAVE_D_UNI,
    WAVE_TATUNOOTOSIGO, WAVE_GIMMICKS_1_TLB, WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_OOIRI, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_335[] = {
    WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_335, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_335, WAVE_WATER_TEX, WAVE_MINIMAP_335,
    WAVE_LOG_ASIBA, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_STAGE_EFFECTS_TLB, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX,
    WAVE_SIKAODORI, WAVE_ENEMIES_1_TLB, WAVE_TAKE_HEBI, WAVE_PICKUPS_TLB, WAVE_DANGO2, WAVE_POT_TLB, WAVE_TUBO, 0,
};
unsigned short g_ene_stage_waves_336[] = {
#ifdef JAPAN_0
    WAVE_SC_KUNIMEI_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_336, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_335, WAVE_WATER_TEX,
    WAVE_MINIMAP_336, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_LOG_ASIBA, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_SWITCHES_TLB,
    WAVE_SWITCH, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, WAVE_POT_TLB, WAVE_TUBO, WAVE_DANGO2,
    WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, WAVE_SIKAODORI, WAVE_ENEMIES_1_TLB, WAVE_TAKE_HEBI, 0,
#else
    WAVE_SC_KUNIMEI_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_336, WAVE_BAKUHATU,
    WAVE_ITEM_EFFECT, WAVE_WATER_335, WAVE_WATER_TEX, WAVE_MINIMAP_336, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_LOG_ASIBA, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU,
    WAVE_DOOR_DOTYU_UNI_TEX, WAVE_SWITCHES_TLB, WAVE_SWITCH, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_STAGE_EFFECTS_TLB, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX, WAVE_SIKAODORI,
    WAVE_ENEMIES_1_TLB, WAVE_TAKE_HEBI, WAVE_PICKUPS_TLB, WAVE_POT_TLB, WAVE_TUBO, WAVE_DANGO2, 0,
#endif
};
unsigned short g_ene_stage_waves_337[] = {
#if defined(JAPAN_0) || defined(JAPAN_1)
    WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_337, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_MINIMAP_337, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_HANATABA_OTUKITAI_TLB, WAVE_HANATABA_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_ENEMIES_2_TLB, WAVE_TURU_BOMBER, WAVE_ENEMIES_4_TLB, WAVE_SYANSYAN, WAVE_SIKAODORI, 0,
#else
    WAVE_SC_KUNIMEI_TLB, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_MINIMAP_337, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_HANATABA_OTUKITAI_TLB,
    WAVE_HANATABA_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_ENEMIES_2_TLB, WAVE_TURU_BOMBER, WAVE_ENEMIES_4_TLB, WAVE_SYANSYAN, WAVE_SIKAODORI, WAVE_OBJECTS_337, 0,
#endif
};
unsigned short g_ene_stage_waves_338[] = {
#ifdef JAPAN_0
    WAVE_SC_KUNIMEI_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_338, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_338, WAVE_WATER_TEX, WAVE_WATER_338_2,
    WAVE_WATER_338_3, WAVE_WATER_338_4, WAVE_MINIMAP_338, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_LONG,
    WAVE_LADDER_MID, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_HANATABA_OTUKITAI_TLB, WAVE_HANATABA_OTUKITAI,
    WAVE_STAGE_EFFECTS_TLB, WAVE_KUBIDEKO, WAVE_SISIGASIRA, WAVE_POT_TLB, WAVE_TUBO, WAVE_PICKUPS_TLB, 0,
#elif defined(JAPAN_1)
    WAVE_SC_KUNIMEI_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_338, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_338, WAVE_WATER_TEX, WAVE_WATER_338_2,
    WAVE_WATER_338_3, WAVE_WATER_338_4, WAVE_MINIMAP_338, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_GIMMICKS_1_TLB,
    WAVE_LADDER_LONG, WAVE_LADDER_MID, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_POT_TLB, WAVE_TUBO, WAVE_PICKUPS_TLB, WAVE_ENEMIES_4_TLB,
    WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_HANATABA_OTUKITAI_TLB, WAVE_HANATABA_OTUKITAI, WAVE_KUBIDEKO, WAVE_SISIGASIRA, 0,
#else
    WAVE_SC_KUNIMEI_TLB, WAVE_SC_KYOTU_TLB, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_338, WAVE_WATER_TEX,
    WAVE_WATER_338_2, WAVE_WATER_338_3, WAVE_WATER_338_4, WAVE_MINIMAP_338, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_LONG,
    WAVE_LADDER_MID, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_POT_TLB, WAVE_TUBO, WAVE_PICKUPS_TLB, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_HANATABA_OTUKITAI_TLB,
    WAVE_HANATABA_OTUKITAI, WAVE_KUBIDEKO, WAVE_SISIGASIRA, WAVE_OBJECTS_338, 0,
#endif
};
unsigned short g_ene_stage_waves_339[] = {
    WAVE_SC_KANMON_TLB, WAVE_SC_KUNIMEI_TLB, WAVE_OBJECTS_339, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_339,
    WAVE_WATER_TEX, WAVE_KYUSHU_DEMO_TLB, WAVE_KYUSHU_BRIDGE, WAVE_OMITCHAN, WAVE_KYUSHU_SIGNBOARD, WAVE_MINIMAP_339, WAVE_SC_FACE_PLAYER, WAVE_SC_FACE_OMITSU, WAVE_DOOR_TLB,
    WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STONE_PILLAR, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_340[] = {
    WAVE_SC_KUNIMEI_TLB, WAVE_SC_SYUGYO_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_340, WAVE_BAKUHATU,
    WAVE_ITEM_EFFECT, WAVE_WATER_340, WAVE_WATER_TEX, WAVE_WATERFALL_340, WAVE_WATERFALL_TEX, WAVE_STAGE_EFFECTS_TLB, WAVE_WATER_RING, WAVE_WATER_RING_UNI_TEX, WAVE_SIGNBOARD_TWO_LEGS,
    WAVE_MINIMAP_340, WAVE_SC_FACE_KOREZOU, WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_PICKUPS_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_SHUGYO4_TLB, WAVE_SOYAKATA,
    WAVE_OYAKATA_UNI_TEX, WAVE_ENEMIES_1_TLB, WAVE_TAKE_HEBI, 0,
};
unsigned short g_ene_stage_waves_341[] = {
    WAVE_SC_DRAGON_TLB, WAVE_OBJECTS_341, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_341, WAVE_ENEMIES_4_TLB, WAVE_SISIGASIRA,
    WAVE_SYANSYAN, WAVE_SC_FACE_PLAYER, WAVE_SHOW_ATARI, WAVE_STONE_PILLAR, WAVE_STAGE_EFFECTS_TLB, WAVE_RYU_DEMO_TLB, WAVE_ENE_WACT31_TLB, WAVE_RYU, 0,
};
unsigned short g_ene_stage_waves_342[] = {
    WAVE_SC_FACE_PLAYER, WAVE_OBJECTS_342, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_343[] = {
    WAVE_OBJECTS_343, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_340, WAVE_WATER_TEX, WAVE_WATERFALL_340, WAVE_WATERFALL_TEX, WAVE_STAGE_EFFECTS_TLB,
    WAVE_WATER_RING, WAVE_WATER_RING_UNI_TEX, WAVE_SIGNBOARD_TWO_LEGS, WAVE_GIMMICKS_1_TLB, WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_344[] = {
    WAVE_OBJECTS_344, WAVE_OCS_13, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SNOW, WAVE_SNOW_UNI_TEX, WAVE_DOGU_DEMO_TLB, WAVE_DOGU,
    WAVE_STAGE_EFFECTS_TLB, WAVE_WATER_RING, WAVE_WATER_RING_UNI_TEX, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_345[] = {
    WAVE_OBJECTS_345, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_LOG_ASIBA, WAVE_PLATFORMS_TLB, WAVE_ROLLING_OBJECTS_TLB, WAVE_SYAKU, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_346[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_20, WAVE_OBJECTS_346, WAVE_OCS_11, WAVE_BAKUHATU, WAVE_ITEM_EFFECT,
    WAVE_TOWNSFOLK_TLB, WAVE_DOG, WAVE_MINIMAP_320, WAVE_SIGNBOARD, WAVE_KOBAN_ATARI_TLB, 0,
};
unsigned short g_ene_stage_waves_347[] = {
    WAVE_TREE, WAVE_TREE_DOUCHU_23, WAVE_OBJECTS_347, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_WATER_323, WAVE_WATER_TEX,
    WAVE_DOOR_TLB, WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_323, WAVE_STAGE_EFFECTS_TLB, WAVE_POT_TLB, WAVE_TUBO, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX,
    WAVE_KUBIDEKO, WAVE_KAKASI, WAVE_SISIGASIRA, 0,
};
unsigned short g_ene_stage_waves_348[] = {
    WAVE_OBJECTS_348, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOW_ATARI, WAVE_WATER_334, WAVE_WATER_TEX, WAVE_ENEMIES_5_TLB, WAVE_D_UNI,
    WAVE_TATUNOOTOSIGO, WAVE_GIMMICKS_1_TLB, WAVE_STAGE_EFFECTS_TLB, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_350[] = {
    WAVE_SC_MISE00_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_HAGURE_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_350,
    WAVE_OCS_15, WAVE_ITEM_EFFECT, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_GUARD, WAVE_GUARD_TEX, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_WATER_350, WAVE_WATER_MACHI_TEX, WAVE_MINIMAP_350, WAVE_DOOR_TLB, WAVE_EDO_TOBIRA_WALL, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_PICKUPS_TLB, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_351[] = {
    WAVE_SC_HAGURE_TLB, WAVE_TREE, WAVE_TREE_MACHI_1, WAVE_OBJECTS_351, WAVE_OCS_16, WAVE_ITEM_EFFECT,
    WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_351, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_RED_WOMAN, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, WAVE_TOWNSFOLK_BLUE_MAN,
    WAVE_DOG, WAVE_TOWNSFOLK_PURPLE_WOMAN, WAVE_TOWNSFOLK_GIRL, WAVE_TOWNSFOLK_BOY, WAVE_TOWNSFOLK_RUNNING_MAN, 0,
};
unsigned short g_ene_stage_waves_352[] = {
    WAVE_SC_HAGURE_TLB, WAVE_TREE, WAVE_TREE_MACHI_2, WAVE_OBJECTS_352, WAVE_OCS_17, WAVE_ITEM_EFFECT,
    WAVE_BAKUHATU, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_352, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_SIGNBOARD, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_OLD_MAN,
    WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, WAVE_TOWNSFOLK_BLUE_MAN, WAVE_TOWNSFOLK_RONIN, WAVE_SURI, WAVE_TOWNSFOLK_GUARD, WAVE_GUARD_TEX, 0,
};
unsigned short g_ene_stage_waves_353[] = {
    WAVE_SC_HAGURE_TLB, WAVE_TREE, WAVE_TREE_MACHI_3, WAVE_OBJECTS_353, WAVE_OCS_18, WAVE_ITEM_EFFECT,
    WAVE_WATER_353, WAVE_WATER_MACHI_TEX, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_353, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_RED_WOMAN,
    WAVE_TOWNSFOLK_OLD_MAN, WAVE_TOWNSFOLK_GIRL, WAVE_TOWNSFOLK_BOY, WAVE_SIGNBOARD, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_354[] = {
    WAVE_TREE, WAVE_TREE_MACHI_4, WAVE_SC_HAGURE_TLB, WAVE_OBJECTS_354, WAVE_OCS_19, WAVE_ITEM_EFFECT,
    WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_WATER_354, WAVE_WATER_MACHI_TEX, WAVE_MINIMAP_354, WAVE_DOOR_TLB, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_YOUNG_WOMAN, WAVE_TOWNSFOLK_HIKER,
    WAVE_GIMMICKS_1_TLB, WAVE_LADDER, WAVE_SIGNBOARD, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_355[] = {
    WAVE_TREE, WAVE_TREE_MACHI_5, WAVE_SC_HAGURE_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_355,
    WAVE_OCS_20, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_355, WAVE_DOOR_TLB, WAVE_TOWNSFOLK_TLB,
    WAVE_TOWNSFOLK_BROWN_MAN, WAVE_DOG, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, WAVE_TOWNSFOLK_OLD_MAN, WAVE_SIGNBOARD, 0,
};
unsigned short g_ene_stage_waves_356[] = {
    WAVE_SC_HAGURE_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_356, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA,
    WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_356, WAVE_WATER_356, WAVE_WATER_MACHI_TEX, WAVE_DOOR_TLB, WAVE_SIGNBOARD, WAVE_GIMMICKS_1_TLB, WAVE_MANJI_BLOCK, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA,
    WAVE_PICKUPS_TLB, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_357[] = {
    WAVE_OBJECTS_357, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_357, WAVE_DOOR_TLB, 0,
};
unsigned short g_ene_stage_waves_358[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_HAGURE_TLB, WAVE_OBJECTS_358, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA,
    WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_358, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_SIGNBOARD, WAVE_GAUGE_RESTORE_TLB, 0,
};
unsigned short g_ene_stage_waves_359[] = {
    WAVE_SC_FACE_PLAYER, WAVE_SC_FACE_KOREZOU, WAVE_SC_ZAZEN_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_359, WAVE_ITEM_EFFECT,
    WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_YAE_DEMO, WAVE_MINIMAP_359, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_YAESANNYUU_DEMO_TLB, 0,
};
unsigned short g_ene_stage_waves_360[] = {
    WAVE_TREE, WAVE_TREE_MACHI_10, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_360, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB,
    WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_WATER_360, WAVE_WATER_MACHI_TEX, WAVE_MINIMAP_360, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_FISH_TLB, WAVE_FISH, WAVE_STAGE_EFFECTS_TLB,
    0,
};
unsigned short g_ene_stage_waves_361[] = {
    WAVE_SC_ZAZEN_TLB, WAVE_OBJECTS_361, WAVE_OCS_21, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_MINIMAP_361, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_OLD_MAN, WAVE_TOWNSFOLK_RUNNING_MAN, WAVE_TOWNSFOLK_BLUE_MAN, WAVE_TOWNSFOLK_PURPLE_WOMAN, WAVE_DOG,
    WAVE_TOWNSFOLK_RED_WOMAN, WAVE_SIGNBOARD, 0,
};
unsigned short g_ene_stage_waves_362[] = {
    WAVE_SC_ZAZEN_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_362, WAVE_OCS_22, WAVE_ITEM_EFFECT, WAVE_WATER_322,
    WAVE_WATER_MACHI_TEX, WAVE_PICKUPS_TLB, WAVE_MINIMAP_362, WAVE_HANATABA_OTUKITAI_TLB, WAVE_D_KTE_B_BOMB, WAVE_SC_FACE_PLAYER, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_KIHACHI_DEMO_TLB,
    WAVE_KIHACHI, WAVE_CHARA_UNI_TEX, WAVE_SISIODOSI, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_363[] = {
#ifdef JAPAN_0
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_363, WAVE_ITEM_EFFECT, WAVE_WATER_363, WAVE_WATER_MACHI_TEX, WAVE_MINIMAP_363, WAVE_SC_FACE_PLAYER, WAVE_FISH_TLB,
    WAVE_FISH, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, 0,
#else
    WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_363, WAVE_ITEM_EFFECT, WAVE_WATER_363, WAVE_WATER_MACHI_TEX, WAVE_MINIMAP_363, WAVE_SC_FACE_PLAYER,
    WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_FISH_TLB, WAVE_FISH, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, 0,
#endif
};
unsigned short g_ene_stage_waves_364[] = {
    WAVE_SC_ZAZEN_TLB, WAVE_OBJECTS_364, WAVE_OCS_23, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_MINIMAP_364, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BROWN_MAN, WAVE_TOWNSFOLK_RED_WOMAN, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, WAVE_TOWNSFOLK_BOY, WAVE_SURI,
    WAVE_SIGNBOARD, 0,
};
unsigned short g_ene_stage_waves_365[] = {
    WAVE_SC_ZAZEN_TLB, WAVE_TREE, WAVE_TREE_MACHI_15, WAVE_OBJECTS_365, WAVE_ITEM_EFFECT, WAVE_WATER_365,
    WAVE_WATER_MACHI_TEX, WAVE_CHARA_UNI_TEX, WAVE_USHIWAKA_TLB, WAVE_USHIWAKA, WAVE_CHARA_UNI_TEX, WAVE_SHOP_TLB, WAVE_SHOP_PRIEST, WAVE_SHOP_CHARA_TEX, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA,
    WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_365, WAVE_SHOW_ATARI, WAVE_SC_FACE_KOREZOU, WAVE_SC_FACE_PLAYER, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_366[] = {
    WAVE_SC_ZAZEN_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_366, WAVE_OCS_24, WAVE_ITEM_EFFECT, WAVE_WATER_366,
    WAVE_WATER_MACHI_TEX, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_SHOW_ATARI, WAVE_MINIMAP_366, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_HIKER, WAVE_TOWNSFOLK_BOY, WAVE_DOOR_TLB,
    WAVE_FISH_TLB, WAVE_FISH, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_367[] = {
    WAVE_SC_ZAZEN_TLB, WAVE_OBJECTS_367, WAVE_OCS_25, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_MINIMAP_367, WAVE_DOOR_TLB, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_RONIN, WAVE_SIGNBOARD, 0,
};
unsigned short g_ene_stage_waves_368[] = {
    WAVE_SC_ZAZEN_TLB, WAVE_OBJECTS_368, WAVE_ITEM_EFFECT, WAVE_BAKUHATU, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_MINIMAP_368, WAVE_PLATFORMS_TLB, WAVE_WOOD_ASIBA, WAVE_DOOR_TLB, WAVE_SHOP_TLB, WAVE_SHOP_PRIEST, WAVE_SHOP_CHARA_TEX, WAVE_USHIWAKA_TLB, 0,
};
unsigned short g_ene_stage_waves_369[] = {
    WAVE_SC_GOJYO_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_369, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA,
    WAVE_DOOR_DOTYU_UNI_TEX, WAVE_WATER_369, WAVE_WATER_MACHI_TEX, WAVE_BAKUHATU, WAVE_MINIMAP_369, WAVE_SC_FACE_PLAYER, WAVE_SC_FACE_KOREZOU, WAVE_DOOR_TLB, WAVE_GIMMICKS_1_TLB,
    WAVE_LADDER, WAVE_BENKEI_TLB, WAVE_BENKEI, WAVE_CHARA_UNI_TEX, WAVE_FISH_TLB, WAVE_FISH, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_370[] = {
    WAVE_SC_ZAZEN_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_370, WAVE_OCS_26, WAVE_ITEM_EFFECT, WAVE_WATER_370,
    WAVE_WATER_MACHI_TEX, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_370, WAVE_DOOR_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER, WAVE_TOWNSFOLK_TLB, WAVE_DOG,
    WAVE_FISH_TLB, WAVE_FISH, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_371[] = {
    WAVE_SC_ZAZEN_TLB, WAVE_TREE, WAVE_TREE_MACHI_21, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_371,
    WAVE_ITEM_EFFECT, WAVE_WATER_371, WAVE_WATER_MACHI_TEX, WAVE_BENKEI_TLB, WAVE_KORO, WAVE_FISH_TLB, WAVE_FISH, WAVE_MINIMAP_371, WAVE_SC_FACE_PLAYER,
    WAVE_GIMMICKS_1_TLB, WAVE_LADDER, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_SIGNBOARD, WAVE_USHIWAKA_TLB, WAVE_USHIWAKA, WAVE_CHARA_UNI_TEX, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_372[] = {
    WAVE_OBJECTS_372, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_373[] = {
    WAVE_SC_ERAYA_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_373, WAVE_OCS_27, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB,
    WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_373, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BOY, WAVE_TOWNSFOLK_GIRL, WAVE_DOOR_TLB, WAVE_TOWNSFOLK_OLD_MAN, WAVE_TOWNSFOLK_FARMER, WAVE_PICKUPS_TLB,
    0,
};
unsigned short g_ene_stage_waves_374[] = {
    WAVE_SC_ERAYA_TLB, WAVE_OBJECTS_374, WAVE_OCS_28, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_MINIMAP_374, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BOY, WAVE_TOWNSFOLK_GIRL, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_TOWNSFOLK_RED_WOMAN, WAVE_DOG, WAVE_TOWNSFOLK_FARMER, 0,
};
unsigned short g_ene_stage_waves_375[] = {
    WAVE_SC_ERAYA_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_375, WAVE_OCS_29, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB,
    WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_375, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BOY, WAVE_TOWNSFOLK_GIRL, WAVE_DOOR_TLB, WAVE_TOWNSFOLK_RED_WOMAN, WAVE_TOWNSFOLK_FARMER,
    WAVE_DOG, 0,
};
unsigned short g_ene_stage_waves_376[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_ERAYA_TLB, WAVE_OBJECTS_376, WAVE_OCS_30, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB,
    WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_376, WAVE_DOOR_TLB, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_RED_WOMAN, WAVE_TOWNSFOLK_FARMER, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, 0,
};
unsigned short g_ene_stage_waves_377[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_OMATU_TLB, WAVE_TREE, WAVE_TREE_MACHI_27, WAVE_OBJECTS_377,
    WAVE_OCS_31, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_377, WAVE_DOOR_TLB, WAVE_TOWNSFOLK_TLB,
    WAVE_TOWNSFOLK_BOY, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, WAVE_TOWNSFOLK_RED_WOMAN, WAVE_TOWNSFOLK_OLD_MAN, WAVE_TOWNSFOLK_BLUE_MAN, 0,
};
unsigned short g_ene_stage_waves_378[] = {
    WAVE_TREE, WAVE_TREE_MACHI_28, WAVE_SC_OMATU_TLB, WAVE_OBJECTS_378, WAVE_OCS_32, WAVE_ITEM_EFFECT,
    WAVE_WATER_378, WAVE_WATER_MACHI_TEX, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_378, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BOY,
    WAVE_DOG, WAVE_TOWNSFOLK_GIRL, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, WAVE_TOWNSFOLK_RED_WOMAN, WAVE_TOWNSFOLK_OLD_MAN, WAVE_STAGE_EFFECTS_TLB, 0,
};
unsigned short g_ene_stage_waves_379[] = {
    WAVE_SC_OMATU_TLB, WAVE_OBJECTS_379, WAVE_OCS_33, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_MINIMAP_379, WAVE_DOOR_TLB, WAVE_GIMMICKS_1_TLB, WAVE_LADDER, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_OLD_MAN, WAVE_DOG, WAVE_TOWNSFOLK_YOUNG_WOMAN, WAVE_TOWNSFOLK_BLUE_MAN, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN,
    WAVE_TOWNSFOLK_BOY, 0,
};
unsigned short g_ene_stage_waves_380[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_OMATU_TLB, WAVE_TREE, WAVE_TREE_MACHI_30, WAVE_OBJECTS_380,
    WAVE_OCS_34, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_MINIMAP_380, WAVE_DOOR_TLB, WAVE_OOEDO_TOBIRA,
    WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_YOUNG_WOMAN, WAVE_TOWNSFOLK_BLUE_MAN, WAVE_TOWNSFOLK_RED_WOMAN, WAVE_TOWNSFOLK_BOY, 0,
};
unsigned short g_ene_stage_waves_381[] = {
    WAVE_SC_KYOTU_TLB, WAVE_SC_MEOTO_TLB, WAVE_OBJECTS_381, WAVE_ITEM_EFFECT, WAVE_WATER_381, WAVE_WATER_MACHI_TEX,
    WAVE_MINIMAP_381, WAVE_STAGE_EFFECTS_TLB, WAVE_PICKUPS_TLB, 0,
};
unsigned short g_ene_stage_waves_382[] = {
    WAVE_TREE, WAVE_TREE_MACHI_10, WAVE_OBJECTS_382, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX,
    WAVE_WATER_360, WAVE_WATER_MACHI_TEX, WAVE_FISH_TLB, WAVE_FISH, WAVE_STAGE_EFFECTS_TLB, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_383[] = {
    WAVE_OBJECTS_383, WAVE_OCS_30, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_RED_WOMAN,
    WAVE_TOWNSFOLK_FARMER, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_384[] = {
    WAVE_OBJECTS_384, WAVE_ITEM_EFFECT, WAVE_WATER_363, WAVE_WATER_MACHI_TEX, WAVE_MINIMAP_363, WAVE_FISH_TLB, WAVE_FISH, WAVE_STAGE_EFFECTS_TLB,
    WAVE_PICKUPS_TLB, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_385[] = {
    WAVE_OBJECTS_385, WAVE_OCS_33, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_GIMMICKS_1_TLB, WAVE_LADDER,
    WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_OLD_MAN, WAVE_DOG, WAVE_TOWNSFOLK_YOUNG_WOMAN, WAVE_TOWNSFOLK_BLUE_MAN, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, WAVE_TOWNSFOLK_BOY, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_386[] = {
    WAVE_OBJECTS_386, WAVE_OCS_22, WAVE_ITEM_EFFECT, WAVE_WATER_322, WAVE_WATER_MACHI_TEX, WAVE_PICKUPS_TLB, WAVE_HANATABA_OTUKITAI_TLB, WAVE_D_KTE_B_BOMB,
    WAVE_KIHACHI_DEMO_TLB, WAVE_KIHACHI, WAVE_CHARA_UNI_TEX, WAVE_SISIODOSI, WAVE_STAGE_EFFECTS_TLB, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_387[] = {
    WAVE_OBJECTS_387, WAVE_OCS_23, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BROWN_MAN,
    WAVE_TOWNSFOLK_RED_WOMAN, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, WAVE_TOWNSFOLK_BOY, WAVE_SIGNBOARD, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_388[] = {
    WAVE_TREE, WAVE_TREE_MACHI_28, WAVE_OBJECTS_388, WAVE_OCS_32, WAVE_ITEM_EFFECT, WAVE_WATER_378,
    WAVE_WATER_MACHI_TEX, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BOY, WAVE_DOG, WAVE_TOWNSFOLK_GIRL, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN,
    WAVE_TOWNSFOLK_RED_WOMAN, WAVE_TOWNSFOLK_OLD_MAN, WAVE_STAGE_EFFECTS_TLB, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_389[] = {
    WAVE_OBJECTS_389, WAVE_OCS_16, WAVE_ITEM_EFFECT, WAVE_EDO_TOBIRA_TLB, WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_RED_WOMAN,
    WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, WAVE_TOWNSFOLK_BLUE_MAN, WAVE_TOWNSFOLK_RUNNING_MAN, WAVE_STAFF_ROLL_TLB, 0,
};
unsigned short g_ene_stage_waves_400[] = {
    WAVE_SC_FACE_OMITSU, WAVE_SC_MISE00_TLB, WAVE_OBJECTS_400, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_RESTAURANT_TABLE,
    WAVE_DANGO_PLATE, WAVE_YADOYA_OYAJI, WAVE_SHOP_CHARA_TEX, WAVE_SHOP_GUARD, WAVE_SHOP_DRUNK, WAVE_SHOP_RESTAURANT, WAVE_SHOP_HOSTESS, 0,
};
unsigned short g_ene_stage_waves_401[] = {
    WAVE_SC_MISE01_TLB, WAVE_OBJECTS_401, WAVE_ITEM_EFFECT, WAVE_BAKUHATU, WAVE_SHOP_TLB, WAVE_SHOP_RESTAURANT_TABLE, WAVE_DANGO_PLATE,
    WAVE_YADOYA_OYAJI, WAVE_SHOP_CHARA_TEX, WAVE_EBISUMARU_DEMO, WAVE_CAMERA_TEX, WAVE_SHOP_DRUNK, WAVE_SHOP_RESTAURANT, WAVE_SHOP_HOSTESS, 0,
};
unsigned short g_ene_stage_waves_402[] = {
    WAVE_SC_MISE02_TLB, WAVE_OBJECTS_402, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_RESTAURANT_TABLE, WAVE_DANGO_PLATE,
    WAVE_SHOP_DRUNK, WAVE_SHOP_CHARA_TEX, WAVE_SHOP_PRIEST, WAVE_SHOP_BASKET, WAVE_METAL_TEX, WAVE_SHOP_RESTAURANT, WAVE_SHOP_HOSTESS, 0,
};
unsigned short g_ene_stage_waves_403[] = {
    WAVE_SC_MISE03_TLB, WAVE_OBJECTS_403, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_RESTAURANT_TABLE, WAVE_YADOYA_OYAJI,
    WAVE_SHOP_CHARA_TEX, WAVE_DANGO_PLATE, WAVE_SHOP_GUARD, WAVE_SHOP_YOROZUYA, WAVE_SHOP_RESTAURANT, WAVE_SHOP_HOSTESS, 0,
};
unsigned short g_ene_stage_waves_404[] = {
    WAVE_SC_MISE04_TLB, WAVE_SC_SOGEN_TLB, WAVE_OBJECTS_404, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_RESTAURANT_TABLE, WAVE_DANGO_PLATE, WAVE_MMIMIC, WAVE_CHARA_UNI_TEX, WAVE_SHOP_DRUNK, WAVE_SHOP_CHARA_TEX, WAVE_METAL_KISERU, WAVE_METAL_TEX, WAVE_METAL_KOZUCHI,
    WAVE_METAL_KUNAI, WAVE_METAL_KATANA, WAVE_SC_FACE_MONOSHIRI, WAVE_SC_FACE_PLAYER, WAVE_WEAPON_UPGRADE_TLB, WAVE_SHOP_RESTAURANT, WAVE_SHOP_HOSTESS, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, 0,
};
unsigned short g_ene_stage_waves_405[] = {
    WAVE_OBJECTS_405, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_406[] = {
    WAVE_SC_MISE00_TLB, WAVE_OBJECTS_406, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_BASKET, WAVE_METAL_TEX, WAVE_SHOP_TLB,
    WAVE_SHOP_YOROZUYA_TABLE, WAVE_SHOP_YOROZUYA, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_407[] = {
    WAVE_SC_MISE00_TLB, WAVE_OBJECTS_407, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_YOROZUYA_TABLE, WAVE_SHOP_BASKET,
    WAVE_METAL_TEX, WAVE_SHOP_YOROZUYA, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_408[] = {
    WAVE_SC_MISE01_TLB, WAVE_OBJECTS_408, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_YOROZUYA_TABLE, WAVE_SHOP_BASKET,
    WAVE_METAL_TEX, WAVE_SHOP_YOROZUYA, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_409[] = {
    WAVE_SC_MISE01_TLB, WAVE_OBJECTS_409, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_YOROZUYA_TABLE, WAVE_SHOP_BASKET,
    WAVE_METAL_TEX, WAVE_SHOP_YOROZUYA, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_410[] = {
    WAVE_SC_MISE02_TLB, WAVE_OBJECTS_410, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_YOROZUYA_TABLE, WAVE_SHOP_BASKET,
    WAVE_METAL_TEX, WAVE_PICKUPS_TLB, WAVE_OOIRI, WAVE_SHOP_YOROZUYA, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_411[] = {
    WAVE_SC_MISE02_TLB, WAVE_OBJECTS_411, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_YOROZUYA_TABLE, WAVE_SHOP_BASKET,
    WAVE_METAL_TEX, WAVE_SHOP_YOROZUYA, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_412[] = {
    WAVE_SC_MISE03_TLB, WAVE_SC_OMATU_TLB, WAVE_OBJECTS_412, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_YOROZUYA_TABLE, WAVE_SHOP_BASKET, WAVE_METAL_TEX, WAVE_SHOP_YOROZUYA, WAVE_SHOP_CHARA_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BLUE_MAN, 0,
};
unsigned short g_ene_stage_waves_413[] = {
    WAVE_SC_MISE03_TLB, WAVE_OBJECTS_413, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_YOROZUYA_TABLE, WAVE_SHOP_BASKET,
    WAVE_METAL_TEX, WAVE_PICKUPS_TLB, WAVE_OOIRI, WAVE_SHOP_YOROZUYA, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_414[] = {
    WAVE_SC_MISE04_TLB, WAVE_SC_SOGEN_TLB, WAVE_OBJECTS_414, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_YOROZUYA_TABLE, WAVE_SHOP_BASKET, WAVE_METAL_TEX, WAVE_PICKUPS_TLB, WAVE_OOIRI, WAVE_SHOP_YOROZUYA, WAVE_SHOP_CHARA_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BLUE_MAN,
    WAVE_TOWNSFOLK_RED_WOMAN, WAVE_TOWNSFOLK_BOY, 0,
};
unsigned short g_ene_stage_waves_415[] = {
    WAVE_SC_MISE04_TLB, WAVE_SC_SOGEN_TLB, WAVE_OBJECTS_415, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_YOROZUYA_TABLE, WAVE_SHOP_BASKET, WAVE_METAL_TEX, WAVE_KYUSHU_DEMO_TLB, WAVE_OMITCHAN, WAVE_SC_FACE_OMITSU, WAVE_SC_FACE_PLAYER, WAVE_SHOP_YOROZUYA, WAVE_SHOP_CHARA_TEX,
    WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_GIRL, WAVE_TOWNSFOLK_OLD_MAN, 0,
};
unsigned short g_ene_stage_waves_416[] = {
    WAVE_OBJECTS_416, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_YOROZUYA_TABLE, WAVE_DANGO_PLATE, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_417[] = {
    WAVE_SC_MISE00_TLB, WAVE_SC_IGA_TLB, WAVE_OBJECTS_417, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_PART_OYAJI, WAVE_YADOYA_OYAJI, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_418[] = {
    WAVE_SC_IGA_TLB, WAVE_SC_MISE01_TLB, WAVE_SC_MISE00_TLB, WAVE_OBJECTS_418, WAVE_BAKUHATU,
    WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_OYAJI, WAVE_YADOYA_OYAJI, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_419[] = {
    WAVE_SC_IGA_TLB, WAVE_SC_MISE02_TLB, WAVE_SC_MISE00_TLB, WAVE_OBJECTS_419, WAVE_BAKUHATU,
    WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_OYAJI, WAVE_YADOYA_OYAJI, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_420[] = {
    WAVE_SC_IGA_TLB, WAVE_SC_MISE03_TLB, WAVE_OBJECTS_420, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_PART_OYAJI, WAVE_YADOYA_OYAJI, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_421[] = {
    WAVE_SC_IGA_TLB, WAVE_SC_MISE04_TLB, WAVE_SC_SOGEN_TLB, WAVE_SC_MISE00_TLB, WAVE_OBJECTS_421,
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_OYAJI, WAVE_YADOYA_OYAJI, WAVE_SHOP_CHARA_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BLUE_MAN, WAVE_TOWNSFOLK_RED_WOMAN,
    WAVE_TOWNSFOLK_BROWN_MAN, 0,
};
unsigned short g_ene_stage_waves_422[] = {
    WAVE_OBJECTS_422, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_423[] = {
    WAVE_SC_MISE00_TLB, WAVE_SC_URANAI_TLB, WAVE_OBJECTS_423, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_PART_OYAJI, WAVE_SHOP_URANAI, WAVE_SHOP_CHARA_TEX, WAVE_SHOP_URANAI_DANCER, 0,
};
unsigned short g_ene_stage_waves_424[] = {
    WAVE_SC_URANAI_TLB, WAVE_OBJECTS_424, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_OYAJI, WAVE_SHOP_URANAI,
    WAVE_SHOP_CHARA_TEX, WAVE_SHOP_URANAI_DANCER, 0,
};
unsigned short g_ene_stage_waves_425[] = {
    WAVE_SC_URANAI_TLB, WAVE_OBJECTS_425, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_OYAJI, WAVE_SHOP_URANAI,
    WAVE_SHOP_CHARA_TEX, WAVE_SHOP_URANAI_DANCER, 0,
};
unsigned short g_ene_stage_waves_426[] = {
    WAVE_SC_URANAI_TLB, WAVE_OBJECTS_426, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_OYAJI, WAVE_SHOP_URANAI,
    WAVE_SHOP_CHARA_TEX, WAVE_SHOP_URANAI_DANCER, 0,
};
unsigned short g_ene_stage_waves_427[] = {
    WAVE_SC_URANAI_TLB, WAVE_OBJECTS_427, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_OYAJI, WAVE_SHOP_URANAI,
    WAVE_SHOP_CHARA_TEX, WAVE_SHOP_URANAI_DANCER, 0,
};
unsigned short g_ene_stage_waves_428[] = {
    WAVE_OBJECTS_428, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_429[] = {
    WAVE_SC_HAGURE_TLB, WAVE_OBJECTS_429, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_6, WAVE_SHOP_YOROZUYA_TABLE,
    WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_GUARD, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_430[] = {
    WAVE_SC_MISE01_TLB, WAVE_SC_ZAZEN_TLB, WAVE_OBJECTS_430, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_PART_OYAJI, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_GUARD, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_431[] = {
    WAVE_OBJECTS_431, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_432[] = {
    WAVE_SC_HAGURE_TLB, WAVE_SC_KYOTU_TLB, WAVE_SC_FACE_OMITSU, WAVE_SC_FACE_PLAYER, WAVE_OBJECTS_432, WAVE_BAKUHATU,
    WAVE_ITEM_EFFECT, WAVE_KYUSHU_DEMO_TLB, WAVE_OMITCHAN, WAVE_SHOP_TLB, WAVE_SHOP_GLASS, WAVE_SHOP_OLD_WOMAN, WAVE_SHOP_CHARA_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_OLD_MAN,
    WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, WAVE_TOWNSFOLK_BLUE_MAN, 0,
};
unsigned short g_ene_stage_waves_433[] = {
    WAVE_SC_TYAMISE_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_433, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_SHOP_OLD_WOMAN, WAVE_SHOP_CHARA_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BLUE_MAN, WAVE_TOWNSFOLK_RED_WOMAN, WAVE_TOWNSFOLK_HIKER, 0,
};
unsigned short g_ene_stage_waves_434[] = {
    WAVE_SC_TYAMISE_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_434, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, 0,
};
unsigned short g_ene_stage_waves_435[] = {
    WAVE_SC_TYAMISE_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_435, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_SHOP_OLD_WOMAN, WAVE_SHOP_CHARA_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_YOUNG_WOMAN, WAVE_TOWNSFOLK_OLD_MAN, WAVE_TOWNSFOLK_RUNNING_MAN, 0,
};
unsigned short g_ene_stage_waves_436[] = {
    WAVE_SC_TYAMISE_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_436, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_SHOP_OLD_WOMAN, WAVE_SHOP_CHARA_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_OLD_MAN, WAVE_TOWNSFOLK_HIKER, WAVE_TOWNSFOLK_YOUNG_WOMAN, 0,
};
unsigned short g_ene_stage_waves_437[] = {
    WAVE_SC_TYAMISE_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_437, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_SHOP_OLD_WOMAN, WAVE_SHOP_CHARA_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_HIKER, WAVE_TOWNSFOLK_RONIN, WAVE_TOWNSFOLK_OLD_MAN, WAVE_TOWNSFOLK_RED_WOMAN, 0,
};
unsigned short g_ene_stage_waves_438[] = {
    WAVE_SC_TYAMISE_TLB, WAVE_SC_KYOTU_TLB, WAVE_OBJECTS_438, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_SHOP_OLD_WOMAN, WAVE_SHOP_CHARA_TEX, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_OLD_MAN, WAVE_TOWNSFOLK_YOUNG_WOMAN, WAVE_TOWNSFOLK_HIKER, 0,
};
unsigned short g_ene_stage_waves_439[] = {
    WAVE_OBJECTS_439, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_440[] = {
    WAVE_SC_MISE02_TLB, WAVE_OBJECTS_440, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_TENSOUKI_BLOCK, WAVE_TENSOUKI,
    WAVE_TENSOUKI_RECEPTIONIST, WAVE_SHOP_CHARA_TEX, WAVE_SHOP_PRIEST, 0,
};
unsigned short g_ene_stage_waves_441[] = {
    WAVE_SC_MISE02_TLB, WAVE_OBJECTS_441, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_TENSOUKI_BLOCK, WAVE_TENSOUKI,
    WAVE_TENSOUKI_RECEPTIONIST, WAVE_SHOP_CHARA_TEX, WAVE_SHOP_TOURISM_WOMAN, 0,
};
unsigned short g_ene_stage_waves_442[] = {
    WAVE_OBJECTS_442, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_443[] = {
    WAVE_SC_HAGURE_TLB, WAVE_OBJECTS_443, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_SHOP_DRUNK, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_444[] = {
    WAVE_SC_HAGURE_TLB, WAVE_OBJECTS_444, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BOY, 0,
};
unsigned short g_ene_stage_waves_445[] = {
    WAVE_SC_HAGURE_TLB, WAVE_OBJECTS_445, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_RED_WOMAN, 0,
};
unsigned short g_ene_stage_waves_446[] = {
    WAVE_SC_ZAZEN_TLB, WAVE_OBJECTS_446, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_SHOP_OLD_WOMAN, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_447[] = {
    WAVE_SC_TYAMISE_TLB, WAVE_OBJECTS_447, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, 0,
};
unsigned short g_ene_stage_waves_448[] = {
    WAVE_OBJECTS_448, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_449[] = {
    WAVE_SC_HAGURE_TLB, WAVE_OBJECTS_449, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_SHOP_OLD_WOMAN, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_450[] = {
    WAVE_SC_HAGURE_TLB, WAVE_OBJECTS_450, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_YOUNG_WOMAN, 0,
};
unsigned short g_ene_stage_waves_451[] = {
    WAVE_SC_HAGURE_TLB, WAVE_OBJECTS_451, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BLUE_MAN, 0,
};
unsigned short g_ene_stage_waves_452[] = {
    WAVE_SC_HAGURE_TLB, WAVE_OBJECTS_452, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, 0,
};
unsigned short g_ene_stage_waves_453[] = {
    WAVE_SC_HAGURE_TLB, WAVE_OBJECTS_453, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BLUE_MAN, 0,
};
unsigned short g_ene_stage_waves_454[] = {
    WAVE_SC_ERAYA_TLB, WAVE_OBJECTS_454, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_BOY, 0,
};
unsigned short g_ene_stage_waves_455[] = {
    WAVE_SC_ERAYA_TLB, WAVE_OBJECTS_455, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_SHOP_OLD_WOMAN, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_456[] = {
    WAVE_SC_ERAYA_TLB, WAVE_OBJECTS_456, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_SHOP_DRUNK, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_457[] = {
    WAVE_SC_ERAYA_TLB, WAVE_OBJECTS_457, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_RED_WOMAN, 0,
};
unsigned short g_ene_stage_waves_458[] = {
    WAVE_SC_OMATU_TLB, WAVE_OBJECTS_458, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_TOWNSFOLK_TLB, WAVE_DOG, 0,
};
unsigned short g_ene_stage_waves_459[] = {
    WAVE_SC_OMATU_TLB, WAVE_OBJECTS_459, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_RED_WOMAN, 0,
};
unsigned short g_ene_stage_waves_460[] = {
    WAVE_SC_OMATU_TLB, WAVE_OBJECTS_460, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_SHOP_DRUNK, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_461[] = {
    WAVE_SC_OMATU_TLB, WAVE_OBJECTS_461, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_TLB,
    WAVE_SHOP_GLASS, WAVE_TOWNSFOLK_TLB, WAVE_TOWNSFOLK_OLD_MAN, 0,
};
unsigned short g_ene_stage_waves_462[] = {
    WAVE_OBJECTS_462, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_463[] = {
#ifdef JAPAN_0
    WAVE_SC_MISE00_TLB, WAVE_SC_SYUGYO_TLB, WAVE_OBJECTS_463, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_OYAJI, WAVE_DOOR_TLB,
    WAVE_TENNAI_TOBIRA, WAVE_SHOP_GLASS, WAVE_SHOP_GYM_TRAINER, WAVE_SHOP_CHARA_TEX, WAVE_SHOP_SLEEPING_WOMAN, 0,
#else
    WAVE_SC_MISE00_TLB, WAVE_SC_SYUGYO_TLB, WAVE_OBJECTS_463, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB,
    WAVE_SHOP_PART_OYAJI, WAVE_SHOW_ATARI, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_GLASS, WAVE_SHOP_GYM_TRAINER, WAVE_SHOP_CHARA_TEX, WAVE_SHOP_SLEEPING_WOMAN, 0,
#endif
};
unsigned short g_ene_stage_waves_464[] = {
#ifdef JAPAN_0
    WAVE_SC_SYUGYO_TLB, WAVE_OBJECTS_464, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_OYAJI, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA,
    WAVE_SHOP_GLASS, WAVE_SHOP_GYM_TRAINER, WAVE_SHOP_CHARA_TEX, WAVE_SHOP_SLEEPING_WOMAN, 0,
#else
    WAVE_SC_SYUGYO_TLB, WAVE_OBJECTS_464, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_OYAJI, WAVE_SHOW_ATARI,
    WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_GLASS, WAVE_SHOP_GYM_TRAINER, WAVE_SHOP_CHARA_TEX, WAVE_SHOP_SLEEPING_WOMAN, 0,
#endif
};
unsigned short g_ene_stage_waves_465[] = {
    WAVE_SC_HAGURE_TLB, WAVE_SC_ERAYA_TLB, WAVE_OBJECTS_465, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_TONOSAMA,
    WAVE_TONOSAMA_UNI_TEX, WAVE_YUKIHIME, WAVE_ENEMIES_1_TLB, WAVE_DARUMA_SAN, WAVE_SIGNBOARD, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA,
    WAVE_TONOSAMA_DEMO_TLB, WAVE_SHOP_TLB, WAVE_INN_AND_HOUSE_TLB, 0,
};
unsigned short g_ene_stage_waves_466[] = {
    WAVE_SC_DOUTYU_TLB, WAVE_OBJECTS_466, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_YOROZUYA_TABLE, WAVE_SHOP_PART_OYAJI,
    WAVE_METAL_KISERU, WAVE_METAL_TEX, WAVE_METAL_KOZUCHI, WAVE_METAL_KUNAI, WAVE_METAL_KATANA, WAVE_SC_FACE_PLAYER, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_GLASS,
    WAVE_WEAPON_UPGRADE_TLB, WAVE_SHOP_MOKUBEI, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_467[] = {
    WAVE_SC_TYAMISE_TLB, WAVE_OBJECTS_467, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_YOROZUYA_TABLE, WAVE_DOOR_TLB,
    WAVE_TENNAI_TOBIRA, WAVE_SHOP_EBOSHI_PRIEST, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_468[] = {
    WAVE_SC_DOUTYU_TLB, WAVE_OBJECTS_468, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_PART_OYAJI, WAVE_MMIMIC,
    WAVE_CHARA_UNI_TEX, WAVE_SC_FACE_PLAYER, WAVE_SC_FACE_MONOSHIRI, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA, WAVE_SHOP_GLASS, WAVE_ITAKO_DEMO_TLB, WAVE_SHOP_WITCH, WAVE_SHOP_CHARA_TEX, 0,
};
unsigned short g_ene_stage_waves_469[] = {
    WAVE_OBJECTS_469, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_470[] = {
    WAVE_OBJECTS_470, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_GLASS, 0,
};
unsigned short g_ene_stage_waves_471[] = {
    WAVE_OBJECTS_471, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_GLASS, 0,
};
unsigned short g_ene_stage_waves_472[] = {
    WAVE_OBJECTS_472, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_GLASS, 0,
};
unsigned short g_ene_stage_waves_473[] = {
    WAVE_OBJECTS_473, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_474[] = {
    WAVE_OBJECTS_474, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SHOP_TLB, WAVE_SHOP_FAN_WOMAN, WAVE_SHOP_CHARA_TEX, WAVE_INN_SLEEP, WAVE_SHOP_GLASS,
    WAVE_INN_AND_HOUSE_TLB, 0,
};
unsigned short g_ene_stage_waves_475[] = {
    WAVE_OBJECTS_475, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_INN_SLEEP, WAVE_SHOP_TLB, WAVE_SHOP_GLASS, WAVE_INN_AND_HOUSE_TLB, 0,
};
unsigned short g_ene_stage_waves_476[] = {
    WAVE_OBJECTS_476, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_INN_SLEEP, WAVE_SHOP_TLB, WAVE_SHOP_GLASS, WAVE_INN_AND_HOUSE_TLB, 0,
};
unsigned short g_ene_stage_waves_477[] = {
    WAVE_OBJECTS_477, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_478[] = {
    WAVE_OBJECTS_478, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_479[] = {
    WAVE_BAKUHATU, WAVE_ITEM_EFFECT, 0,
};
unsigned short g_ene_stage_waves_480[] = {
    WAVE_SC_SYUGYO_TLB, WAVE_OBJECTS_480, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SC_FACE_KOREZOU, WAVE_SHUGYO1_TLB, WAVE_EGOE_ANGRY, 0,
};
unsigned short g_ene_stage_waves_481[] = {
    WAVE_OBJECTS_481, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_ENEMIES_4_TLB, WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX, WAVE_SHUGYO2_TLB, WAVE_MIZUYA_SHADOW,
    WAVE_OYAKATA_BOMB, WAVE_OYAKATA_MANJUU, WAVE_OYAKATA_DOOR, WAVE_SC_FACE_KOREZOU, WAVE_OYAKATA, WAVE_OYAKATA_UNI_TEX, 0,
};
unsigned short g_ene_stage_waves_482[] = {
    WAVE_SC_SYUGYO_TLB, WAVE_OBJECTS_482, WAVE_BAKUHATU, WAVE_ITEM_EFFECT, WAVE_SC_FACE_KOREZOU, WAVE_SHUGYO3_TLB, WAVE_SHUGYO3_ASIBA, 0,
};
unsigned short g_ene_stage_waves_483[] = {
    WAVE_SC_HAGURE_TLB, WAVE_SC_ERAYA_TLB, WAVE_OBJECTS_483, WAVE_ITEM_EFFECT, WAVE_DOOR_TLB, WAVE_TENNAI_TOBIRA,
    WAVE_SHOP_TLB, WAVE_INN_AND_HOUSE_TLB, WAVE_STAFF_ROLL_TLB, 0,
};

StageDef g_ene_stage_def_0 = {
    g_ene_stage_spawns_0, NULL, g_objects_0_spawns, g_objects_0_cells, &g_objects_0_grid,
    WAVE_OBJECTS_0, ene_stage_load_0,
};
StageDef g_ene_stage_def_1 = {
    g_ene_stage_spawns_1, NULL, g_objects_1_spawns, g_objects_1_cells, &g_objects_1_grid,
    WAVE_OBJECTS_1, ene_stage_load_1,
};
StageDef g_ene_stage_def_2 = {
    g_ene_stage_spawns_2, NULL, g_objects_2_spawns, g_objects_2_cells, &g_objects_2_grid,
    WAVE_OBJECTS_2, ene_stage_load_2,
};
StageDef g_ene_stage_def_3 = {
    g_ene_stage_spawns_3, NULL, g_objects_3_spawns, g_objects_3_cells, &g_objects_3_grid,
    WAVE_OBJECTS_3, ene_stage_load_3,
};
StageDef g_ene_stage_def_4 = {
    g_ene_stage_spawns_4, NULL, g_objects_4_spawns, g_objects_4_cells, &g_objects_4_grid,
    WAVE_OBJECTS_4, ene_stage_load_4,
};
StageDef g_ene_stage_def_5 = {
    g_ene_stage_spawns_5, NULL, g_objects_5_spawns, g_objects_5_cells, &g_objects_5_grid,
    WAVE_OBJECTS_5, ene_stage_load_5,
};
StageDef g_ene_stage_def_6 = {
    g_ene_stage_spawns_6, NULL, g_objects_6_spawns, g_objects_6_cells, &g_objects_6_grid,
    WAVE_OBJECTS_6, ene_stage_load_6,
};
StageDef g_ene_stage_def_7 = {
    g_ene_stage_spawns_7, NULL, g_objects_7_spawns, g_objects_7_cells, &g_objects_7_grid,
    WAVE_OBJECTS_7, ene_stage_load_7,
};
StageDef g_ene_stage_def_8 = {
    g_ene_stage_spawns_8, NULL, g_objects_8_spawns, g_objects_8_cells, &g_objects_8_grid,
    WAVE_OBJECTS_8, ene_stage_load_8,
};
StageDef g_ene_stage_def_9 = {
    g_ene_stage_spawns_9, NULL, g_objects_9_spawns, g_objects_9_cells, &g_objects_9_grid,
    WAVE_OBJECTS_9, ene_stage_load_9,
};
StageDef g_ene_stage_def_10 = {
    g_ene_stage_spawns_10, NULL, g_objects_10_spawns, g_objects_10_cells, &g_objects_10_grid,
    WAVE_OBJECTS_10, ene_stage_load_10,
};
StageDef g_ene_stage_def_11 = {
    g_ene_stage_spawns_11, NULL, g_objects_11_spawns, g_objects_11_cells, &g_objects_11_grid,
    WAVE_OBJECTS_11, ene_stage_load_11,
};
StageDef g_ene_stage_def_12 = {
    g_ene_stage_spawns_12, NULL, g_objects_12_spawns, g_objects_12_cells, &g_objects_12_grid,
    WAVE_OBJECTS_12, ene_stage_load_12,
};
StageDef g_ene_stage_def_13 = {
    g_ene_stage_spawns_13, NULL, g_objects_13_spawns, g_objects_13_cells, &g_objects_13_grid,
    WAVE_OBJECTS_13, ene_stage_load_13,
};
StageDef g_ene_stage_def_14 = {
    g_ene_stage_spawns_14, NULL, g_objects_14_spawns, g_objects_14_cells, &g_objects_14_grid,
    WAVE_OBJECTS_14, ene_stage_load_14,
};
StageDef g_ene_stage_def_15 = {
    g_ene_stage_spawns_15, NULL, g_objects_15_spawns, g_objects_15_cells, &g_objects_15_grid,
    WAVE_OBJECTS_15, ene_stage_load_15,
};
StageDef g_ene_stage_def_16 = {
    g_ene_stage_spawns_16, NULL, g_objects_16_spawns, g_objects_16_cells, &g_objects_16_grid,
    WAVE_OBJECTS_16, ene_stage_load_16,
};
StageDef g_ene_stage_def_17 = {
    g_ene_stage_spawns_17, NULL, g_objects_17_spawns, g_objects_17_cells, &g_objects_17_grid,
    WAVE_OBJECTS_17, ene_stage_load_17,
};
StageDef g_ene_stage_def_18 = {
    g_ene_stage_spawns_18, NULL, g_objects_18_spawns, g_objects_18_cells, &g_objects_18_grid,
    WAVE_OBJECTS_18, ene_stage_load_18,
};
StageDef g_ene_stage_def_19 = {
    g_ene_stage_spawns_19, NULL, g_objects_19_spawns, g_objects_19_cells, &g_objects_19_grid,
    WAVE_OBJECTS_19, ene_stage_load_19,
};
StageDef g_ene_stage_def_20 = {
    g_ene_stage_spawns_20, NULL, g_objects_20_spawns, g_objects_20_cells, &g_objects_20_grid,
    WAVE_OBJECTS_20, ene_stage_load_20,
};
StageDef g_ene_stage_def_21 = {
    g_ene_stage_spawns_21, NULL, g_objects_21_spawns, g_objects_21_cells, &g_objects_21_grid,
    WAVE_OBJECTS_21, ene_stage_load_21,
};
StageDef g_ene_stage_def_22 = {
    g_ene_stage_spawns_22, NULL, g_objects_22_spawns, g_objects_22_cells, &g_objects_22_grid,
    WAVE_OBJECTS_22, ene_stage_load_22,
};
StageDef g_ene_stage_def_23 = {
    g_ene_stage_spawns_23, NULL, g_objects_23_spawns, g_objects_23_cells, &g_objects_23_grid,
    WAVE_OBJECTS_23, ene_stage_load_23,
};
StageDef g_ene_stage_def_24 = {
    g_ene_stage_spawns_24, NULL, g_objects_24_spawns, g_objects_24_cells, &g_objects_24_grid,
    WAVE_OBJECTS_24, ene_stage_load_24,
};
StageDef g_ene_stage_def_25 = {
    g_ene_stage_spawns_25, NULL, g_objects_25_spawns, g_objects_25_cells, &g_objects_25_grid,
    WAVE_OBJECTS_25, ene_stage_load_25,
};
StageDef g_ene_stage_def_26 = {
    g_ene_stage_spawns_26, g_ene_stage_spawn_source_text_26, g_objects_26_spawns, g_objects_26_cells, &g_objects_26_grid,
    WAVE_OBJECTS_26, ene_stage_load_26,
};
StageDef g_ene_stage_def_27 = {
    g_ene_stage_spawns_27, NULL, g_objects_27_spawns, g_objects_27_cells, &g_objects_27_grid,
    WAVE_OBJECTS_27, ene_stage_load_27,
};
StageDef g_ene_stage_def_28 = {
    g_ene_stage_spawns_28, NULL, g_objects_28_spawns, g_objects_28_cells, &g_objects_28_grid,
    WAVE_OBJECTS_28, ene_stage_load_28,
};
StageDef g_ene_stage_def_29 = {
    g_ene_stage_spawns_29, NULL, g_objects_29_spawns, g_objects_29_cells, &g_objects_29_grid,
    WAVE_OBJECTS_29, ene_stage_load_29,
};
StageDef g_ene_stage_def_30 = {
    g_ene_stage_spawns_30, NULL, g_objects_30_spawns, g_objects_30_cells, &g_objects_30_grid,
    WAVE_OBJECTS_30, ene_stage_load_30,
};
StageDef g_ene_stage_def_31 = {
    g_ene_stage_spawns_31, g_ene_stage_spawn_source_text_31, g_objects_31_spawns, g_objects_31_cells, &g_objects_31_grid,
    WAVE_OBJECTS_31, ene_stage_load_31,
};
StageDef g_ene_stage_def_32 = {
    g_ene_stage_spawns_32, NULL, g_objects_32_spawns, g_objects_32_cells, &g_objects_32_grid,
    WAVE_OBJECTS_32, ene_stage_load_32,
};
StageDef g_ene_stage_def_33 = {
    g_ene_stage_spawns_33, NULL, g_objects_33_spawns, g_objects_33_cells, &g_objects_33_grid,
    WAVE_OBJECTS_33, ene_stage_load_33,
};
StageDef g_ene_stage_def_34 = {
    g_ene_stage_spawns_34, NULL, g_objects_34_spawns, g_objects_34_cells, &g_objects_34_grid,
    WAVE_OBJECTS_34, ene_stage_load_34,
};
StageDef g_ene_stage_def_35 = {
    g_ene_stage_spawns_35, NULL, g_objects_35_spawns, g_objects_35_cells, &g_objects_35_grid,
    WAVE_OBJECTS_35, ene_stage_load_35,
};
StageDef g_ene_stage_def_36 = {
    g_ene_stage_spawns_36, NULL, g_objects_36_spawns, g_objects_36_cells, &g_objects_36_grid,
    WAVE_OBJECTS_36, ene_stage_load_36,
};
StageDef g_ene_stage_def_37 = {
    g_ene_stage_spawns_37, NULL, g_objects_37_spawns, g_objects_37_cells, &g_objects_37_grid,
    WAVE_OBJECTS_37, ene_stage_load_37,
};
StageDef g_ene_stage_def_38 = {
    g_ene_stage_spawns_38, NULL, g_objects_38_spawns, g_objects_38_cells, &g_objects_38_grid,
    WAVE_OBJECTS_38, ene_stage_load_38,
};
StageDef g_ene_stage_def_39 = {
    g_ene_stage_spawns_39, NULL, g_objects_39_spawns, g_objects_39_cells, &g_objects_39_grid,
    WAVE_OBJECTS_39, ene_stage_load_39,
};
StageDef g_ene_stage_def_40 = {
    g_ene_stage_spawns_40, NULL, g_objects_40_spawns, g_objects_40_cells, &g_objects_40_grid,
    WAVE_OBJECTS_40, ene_stage_load_40,
};
StageDef g_ene_stage_def_41 = {
    g_ene_stage_spawns_41, NULL, g_objects_41_spawns, g_objects_41_cells, &g_objects_41_grid,
    WAVE_OBJECTS_41, ene_stage_load_41,
};
StageDef g_ene_stage_def_42 = {
    g_ene_stage_spawns_42, NULL, NULL, NULL, NULL,
    0, ene_stage_load_42,
};
StageDef g_ene_stage_def_43 = {
    g_ene_stage_spawns_43, NULL, NULL, NULL, NULL,
    0, ene_stage_load_43,
};
StageDef g_ene_stage_def_44 = {
    g_ene_stage_spawns_44, NULL, NULL, NULL, NULL,
    0, ene_stage_load_44,
};
StageDef g_ene_stage_def_45 = {
    g_ene_stage_spawns_45, NULL, NULL, NULL, NULL,
    0, ene_stage_load_45,
};
StageDef g_ene_stage_def_46 = {
    g_ene_stage_spawns_46, NULL, NULL, NULL, NULL,
    0, ene_stage_load_46,
};
StageDef g_ene_stage_def_47 = {
    g_ene_stage_spawns_47, NULL, g_objects_47_spawns, g_objects_47_cells, &g_objects_47_grid,
    WAVE_OBJECTS_47, ene_stage_load_47,
};
StageDef g_ene_stage_def_48 = {
    g_ene_stage_spawns_48, NULL, g_objects_48_spawns, g_objects_48_cells, &g_objects_48_grid,
    WAVE_OBJECTS_48, ene_stage_load_48,
};
StageDef g_ene_stage_def_49 = {
    g_ene_stage_spawns_49, NULL, g_objects_49_spawns, g_objects_49_cells, &g_objects_49_grid,
    WAVE_OBJECTS_49, ene_stage_load_49,
};
StageDef g_ene_stage_def_50 = {
    g_ene_stage_spawns_50, NULL, g_objects_50_spawns, g_objects_50_cells, &g_objects_50_grid,
    WAVE_OBJECTS_50, ene_stage_load_50,
};
StageDef g_ene_stage_def_51 = {
    g_ene_stage_spawns_51, NULL, g_objects_51_spawns, g_objects_51_cells, &g_objects_51_grid,
    WAVE_OBJECTS_51, ene_stage_load_51,
};
StageDef g_ene_stage_def_52 = {
    g_ene_stage_spawns_52, NULL, g_objects_52_spawns, g_objects_52_cells, &g_objects_52_grid,
    WAVE_OBJECTS_52, ene_stage_load_52,
};
StageDef g_ene_stage_def_53 = {
    g_ene_stage_spawns_53, NULL, g_objects_53_spawns, g_objects_53_cells, &g_objects_53_grid,
    WAVE_OBJECTS_53, ene_stage_load_53,
};
StageDef g_ene_stage_def_54 = {
    g_ene_stage_spawns_54, NULL, g_objects_54_spawns, g_objects_54_cells, &g_objects_54_grid,
    WAVE_OBJECTS_54, ene_stage_load_54,
};
StageDef g_ene_stage_def_55 = {
    g_ene_stage_spawns_55, NULL, g_objects_55_spawns, g_objects_55_cells, &g_objects_55_grid,
    WAVE_OBJECTS_55, ene_stage_load_55,
};
StageDef g_ene_stage_def_56 = {
    g_ene_stage_spawns_56, NULL, g_objects_56_spawns, g_objects_56_cells, &g_objects_56_grid,
    WAVE_OBJECTS_56, ene_stage_load_56,
};
StageDef g_ene_stage_def_57 = {
    g_ene_stage_spawns_57, NULL, g_objects_57_spawns, g_objects_57_cells, &g_objects_57_grid,
    WAVE_OBJECTS_57, ene_stage_load_57,
};
StageDef g_ene_stage_def_58 = {
    g_ene_stage_spawns_58, NULL, g_objects_58_spawns, g_objects_58_cells, &g_objects_58_grid,
    WAVE_OBJECTS_58, ene_stage_load_58,
};
StageDef g_ene_stage_def_59 = {
    g_ene_stage_spawns_59, NULL, g_objects_59_spawns, g_objects_59_cells, &g_objects_59_grid,
    WAVE_OBJECTS_59, ene_stage_load_59,
};
StageDef g_ene_stage_def_60 = {
    g_ene_stage_spawns_60, NULL, g_objects_60_spawns, g_objects_60_cells, &g_objects_60_grid,
    WAVE_OBJECTS_60, ene_stage_load_60,
};
StageDef g_ene_stage_def_61 = {
    g_ene_stage_spawns_61, NULL, g_objects_61_spawns, g_objects_61_cells, &g_objects_61_grid,
    WAVE_OBJECTS_61, ene_stage_load_61,
};
StageDef g_ene_stage_def_62 = {
    g_ene_stage_spawns_62, NULL, g_objects_62_spawns, g_objects_62_cells, &g_objects_62_grid,
    WAVE_OBJECTS_62, ene_stage_load_62,
};
StageDef g_ene_stage_def_63 = {
    g_ene_stage_spawns_63, NULL, g_objects_63_spawns, g_objects_63_cells, &g_objects_63_grid,
    WAVE_OBJECTS_63, ene_stage_load_63,
};
StageDef g_ene_stage_def_64 = {
    g_ene_stage_spawns_64, NULL, g_objects_64_spawns, g_objects_64_cells, &g_objects_64_grid,
    WAVE_OBJECTS_64, ene_stage_load_64,
};
StageDef g_ene_stage_def_65 = {
    g_ene_stage_spawns_65, NULL, g_objects_65_spawns, g_objects_65_cells, &g_objects_65_grid,
    WAVE_OBJECTS_65, ene_stage_load_65,
};
StageDef g_ene_stage_def_66 = {
    g_ene_stage_spawns_66, NULL, g_objects_66_spawns, g_objects_66_cells, &g_objects_66_grid,
    WAVE_OBJECTS_66, ene_stage_load_66,
};
StageDef g_ene_stage_def_67 = {
    g_ene_stage_spawns_67, NULL, g_objects_67_spawns, g_objects_67_cells, &g_objects_67_grid,
    WAVE_OBJECTS_67, ene_stage_load_67,
};
StageDef g_ene_stage_def_68 = {
    g_ene_stage_spawns_68, NULL, g_objects_68_spawns, g_objects_68_cells, &g_objects_68_grid,
    WAVE_OBJECTS_68, ene_stage_load_68,
};
StageDef g_ene_stage_def_69 = {
    g_ene_stage_spawns_69, NULL, g_objects_69_spawns, g_objects_69_cells, &g_objects_69_grid,
    WAVE_OBJECTS_69, ene_stage_load_69,
};
StageDef g_ene_stage_def_70 = {
    g_ene_stage_spawns_70, NULL, g_objects_70_spawns, g_objects_70_cells, &g_objects_70_grid,
    WAVE_OBJECTS_70, ene_stage_load_70,
};
StageDef g_ene_stage_def_71 = {
    g_ene_stage_spawns_71, NULL, g_objects_71_spawns, g_objects_71_cells, &g_objects_71_grid,
    WAVE_OBJECTS_71, ene_stage_load_71,
};
StageDef g_ene_stage_def_72 = {
    g_ene_stage_spawns_72, NULL, g_objects_72_spawns, g_objects_72_cells, &g_objects_72_grid,
    WAVE_OBJECTS_72, ene_stage_load_72,
};
StageDef g_ene_stage_def_73 = {
    g_ene_stage_spawns_73, NULL, g_objects_73_spawns, g_objects_73_cells, &g_objects_73_grid,
    WAVE_OBJECTS_73, ene_stage_load_73,
};
StageDef g_ene_stage_def_74 = {
    g_ene_stage_spawns_74, NULL, NULL, NULL, NULL,
    0, ene_stage_load_74,
};
StageDef g_ene_stage_def_75 = {
    g_ene_stage_spawns_75, NULL, NULL, NULL, NULL,
    0, ene_stage_load_75,
};
StageDef g_ene_stage_def_76 = {
    g_ene_stage_spawns_76, NULL, NULL, NULL, NULL,
    0, ene_stage_load_76,
};
StageDef g_ene_stage_def_77 = {
    g_ene_stage_spawns_77, NULL, NULL, NULL, NULL,
    0, ene_stage_load_77,
};
StageDef g_ene_stage_def_78 = {
    g_ene_stage_spawns_78, NULL, NULL, NULL, NULL,
    0, ene_stage_load_78,
};
StageDef g_ene_stage_def_79 = {
    g_ene_stage_spawns_79, NULL, NULL, NULL, NULL,
    0, ene_stage_load_79,
};
StageDef g_ene_stage_def_80 = {
    g_ene_stage_spawns_80, NULL, NULL, NULL, NULL,
    0, ene_stage_load_80,
};
StageDef g_ene_stage_def_81 = {
    g_ene_stage_spawns_81, NULL, NULL, NULL, NULL,
    0, ene_stage_load_81,
};
StageDef g_ene_stage_def_82 = {
    g_ene_stage_spawns_82, NULL, NULL, NULL, NULL,
    0, ene_stage_load_82,
};
StageDef g_ene_stage_def_83 = {
    g_ene_stage_spawns_83, NULL, NULL, NULL, NULL,
    0, ene_stage_load_83,
};
StageDef g_ene_stage_def_84 = {
    g_ene_stage_spawns_84, NULL, g_objects_84_spawns, g_objects_84_cells, &g_objects_84_grid,
    WAVE_OBJECTS_84, ene_stage_load_84,
};
StageDef g_ene_stage_def_85 = {
    g_ene_stage_spawns_85, NULL, g_objects_85_spawns, g_objects_85_cells, &g_objects_85_grid,
    WAVE_OBJECTS_85, ene_stage_load_85,
};
StageDef g_ene_stage_def_86 = {
    g_ene_stage_spawns_86, NULL, g_objects_86_spawns, g_objects_86_cells, &g_objects_86_grid,
    WAVE_OBJECTS_86, ene_stage_load_86,
};
StageDef g_ene_stage_def_87 = {
    g_ene_stage_spawns_87, NULL, NULL, NULL, NULL,
    0, ene_stage_load_87,
};
StageDef g_ene_stage_def_88 = {
    g_ene_stage_spawns_88, NULL, NULL, NULL, NULL,
    0, ene_stage_load_88,
};
StageDef g_ene_stage_def_89 = {
    g_ene_stage_spawns_89, NULL, g_objects_89_spawns, g_objects_89_cells, &g_objects_89_grid,
    WAVE_OBJECTS_89, ene_stage_load_89,
};
StageDef g_ene_stage_def_90 = {
    g_ene_stage_spawns_90, NULL, g_objects_90_spawns, g_objects_90_cells, &g_objects_90_grid,
    WAVE_OBJECTS_90, ene_stage_load_90,
};
StageDef g_ene_stage_def_91 = {
    g_ene_stage_spawns_91, NULL, g_objects_91_spawns, g_objects_91_cells, &g_objects_91_grid,
    WAVE_OBJECTS_91, ene_stage_load_91,
};
StageDef g_ene_stage_def_92 = {
    g_ene_stage_spawns_92, NULL, g_objects_92_spawns, g_objects_92_cells, &g_objects_92_grid,
    WAVE_OBJECTS_92, ene_stage_load_92,
};
StageDef g_ene_stage_def_93 = {
    g_ene_stage_spawns_93, NULL, g_objects_93_spawns, g_objects_93_cells, &g_objects_93_grid,
    WAVE_OBJECTS_93, ene_stage_load_93,
};
StageDef g_ene_stage_def_94 = {
    g_ene_stage_spawns_94, NULL, g_objects_94_spawns, g_objects_94_cells, &g_objects_94_grid,
    WAVE_OBJECTS_94, ene_stage_load_94,
};
StageDef g_ene_stage_def_95 = {
    g_ene_stage_spawns_95, NULL, g_objects_95_spawns, g_objects_95_cells, &g_objects_95_grid,
    WAVE_OBJECTS_95, ene_stage_load_95,
};
StageDef g_ene_stage_def_96 = {
    g_ene_stage_spawns_96, NULL, g_objects_96_spawns, g_objects_96_cells, &g_objects_96_grid,
    WAVE_OBJECTS_96, ene_stage_load_96,
};
StageDef g_ene_stage_def_97 = {
    g_ene_stage_spawns_97, NULL, g_objects_97_spawns, g_objects_97_cells, &g_objects_97_grid,
    WAVE_OBJECTS_97, ene_stage_load_97,
};
StageDef g_ene_stage_def_98 = {
    g_ene_stage_spawns_98, NULL, g_objects_98_spawns, g_objects_98_cells, &g_objects_98_grid,
    WAVE_OBJECTS_98, ene_stage_load_98,
};
StageDef g_ene_stage_def_99 = {
    g_ene_stage_spawns_99, NULL, g_objects_99_spawns, g_objects_99_cells, &g_objects_99_grid,
    WAVE_OBJECTS_99, ene_stage_load_99,
};
StageDef g_ene_stage_def_100 = {
    g_ene_stage_spawns_100, NULL, g_objects_100_spawns, g_objects_100_cells, &g_objects_100_grid,
    WAVE_OBJECTS_100, ene_stage_load_100,
};
StageDef g_ene_stage_def_101 = {
    g_ene_stage_spawns_101, NULL, g_objects_101_spawns, g_objects_101_cells, &g_objects_101_grid,
    WAVE_OBJECTS_101, ene_stage_load_101,
};
StageDef g_ene_stage_def_102 = {
    g_ene_stage_spawns_102, NULL, g_objects_102_spawns, g_objects_102_cells, &g_objects_102_grid,
    WAVE_OBJECTS_102, ene_stage_load_102,
};
StageDef g_ene_stage_def_103 = {
    g_ene_stage_spawns_103, NULL, g_objects_103_spawns, g_objects_103_cells, &g_objects_103_grid,
    WAVE_OBJECTS_103, ene_stage_load_103,
};
StageDef g_ene_stage_def_104 = {
    g_ene_stage_spawns_104, NULL, g_objects_104_spawns, g_objects_104_cells, &g_objects_104_grid,
    WAVE_OBJECTS_104, ene_stage_load_104,
};
StageDef g_ene_stage_def_105 = {
    g_ene_stage_spawns_105, NULL, g_objects_105_spawns, g_objects_105_cells, &g_objects_105_grid,
    WAVE_OBJECTS_105, ene_stage_load_105,
};
StageDef g_ene_stage_def_106 = {
    g_ene_stage_spawns_106, NULL, g_objects_106_spawns, g_objects_106_cells, &g_objects_106_grid,
    WAVE_OBJECTS_106, ene_stage_load_106,
};
StageDef g_ene_stage_def_107 = {
    g_ene_stage_spawns_107, NULL, g_objects_107_spawns, g_objects_107_cells, &g_objects_107_grid,
    WAVE_OBJECTS_107, ene_stage_load_107,
};
StageDef g_ene_stage_def_108 = {
    g_ene_stage_spawns_108, NULL, g_objects_108_spawns, g_objects_108_cells, &g_objects_108_grid,
    WAVE_OBJECTS_108, ene_stage_load_108,
};
StageDef g_ene_stage_def_109 = {
    g_ene_stage_spawns_109, NULL, g_objects_109_spawns, g_objects_109_cells, &g_objects_109_grid,
    WAVE_OBJECTS_109, ene_stage_load_109,
};
StageDef g_ene_stage_def_110 = {
    g_ene_stage_spawns_110, NULL, g_objects_110_spawns, g_objects_110_cells, &g_objects_110_grid,
    WAVE_OBJECTS_110, ene_stage_load_110,
};
StageDef g_ene_stage_def_111 = {
    g_ene_stage_spawns_111, NULL, g_objects_111_spawns, g_objects_111_cells, &g_objects_111_grid,
    WAVE_OBJECTS_111, ene_stage_load_111,
};
StageDef g_ene_stage_def_112 = {
    g_ene_stage_spawns_112, NULL, g_objects_112_spawns, g_objects_112_cells, &g_objects_112_grid,
    WAVE_OBJECTS_112, ene_stage_load_112,
};
StageDef g_ene_stage_def_113 = {
    g_ene_stage_spawns_113, NULL, g_objects_113_spawns, g_objects_113_cells, &g_objects_113_grid,
    WAVE_OBJECTS_113, ene_stage_load_113,
};
StageDef g_ene_stage_def_114 = {
    g_ene_stage_spawns_114, NULL, g_objects_114_spawns, g_objects_114_cells, &g_objects_114_grid,
    WAVE_OBJECTS_114, ene_stage_load_114,
};
StageDef g_ene_stage_def_115 = {
    g_ene_stage_spawns_115, NULL, g_objects_115_spawns, g_objects_115_cells, &g_objects_115_grid,
    WAVE_OBJECTS_115, ene_stage_load_115,
};
StageDef g_ene_stage_def_116 = {
    g_ene_stage_spawns_116, NULL, g_objects_116_spawns, g_objects_116_cells, &g_objects_116_grid,
    WAVE_OBJECTS_116, ene_stage_load_116,
};
StageDef g_ene_stage_def_117 = {
    g_ene_stage_spawns_117, NULL, g_objects_117_spawns, g_objects_117_cells, &g_objects_117_grid,
    WAVE_OBJECTS_117, ene_stage_load_117,
};
StageDef g_ene_stage_def_118 = {
    g_ene_stage_spawns_118, NULL, g_objects_118_spawns, g_objects_118_cells, &g_objects_118_grid,
    WAVE_OBJECTS_118, ene_stage_load_118,
};
StageDef g_ene_stage_def_119 = {
    g_ene_stage_spawns_119, NULL, g_objects_119_spawns, g_objects_119_cells, &g_objects_119_grid,
    WAVE_OBJECTS_119, ene_stage_load_119,
};
StageDef g_ene_stage_def_120 = {
    g_ene_stage_spawns_120, NULL, g_objects_120_spawns, g_objects_120_cells, &g_objects_120_grid,
    WAVE_OBJECTS_120, ene_stage_load_120,
};
StageDef g_ene_stage_def_121 = {
    g_ene_stage_spawns_121, NULL, NULL, NULL, NULL,
    0, ene_stage_load_121,
};
StageDef g_ene_stage_def_122 = {
    g_ene_stage_spawns_122, NULL, NULL, NULL, NULL,
    0, ene_stage_load_122,
};
StageDef g_ene_stage_def_123 = {
    g_ene_stage_spawns_123, NULL, NULL, NULL, NULL,
    0, ene_stage_load_123,
};
StageDef g_ene_stage_def_124 = {
    g_ene_stage_spawns_124, NULL, NULL, NULL, NULL,
    0, ene_stage_load_124,
};
StageDef g_ene_stage_def_125 = {
    g_ene_stage_spawns_125, NULL, NULL, NULL, NULL,
    0, ene_stage_load_125,
};
StageDef g_ene_stage_def_126 = {
    g_ene_stage_spawns_126, NULL, NULL, NULL, NULL,
    0, ene_stage_load_126,
};
StageDef g_ene_stage_def_127 = {
    g_ene_stage_spawns_127, NULL, NULL, NULL, NULL,
    0, ene_stage_load_127,
};
StageDef g_ene_stage_def_128 = {
    g_ene_stage_spawns_128, NULL, g_objects_128_spawns, g_objects_128_cells, &g_objects_128_grid,
    WAVE_OBJECTS_128, ene_stage_load_128,
};
StageDef g_ene_stage_def_129 = {
    g_ene_stage_spawns_129, NULL, g_objects_129_spawns, g_objects_129_cells, &g_objects_129_grid,
    WAVE_OBJECTS_129, ene_stage_load_129,
};
StageDef g_ene_stage_def_130 = {
    g_ene_stage_spawns_130, NULL, g_objects_130_spawns, g_objects_130_cells, &g_objects_130_grid,
    WAVE_OBJECTS_130, ene_stage_load_130,
};
StageDef g_ene_stage_def_131 = {
    g_ene_stage_spawns_131, NULL, g_objects_131_spawns, g_objects_131_cells, &g_objects_131_grid,
    WAVE_OBJECTS_131, ene_stage_load_131,
};
StageDef g_ene_stage_def_132 = {
    g_ene_stage_spawns_132, NULL, g_objects_132_spawns, g_objects_132_cells, &g_objects_132_grid,
    WAVE_OBJECTS_132, ene_stage_load_132,
};
StageDef g_ene_stage_def_133 = {
    g_ene_stage_spawns_133, NULL, g_objects_133_spawns, g_objects_133_cells, &g_objects_133_grid,
    WAVE_OBJECTS_133, ene_stage_load_133,
};
StageDef g_ene_stage_def_134 = {
    g_ene_stage_spawns_134, NULL, g_objects_134_spawns, g_objects_134_cells, &g_objects_134_grid,
    WAVE_OBJECTS_134, ene_stage_load_134,
};
StageDef g_ene_stage_def_135 = {
    g_ene_stage_spawns_135, NULL, g_objects_135_spawns, g_objects_135_cells, &g_objects_135_grid,
    WAVE_OBJECTS_135, ene_stage_load_135,
};
StageDef g_ene_stage_def_136 = {
    g_ene_stage_spawns_136, NULL, g_objects_136_spawns, g_objects_136_cells, &g_objects_136_grid,
    WAVE_OBJECTS_136, ene_stage_load_136,
};
StageDef g_ene_stage_def_137 = {
    g_ene_stage_spawns_137, NULL, g_objects_137_spawns, g_objects_137_cells, &g_objects_137_grid,
    WAVE_OBJECTS_137, ene_stage_load_137,
};
StageDef g_ene_stage_def_138 = {
    g_ene_stage_spawns_138, NULL, g_objects_138_spawns, g_objects_138_cells, &g_objects_138_grid,
    WAVE_OBJECTS_138, ene_stage_load_138,
};
StageDef g_ene_stage_def_139 = {
    g_ene_stage_spawns_139, NULL, g_objects_139_spawns, g_objects_139_cells, &g_objects_139_grid,
    WAVE_OBJECTS_139, ene_stage_load_139,
};
StageDef g_ene_stage_def_140 = {
    g_ene_stage_spawns_140, NULL, g_objects_140_spawns, g_objects_140_cells, &g_objects_140_grid,
    WAVE_OBJECTS_140, ene_stage_load_140,
};
StageDef g_ene_stage_def_141 = {
    g_ene_stage_spawns_141, NULL, g_objects_141_spawns, g_objects_141_cells, &g_objects_141_grid,
    WAVE_OBJECTS_141, ene_stage_load_141,
};
StageDef g_ene_stage_def_142 = {
    g_ene_stage_spawns_142, NULL, g_objects_142_spawns, g_objects_142_cells, &g_objects_142_grid,
    WAVE_OBJECTS_142, ene_stage_load_142,
};
StageDef g_ene_stage_def_143 = {
    g_ene_stage_spawns_143, NULL, g_objects_143_spawns, g_objects_143_cells, &g_objects_143_grid,
    WAVE_OBJECTS_143, ene_stage_load_143,
};
StageDef g_ene_stage_def_144 = {
    g_ene_stage_spawns_144, NULL, g_objects_144_spawns, g_objects_144_cells, &g_objects_144_grid,
    WAVE_OBJECTS_144, ene_stage_load_144,
};
StageDef g_ene_stage_def_145 = {
    g_ene_stage_spawns_145, NULL, g_objects_145_spawns, g_objects_145_cells, &g_objects_145_grid,
    WAVE_OBJECTS_145, ene_stage_load_145,
};
StageDef g_ene_stage_def_146 = {
    g_ene_stage_spawns_146, NULL, g_objects_146_spawns, g_objects_146_cells, &g_objects_146_grid,
    WAVE_OBJECTS_146, ene_stage_load_146,
};
StageDef g_ene_stage_def_147 = {
    g_ene_stage_spawns_147, NULL, g_objects_147_spawns, g_objects_147_cells, &g_objects_147_grid,
    WAVE_OBJECTS_147, ene_stage_load_147,
};
StageDef g_ene_stage_def_148 = {
    g_ene_stage_spawns_148, NULL, g_objects_148_spawns, g_objects_148_cells, &g_objects_148_grid,
    WAVE_OBJECTS_148, ene_stage_load_148,
};
StageDef g_ene_stage_def_149 = {
    g_ene_stage_spawns_149, NULL, g_objects_149_spawns, g_objects_149_cells, &g_objects_149_grid,
    WAVE_OBJECTS_149, ene_stage_load_149,
};
StageDef g_ene_stage_def_150 = {
    g_ene_stage_spawns_150, NULL, g_objects_150_spawns, g_objects_150_cells, &g_objects_150_grid,
    WAVE_OBJECTS_150, ene_stage_load_150,
};
StageDef g_ene_stage_def_151 = {
    g_ene_stage_spawns_151, NULL, g_objects_151_spawns, g_objects_151_cells, &g_objects_151_grid,
    WAVE_OBJECTS_151, ene_stage_load_151,
};
StageDef g_ene_stage_def_152 = {
    g_ene_stage_spawns_152, NULL, g_objects_152_spawns, g_objects_152_cells, &g_objects_152_grid,
    WAVE_OBJECTS_152, ene_stage_load_152,
};
StageDef g_ene_stage_def_153 = {
    g_ene_stage_spawns_153, NULL, g_objects_153_spawns, g_objects_153_cells, &g_objects_153_grid,
    WAVE_OBJECTS_153, ene_stage_load_153,
};
StageDef g_ene_stage_def_154 = {
    g_ene_stage_spawns_154, NULL, g_objects_154_spawns, g_objects_154_cells, &g_objects_154_grid,
    WAVE_OBJECTS_154, ene_stage_load_154,
};
StageDef g_ene_stage_def_155 = {
    g_ene_stage_spawns_155, NULL, g_objects_155_spawns, g_objects_155_cells, &g_objects_155_grid,
    WAVE_OBJECTS_155, ene_stage_load_155,
};
StageDef g_ene_stage_def_156 = {
    g_ene_stage_spawns_156, NULL, g_objects_156_spawns, g_objects_156_cells, &g_objects_156_grid,
    WAVE_OBJECTS_156, ene_stage_load_156,
};
StageDef g_ene_stage_def_157 = {
    g_ene_stage_spawns_157, NULL, g_objects_157_spawns, g_objects_157_cells, &g_objects_157_grid,
    WAVE_OBJECTS_157, ene_stage_load_157,
};
StageDef g_ene_stage_def_158 = {
    g_ene_stage_spawns_158, NULL, NULL, NULL, NULL,
    0, ene_stage_load_158,
};
StageDef g_ene_stage_def_159 = {
    g_ene_stage_spawns_159, NULL, NULL, NULL, NULL,
    0, ene_stage_load_159,
};
StageDef g_ene_stage_def_160 = {
    g_ene_stage_spawns_160, NULL, NULL, NULL, NULL,
    0, ene_stage_load_160,
};
StageDef g_ene_stage_def_161 = {
    g_ene_stage_spawns_161, NULL, NULL, NULL, NULL,
    0, ene_stage_load_161,
};
StageDef g_ene_stage_def_162 = {
    g_ene_stage_spawns_162, NULL, NULL, NULL, NULL,
    0, ene_stage_load_162,
};
StageDef g_ene_stage_def_163 = {
    g_ene_stage_spawns_163, NULL, NULL, NULL, NULL,
    0, ene_stage_load_163,
};
StageDef g_ene_stage_def_164 = {
    g_ene_stage_spawns_164, NULL, NULL, NULL, NULL,
    0, ene_stage_load_164,
};
StageDef g_ene_stage_def_165 = {
    g_ene_stage_spawns_165, NULL, NULL, NULL, NULL,
    0, ene_stage_load_165,
};
StageDef g_ene_stage_def_166 = {
    g_ene_stage_spawns_166, NULL, NULL, NULL, NULL,
    0, ene_stage_load_166,
};
StageDef g_ene_stage_def_167 = {
    g_ene_stage_spawns_167, NULL, NULL, NULL, NULL,
    0, ene_stage_load_167,
};
StageDef g_ene_stage_def_168 = {
    g_ene_stage_spawns_168, NULL, g_objects_168_spawns, g_objects_168_cells, &g_objects_168_grid,
    WAVE_OBJECTS_168, ene_stage_load_168,
};
StageDef g_ene_stage_def_169 = {
    g_ene_stage_spawns_169, NULL, g_objects_169_spawns, g_objects_169_cells, &g_objects_169_grid,
    WAVE_OBJECTS_169, ene_stage_load_169,
};
StageDef g_ene_stage_def_170 = {
    g_ene_stage_spawns_170, NULL, g_objects_170_spawns, g_objects_170_cells, &g_objects_170_grid,
    WAVE_OBJECTS_170, ene_stage_load_170,
};
StageDef g_ene_stage_def_171 = {
    g_ene_stage_spawns_171, NULL, g_objects_171_spawns, g_objects_171_cells, &g_objects_171_grid,
    WAVE_OBJECTS_171, ene_stage_load_171,
};
StageDef g_ene_stage_def_172 = {
    g_ene_stage_spawns_172, NULL, g_objects_172_spawns, g_objects_172_cells, &g_objects_172_grid,
    WAVE_OBJECTS_172, ene_stage_load_172,
};
StageDef g_ene_stage_def_173 = {
    g_ene_stage_spawns_173, NULL, g_objects_173_spawns, g_objects_173_cells, &g_objects_173_grid,
    WAVE_OBJECTS_173, ene_stage_load_173,
};
StageDef g_ene_stage_def_174 = {
    g_ene_stage_spawns_174, NULL, g_objects_174_spawns, g_objects_174_cells, &g_objects_174_grid,
    WAVE_OBJECTS_174, ene_stage_load_174,
};
StageDef g_ene_stage_def_175 = {
    g_ene_stage_spawns_175, NULL, g_objects_175_spawns, g_objects_175_cells, &g_objects_175_grid,
    WAVE_OBJECTS_175, ene_stage_load_175,
};
StageDef g_ene_stage_def_176 = {
    g_ene_stage_spawns_176, NULL, g_objects_176_spawns, g_objects_176_cells, &g_objects_176_grid,
    WAVE_OBJECTS_176, ene_stage_load_176,
};
StageDef g_ene_stage_def_177 = {
    g_ene_stage_spawns_177, NULL, g_objects_177_spawns, g_objects_177_cells, &g_objects_177_grid,
    WAVE_OBJECTS_177, ene_stage_load_177,
};
StageDef g_ene_stage_def_178 = {
    g_ene_stage_spawns_178, NULL, g_objects_178_spawns, g_objects_178_cells, &g_objects_178_grid,
    WAVE_OBJECTS_178, ene_stage_load_178,
};
StageDef g_ene_stage_def_179 = {
    g_ene_stage_spawns_179, NULL, g_objects_179_spawns, g_objects_179_cells, &g_objects_179_grid,
    WAVE_OBJECTS_179, ene_stage_load_179,
};
StageDef g_ene_stage_def_180 = {
    g_ene_stage_spawns_180, NULL, g_objects_180_spawns, g_objects_180_cells, &g_objects_180_grid,
    WAVE_OBJECTS_180, ene_stage_load_180,
};
StageDef g_ene_stage_def_181 = {
    g_ene_stage_spawns_181, NULL, g_objects_181_spawns, g_objects_181_cells, &g_objects_181_grid,
    WAVE_OBJECTS_181, ene_stage_load_181,
};
StageDef g_ene_stage_def_182 = {
    g_ene_stage_spawns_182, NULL, g_objects_182_spawns, g_objects_182_cells, &g_objects_182_grid,
    WAVE_OBJECTS_182, ene_stage_load_182,
};
StageDef g_ene_stage_def_183 = {
    g_ene_stage_spawns_183, NULL, g_objects_183_spawns, g_objects_183_cells, &g_objects_183_grid,
    WAVE_OBJECTS_183, ene_stage_load_183,
};
StageDef g_ene_stage_def_184 = {
    g_ene_stage_spawns_184, NULL, g_objects_184_spawns, g_objects_184_cells, &g_objects_184_grid,
    WAVE_OBJECTS_184, ene_stage_load_184,
};
StageDef g_ene_stage_def_185 = {
    g_ene_stage_spawns_185, NULL, g_objects_185_spawns, g_objects_185_cells, &g_objects_185_grid,
    WAVE_OBJECTS_185, ene_stage_load_185,
};
StageDef g_ene_stage_def_186 = {
    g_ene_stage_spawns_186, NULL, g_objects_186_spawns, g_objects_186_cells, &g_objects_186_grid,
    WAVE_OBJECTS_186, ene_stage_load_186,
};
StageDef g_ene_stage_def_187 = {
    g_ene_stage_spawns_187, NULL, g_objects_187_spawns, g_objects_187_cells, &g_objects_187_grid,
    WAVE_OBJECTS_187, ene_stage_load_187,
};
StageDef g_ene_stage_def_188 = {
    g_ene_stage_spawns_188, NULL, g_objects_188_spawns, g_objects_188_cells, &g_objects_188_grid,
    WAVE_OBJECTS_188, ene_stage_load_188,
};
StageDef g_ene_stage_def_189 = {
    g_ene_stage_spawns_189, NULL, g_objects_189_spawns, g_objects_189_cells, &g_objects_189_grid,
    WAVE_OBJECTS_189, ene_stage_load_189,
};
StageDef g_ene_stage_def_190 = {
    g_ene_stage_spawns_190, NULL, g_objects_190_spawns, g_objects_190_cells, &g_objects_190_grid,
    WAVE_OBJECTS_190, ene_stage_load_190,
};
StageDef g_ene_stage_def_191 = {
    g_ene_stage_spawns_191, NULL, g_objects_191_spawns, g_objects_191_cells, &g_objects_191_grid,
    WAVE_OBJECTS_191, ene_stage_load_191,
};
StageDef g_ene_stage_def_192 = {
    g_ene_stage_spawns_192, NULL, g_objects_192_spawns, g_objects_192_cells, &g_objects_192_grid,
    WAVE_OBJECTS_192, ene_stage_load_192,
};
StageDef g_ene_stage_def_193 = {
    g_ene_stage_spawns_193, NULL, g_objects_193_spawns, g_objects_193_cells, &g_objects_193_grid,
    WAVE_OBJECTS_193, ene_stage_load_193,
};
StageDef g_ene_stage_def_194 = {
    g_ene_stage_spawns_194, NULL, NULL, NULL, NULL,
    0, ene_stage_load_194,
};
StageDef g_ene_stage_def_195 = {
    g_ene_stage_spawns_195, NULL, NULL, NULL, NULL,
    0, ene_stage_load_195,
};
StageDef g_ene_stage_def_196 = {
    g_ene_stage_spawns_196, NULL, NULL, NULL, NULL,
    0, ene_stage_load_196,
};
StageDef g_ene_stage_def_197 = {
    g_ene_stage_spawns_197, NULL, g_objects_197_spawns, g_objects_197_cells, &g_objects_197_grid,
    WAVE_OBJECTS_197, ene_stage_load_197,
};
StageDef g_ene_stage_def_198 = {
    g_ene_stage_spawns_198, NULL, NULL, NULL, NULL,
    0, ene_stage_load_198,
};
StageDef g_ene_stage_def_199 = {
    g_ene_stage_spawns_199, NULL, NULL, NULL, NULL,
    0, ene_stage_load_199,
};
StageDef g_ene_stage_def_200 = {
    g_ene_stage_spawns_200, NULL, NULL, NULL, NULL,
    0, ene_stage_load_200,
};
StageDef g_ene_stage_def_300 = {
    g_ene_stage_spawns_300, NULL, g_objects_300_spawns, g_objects_300_cells, &g_objects_300_grid,
    WAVE_OBJECTS_300, ene_stage_load_300,
};
StageDef g_ene_stage_def_301 = {
    g_ene_stage_spawns_301, NULL, g_objects_301_spawns, g_objects_301_cells, &g_objects_301_grid,
    WAVE_OBJECTS_301, ene_stage_load_301,
};
StageDef g_ene_stage_def_302 = {
    g_ene_stage_spawns_302, NULL, g_objects_302_spawns, g_objects_302_cells, &g_objects_302_grid,
    WAVE_OBJECTS_302, ene_stage_load_302,
};
StageDef g_ene_stage_def_303 = {
    g_ene_stage_spawns_303, NULL, g_objects_303_spawns, g_objects_303_cells, &g_objects_303_grid,
    WAVE_OBJECTS_303, ene_stage_load_303,
};
StageDef g_ene_stage_def_304 = {
    g_ene_stage_spawns_304, NULL, g_objects_304_spawns, g_objects_304_cells, &g_objects_304_grid,
    WAVE_OBJECTS_304, ene_stage_load_304,
};
StageDef g_ene_stage_def_305 = {
    g_ene_stage_spawns_305, NULL, g_objects_305_spawns, g_objects_305_cells, &g_objects_305_grid,
    WAVE_OBJECTS_305, ene_stage_load_305,
};
StageDef g_ene_stage_def_306 = {
    g_ene_stage_spawns_306, NULL, g_objects_306_spawns, g_objects_306_cells, &g_objects_306_grid,
    WAVE_OBJECTS_306, ene_stage_load_306,
};
StageDef g_ene_stage_def_307 = {
    g_ene_stage_spawns_307, NULL, g_objects_307_spawns, g_objects_307_cells, &g_objects_307_grid,
    WAVE_OBJECTS_307, ene_stage_load_307,
};
StageDef g_ene_stage_def_308 = {
    g_ene_stage_spawns_308, NULL, g_objects_308_spawns, g_objects_308_cells, &g_objects_308_grid,
    WAVE_OBJECTS_308, ene_stage_load_308,
};
StageDef g_ene_stage_def_309 = {
    g_ene_stage_spawns_309, NULL, g_objects_309_spawns, g_objects_309_cells, &g_objects_309_grid,
    WAVE_OBJECTS_309, ene_stage_load_309,
};
StageDef g_ene_stage_def_310 = {
    g_ene_stage_spawns_310, NULL, g_objects_310_spawns, g_objects_310_cells, &g_objects_310_grid,
    WAVE_OBJECTS_310, ene_stage_load_310,
};
StageDef g_ene_stage_def_311 = {
    g_ene_stage_spawns_311, NULL, g_objects_311_spawns, g_objects_311_cells, &g_objects_311_grid,
    WAVE_OBJECTS_311, ene_stage_load_311,
};
StageDef g_ene_stage_def_312 = {
    g_ene_stage_spawns_312, NULL, g_objects_312_spawns, g_objects_312_cells, &g_objects_312_grid,
    WAVE_OBJECTS_312, ene_stage_load_312,
};
StageDef g_ene_stage_def_313 = {
    g_ene_stage_spawns_313, NULL, g_objects_313_spawns, g_objects_313_cells, &g_objects_313_grid,
    WAVE_OBJECTS_313, ene_stage_load_313,
};
StageDef g_ene_stage_def_314 = {
    g_ene_stage_spawns_314, NULL, g_objects_314_spawns, g_objects_314_cells, &g_objects_314_grid,
    WAVE_OBJECTS_314, ene_stage_load_314,
};
StageDef g_ene_stage_def_315 = {
    g_ene_stage_spawns_315, NULL, g_objects_315_spawns, g_objects_315_cells, &g_objects_315_grid,
    WAVE_OBJECTS_315, ene_stage_load_315,
};
StageDef g_ene_stage_def_316 = {
    g_ene_stage_spawns_316, NULL, g_objects_316_spawns, g_objects_316_cells, &g_objects_316_grid,
    WAVE_OBJECTS_316, ene_stage_load_316,
};
StageDef g_ene_stage_def_317 = {
    g_ene_stage_spawns_317, NULL, g_objects_317_spawns, g_objects_317_cells, &g_objects_317_grid,
    WAVE_OBJECTS_317, ene_stage_load_317,
};
StageDef g_ene_stage_def_318 = {
    g_ene_stage_spawns_318, NULL, g_objects_318_spawns, g_objects_318_cells, &g_objects_318_grid,
    WAVE_OBJECTS_318, ene_stage_load_318,
};
StageDef g_ene_stage_def_319 = {
    g_ene_stage_spawns_319, NULL, g_objects_319_spawns, g_objects_319_cells, &g_objects_319_grid,
    WAVE_OBJECTS_319, ene_stage_load_319,
};
StageDef g_ene_stage_def_320 = {
    g_ene_stage_spawns_320, NULL, g_objects_320_spawns, g_objects_320_cells, &g_objects_320_grid,
    WAVE_OBJECTS_320, ene_stage_load_320,
};
StageDef g_ene_stage_def_321 = {
    g_ene_stage_spawns_321, NULL, g_objects_321_spawns, g_objects_321_cells, &g_objects_321_grid,
    WAVE_OBJECTS_321, ene_stage_load_321,
};
StageDef g_ene_stage_def_322 = {
    g_ene_stage_spawns_322, NULL, g_objects_322_spawns, g_objects_322_cells, &g_objects_322_grid,
    WAVE_OBJECTS_322, ene_stage_load_322,
};
StageDef g_ene_stage_def_323 = {
    g_ene_stage_spawns_323, NULL, g_objects_323_spawns, g_objects_323_cells, &g_objects_323_grid,
    WAVE_OBJECTS_323, ene_stage_load_323,
};
StageDef g_ene_stage_def_324 = {
    g_ene_stage_spawns_324, NULL, g_objects_324_spawns, g_objects_324_cells, &g_objects_324_grid,
    WAVE_OBJECTS_324, ene_stage_load_324,
};
StageDef g_ene_stage_def_325 = {
    g_ene_stage_spawns_325, NULL, g_objects_325_spawns, g_objects_325_cells, &g_objects_325_grid,
    WAVE_OBJECTS_325, ene_stage_load_325,
};
StageDef g_ene_stage_def_326 = {
    g_ene_stage_spawns_326, NULL, g_objects_326_spawns, g_objects_326_cells, &g_objects_326_grid,
    WAVE_OBJECTS_326, ene_stage_load_326,
};
StageDef g_ene_stage_def_327 = {
    g_ene_stage_spawns_327, NULL, g_objects_327_spawns, g_objects_327_cells, &g_objects_327_grid,
    WAVE_OBJECTS_327, ene_stage_load_327,
};
StageDef g_ene_stage_def_328 = {
    g_ene_stage_spawns_328, NULL, g_objects_328_spawns, g_objects_328_cells, &g_objects_328_grid,
    WAVE_OBJECTS_328, ene_stage_load_328,
};
StageDef g_ene_stage_def_329 = {
    g_ene_stage_spawns_329, NULL, g_objects_329_spawns, g_objects_329_cells, &g_objects_329_grid,
    WAVE_OBJECTS_329, ene_stage_load_329,
};
StageDef g_ene_stage_def_330 = {
    g_ene_stage_spawns_330, NULL, g_objects_330_spawns, g_objects_330_cells, &g_objects_330_grid,
    WAVE_OBJECTS_330, ene_stage_load_330,
};
StageDef g_ene_stage_def_331 = {
    g_ene_stage_spawns_331, NULL, g_objects_331_spawns, g_objects_331_cells, &g_objects_331_grid,
    WAVE_OBJECTS_331, ene_stage_load_331,
};
StageDef g_ene_stage_def_332 = {
    g_ene_stage_spawns_332, NULL, g_objects_332_spawns, g_objects_332_cells, &g_objects_332_grid,
    WAVE_OBJECTS_332, ene_stage_load_332,
};
StageDef g_ene_stage_def_333 = {
    g_ene_stage_spawns_333, NULL, g_objects_333_spawns, g_objects_333_cells, &g_objects_333_grid,
    WAVE_OBJECTS_333, ene_stage_load_333,
};
StageDef g_ene_stage_def_334 = {
    g_ene_stage_spawns_334, NULL, g_objects_334_spawns, g_objects_334_cells, &g_objects_334_grid,
    WAVE_OBJECTS_334, ene_stage_load_334,
};
StageDef g_ene_stage_def_335 = {
    g_ene_stage_spawns_335, NULL, g_objects_335_spawns, g_objects_335_cells, &g_objects_335_grid,
    WAVE_OBJECTS_335, ene_stage_load_335,
};
StageDef g_ene_stage_def_336 = {
    g_ene_stage_spawns_336, NULL, g_objects_336_spawns, g_objects_336_cells, &g_objects_336_grid,
    WAVE_OBJECTS_336, ene_stage_load_336,
};
StageDef g_ene_stage_def_337 = {
    g_ene_stage_spawns_337, NULL, g_objects_337_spawns, g_objects_337_cells, &g_objects_337_grid,
    WAVE_OBJECTS_337, ene_stage_load_337,
};
StageDef g_ene_stage_def_338 = {
    g_ene_stage_spawns_338, NULL, g_objects_338_spawns, g_objects_338_cells, &g_objects_338_grid,
    WAVE_OBJECTS_338, ene_stage_load_338,
};
StageDef g_ene_stage_def_339 = {
    g_ene_stage_spawns_339, NULL, g_objects_339_spawns, g_objects_339_cells, &g_objects_339_grid,
    WAVE_OBJECTS_339, ene_stage_load_339,
};
StageDef g_ene_stage_def_340 = {
    g_ene_stage_spawns_340, NULL, g_objects_340_spawns, g_objects_340_cells, &g_objects_340_grid,
    WAVE_OBJECTS_340, ene_stage_load_340,
};
StageDef g_ene_stage_def_341 = {
    g_ene_stage_spawns_341, NULL, g_objects_341_spawns, g_objects_341_cells, &g_objects_341_grid,
    WAVE_OBJECTS_341, ene_stage_load_341,
};
StageDef g_ene_stage_def_342 = {
    g_ene_stage_spawns_342, NULL, g_objects_342_spawns, g_objects_342_cells, &g_objects_342_grid,
    WAVE_OBJECTS_342, ene_stage_load_342,
};
StageDef g_ene_stage_def_343 = {
    g_ene_stage_spawns_343, NULL, g_objects_343_spawns, g_objects_343_cells, &g_objects_343_grid,
    WAVE_OBJECTS_343, ene_stage_load_343,
};
StageDef g_ene_stage_def_344 = {
    g_ene_stage_spawns_344, NULL, g_objects_344_spawns, g_objects_344_cells, &g_objects_344_grid,
    WAVE_OBJECTS_344, ene_stage_load_344,
};
StageDef g_ene_stage_def_345 = {
    g_ene_stage_spawns_345, NULL, g_objects_345_spawns, g_objects_345_cells, &g_objects_345_grid,
    WAVE_OBJECTS_345, ene_stage_load_345,
};
StageDef g_ene_stage_def_346 = {
    g_ene_stage_spawns_346, NULL, g_objects_346_spawns, g_objects_346_cells, &g_objects_346_grid,
    WAVE_OBJECTS_346, ene_stage_load_346,
};
StageDef g_ene_stage_def_347 = {
    g_ene_stage_spawns_347, NULL, g_objects_347_spawns, g_objects_347_cells, &g_objects_347_grid,
    WAVE_OBJECTS_347, ene_stage_load_347,
};
StageDef g_ene_stage_def_348 = {
    g_ene_stage_spawns_348, NULL, g_objects_348_spawns, g_objects_348_cells, &g_objects_348_grid,
    WAVE_OBJECTS_348, ene_stage_load_348,
};
StageDef g_ene_stage_def_350 = {
    g_ene_stage_spawns_350, NULL, g_objects_350_spawns, g_objects_350_cells, &g_objects_350_grid,
    WAVE_OBJECTS_350, ene_stage_load_350,
};
StageDef g_ene_stage_def_351 = {
    g_ene_stage_spawns_351, NULL, g_objects_351_spawns, g_objects_351_cells, &g_objects_351_grid,
    WAVE_OBJECTS_351, ene_stage_load_351,
};
StageDef g_ene_stage_def_352 = {
    g_ene_stage_spawns_352, NULL, g_objects_352_spawns, g_objects_352_cells, &g_objects_352_grid,
    WAVE_OBJECTS_352, ene_stage_load_352,
};
StageDef g_ene_stage_def_353 = {
    g_ene_stage_spawns_353, NULL, g_objects_353_spawns, g_objects_353_cells, &g_objects_353_grid,
    WAVE_OBJECTS_353, ene_stage_load_353,
};
StageDef g_ene_stage_def_354 = {
    g_ene_stage_spawns_354, NULL, g_objects_354_spawns, g_objects_354_cells, &g_objects_354_grid,
    WAVE_OBJECTS_354, ene_stage_load_354,
};
StageDef g_ene_stage_def_355 = {
    g_ene_stage_spawns_355, NULL, g_objects_355_spawns, g_objects_355_cells, &g_objects_355_grid,
    WAVE_OBJECTS_355, ene_stage_load_355,
};
StageDef g_ene_stage_def_356 = {
    g_ene_stage_spawns_356, NULL, g_objects_356_spawns, g_objects_356_cells, &g_objects_356_grid,
    WAVE_OBJECTS_356, ene_stage_load_356,
};
StageDef g_ene_stage_def_357 = {
    g_ene_stage_spawns_357, NULL, g_objects_357_spawns, g_objects_357_cells, &g_objects_357_grid,
    WAVE_OBJECTS_357, ene_stage_load_357,
};
StageDef g_ene_stage_def_358 = {
    g_ene_stage_spawns_358, NULL, g_objects_358_spawns, g_objects_358_cells, &g_objects_358_grid,
    WAVE_OBJECTS_358, ene_stage_load_358,
};
StageDef g_ene_stage_def_359 = {
    g_ene_stage_spawns_359, NULL, g_objects_359_spawns, g_objects_359_cells, &g_objects_359_grid,
    WAVE_OBJECTS_359, ene_stage_load_359,
};
StageDef g_ene_stage_def_360 = {
    g_ene_stage_spawns_360, NULL, g_objects_360_spawns, g_objects_360_cells, &g_objects_360_grid,
    WAVE_OBJECTS_360, ene_stage_load_360,
};
StageDef g_ene_stage_def_361 = {
    g_ene_stage_spawns_361, NULL, g_objects_361_spawns, g_objects_361_cells, &g_objects_361_grid,
    WAVE_OBJECTS_361, ene_stage_load_361,
};
StageDef g_ene_stage_def_362 = {
    g_ene_stage_spawns_362, NULL, g_objects_362_spawns, g_objects_362_cells, &g_objects_362_grid,
    WAVE_OBJECTS_362, ene_stage_load_362,
};
StageDef g_ene_stage_def_363 = {
    g_ene_stage_spawns_363, NULL, g_objects_363_spawns, g_objects_363_cells, &g_objects_363_grid,
    WAVE_OBJECTS_363, ene_stage_load_363,
};
StageDef g_ene_stage_def_364 = {
    g_ene_stage_spawns_364, NULL, g_objects_364_spawns, g_objects_364_cells, &g_objects_364_grid,
    WAVE_OBJECTS_364, ene_stage_load_364,
};
StageDef g_ene_stage_def_365 = {
    g_ene_stage_spawns_365, NULL, g_objects_365_spawns, g_objects_365_cells, &g_objects_365_grid,
    WAVE_OBJECTS_365, ene_stage_load_365,
};
StageDef g_ene_stage_def_366 = {
    g_ene_stage_spawns_366, NULL, g_objects_366_spawns, g_objects_366_cells, &g_objects_366_grid,
    WAVE_OBJECTS_366, ene_stage_load_366,
};
StageDef g_ene_stage_def_367 = {
    g_ene_stage_spawns_367, NULL, g_objects_367_spawns, g_objects_367_cells, &g_objects_367_grid,
    WAVE_OBJECTS_367, ene_stage_load_367,
};
StageDef g_ene_stage_def_368 = {
    g_ene_stage_spawns_368, NULL, g_objects_368_spawns, g_objects_368_cells, &g_objects_368_grid,
    WAVE_OBJECTS_368, ene_stage_load_368,
};
StageDef g_ene_stage_def_369 = {
    g_ene_stage_spawns_369, NULL, g_objects_369_spawns, g_objects_369_cells, &g_objects_369_grid,
    WAVE_OBJECTS_369, ene_stage_load_369,
};
StageDef g_ene_stage_def_370 = {
    g_ene_stage_spawns_370, NULL, g_objects_370_spawns, g_objects_370_cells, &g_objects_370_grid,
    WAVE_OBJECTS_370, ene_stage_load_370,
};
StageDef g_ene_stage_def_371 = {
    g_ene_stage_spawns_371, NULL, g_objects_371_spawns, g_objects_371_cells, &g_objects_371_grid,
    WAVE_OBJECTS_371, ene_stage_load_371,
};
StageDef g_ene_stage_def_372 = {
    g_ene_stage_spawns_372, NULL, g_objects_372_spawns, g_objects_372_cells, &g_objects_372_grid,
    WAVE_OBJECTS_372, ene_stage_load_372,
};
StageDef g_ene_stage_def_373 = {
    g_ene_stage_spawns_373, NULL, g_objects_373_spawns, g_objects_373_cells, &g_objects_373_grid,
    WAVE_OBJECTS_373, ene_stage_load_373,
};
StageDef g_ene_stage_def_374 = {
    g_ene_stage_spawns_374, NULL, g_objects_374_spawns, g_objects_374_cells, &g_objects_374_grid,
    WAVE_OBJECTS_374, ene_stage_load_374,
};
StageDef g_ene_stage_def_375 = {
    g_ene_stage_spawns_375, NULL, g_objects_375_spawns, g_objects_375_cells, &g_objects_375_grid,
    WAVE_OBJECTS_375, ene_stage_load_375,
};
StageDef g_ene_stage_def_376 = {
    g_ene_stage_spawns_376, NULL, g_objects_376_spawns, g_objects_376_cells, &g_objects_376_grid,
    WAVE_OBJECTS_376, ene_stage_load_376,
};
StageDef g_ene_stage_def_377 = {
    g_ene_stage_spawns_377, NULL, g_objects_377_spawns, g_objects_377_cells, &g_objects_377_grid,
    WAVE_OBJECTS_377, ene_stage_load_377,
};
StageDef g_ene_stage_def_378 = {
    g_ene_stage_spawns_378, NULL, g_objects_378_spawns, g_objects_378_cells, &g_objects_378_grid,
    WAVE_OBJECTS_378, ene_stage_load_378,
};
StageDef g_ene_stage_def_379 = {
    g_ene_stage_spawns_379, NULL, g_objects_379_spawns, g_objects_379_cells, &g_objects_379_grid,
    WAVE_OBJECTS_379, ene_stage_load_379,
};
StageDef g_ene_stage_def_380 = {
    g_ene_stage_spawns_380, NULL, g_objects_380_spawns, g_objects_380_cells, &g_objects_380_grid,
    WAVE_OBJECTS_380, ene_stage_load_380,
};
StageDef g_ene_stage_def_381 = {
    g_ene_stage_spawns_381, NULL, g_objects_381_spawns, g_objects_381_cells, &g_objects_381_grid,
    WAVE_OBJECTS_381, ene_stage_load_381,
};
StageDef g_ene_stage_def_382 = {
    g_ene_stage_spawns_382, NULL, g_objects_382_spawns, g_objects_382_cells, &g_objects_382_grid,
    WAVE_OBJECTS_382, ene_stage_load_382,
};
StageDef g_ene_stage_def_383 = {
    g_ene_stage_spawns_383, NULL, g_objects_383_spawns, g_objects_383_cells, &g_objects_383_grid,
    WAVE_OBJECTS_383, ene_stage_load_383,
};
StageDef g_ene_stage_def_384 = {
    g_ene_stage_spawns_384, NULL, g_objects_384_spawns, g_objects_384_cells, &g_objects_384_grid,
    WAVE_OBJECTS_384, ene_stage_load_384,
};
StageDef g_ene_stage_def_385 = {
    g_ene_stage_spawns_385, NULL, g_objects_385_spawns, g_objects_385_cells, &g_objects_385_grid,
    WAVE_OBJECTS_385, ene_stage_load_385,
};
StageDef g_ene_stage_def_386 = {
    g_ene_stage_spawns_386, NULL, g_objects_386_spawns, g_objects_386_cells, &g_objects_386_grid,
    WAVE_OBJECTS_386, ene_stage_load_386,
};
StageDef g_ene_stage_def_387 = {
    g_ene_stage_spawns_387, NULL, g_objects_387_spawns, g_objects_387_cells, &g_objects_387_grid,
    WAVE_OBJECTS_387, ene_stage_load_387,
};
StageDef g_ene_stage_def_388 = {
    g_ene_stage_spawns_388, NULL, g_objects_388_spawns, g_objects_388_cells, &g_objects_388_grid,
    WAVE_OBJECTS_388, ene_stage_load_388,
};
StageDef g_ene_stage_def_389 = {
    g_ene_stage_spawns_389, NULL, g_objects_389_spawns, g_objects_389_cells, &g_objects_389_grid,
    WAVE_OBJECTS_389, ene_stage_load_389,
};
StageDef g_ene_stage_def_400 = {
    g_ene_stage_spawns_400, NULL, g_objects_400_spawns, g_objects_400_cells, &g_objects_400_grid,
    WAVE_OBJECTS_400, ene_stage_load_400,
};
StageDef g_ene_stage_def_401 = {
    g_ene_stage_spawns_401, NULL, g_objects_401_spawns, g_objects_401_cells, &g_objects_401_grid,
    WAVE_OBJECTS_401, ene_stage_load_401,
};
StageDef g_ene_stage_def_402 = {
    g_ene_stage_spawns_402, NULL, g_objects_402_spawns, g_objects_402_cells, &g_objects_402_grid,
    WAVE_OBJECTS_402, ene_stage_load_402,
};
StageDef g_ene_stage_def_403 = {
    g_ene_stage_spawns_403, NULL, g_objects_403_spawns, g_objects_403_cells, &g_objects_403_grid,
    WAVE_OBJECTS_403, ene_stage_load_403,
};
StageDef g_ene_stage_def_404 = {
    g_ene_stage_spawns_404, NULL, g_objects_404_spawns, g_objects_404_cells, &g_objects_404_grid,
    WAVE_OBJECTS_404, ene_stage_load_404,
};
StageDef g_ene_stage_def_405 = {
    g_ene_stage_spawns_405, NULL, g_objects_405_spawns, g_objects_405_cells, &g_objects_405_grid,
    WAVE_OBJECTS_405, ene_stage_load_405,
};
StageDef g_ene_stage_def_406 = {
    g_ene_stage_spawns_406, NULL, g_objects_406_spawns, g_objects_406_cells, &g_objects_406_grid,
    WAVE_OBJECTS_406, ene_stage_load_406,
};
StageDef g_ene_stage_def_407 = {
    g_ene_stage_spawns_407, NULL, g_objects_407_spawns, g_objects_407_cells, &g_objects_407_grid,
    WAVE_OBJECTS_407, ene_stage_load_407,
};
StageDef g_ene_stage_def_408 = {
    g_ene_stage_spawns_408, NULL, g_objects_408_spawns, g_objects_408_cells, &g_objects_408_grid,
    WAVE_OBJECTS_408, ene_stage_load_408,
};
StageDef g_ene_stage_def_409 = {
    g_ene_stage_spawns_409, NULL, g_objects_409_spawns, g_objects_409_cells, &g_objects_409_grid,
    WAVE_OBJECTS_409, ene_stage_load_409,
};
StageDef g_ene_stage_def_410 = {
    g_ene_stage_spawns_410, NULL, g_objects_410_spawns, g_objects_410_cells, &g_objects_410_grid,
    WAVE_OBJECTS_410, ene_stage_load_410,
};
StageDef g_ene_stage_def_411 = {
    g_ene_stage_spawns_411, NULL, g_objects_411_spawns, g_objects_411_cells, &g_objects_411_grid,
    WAVE_OBJECTS_411, ene_stage_load_411,
};
StageDef g_ene_stage_def_412 = {
    g_ene_stage_spawns_412, NULL, g_objects_412_spawns, g_objects_412_cells, &g_objects_412_grid,
    WAVE_OBJECTS_412, ene_stage_load_412,
};
StageDef g_ene_stage_def_413 = {
    g_ene_stage_spawns_413, NULL, g_objects_413_spawns, g_objects_413_cells, &g_objects_413_grid,
    WAVE_OBJECTS_413, ene_stage_load_413,
};
StageDef g_ene_stage_def_414 = {
    g_ene_stage_spawns_414, NULL, g_objects_414_spawns, g_objects_414_cells, &g_objects_414_grid,
    WAVE_OBJECTS_414, ene_stage_load_414,
};
StageDef g_ene_stage_def_415 = {
    g_ene_stage_spawns_415, NULL, g_objects_415_spawns, g_objects_415_cells, &g_objects_415_grid,
    WAVE_OBJECTS_415, ene_stage_load_415,
};
StageDef g_ene_stage_def_416 = {
    g_ene_stage_spawns_416, NULL, g_objects_416_spawns, g_objects_416_cells, &g_objects_416_grid,
    WAVE_OBJECTS_416, ene_stage_load_416,
};
StageDef g_ene_stage_def_417 = {
    g_ene_stage_spawns_417, NULL, g_objects_417_spawns, g_objects_417_cells, &g_objects_417_grid,
    WAVE_OBJECTS_417, ene_stage_load_417,
};
StageDef g_ene_stage_def_418 = {
    g_ene_stage_spawns_418, NULL, g_objects_418_spawns, g_objects_418_cells, &g_objects_418_grid,
    WAVE_OBJECTS_418, ene_stage_load_418,
};
StageDef g_ene_stage_def_419 = {
    g_ene_stage_spawns_419, NULL, g_objects_419_spawns, g_objects_419_cells, &g_objects_419_grid,
    WAVE_OBJECTS_419, ene_stage_load_419,
};
StageDef g_ene_stage_def_420 = {
    g_ene_stage_spawns_420, NULL, g_objects_420_spawns, g_objects_420_cells, &g_objects_420_grid,
    WAVE_OBJECTS_420, ene_stage_load_420,
};
StageDef g_ene_stage_def_421 = {
    g_ene_stage_spawns_421, NULL, g_objects_421_spawns, g_objects_421_cells, &g_objects_421_grid,
    WAVE_OBJECTS_421, ene_stage_load_421,
};
StageDef g_ene_stage_def_422 = {
    g_ene_stage_spawns_422, NULL, g_objects_422_spawns, g_objects_422_cells, &g_objects_422_grid,
    WAVE_OBJECTS_422, ene_stage_load_422,
};
StageDef g_ene_stage_def_423 = {
    g_ene_stage_spawns_423, NULL, g_objects_423_spawns, g_objects_423_cells, &g_objects_423_grid,
    WAVE_OBJECTS_423, ene_stage_load_423,
};
StageDef g_ene_stage_def_424 = {
    g_ene_stage_spawns_424, NULL, g_objects_424_spawns, g_objects_424_cells, &g_objects_424_grid,
    WAVE_OBJECTS_424, ene_stage_load_424,
};
StageDef g_ene_stage_def_425 = {
    g_ene_stage_spawns_425, NULL, g_objects_425_spawns, g_objects_425_cells, &g_objects_425_grid,
    WAVE_OBJECTS_425, ene_stage_load_425,
};
StageDef g_ene_stage_def_426 = {
    g_ene_stage_spawns_426, NULL, g_objects_426_spawns, g_objects_426_cells, &g_objects_426_grid,
    WAVE_OBJECTS_426, ene_stage_load_426,
};
StageDef g_ene_stage_def_427 = {
    g_ene_stage_spawns_427, NULL, g_objects_427_spawns, g_objects_427_cells, &g_objects_427_grid,
    WAVE_OBJECTS_427, ene_stage_load_427,
};
StageDef g_ene_stage_def_428 = {
    g_ene_stage_spawns_428, NULL, g_objects_428_spawns, g_objects_428_cells, &g_objects_428_grid,
    WAVE_OBJECTS_428, ene_stage_load_428,
};
StageDef g_ene_stage_def_429 = {
    g_ene_stage_spawns_429, NULL, g_objects_429_spawns, g_objects_429_cells, &g_objects_429_grid,
    WAVE_OBJECTS_429, ene_stage_load_429,
};
StageDef g_ene_stage_def_430 = {
    g_ene_stage_spawns_430, NULL, g_objects_430_spawns, g_objects_430_cells, &g_objects_430_grid,
    WAVE_OBJECTS_430, ene_stage_load_430,
};
StageDef g_ene_stage_def_431 = {
    g_ene_stage_spawns_431, NULL, g_objects_431_spawns, g_objects_431_cells, &g_objects_431_grid,
    WAVE_OBJECTS_431, ene_stage_load_431,
};
StageDef g_ene_stage_def_432 = {
    g_ene_stage_spawns_432, NULL, g_objects_432_spawns, g_objects_432_cells, &g_objects_432_grid,
    WAVE_OBJECTS_432, ene_stage_load_432,
};
StageDef g_ene_stage_def_433 = {
    g_ene_stage_spawns_433, NULL, g_objects_433_spawns, g_objects_433_cells, &g_objects_433_grid,
    WAVE_OBJECTS_433, ene_stage_load_433,
};
StageDef g_ene_stage_def_434 = {
    g_ene_stage_spawns_434, NULL, g_objects_434_spawns, g_objects_434_cells, &g_objects_434_grid,
    WAVE_OBJECTS_434, ene_stage_load_434,
};
StageDef g_ene_stage_def_435 = {
    g_ene_stage_spawns_435, NULL, g_objects_435_spawns, g_objects_435_cells, &g_objects_435_grid,
    WAVE_OBJECTS_435, ene_stage_load_435,
};
StageDef g_ene_stage_def_436 = {
    g_ene_stage_spawns_436, NULL, g_objects_436_spawns, g_objects_436_cells, &g_objects_436_grid,
    WAVE_OBJECTS_436, ene_stage_load_436,
};
StageDef g_ene_stage_def_437 = {
    g_ene_stage_spawns_437, NULL, g_objects_437_spawns, g_objects_437_cells, &g_objects_437_grid,
    WAVE_OBJECTS_437, ene_stage_load_437,
};
StageDef g_ene_stage_def_438 = {
    g_ene_stage_spawns_438, NULL, g_objects_438_spawns, g_objects_438_cells, &g_objects_438_grid,
    WAVE_OBJECTS_438, ene_stage_load_438,
};
StageDef g_ene_stage_def_439 = {
    g_ene_stage_spawns_439, NULL, g_objects_439_spawns, g_objects_439_cells, &g_objects_439_grid,
    WAVE_OBJECTS_439, ene_stage_load_439,
};
StageDef g_ene_stage_def_440 = {
    g_ene_stage_spawns_440, NULL, g_objects_440_spawns, g_objects_440_cells, &g_objects_440_grid,
    WAVE_OBJECTS_440, ene_stage_load_440,
};
StageDef g_ene_stage_def_441 = {
    g_ene_stage_spawns_441, NULL, g_objects_441_spawns, g_objects_441_cells, &g_objects_441_grid,
    WAVE_OBJECTS_441, ene_stage_load_441,
};
StageDef g_ene_stage_def_442 = {
    g_ene_stage_spawns_442, NULL, g_objects_442_spawns, g_objects_442_cells, &g_objects_442_grid,
    WAVE_OBJECTS_442, ene_stage_load_442,
};
StageDef g_ene_stage_def_443 = {
    g_ene_stage_spawns_443, NULL, g_objects_443_spawns, g_objects_443_cells, &g_objects_443_grid,
    WAVE_OBJECTS_443, ene_stage_load_443,
};
StageDef g_ene_stage_def_444 = {
    g_ene_stage_spawns_444, NULL, g_objects_444_spawns, g_objects_444_cells, &g_objects_444_grid,
    WAVE_OBJECTS_444, ene_stage_load_444,
};
StageDef g_ene_stage_def_445 = {
    g_ene_stage_spawns_445, NULL, g_objects_445_spawns, g_objects_445_cells, &g_objects_445_grid,
    WAVE_OBJECTS_445, ene_stage_load_445,
};
StageDef g_ene_stage_def_446 = {
    g_ene_stage_spawns_446, NULL, g_objects_446_spawns, g_objects_446_cells, &g_objects_446_grid,
    WAVE_OBJECTS_446, ene_stage_load_446,
};
StageDef g_ene_stage_def_447 = {
    g_ene_stage_spawns_447, NULL, g_objects_447_spawns, g_objects_447_cells, &g_objects_447_grid,
    WAVE_OBJECTS_447, ene_stage_load_447,
};
StageDef g_ene_stage_def_448 = {
    g_ene_stage_spawns_448, NULL, g_objects_448_spawns, g_objects_448_cells, &g_objects_448_grid,
    WAVE_OBJECTS_448, ene_stage_load_448,
};
StageDef g_ene_stage_def_449 = {
    g_ene_stage_spawns_449, NULL, g_objects_449_spawns, g_objects_449_cells, &g_objects_449_grid,
    WAVE_OBJECTS_449, ene_stage_load_449,
};
StageDef g_ene_stage_def_450 = {
    g_ene_stage_spawns_450, NULL, g_objects_450_spawns, g_objects_450_cells, &g_objects_450_grid,
    WAVE_OBJECTS_450, ene_stage_load_450,
};
StageDef g_ene_stage_def_451 = {
    g_ene_stage_spawns_451, NULL, g_objects_451_spawns, g_objects_451_cells, &g_objects_451_grid,
    WAVE_OBJECTS_451, ene_stage_load_451,
};
StageDef g_ene_stage_def_452 = {
    g_ene_stage_spawns_452, NULL, g_objects_452_spawns, g_objects_452_cells, &g_objects_452_grid,
    WAVE_OBJECTS_452, ene_stage_load_452,
};
StageDef g_ene_stage_def_453 = {
    g_ene_stage_spawns_453, NULL, g_objects_453_spawns, g_objects_453_cells, &g_objects_453_grid,
    WAVE_OBJECTS_453, ene_stage_load_453,
};
StageDef g_ene_stage_def_454 = {
    g_ene_stage_spawns_454, NULL, g_objects_454_spawns, g_objects_454_cells, &g_objects_454_grid,
    WAVE_OBJECTS_454, ene_stage_load_454,
};
StageDef g_ene_stage_def_455 = {
    g_ene_stage_spawns_455, NULL, g_objects_455_spawns, g_objects_455_cells, &g_objects_455_grid,
    WAVE_OBJECTS_455, ene_stage_load_455,
};
StageDef g_ene_stage_def_456 = {
    g_ene_stage_spawns_456, NULL, g_objects_456_spawns, g_objects_456_cells, &g_objects_456_grid,
    WAVE_OBJECTS_456, ene_stage_load_456,
};
StageDef g_ene_stage_def_457 = {
    g_ene_stage_spawns_457, NULL, g_objects_457_spawns, g_objects_457_cells, &g_objects_457_grid,
    WAVE_OBJECTS_457, ene_stage_load_457,
};
StageDef g_ene_stage_def_458 = {
    g_ene_stage_spawns_458, NULL, g_objects_458_spawns, g_objects_458_cells, &g_objects_458_grid,
    WAVE_OBJECTS_458, ene_stage_load_458,
};
StageDef g_ene_stage_def_459 = {
    g_ene_stage_spawns_459, NULL, g_objects_459_spawns, g_objects_459_cells, &g_objects_459_grid,
    WAVE_OBJECTS_459, ene_stage_load_459,
};
StageDef g_ene_stage_def_460 = {
    g_ene_stage_spawns_460, NULL, g_objects_460_spawns, g_objects_460_cells, &g_objects_460_grid,
    WAVE_OBJECTS_460, ene_stage_load_460,
};
StageDef g_ene_stage_def_461 = {
    g_ene_stage_spawns_461, NULL, g_objects_461_spawns, g_objects_461_cells, &g_objects_461_grid,
    WAVE_OBJECTS_461, ene_stage_load_461,
};
StageDef g_ene_stage_def_462 = {
    g_ene_stage_spawns_462, NULL, g_objects_462_spawns, g_objects_462_cells, &g_objects_462_grid,
    WAVE_OBJECTS_462, ene_stage_load_462,
};
StageDef g_ene_stage_def_463 = {
    g_ene_stage_spawns_463, NULL, g_objects_463_spawns, g_objects_463_cells, &g_objects_463_grid,
    WAVE_OBJECTS_463, ene_stage_load_463,
};
StageDef g_ene_stage_def_464 = {
    g_ene_stage_spawns_464, NULL, g_objects_464_spawns, g_objects_464_cells, &g_objects_464_grid,
    WAVE_OBJECTS_464, ene_stage_load_464,
};
StageDef g_ene_stage_def_465 = {
    g_ene_stage_spawns_465, NULL, g_objects_465_spawns, g_objects_465_cells, &g_objects_465_grid,
    WAVE_OBJECTS_465, ene_stage_load_465,
};
StageDef g_ene_stage_def_466 = {
    g_ene_stage_spawns_466, NULL, g_objects_466_spawns, g_objects_466_cells, &g_objects_466_grid,
    WAVE_OBJECTS_466, ene_stage_load_466,
};
StageDef g_ene_stage_def_467 = {
    g_ene_stage_spawns_467, NULL, g_objects_467_spawns, g_objects_467_cells, &g_objects_467_grid,
    WAVE_OBJECTS_467, ene_stage_load_467,
};
StageDef g_ene_stage_def_468 = {
    g_ene_stage_spawns_468, NULL, g_objects_468_spawns, g_objects_468_cells, &g_objects_468_grid,
    WAVE_OBJECTS_468, ene_stage_load_468,
};
StageDef g_ene_stage_def_469 = {
    g_ene_stage_spawns_469, NULL, g_objects_469_spawns, g_objects_469_cells, &g_objects_469_grid,
    WAVE_OBJECTS_469, ene_stage_load_469,
};
StageDef g_ene_stage_def_470 = {
    g_ene_stage_spawns_470, NULL, g_objects_470_spawns, g_objects_470_cells, &g_objects_470_grid,
    WAVE_OBJECTS_470, ene_stage_load_470,
};
StageDef g_ene_stage_def_471 = {
    g_ene_stage_spawns_471, NULL, g_objects_471_spawns, g_objects_471_cells, &g_objects_471_grid,
    WAVE_OBJECTS_471, ene_stage_load_471,
};
StageDef g_ene_stage_def_472 = {
    g_ene_stage_spawns_472, NULL, g_objects_472_spawns, g_objects_472_cells, &g_objects_472_grid,
    WAVE_OBJECTS_472, ene_stage_load_472,
};
StageDef g_ene_stage_def_473 = {
    g_ene_stage_spawns_473, NULL, g_objects_473_spawns, g_objects_473_cells, &g_objects_473_grid,
    WAVE_OBJECTS_473, ene_stage_load_473,
};
StageDef g_ene_stage_def_474 = {
    g_ene_stage_spawns_474, NULL, g_objects_474_spawns, g_objects_474_cells, &g_objects_474_grid,
    WAVE_OBJECTS_474, ene_stage_load_474,
};
StageDef g_ene_stage_def_475 = {
    g_ene_stage_spawns_475, NULL, g_objects_475_spawns, g_objects_475_cells, &g_objects_475_grid,
    WAVE_OBJECTS_475, ene_stage_load_475,
};
StageDef g_ene_stage_def_476 = {
    g_ene_stage_spawns_476, NULL, g_objects_476_spawns, g_objects_476_cells, &g_objects_476_grid,
    WAVE_OBJECTS_476, ene_stage_load_476,
};
StageDef g_ene_stage_def_477 = {
    g_ene_stage_spawns_477, NULL, g_objects_477_spawns, g_objects_477_cells, &g_objects_477_grid,
    WAVE_OBJECTS_477, ene_stage_load_477,
};
StageDef g_ene_stage_def_478 = {
    g_ene_stage_spawns_478, NULL, g_objects_478_spawns, g_objects_478_cells, &g_objects_478_grid,
    WAVE_OBJECTS_478, ene_stage_load_478,
};
StageDef g_ene_stage_def_479 = {
    g_ene_stage_spawns_479, NULL, NULL, NULL, NULL,
    0, ene_stage_load_479,
};
StageDef g_ene_stage_def_480 = {
    g_ene_stage_spawns_480, NULL, g_objects_480_spawns, g_objects_480_cells, &g_objects_480_grid,
    WAVE_OBJECTS_480, ene_stage_load_480,
};
StageDef g_ene_stage_def_481 = {
    g_ene_stage_spawns_481, NULL, g_objects_481_spawns, g_objects_481_cells, &g_objects_481_grid,
    WAVE_OBJECTS_481, ene_stage_load_481,
};
StageDef g_ene_stage_def_482 = {
    g_ene_stage_spawns_482, NULL, g_objects_482_spawns, g_objects_482_cells, &g_objects_482_grid,
    WAVE_OBJECTS_482, ene_stage_load_482,
};
StageDef g_ene_stage_def_483 = {
    g_ene_stage_spawns_483, NULL, g_objects_483_spawns, g_objects_483_cells, &g_objects_483_grid,
    WAVE_OBJECTS_483, ene_stage_load_483,
};

StageDef *g_ene_stage_defs[800] = {
    &g_ene_stage_def_0,
    &g_ene_stage_def_1,
    &g_ene_stage_def_2,
    &g_ene_stage_def_3,
    &g_ene_stage_def_4,
    &g_ene_stage_def_5,
    &g_ene_stage_def_6,
    &g_ene_stage_def_7,
    &g_ene_stage_def_8,
    &g_ene_stage_def_9,
    &g_ene_stage_def_10,
    &g_ene_stage_def_11,
    &g_ene_stage_def_12,
    &g_ene_stage_def_13,
    &g_ene_stage_def_14,
    &g_ene_stage_def_15,
    &g_ene_stage_def_16,
    &g_ene_stage_def_17,
    &g_ene_stage_def_18,
    &g_ene_stage_def_19,
    &g_ene_stage_def_20,
    &g_ene_stage_def_21,
    &g_ene_stage_def_22,
    &g_ene_stage_def_23,
    &g_ene_stage_def_24,
    &g_ene_stage_def_25,
    &g_ene_stage_def_26,
    &g_ene_stage_def_27,
    &g_ene_stage_def_28,
    &g_ene_stage_def_29,
    &g_ene_stage_def_30,
    &g_ene_stage_def_31,
    &g_ene_stage_def_32,
    &g_ene_stage_def_33,
    &g_ene_stage_def_34,
    &g_ene_stage_def_35,
    &g_ene_stage_def_36,
    &g_ene_stage_def_37,
    &g_ene_stage_def_38,
    &g_ene_stage_def_39,
    &g_ene_stage_def_40,
    &g_ene_stage_def_41,
    &g_ene_stage_def_42,
    &g_ene_stage_def_43,
    &g_ene_stage_def_44,
    &g_ene_stage_def_45,
    &g_ene_stage_def_46,
    &g_ene_stage_def_47,
    &g_ene_stage_def_48,
    &g_ene_stage_def_49,
    &g_ene_stage_def_50,
    &g_ene_stage_def_51,
    &g_ene_stage_def_52,
    &g_ene_stage_def_53,
    &g_ene_stage_def_54,
    &g_ene_stage_def_55,
    &g_ene_stage_def_56,
    &g_ene_stage_def_57,
    &g_ene_stage_def_58,
    &g_ene_stage_def_59,
    &g_ene_stage_def_60,
    &g_ene_stage_def_61,
    &g_ene_stage_def_62,
    &g_ene_stage_def_63,
    &g_ene_stage_def_64,
    &g_ene_stage_def_65,
    &g_ene_stage_def_66,
    &g_ene_stage_def_67,
    &g_ene_stage_def_68,
    &g_ene_stage_def_69,
    &g_ene_stage_def_70,
    &g_ene_stage_def_71,
    &g_ene_stage_def_72,
    &g_ene_stage_def_73,
    &g_ene_stage_def_74,
    &g_ene_stage_def_75,
    &g_ene_stage_def_76,
    &g_ene_stage_def_77,
    &g_ene_stage_def_78,
    &g_ene_stage_def_79,
    &g_ene_stage_def_80,
    &g_ene_stage_def_81,
    &g_ene_stage_def_82,
    &g_ene_stage_def_83,
    &g_ene_stage_def_84,
    &g_ene_stage_def_85,
    &g_ene_stage_def_86,
    &g_ene_stage_def_87,
    &g_ene_stage_def_88,
    &g_ene_stage_def_89,
    &g_ene_stage_def_90,
    &g_ene_stage_def_91,
    &g_ene_stage_def_92,
    &g_ene_stage_def_93,
    &g_ene_stage_def_94,
    &g_ene_stage_def_95,
    &g_ene_stage_def_96,
    &g_ene_stage_def_97,
    &g_ene_stage_def_98,
    &g_ene_stage_def_99,
    &g_ene_stage_def_100,
    &g_ene_stage_def_101,
    &g_ene_stage_def_102,
    &g_ene_stage_def_103,
    &g_ene_stage_def_104,
    &g_ene_stage_def_105,
    &g_ene_stage_def_106,
    &g_ene_stage_def_107,
    &g_ene_stage_def_108,
    &g_ene_stage_def_109,
    &g_ene_stage_def_110,
    &g_ene_stage_def_111,
    &g_ene_stage_def_112,
    &g_ene_stage_def_113,
    &g_ene_stage_def_114,
    &g_ene_stage_def_115,
    &g_ene_stage_def_116,
    &g_ene_stage_def_117,
    &g_ene_stage_def_118,
    &g_ene_stage_def_119,
    &g_ene_stage_def_120,
    &g_ene_stage_def_121,
    &g_ene_stage_def_122,
    &g_ene_stage_def_123,
    &g_ene_stage_def_124,
    &g_ene_stage_def_125,
    &g_ene_stage_def_126,
    &g_ene_stage_def_127,
    &g_ene_stage_def_128,
    &g_ene_stage_def_129,
    &g_ene_stage_def_130,
    &g_ene_stage_def_131,
    &g_ene_stage_def_132,
    &g_ene_stage_def_133,
    &g_ene_stage_def_134,
    &g_ene_stage_def_135,
    &g_ene_stage_def_136,
    &g_ene_stage_def_137,
    &g_ene_stage_def_138,
    &g_ene_stage_def_139,
    &g_ene_stage_def_140,
    &g_ene_stage_def_141,
    &g_ene_stage_def_142,
    &g_ene_stage_def_143,
    &g_ene_stage_def_144,
    &g_ene_stage_def_145,
    &g_ene_stage_def_146,
    &g_ene_stage_def_147,
    &g_ene_stage_def_148,
    &g_ene_stage_def_149,
    &g_ene_stage_def_150,
    &g_ene_stage_def_151,
    &g_ene_stage_def_152,
    &g_ene_stage_def_153,
    &g_ene_stage_def_154,
    &g_ene_stage_def_155,
    &g_ene_stage_def_156,
    &g_ene_stage_def_157,
    &g_ene_stage_def_158,
    &g_ene_stage_def_159,
    &g_ene_stage_def_160,
    &g_ene_stage_def_161,
    &g_ene_stage_def_162,
    &g_ene_stage_def_163,
    &g_ene_stage_def_164,
    &g_ene_stage_def_165,
    &g_ene_stage_def_166,
    &g_ene_stage_def_167,
    &g_ene_stage_def_168,
    &g_ene_stage_def_169,
    &g_ene_stage_def_170,
    &g_ene_stage_def_171,
    &g_ene_stage_def_172,
    &g_ene_stage_def_173,
    &g_ene_stage_def_174,
    &g_ene_stage_def_175,
    &g_ene_stage_def_176,
    &g_ene_stage_def_177,
    &g_ene_stage_def_178,
    &g_ene_stage_def_179,
    &g_ene_stage_def_180,
    &g_ene_stage_def_181,
    &g_ene_stage_def_182,
    &g_ene_stage_def_183,
    &g_ene_stage_def_184,
    &g_ene_stage_def_185,
    &g_ene_stage_def_186,
    &g_ene_stage_def_187,
    &g_ene_stage_def_188,
    &g_ene_stage_def_189,
    &g_ene_stage_def_190,
    &g_ene_stage_def_191,
    &g_ene_stage_def_192,
    &g_ene_stage_def_193,
    &g_ene_stage_def_194,
    &g_ene_stage_def_195,
    &g_ene_stage_def_196,
    &g_ene_stage_def_197,
    &g_ene_stage_def_198,
    &g_ene_stage_def_199,
    &g_ene_stage_def_200,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_stage_def_300,
    &g_ene_stage_def_301,
    &g_ene_stage_def_302,
    &g_ene_stage_def_303,
    &g_ene_stage_def_304,
    &g_ene_stage_def_305,
    &g_ene_stage_def_306,
    &g_ene_stage_def_307,
    &g_ene_stage_def_308,
    &g_ene_stage_def_309,
    &g_ene_stage_def_310,
    &g_ene_stage_def_311,
    &g_ene_stage_def_312,
    &g_ene_stage_def_313,
    &g_ene_stage_def_314,
    &g_ene_stage_def_315,
    &g_ene_stage_def_316,
    &g_ene_stage_def_317,
    &g_ene_stage_def_318,
    &g_ene_stage_def_319,
    &g_ene_stage_def_320,
    &g_ene_stage_def_321,
    &g_ene_stage_def_322,
    &g_ene_stage_def_323,
    &g_ene_stage_def_324,
    &g_ene_stage_def_325,
    &g_ene_stage_def_326,
    &g_ene_stage_def_327,
    &g_ene_stage_def_328,
    &g_ene_stage_def_329,
    &g_ene_stage_def_330,
    &g_ene_stage_def_331,
    &g_ene_stage_def_332,
    &g_ene_stage_def_333,
    &g_ene_stage_def_334,
    &g_ene_stage_def_335,
    &g_ene_stage_def_336,
    &g_ene_stage_def_337,
    &g_ene_stage_def_338,
    &g_ene_stage_def_339,
    &g_ene_stage_def_340,
    &g_ene_stage_def_341,
    &g_ene_stage_def_342,
    &g_ene_stage_def_343,
    &g_ene_stage_def_344,
    &g_ene_stage_def_345,
    &g_ene_stage_def_346,
    &g_ene_stage_def_347,
    &g_ene_stage_def_348,
    NULL,
    &g_ene_stage_def_350,
    &g_ene_stage_def_351,
    &g_ene_stage_def_352,
    &g_ene_stage_def_353,
    &g_ene_stage_def_354,
    &g_ene_stage_def_355,
    &g_ene_stage_def_356,
    &g_ene_stage_def_357,
    &g_ene_stage_def_358,
    &g_ene_stage_def_359,
    &g_ene_stage_def_360,
    &g_ene_stage_def_361,
    &g_ene_stage_def_362,
    &g_ene_stage_def_363,
    &g_ene_stage_def_364,
    &g_ene_stage_def_365,
    &g_ene_stage_def_366,
    &g_ene_stage_def_367,
    &g_ene_stage_def_368,
    &g_ene_stage_def_369,
    &g_ene_stage_def_370,
    &g_ene_stage_def_371,
    &g_ene_stage_def_372,
    &g_ene_stage_def_373,
    &g_ene_stage_def_374,
    &g_ene_stage_def_375,
    &g_ene_stage_def_376,
    &g_ene_stage_def_377,
    &g_ene_stage_def_378,
    &g_ene_stage_def_379,
    &g_ene_stage_def_380,
    &g_ene_stage_def_381,
    &g_ene_stage_def_382,
    &g_ene_stage_def_383,
    &g_ene_stage_def_384,
    &g_ene_stage_def_385,
    &g_ene_stage_def_386,
    &g_ene_stage_def_387,
    &g_ene_stage_def_388,
    &g_ene_stage_def_389,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_stage_def_400,
    &g_ene_stage_def_401,
    &g_ene_stage_def_402,
    &g_ene_stage_def_403,
    &g_ene_stage_def_404,
    &g_ene_stage_def_405,
    &g_ene_stage_def_406,
    &g_ene_stage_def_407,
    &g_ene_stage_def_408,
    &g_ene_stage_def_409,
    &g_ene_stage_def_410,
    &g_ene_stage_def_411,
    &g_ene_stage_def_412,
    &g_ene_stage_def_413,
    &g_ene_stage_def_414,
    &g_ene_stage_def_415,
    &g_ene_stage_def_416,
    &g_ene_stage_def_417,
    &g_ene_stage_def_418,
    &g_ene_stage_def_419,
    &g_ene_stage_def_420,
    &g_ene_stage_def_421,
    &g_ene_stage_def_422,
    &g_ene_stage_def_423,
    &g_ene_stage_def_424,
    &g_ene_stage_def_425,
    &g_ene_stage_def_426,
    &g_ene_stage_def_427,
    &g_ene_stage_def_428,
    &g_ene_stage_def_429,
    &g_ene_stage_def_430,
    &g_ene_stage_def_431,
    &g_ene_stage_def_432,
    &g_ene_stage_def_433,
    &g_ene_stage_def_434,
    &g_ene_stage_def_435,
    &g_ene_stage_def_436,
    &g_ene_stage_def_437,
    &g_ene_stage_def_438,
    &g_ene_stage_def_439,
    &g_ene_stage_def_440,
    &g_ene_stage_def_441,
    &g_ene_stage_def_442,
    &g_ene_stage_def_443,
    &g_ene_stage_def_444,
    &g_ene_stage_def_445,
    &g_ene_stage_def_446,
    &g_ene_stage_def_447,
    &g_ene_stage_def_448,
    &g_ene_stage_def_449,
    &g_ene_stage_def_450,
    &g_ene_stage_def_451,
    &g_ene_stage_def_452,
    &g_ene_stage_def_453,
    &g_ene_stage_def_454,
    &g_ene_stage_def_455,
    &g_ene_stage_def_456,
    &g_ene_stage_def_457,
    &g_ene_stage_def_458,
    &g_ene_stage_def_459,
    &g_ene_stage_def_460,
    &g_ene_stage_def_461,
    &g_ene_stage_def_462,
    &g_ene_stage_def_463,
    &g_ene_stage_def_464,
    &g_ene_stage_def_465,
    &g_ene_stage_def_466,
    &g_ene_stage_def_467,
    &g_ene_stage_def_468,
    &g_ene_stage_def_469,
    &g_ene_stage_def_470,
    &g_ene_stage_def_471,
    &g_ene_stage_def_472,
    &g_ene_stage_def_473,
    &g_ene_stage_def_474,
    &g_ene_stage_def_475,
    &g_ene_stage_def_476,
    &g_ene_stage_def_477,
    &g_ene_stage_def_478,
    &g_ene_stage_def_479,
    &g_ene_stage_def_480,
    &g_ene_stage_def_481,
    &g_ene_stage_def_482,
    &g_ene_stage_def_483,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};
// clang-format on

void ene_stage_load_0(void)
{
    wave_uty_load_list(g_ene_stage_waves_0);
}

void ene_stage_load_1(void)
{
    wave_uty_load_list(g_ene_stage_waves_1);
}

void ene_stage_load_2(void)
{
    wave_uty_load_list(g_ene_stage_waves_2);
}

void ene_stage_load_3(void)
{
    wave_uty_load_list(g_ene_stage_waves_3);
}

void ene_stage_load_4(void)
{
    wave_uty_load_list(g_ene_stage_waves_4);
}

void ene_stage_load_5(void)
{
    wave_uty_load_list(g_ene_stage_waves_5);
}

void ene_stage_load_6(void)
{
    wave_uty_load_list(g_ene_stage_waves_6);
}

void ene_stage_load_7(void)
{
    wave_uty_load_list(g_ene_stage_waves_7);
}

void ene_stage_load_8(void)
{
    wave_uty_load_list(g_ene_stage_waves_8);
}

void ene_stage_load_9(void)
{
    wave_uty_load_list(g_ene_stage_waves_9);
}

void ene_stage_load_10(void)
{
    wave_uty_load_list(g_ene_stage_waves_10);
}

void ene_stage_load_11(void)
{
    wave_uty_load_list(g_ene_stage_waves_11);
}

void ene_stage_load_12(void)
{
    wave_uty_load_list(g_ene_stage_waves_12);
}

void ene_stage_load_13(void)
{
    wave_uty_load_list(g_ene_stage_waves_13);
}

void ene_stage_load_14(void)
{
    wave_uty_load_list(g_ene_stage_waves_14);
}

void ene_stage_load_15(void)
{
    wave_uty_load_list(g_ene_stage_waves_15);
}

void ene_stage_load_16(void)
{
    wave_uty_load_list(g_ene_stage_waves_16);
}

void ene_stage_load_17(void)
{
    wave_uty_load_list(g_ene_stage_waves_17);
}

void ene_stage_load_18(void)
{
    wave_uty_load_list(g_ene_stage_waves_18);
}

void ene_stage_load_19(void)
{
    wave_uty_load_list(g_ene_stage_waves_19);
}

void ene_stage_load_20(void)
{
    wave_uty_load_list(g_ene_stage_waves_20);
}

void ene_stage_load_21(void)
{
    wave_uty_load_list(g_ene_stage_waves_21);
}

void ene_stage_load_22(void)
{
    wave_uty_load_list(g_ene_stage_waves_22);
}

void ene_stage_load_23(void)
{
    wave_uty_load_list(g_ene_stage_waves_23);
}

void ene_stage_load_24(void)
{
    wave_uty_load_list(g_ene_stage_waves_24);
}

void ene_stage_load_25(void)
{
    wave_uty_load_list(g_ene_stage_waves_25);
}

void ene_stage_load_26(void)
{
    wave_uty_load_list(g_ene_stage_waves_26);
}

void ene_stage_load_27(void)
{
    wave_uty_load_list(g_ene_stage_waves_27);
}

void ene_stage_load_28(void)
{
    wave_uty_load_list(g_ene_stage_waves_28);
}

void ene_stage_load_29(void)
{
    wave_uty_load_list(g_ene_stage_waves_29);
}

void ene_stage_load_30(void)
{
    wave_uty_load_list(g_ene_stage_waves_30);
}

void ene_stage_load_31(void)
{
    wave_uty_load_list(g_ene_stage_waves_31);
}

void ene_stage_load_32(void)
{
    wave_uty_load_list(g_ene_stage_waves_32);
}

void ene_stage_load_33(void)
{
    wave_uty_load_list(g_ene_stage_waves_33);
}

void ene_stage_load_34(void)
{
    wave_uty_load_list(g_ene_stage_waves_34);
}

void ene_stage_load_35(void)
{
    wave_uty_load_list(g_ene_stage_waves_35);
}

void ene_stage_load_36(void)
{
    wave_uty_load_list(g_ene_stage_waves_36);
}

void ene_stage_load_37(void)
{
    wave_uty_load_list(g_ene_stage_waves_37);
}

void ene_stage_load_38(void)
{
    wave_uty_load_list(g_ene_stage_waves_38);
}

void ene_stage_load_39(void)
{
    wave_uty_load_list(g_ene_stage_waves_39);
}

void ene_stage_load_40(void)
{
    wave_uty_load_list(g_ene_stage_waves_40);
}

void ene_stage_load_41(void)
{
    wave_uty_load_list(g_ene_stage_waves_41);
}

void ene_stage_load_42(void)
{
    wave_uty_load_list(g_ene_stage_waves_42);
}

void ene_stage_load_43(void)
{
    wave_uty_load_list(g_ene_stage_waves_43);
}

void ene_stage_load_44(void)
{
    wave_uty_load_list(g_ene_stage_waves_44);
}

void ene_stage_load_45(void)
{
    wave_uty_load_list(g_ene_stage_waves_45);
}

void ene_stage_load_46(void)
{
    wave_uty_load_list(g_ene_stage_waves_46);
}

void ene_stage_load_47(void)
{
    wave_uty_load_list(g_ene_stage_waves_47);
}

void ene_stage_load_48(void)
{
    wave_uty_load_list(g_ene_stage_waves_48);
}

void ene_stage_load_49(void)
{
    wave_uty_load_list(g_ene_stage_waves_49);
}

void ene_stage_load_50(void)
{
    wave_uty_load_list(g_ene_stage_waves_50);
}

void ene_stage_load_51(void)
{
    wave_uty_load_list(g_ene_stage_waves_51);
}

void ene_stage_load_52(void)
{
    wave_uty_load_list(g_ene_stage_waves_52);
}

void ene_stage_load_53(void)
{
    wave_uty_load_list(g_ene_stage_waves_53);
}

void ene_stage_load_54(void)
{
    wave_uty_load_list(g_ene_stage_waves_54);
}

void ene_stage_load_55(void)
{
    wave_uty_load_list(g_ene_stage_waves_55);
}

void ene_stage_load_56(void)
{
    wave_uty_load_list(g_ene_stage_waves_56);
}

void ene_stage_load_57(void)
{
    wave_uty_load_list(g_ene_stage_waves_57);
}

void ene_stage_load_58(void)
{
    wave_uty_load_list(g_ene_stage_waves_58);
}

void ene_stage_load_59(void)
{
    wave_uty_load_list(g_ene_stage_waves_59);
}

void ene_stage_load_60(void)
{
    wave_uty_load_list(g_ene_stage_waves_60);
}

void ene_stage_load_61(void)
{
    wave_uty_load_list(g_ene_stage_waves_61);
}

void ene_stage_load_62(void)
{
    wave_uty_load_list(g_ene_stage_waves_62);
}

void ene_stage_load_63(void)
{
    wave_uty_load_list(g_ene_stage_waves_63);
}

void ene_stage_load_64(void)
{
    wave_uty_load_list(g_ene_stage_waves_64);
}

void ene_stage_load_65(void)
{
    wave_uty_load_list(g_ene_stage_waves_65);
}

void ene_stage_load_66(void)
{
    wave_uty_load_list(g_ene_stage_waves_66);
}

void ene_stage_load_67(void)
{
    wave_uty_load_list(g_ene_stage_waves_67);
}

void ene_stage_load_68(void)
{
    wave_uty_load_list(g_ene_stage_waves_68);
}

void ene_stage_load_69(void)
{
    wave_uty_load_list(g_ene_stage_waves_69);
}

void ene_stage_load_70(void)
{
    wave_uty_load_list(g_ene_stage_waves_70);
}

void ene_stage_load_71(void)
{
    wave_uty_load_list(g_ene_stage_waves_71);
}

void ene_stage_load_72(void)
{
    wave_uty_load_list(g_ene_stage_waves_72);
}

void ene_stage_load_73(void)
{
    wave_uty_load_list(g_ene_stage_waves_73);
}

void ene_stage_load_74(void)
{
    wave_uty_load_list(g_ene_stage_waves_74);
}

void ene_stage_load_75(void)
{
    wave_uty_load_list(g_ene_stage_waves_75);
}

void ene_stage_load_76(void)
{
    wave_uty_load_list(g_ene_stage_waves_76);
}

void ene_stage_load_77(void)
{
    wave_uty_load_list(g_ene_stage_waves_77);
}

void ene_stage_load_78(void)
{
    wave_uty_load_list(g_ene_stage_waves_78);
}

void ene_stage_load_79(void)
{
    wave_uty_load_list(g_ene_stage_waves_79);
}

void ene_stage_load_80(void)
{
    wave_uty_load_list(g_ene_stage_waves_80);
}

void ene_stage_load_81(void)
{
    wave_uty_load_list(g_ene_stage_waves_81);
}

void ene_stage_load_82(void)
{
    wave_uty_load_list(g_ene_stage_waves_82);
}

void ene_stage_load_83(void)
{
    wave_uty_load_list(g_ene_stage_waves_83);
}

void ene_stage_load_84(void)
{
    wave_uty_load_list(g_ene_stage_waves_84);
}

void ene_stage_load_85(void)
{
    wave_uty_load_list(g_ene_stage_waves_85);
}

void ene_stage_load_86(void)
{
    wave_uty_load_list(g_ene_stage_waves_86);
}

void ene_stage_load_87(void)
{
    wave_uty_load_list(g_ene_stage_waves_87);
}

void ene_stage_load_88(void)
{
    wave_uty_load_list(g_ene_stage_waves_88);
}

void ene_stage_load_89(void)
{
    wave_uty_load_list(g_ene_stage_waves_89);
}

void ene_stage_load_90(void)
{
    wave_uty_load_list(g_ene_stage_waves_90);
}

void ene_stage_load_91(void)
{
    wave_uty_load_list(g_ene_stage_waves_91);
}

void ene_stage_load_92(void)
{
    wave_uty_load_list(g_ene_stage_waves_92);
}

void ene_stage_load_93(void)
{
    wave_uty_load_list(g_ene_stage_waves_93);
}

void ene_stage_load_94(void)
{
    wave_uty_load_list(g_ene_stage_waves_94);
}

void ene_stage_load_95(void)
{
    wave_uty_load_list(g_ene_stage_waves_95);
}

void ene_stage_load_96(void)
{
    wave_uty_load_list(g_ene_stage_waves_96);
}

void ene_stage_load_97(void)
{
    wave_uty_load_list(g_ene_stage_waves_97);
}

void ene_stage_load_98(void)
{
    wave_uty_load_list(g_ene_stage_waves_98);
}

void ene_stage_load_99(void)
{
    wave_uty_load_list(g_ene_stage_waves_99);
}

void ene_stage_load_100(void)
{
    wave_uty_load_list(g_ene_stage_waves_100);
}

void ene_stage_load_101(void)
{
    wave_uty_load_list(g_ene_stage_waves_101);
}

void ene_stage_load_102(void)
{
    wave_uty_load_list(g_ene_stage_waves_102);
}

void ene_stage_load_103(void)
{
    wave_uty_load_list(g_ene_stage_waves_103);
}

void ene_stage_load_104(void)
{
    wave_uty_load_list(g_ene_stage_waves_104);
}

void ene_stage_load_105(void)
{
    wave_uty_load_list(g_ene_stage_waves_105);
}

void ene_stage_load_106(void)
{
    wave_uty_load_list(g_ene_stage_waves_106);
}

void ene_stage_load_107(void)
{
    wave_uty_load_list(g_ene_stage_waves_107);
}

void ene_stage_load_108(void)
{
    wave_uty_load_list(g_ene_stage_waves_108);
}

void ene_stage_load_109(void)
{
    wave_uty_load_list(g_ene_stage_waves_109);
}

void ene_stage_load_110(void)
{
    wave_uty_load_list(g_ene_stage_waves_110);
}

void ene_stage_load_111(void)
{
    wave_uty_load_list(g_ene_stage_waves_111);
}

void ene_stage_load_112(void)
{
    wave_uty_load_list(g_ene_stage_waves_112);
}

void ene_stage_load_113(void)
{
    wave_uty_load_list(g_ene_stage_waves_113);
}

void ene_stage_load_114(void)
{
    wave_uty_load_list(g_ene_stage_waves_114);
}

void ene_stage_load_115(void)
{
    wave_uty_load_list(g_ene_stage_waves_115);
}

void ene_stage_load_116(void)
{
    wave_uty_load_list(g_ene_stage_waves_116);
}

void ene_stage_load_117(void)
{
    wave_uty_load_list(g_ene_stage_waves_117);
}

void ene_stage_load_118(void)
{
    wave_uty_load_list(g_ene_stage_waves_118);
}

void ene_stage_load_119(void)
{
    wave_uty_load_list(g_ene_stage_waves_119);
}

void ene_stage_load_120(void)
{
    wave_uty_load_list(g_ene_stage_waves_120);
}

void ene_stage_load_121(void)
{
    wave_uty_load_list(g_ene_stage_waves_121);
}

void ene_stage_load_122(void)
{
    wave_uty_load_list(g_ene_stage_waves_122);
}

void ene_stage_load_123(void)
{
    wave_uty_load_list(g_ene_stage_waves_123);
}

void ene_stage_load_124(void)
{
    wave_uty_load_list(g_ene_stage_waves_124);
}

void ene_stage_load_125(void)
{
    wave_uty_load_list(g_ene_stage_waves_125);
}

void ene_stage_load_126(void)
{
    wave_uty_load_list(g_ene_stage_waves_126);
}

void ene_stage_load_127(void)
{
    wave_uty_load_list(g_ene_stage_waves_127);
}

void ene_stage_load_128(void)
{
    wave_uty_load_list(g_ene_stage_waves_128);
}

void ene_stage_load_129(void)
{
    wave_uty_load_list(g_ene_stage_waves_129);
}

void ene_stage_load_130(void)
{
    wave_uty_load_list(g_ene_stage_waves_130);
}

void ene_stage_load_131(void)
{
    wave_uty_load_list(g_ene_stage_waves_131);
}

void ene_stage_load_132(void)
{
    wave_uty_load_list(g_ene_stage_waves_132);
}

void ene_stage_load_133(void)
{
    wave_uty_load_list(g_ene_stage_waves_133);
}

void ene_stage_load_134(void)
{
    wave_uty_load_list(g_ene_stage_waves_134);
}

void ene_stage_load_135(void)
{
    wave_uty_load_list(g_ene_stage_waves_135);
}

void ene_stage_load_136(void)
{
    wave_uty_load_list(g_ene_stage_waves_136);
}

void ene_stage_load_137(void)
{
    wave_uty_load_list(g_ene_stage_waves_137);
}

void ene_stage_load_138(void)
{
    wave_uty_load_list(g_ene_stage_waves_138);
}

void ene_stage_load_139(void)
{
    wave_uty_load_list(g_ene_stage_waves_139);
}

void ene_stage_load_140(void)
{
    wave_uty_load_list(g_ene_stage_waves_140);
}

void ene_stage_load_141(void)
{
    wave_uty_load_list(g_ene_stage_waves_141);
}

void ene_stage_load_142(void)
{
    wave_uty_load_list(g_ene_stage_waves_142);
}

void ene_stage_load_143(void)
{
    wave_uty_load_list(g_ene_stage_waves_143);
}

void ene_stage_load_144(void)
{
    wave_uty_load_list(g_ene_stage_waves_144);
}

void ene_stage_load_145(void)
{
    wave_uty_load_list(g_ene_stage_waves_145);
}

void ene_stage_load_146(void)
{
    wave_uty_load_list(g_ene_stage_waves_146);
}

void ene_stage_load_147(void)
{
    wave_uty_load_list(g_ene_stage_waves_147);
}

void ene_stage_load_148(void)
{
    wave_uty_load_list(g_ene_stage_waves_148);
}

void ene_stage_load_149(void)
{
    wave_uty_load_list(g_ene_stage_waves_149);
}

void ene_stage_load_150(void)
{
    wave_uty_load_list(g_ene_stage_waves_150);
}

void ene_stage_load_151(void)
{
    wave_uty_load_list(g_ene_stage_waves_151);
}

void ene_stage_load_152(void)
{
    wave_uty_load_list(g_ene_stage_waves_152);
}

void ene_stage_load_153(void)
{
    wave_uty_load_list(g_ene_stage_waves_153);
}

void ene_stage_load_154(void)
{
    wave_uty_load_list(g_ene_stage_waves_154);
}

void ene_stage_load_155(void)
{
    wave_uty_load_list(g_ene_stage_waves_155);
}

void ene_stage_load_156(void)
{
    wave_uty_load_list(g_ene_stage_waves_156);
}

void ene_stage_load_157(void)
{
    wave_uty_load_list(g_ene_stage_waves_157);
}

void ene_stage_load_158(void)
{
    wave_uty_load_list(g_ene_stage_waves_158);
}

void ene_stage_load_159(void)
{
    wave_uty_load_list(g_ene_stage_waves_159);
}

void ene_stage_load_160(void)
{
    wave_uty_load_list(g_ene_stage_waves_160);
}

void ene_stage_load_161(void)
{
    wave_uty_load_list(g_ene_stage_waves_161);
}

void ene_stage_load_162(void)
{
    wave_uty_load_list(g_ene_stage_waves_162);
}

void ene_stage_load_163(void)
{
    wave_uty_load_list(g_ene_stage_waves_163);
}

void ene_stage_load_164(void)
{
    wave_uty_load_list(g_ene_stage_waves_164);
}

void ene_stage_load_165(void)
{
    wave_uty_load_list(g_ene_stage_waves_165);
}

void ene_stage_load_166(void)
{
    wave_uty_load_list(g_ene_stage_waves_166);
}

void ene_stage_load_167(void)
{
    wave_uty_load_list(g_ene_stage_waves_167);
}

void ene_stage_load_168(void)
{
    wave_uty_load_list(g_ene_stage_waves_168);
}

void ene_stage_load_169(void)
{
    wave_uty_load_list(g_ene_stage_waves_169);
}

void ene_stage_load_170(void)
{
    wave_uty_load_list(g_ene_stage_waves_170);
}

void ene_stage_load_171(void)
{
    wave_uty_load_list(g_ene_stage_waves_171);
}

void ene_stage_load_172(void)
{
    wave_uty_load_list(g_ene_stage_waves_172);
}

void ene_stage_load_173(void)
{
    wave_uty_load_list(g_ene_stage_waves_173);
}

void ene_stage_load_174(void)
{
    wave_uty_load_list(g_ene_stage_waves_174);
}

void ene_stage_load_175(void)
{
    wave_uty_load_list(g_ene_stage_waves_175);
}

void ene_stage_load_176(void)
{
    wave_uty_load_list(g_ene_stage_waves_176);
}

void ene_stage_load_177(void)
{
    wave_uty_load_list(g_ene_stage_waves_177);
}

void ene_stage_load_178(void)
{
    wave_uty_load_list(g_ene_stage_waves_178);
}

void ene_stage_load_179(void)
{
    wave_uty_load_list(g_ene_stage_waves_179);
}

void ene_stage_load_180(void)
{
    wave_uty_load_list(g_ene_stage_waves_180);
}

void ene_stage_load_181(void)
{
    wave_uty_load_list(g_ene_stage_waves_181);
}

void ene_stage_load_182(void)
{
    wave_uty_load_list(g_ene_stage_waves_182);
}

void ene_stage_load_183(void)
{
    wave_uty_load_list(g_ene_stage_waves_183);
}

void ene_stage_load_184(void)
{
    wave_uty_load_list(g_ene_stage_waves_184);
}

void ene_stage_load_185(void)
{
    wave_uty_load_list(g_ene_stage_waves_185);
}

void ene_stage_load_186(void)
{
    wave_uty_load_list(g_ene_stage_waves_186);
}

void ene_stage_load_187(void)
{
    wave_uty_load_list(g_ene_stage_waves_187);
}

void ene_stage_load_188(void)
{
    wave_uty_load_list(g_ene_stage_waves_188);
}

void ene_stage_load_189(void)
{
    wave_uty_load_list(g_ene_stage_waves_189);
}

void ene_stage_load_190(void)
{
    wave_uty_load_list(g_ene_stage_waves_190);
}

void ene_stage_load_191(void)
{
    wave_uty_load_list(g_ene_stage_waves_191);
}

void ene_stage_load_192(void)
{
    wave_uty_load_list(g_ene_stage_waves_192);
}

void ene_stage_load_193(void)
{
    wave_uty_load_list(g_ene_stage_waves_193);
}

void ene_stage_load_194(void)
{
    wave_uty_load_list(g_ene_stage_waves_194);
}

void ene_stage_load_195(void)
{
    wave_uty_load_list(g_ene_stage_waves_195);
}

void ene_stage_load_196(void)
{
    wave_uty_load_list(g_ene_stage_waves_196);
}

void ene_stage_load_197(void)
{
    wave_uty_load_list(g_ene_stage_waves_197);
}

void ene_stage_load_198(void)
{
    wave_uty_load_list(g_ene_stage_waves_198);
}

void ene_stage_load_199(void)
{
    wave_uty_load_list(g_ene_stage_waves_199);
}

void ene_stage_load_200(void)
{
    wave_uty_load_list(g_ene_stage_waves_200);
}

void ene_stage_load_300(void)
{
    wave_uty_load_list(g_ene_stage_waves_300);
}

void ene_stage_load_301(void)
{
    wave_uty_load_list(g_ene_stage_waves_301);
}

void ene_stage_load_302(void)
{
    wave_uty_load_list(g_ene_stage_waves_302);
}

void ene_stage_load_303(void)
{
    wave_uty_load_list(g_ene_stage_waves_303);
}

void ene_stage_load_304(void)
{
    wave_uty_load_list(g_ene_stage_waves_304);
}

void ene_stage_load_305(void)
{
    wave_uty_load_list(g_ene_stage_waves_305);
}

void ene_stage_load_306(void)
{
    wave_uty_load_list(g_ene_stage_waves_306);
}

void ene_stage_load_307(void)
{
    wave_uty_load_list(g_ene_stage_waves_307);
}

void ene_stage_load_308(void)
{
    wave_uty_load_list(g_ene_stage_waves_308);
}

void ene_stage_load_309(void)
{
    wave_uty_load_list(g_ene_stage_waves_309);
}

void ene_stage_load_310(void)
{
    wave_uty_load_list(g_ene_stage_waves_310);
}

void ene_stage_load_311(void)
{
    wave_uty_load_list(g_ene_stage_waves_311);
}

void ene_stage_load_312(void)
{
    wave_uty_load_list(g_ene_stage_waves_312);
}

void ene_stage_load_313(void)
{
    wave_uty_load_list(g_ene_stage_waves_313);
}

void ene_stage_load_314(void)
{
    wave_uty_load_list(g_ene_stage_waves_314);
}

void ene_stage_load_315(void)
{
    wave_uty_load_list(g_ene_stage_waves_315);
}

void ene_stage_load_316(void)
{
    wave_uty_load_list(g_ene_stage_waves_316);
}

void ene_stage_load_317(void)
{
    wave_uty_load_list(g_ene_stage_waves_317);
}

void ene_stage_load_318(void)
{
    wave_uty_load_list(g_ene_stage_waves_318);
}

void ene_stage_load_319(void)
{
    wave_uty_load_list(g_ene_stage_waves_319);
}

void ene_stage_load_320(void)
{
    wave_uty_load_list(g_ene_stage_waves_320);
}

void ene_stage_load_321(void)
{
    wave_uty_load_list(g_ene_stage_waves_321);
}

void ene_stage_load_322(void)
{
    wave_uty_load_list(g_ene_stage_waves_322);
}

void ene_stage_load_323(void)
{
    wave_uty_load_list(g_ene_stage_waves_323);
}

void ene_stage_load_324(void)
{
    wave_uty_load_list(g_ene_stage_waves_324);
}

void ene_stage_load_325(void)
{
    wave_uty_load_list(g_ene_stage_waves_325);
}

void ene_stage_load_326(void)
{
    wave_uty_load_list(g_ene_stage_waves_326);
}

void ene_stage_load_327(void)
{
    wave_uty_load_list(g_ene_stage_waves_327);
}

void ene_stage_load_328(void)
{
    wave_uty_load_list(g_ene_stage_waves_328);
}

void ene_stage_load_329(void)
{
    wave_uty_load_list(g_ene_stage_waves_329);
}

void ene_stage_load_330(void)
{
    wave_uty_load_list(g_ene_stage_waves_330);
}

void ene_stage_load_331(void)
{
    wave_uty_load_list(g_ene_stage_waves_331);
}

void ene_stage_load_332(void)
{
    wave_uty_load_list(g_ene_stage_waves_332);
}

void ene_stage_load_333(void)
{
    wave_uty_load_list(g_ene_stage_waves_333);
}

void ene_stage_load_334(void)
{
    wave_uty_load_list(g_ene_stage_waves_334);
}

void ene_stage_load_335(void)
{
    wave_uty_load_list(g_ene_stage_waves_335);
}

void ene_stage_load_336(void)
{
    wave_uty_load_list(g_ene_stage_waves_336);
}

void ene_stage_load_337(void)
{
    wave_uty_load_list(g_ene_stage_waves_337);
}

void ene_stage_load_338(void)
{
    wave_uty_load_list(g_ene_stage_waves_338);
}

void ene_stage_load_339(void)
{
    wave_uty_load_list(g_ene_stage_waves_339);
}

void ene_stage_load_340(void)
{
    wave_uty_load_list(g_ene_stage_waves_340);
}

void ene_stage_load_341(void)
{
    wave_uty_load_list(g_ene_stage_waves_341);
}

void ene_stage_load_342(void)
{
    wave_uty_load_list(g_ene_stage_waves_342);
}

void ene_stage_load_343(void)
{
    wave_uty_load_list(g_ene_stage_waves_343);
}

void ene_stage_load_344(void)
{
    wave_uty_load_list(g_ene_stage_waves_344);
}

void ene_stage_load_345(void)
{
    wave_uty_load_list(g_ene_stage_waves_345);
}

void ene_stage_load_346(void)
{
    wave_uty_load_list(g_ene_stage_waves_346);
}

void ene_stage_load_347(void)
{
    wave_uty_load_list(g_ene_stage_waves_347);
}

void ene_stage_load_348(void)
{
    wave_uty_load_list(g_ene_stage_waves_348);
}

void ene_stage_load_350(void)
{
    wave_uty_load_list(g_ene_stage_waves_350);
}

void ene_stage_load_351(void)
{
    wave_uty_load_list(g_ene_stage_waves_351);
}

void ene_stage_load_352(void)
{
    wave_uty_load_list(g_ene_stage_waves_352);
}

void ene_stage_load_353(void)
{
    wave_uty_load_list(g_ene_stage_waves_353);
}

void ene_stage_load_354(void)
{
    wave_uty_load_list(g_ene_stage_waves_354);
}

void ene_stage_load_355(void)
{
    wave_uty_load_list(g_ene_stage_waves_355);
}

void ene_stage_load_356(void)
{
    wave_uty_load_list(g_ene_stage_waves_356);
}

void ene_stage_load_357(void)
{
    wave_uty_load_list(g_ene_stage_waves_357);
}

void ene_stage_load_358(void)
{
    wave_uty_load_list(g_ene_stage_waves_358);
}

void ene_stage_load_359(void)
{
    wave_uty_load_list(g_ene_stage_waves_359);
}

void ene_stage_load_360(void)
{
    wave_uty_load_list(g_ene_stage_waves_360);
}

void ene_stage_load_361(void)
{
    wave_uty_load_list(g_ene_stage_waves_361);
}

void ene_stage_load_362(void)
{
    wave_uty_load_list(g_ene_stage_waves_362);
}

void ene_stage_load_363(void)
{
    wave_uty_load_list(g_ene_stage_waves_363);
}

void ene_stage_load_364(void)
{
    wave_uty_load_list(g_ene_stage_waves_364);
}

void ene_stage_load_365(void)
{
    wave_uty_load_list(g_ene_stage_waves_365);
}

void ene_stage_load_366(void)
{
    wave_uty_load_list(g_ene_stage_waves_366);
}

void ene_stage_load_367(void)
{
    wave_uty_load_list(g_ene_stage_waves_367);
}

void ene_stage_load_368(void)
{
    wave_uty_load_list(g_ene_stage_waves_368);
}

void ene_stage_load_369(void)
{
    wave_uty_load_list(g_ene_stage_waves_369);
}

void ene_stage_load_370(void)
{
    wave_uty_load_list(g_ene_stage_waves_370);
}

void ene_stage_load_371(void)
{
    wave_uty_load_list(g_ene_stage_waves_371);
}

void ene_stage_load_372(void)
{
    wave_uty_load_list(g_ene_stage_waves_372);
}

void ene_stage_load_373(void)
{
    wave_uty_load_list(g_ene_stage_waves_373);
}

void ene_stage_load_374(void)
{
    wave_uty_load_list(g_ene_stage_waves_374);
}

void ene_stage_load_375(void)
{
    wave_uty_load_list(g_ene_stage_waves_375);
}

void ene_stage_load_376(void)
{
    wave_uty_load_list(g_ene_stage_waves_376);
}

void ene_stage_load_377(void)
{
    wave_uty_load_list(g_ene_stage_waves_377);
}

void ene_stage_load_378(void)
{
    wave_uty_load_list(g_ene_stage_waves_378);
}

void ene_stage_load_379(void)
{
    wave_uty_load_list(g_ene_stage_waves_379);
}

void ene_stage_load_380(void)
{
    wave_uty_load_list(g_ene_stage_waves_380);
}

void ene_stage_load_381(void)
{
    wave_uty_load_list(g_ene_stage_waves_381);
}

void ene_stage_load_382(void)
{
    wave_uty_load_list(g_ene_stage_waves_382);
}

void ene_stage_load_383(void)
{
    wave_uty_load_list(g_ene_stage_waves_383);
}

void ene_stage_load_384(void)
{
    wave_uty_load_list(g_ene_stage_waves_384);
}

void ene_stage_load_385(void)
{
    wave_uty_load_list(g_ene_stage_waves_385);
}

void ene_stage_load_386(void)
{
    wave_uty_load_list(g_ene_stage_waves_386);
}

void ene_stage_load_387(void)
{
    wave_uty_load_list(g_ene_stage_waves_387);
}

void ene_stage_load_388(void)
{
    wave_uty_load_list(g_ene_stage_waves_388);
}

void ene_stage_load_389(void)
{
    wave_uty_load_list(g_ene_stage_waves_389);
}

void ene_stage_load_400(void)
{
    wave_uty_load_list(g_ene_stage_waves_400);
}

void ene_stage_load_401(void)
{
    wave_uty_load_list(g_ene_stage_waves_401);
}

void ene_stage_load_402(void)
{
    wave_uty_load_list(g_ene_stage_waves_402);
}

void ene_stage_load_403(void)
{
    wave_uty_load_list(g_ene_stage_waves_403);
}

void ene_stage_load_404(void)
{
    wave_uty_load_list(g_ene_stage_waves_404);
}

void ene_stage_load_405(void)
{
    wave_uty_load_list(g_ene_stage_waves_405);
}

void ene_stage_load_406(void)
{
    wave_uty_load_list(g_ene_stage_waves_406);
}

void ene_stage_load_407(void)
{
    wave_uty_load_list(g_ene_stage_waves_407);
}

void ene_stage_load_408(void)
{
    wave_uty_load_list(g_ene_stage_waves_408);
}

void ene_stage_load_409(void)
{
    wave_uty_load_list(g_ene_stage_waves_409);
}

void ene_stage_load_410(void)
{
    wave_uty_load_list(g_ene_stage_waves_410);
}

void ene_stage_load_411(void)
{
    wave_uty_load_list(g_ene_stage_waves_411);
}

void ene_stage_load_412(void)
{
    wave_uty_load_list(g_ene_stage_waves_412);
}

void ene_stage_load_413(void)
{
    wave_uty_load_list(g_ene_stage_waves_413);
}

void ene_stage_load_414(void)
{
    wave_uty_load_list(g_ene_stage_waves_414);
}

void ene_stage_load_415(void)
{
    wave_uty_load_list(g_ene_stage_waves_415);
}

void ene_stage_load_416(void)
{
    wave_uty_load_list(g_ene_stage_waves_416);
}

void ene_stage_load_417(void)
{
    wave_uty_load_list(g_ene_stage_waves_417);
}

void ene_stage_load_418(void)
{
    wave_uty_load_list(g_ene_stage_waves_418);
}

void ene_stage_load_419(void)
{
    wave_uty_load_list(g_ene_stage_waves_419);
}

void ene_stage_load_420(void)
{
    wave_uty_load_list(g_ene_stage_waves_420);
}

void ene_stage_load_421(void)
{
    wave_uty_load_list(g_ene_stage_waves_421);
}

void ene_stage_load_422(void)
{
    wave_uty_load_list(g_ene_stage_waves_422);
}

void ene_stage_load_423(void)
{
    wave_uty_load_list(g_ene_stage_waves_423);
}

void ene_stage_load_424(void)
{
    wave_uty_load_list(g_ene_stage_waves_424);
}

void ene_stage_load_425(void)
{
    wave_uty_load_list(g_ene_stage_waves_425);
}

void ene_stage_load_426(void)
{
    wave_uty_load_list(g_ene_stage_waves_426);
}

void ene_stage_load_427(void)
{
    wave_uty_load_list(g_ene_stage_waves_427);
}

void ene_stage_load_428(void)
{
    wave_uty_load_list(g_ene_stage_waves_428);
}

void ene_stage_load_429(void)
{
    wave_uty_load_list(g_ene_stage_waves_429);
}

void ene_stage_load_430(void)
{
    wave_uty_load_list(g_ene_stage_waves_430);
}

void ene_stage_load_431(void)
{
    wave_uty_load_list(g_ene_stage_waves_431);
}

void ene_stage_load_432(void)
{
    wave_uty_load_list(g_ene_stage_waves_432);
}

void ene_stage_load_433(void)
{
    wave_uty_load_list(g_ene_stage_waves_433);
}

void ene_stage_load_434(void)
{
    wave_uty_load_list(g_ene_stage_waves_434);
}

void ene_stage_load_435(void)
{
    wave_uty_load_list(g_ene_stage_waves_435);
}

void ene_stage_load_436(void)
{
    wave_uty_load_list(g_ene_stage_waves_436);
}

void ene_stage_load_437(void)
{
    wave_uty_load_list(g_ene_stage_waves_437);
}

void ene_stage_load_438(void)
{
    wave_uty_load_list(g_ene_stage_waves_438);
}

void ene_stage_load_439(void)
{
    wave_uty_load_list(g_ene_stage_waves_439);
}

void ene_stage_load_440(void)
{
    wave_uty_load_list(g_ene_stage_waves_440);
}

void ene_stage_load_441(void)
{
    wave_uty_load_list(g_ene_stage_waves_441);
}

void ene_stage_load_442(void)
{
    wave_uty_load_list(g_ene_stage_waves_442);
}

void ene_stage_load_443(void)
{
    wave_uty_load_list(g_ene_stage_waves_443);
}

void ene_stage_load_444(void)
{
    wave_uty_load_list(g_ene_stage_waves_444);
}

void ene_stage_load_445(void)
{
    wave_uty_load_list(g_ene_stage_waves_445);
}

void ene_stage_load_446(void)
{
    wave_uty_load_list(g_ene_stage_waves_446);
}

void ene_stage_load_447(void)
{
    wave_uty_load_list(g_ene_stage_waves_447);
}

void ene_stage_load_448(void)
{
    wave_uty_load_list(g_ene_stage_waves_448);
}

void ene_stage_load_449(void)
{
    wave_uty_load_list(g_ene_stage_waves_449);
}

void ene_stage_load_450(void)
{
    wave_uty_load_list(g_ene_stage_waves_450);
}

void ene_stage_load_451(void)
{
    wave_uty_load_list(g_ene_stage_waves_451);
}

void ene_stage_load_452(void)
{
    wave_uty_load_list(g_ene_stage_waves_452);
}

void ene_stage_load_453(void)
{
    wave_uty_load_list(g_ene_stage_waves_453);
}

void ene_stage_load_454(void)
{
    wave_uty_load_list(g_ene_stage_waves_454);
}

void ene_stage_load_455(void)
{
    wave_uty_load_list(g_ene_stage_waves_455);
}

void ene_stage_load_456(void)
{
    wave_uty_load_list(g_ene_stage_waves_456);
}

void ene_stage_load_457(void)
{
    wave_uty_load_list(g_ene_stage_waves_457);
}

void ene_stage_load_458(void)
{
    wave_uty_load_list(g_ene_stage_waves_458);
}

void ene_stage_load_459(void)
{
    wave_uty_load_list(g_ene_stage_waves_459);
}

void ene_stage_load_460(void)
{
    wave_uty_load_list(g_ene_stage_waves_460);
}

void ene_stage_load_461(void)
{
    wave_uty_load_list(g_ene_stage_waves_461);
}

void ene_stage_load_462(void)
{
    wave_uty_load_list(g_ene_stage_waves_462);
}

void ene_stage_load_463(void)
{
    wave_uty_load_list(g_ene_stage_waves_463);
}

void ene_stage_load_464(void)
{
    wave_uty_load_list(g_ene_stage_waves_464);
}

void ene_stage_load_465(void)
{
    wave_uty_load_list(g_ene_stage_waves_465);
}

void ene_stage_load_466(void)
{
    wave_uty_load_list(g_ene_stage_waves_466);
}

void ene_stage_load_467(void)
{
    wave_uty_load_list(g_ene_stage_waves_467);
}

void ene_stage_load_468(void)
{
    wave_uty_load_list(g_ene_stage_waves_468);
}

void ene_stage_load_469(void)
{
    wave_uty_load_list(g_ene_stage_waves_469);
}

void ene_stage_load_470(void)
{
    wave_uty_load_list(g_ene_stage_waves_470);
}

void ene_stage_load_471(void)
{
    wave_uty_load_list(g_ene_stage_waves_471);
}

void ene_stage_load_472(void)
{
    wave_uty_load_list(g_ene_stage_waves_472);
}

void ene_stage_load_473(void)
{
    wave_uty_load_list(g_ene_stage_waves_473);
}

void ene_stage_load_474(void)
{
    wave_uty_load_list(g_ene_stage_waves_474);
}

void ene_stage_load_475(void)
{
    wave_uty_load_list(g_ene_stage_waves_475);
}

void ene_stage_load_476(void)
{
    wave_uty_load_list(g_ene_stage_waves_476);
}

void ene_stage_load_477(void)
{
    wave_uty_load_list(g_ene_stage_waves_477);
}

void ene_stage_load_478(void)
{
    wave_uty_load_list(g_ene_stage_waves_478);
}

void ene_stage_load_479(void)
{
    wave_uty_load_list(g_ene_stage_waves_479);
}

void ene_stage_load_480(void)
{
    wave_uty_load_list(g_ene_stage_waves_480);
}

void ene_stage_load_481(void)
{
    wave_uty_load_list(g_ene_stage_waves_481);
}

void ene_stage_load_482(void)
{
    wave_uty_load_list(g_ene_stage_waves_482);
}

void ene_stage_load_483(void)
{
    wave_uty_load_list(g_ene_stage_waves_483);
}
