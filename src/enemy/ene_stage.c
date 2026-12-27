/*
 * Author: Osamu Maruyama (likely)
 */

#include "enemy/ene_stage.h"
#include "task.h"
#include "enemy/ene_spawn.h"
#include "sys/wave_uty.h"
#include "data/objects.h"
#include "files/enums.h"

// clang-format off

// <<<<< data >>>>>
static EneDef elevator_15 = { 508, { 15 } };
static EneDef elevator_16 = { 508, { 16 } };
#if !defined(JAPAN_0) && !defined(JAPAN_1)
static EneDef otukitai_present_22 = { 254, { 22 } };
static EneDef otukitai_normal_21 = { 252, { 21 } };
#endif

static EneSpawn spawns_0[1] = { { 0 } };
static EneSpawn spawns_1[1] = { { 0 } };
static EneSpawn spawns_2[1] = { { 0 } };
static EneSpawn spawns_3[1] = { { 0 } };
static EneSpawn spawns_4[1] = { { 0 } };
static EneSpawn spawns_5[1] = { { 0 } };
static EneSpawn spawns_6[1] = { { 0 } };
static EneSpawn spawns_7[1] = { { 0 } };
static EneSpawn spawns_8[1] = { { 0 } };
static EneSpawn spawns_9[1] = { { 0 } };
static EneSpawn spawns_10[1] = { { 0 } };
static EneSpawn spawns_11[1] = { { 0 } };
static EneSpawn spawns_12[1] = { { 0 } };
static EneSpawn spawns_13[1] = { { 0 } };
static EneSpawn spawns_14[1] = { { 0 } };
static EneSpawn spawns_15[1] = { { 0 } };
static EneSpawn spawns_16[1] = { { 0 } };
static EneSpawn spawns_17[1] = { { 0 } };
static EneSpawn spawns_18[1] = { { 0 } };
static EneSpawn spawns_19[1] = { { 0 } };
static EneSpawn spawns_20[1] = { { 0 } };
static EneSpawn spawns_21[1] = { { 0 } };
static EneSpawn spawns_22[1] = { { 0 } };
static EneSpawn spawns_23[1] = { { 0 } };
static EneSpawn spawns_24[1] = { { 0 } };
static EneSpawn spawns_25[1] = { { 0 } };
static EneSpawn spawns_26[1] = { { 0 } };
static EneSpawn spawns_27[1] = { { 0 } };
static EneSpawn spawns_28[1] = { { 0 } };
static EneSpawn spawns_29[1] = { { 0 } };
static EneSpawn spawns_30[1] = { { 0 } };
static EneSpawn spawns_31[1] = { { 0 } };
static EneSpawn spawns_32[1] = { { 0 } };
static EneSpawn spawns_33[1] = { { 0 } };
static EneSpawn spawns_34[1] = { { 0 } };
static EneSpawn spawns_35[1] = { { 0 } };
static EneSpawn spawns_36[1] = { { 0 } };
static EneSpawn spawns_37[1] = { { 0 } };
static EneSpawn spawns_38[1] = { { 0 } };
static EneSpawn spawns_39[1] = { { 0 } };
static EneSpawn spawns_40[1] = { { 0 } };
static EneSpawn spawns_41[1] = { { 0 } };
static EneSpawn spawns_42[1] = { { 0 } };
static EneSpawn spawns_43[1] = { { 0 } };
static EneSpawn spawns_44[1] = { { 0 } };
static EneSpawn spawns_45[1] = { { 0 } };
static EneSpawn spawns_46[1] = { { 0 } };
static EneSpawn spawns_47[1] = { { 0 } };
static EneSpawn spawns_48[3] = {
    { 0, 0, 0, 0, 0x100, 0, &elevator_15, 0 },
    { 0, 0, 0, 0, 0x200, 0, &elevator_16, 0 },
    { 0 },
};
static EneSpawn spawns_49[1] = { { 0 } };
static EneSpawn spawns_50[1] = { { 0 } };
static EneSpawn spawns_51[1] = { { 0 } };
static EneSpawn spawns_52[1] = { { 0 } };
static EneSpawn spawns_53[1] = { { 0 } };
static EneSpawn spawns_54[1] = { { 0 } };
static EneSpawn spawns_55[1] = { { 0 } };
static EneSpawn spawns_56[1] = { { 0 } };
static EneSpawn spawns_57[1] = { { 0 } };
static EneSpawn spawns_58[1] = { { 0 } };
static EneSpawn spawns_59[1] = { { 0 } };
static EneSpawn spawns_60[1] = { { 0 } };
static EneSpawn spawns_61[1] = { { 0 } };
static EneSpawn spawns_62[1] = { { 0 } };
static EneSpawn spawns_63[1] = { { 0 } };
static EneSpawn spawns_64[1] = { { 0 } };
static EneSpawn spawns_65[1] = { { 0 } };
static EneSpawn spawns_66[1] = { { 0 } };
static EneSpawn spawns_67[1] = { { 0 } };
static EneSpawn spawns_68[1] = { { 0 } };
static EneSpawn spawns_69[1] = { { 0 } };
static EneSpawn spawns_70[1] = { { 0 } };
static EneSpawn spawns_71[1] = { { 0 } };
static EneSpawn spawns_72[1] = { { 0 } };
static EneSpawn spawns_73[1] = { { 0 } };
static EneSpawn spawns_74[1] = { { 0 } };
static EneSpawn spawns_75[1] = { { 0 } };
static EneSpawn spawns_76[1] = { { 0 } };
static EneSpawn spawns_77[1] = { { 0 } };
static EneSpawn spawns_78[1] = { { 0 } };
static EneSpawn spawns_79[1] = { { 0 } };
static EneSpawn spawns_80[1] = { { 0 } };
static EneSpawn spawns_81[1] = { { 0 } };
static EneSpawn spawns_82[1] = { { 0 } };
static EneSpawn spawns_83[1] = { { 0 } };
static EneSpawn spawns_84[1] = { { 0 } };
static EneSpawn spawns_85[1] = { { 0 } };
static EneSpawn spawns_86[1] = { { 0 } };
static EneSpawn spawns_87[1] = { { 0 } };
static EneSpawn spawns_88[1] = { { 0 } };
static EneSpawn spawns_89[1] = { { 0 } };
static EneSpawn spawns_90[1] = { { 0 } };
static EneSpawn spawns_91[1] = { { 0 } };
static EneSpawn spawns_92[1] = { { 0 } };
static EneSpawn spawns_93[1] = { { 0 } };
static EneSpawn spawns_94[1] = { { 0 } };
static EneSpawn spawns_95[1] = { { 0 } };
static EneSpawn spawns_96[1] = { { 0 } };
static EneSpawn spawns_97[1] = { { 0 } };
static EneSpawn spawns_98[1] = { { 0 } };
static EneSpawn spawns_99[1] = { { 0 } };
static EneSpawn spawns_100[1] = { { 0 } };
static EneSpawn spawns_101[1] = { { 0 } };
static EneSpawn spawns_102[1] = { { 0 } };
static EneSpawn spawns_103[1] = { { 0 } };
static EneSpawn spawns_104[1] = { { 0 } };
static EneSpawn spawns_105[1] = { { 0 } };
static EneSpawn spawns_106[1] = { { 0 } };
static EneSpawn spawns_107[1] = { { 0 } };
static EneSpawn spawns_108[1] = { { 0 } };
static EneSpawn spawns_109[1] = { { 0 } };
static EneSpawn spawns_110[1] = { { 0 } };
static EneSpawn spawns_111[1] = { { 0 } };
static EneSpawn spawns_112[1] = { { 0 } };
static EneSpawn spawns_113[1] = { { 0 } };
static EneSpawn spawns_114[1] = { { 0 } };
static EneSpawn spawns_115[1] = { { 0 } };
static EneSpawn spawns_116[1] = { { 0 } };
static EneSpawn spawns_117[1] = { { 0 } };
static EneSpawn spawns_118[1] = { { 0 } };
static EneSpawn spawns_119[1] = { { 0 } };
static EneSpawn spawns_120[1] = { { 0 } };
static EneSpawn spawns_121[1] = { { 0 } };
static EneSpawn spawns_122[1] = { { 0 } };
static EneSpawn spawns_123[1] = { { 0 } };
static EneSpawn spawns_124[1] = { { 0 } };
static EneSpawn spawns_125[1] = { { 0 } };
static EneSpawn spawns_126[1] = { { 0 } };
static EneSpawn spawns_127[1] = { { 0 } };
static EneSpawn spawns_128[1] = { { 0 } };
static EneSpawn spawns_129[1] = { { 0 } };
static EneSpawn spawns_130[1] = { { 0 } };
static EneSpawn spawns_131[1] = { { 0 } };
static EneSpawn spawns_132[1] = { { 0 } };
static EneSpawn spawns_133[1] = { { 0 } };
static EneSpawn spawns_134[1] = { { 0 } };
static EneSpawn spawns_135[1] = { { 0 } };
static EneSpawn spawns_136[1] = { { 0 } };
static EneSpawn spawns_137[1] = { { 0 } };
static EneSpawn spawns_138[1] = { { 0 } };
static EneSpawn spawns_139[1] = { { 0 } };
static EneSpawn spawns_140[1] = { { 0 } };
static EneSpawn spawns_141[1] = { { 0 } };
static EneSpawn spawns_142[1] = { { 0 } };
static EneSpawn spawns_143[1] = { { 0 } };
static EneSpawn spawns_144[1] = { { 0 } };
static EneSpawn spawns_145[1] = { { 0 } };
static EneSpawn spawns_146[1] = { { 0 } };
static EneSpawn spawns_147[1] = { { 0 } };
static EneSpawn spawns_148[1] = { { 0 } };
static EneSpawn spawns_149[1] = { { 0 } };
static EneSpawn spawns_150[1] = { { 0 } };
static EneSpawn spawns_151[1] = { { 0 } };
static EneSpawn spawns_152[1] = { { 0 } };
static EneSpawn spawns_153[1] = { { 0 } };
static EneSpawn spawns_154[1] = { { 0 } };
static EneSpawn spawns_155[1] = { { 0 } };
static EneSpawn spawns_156[1] = { { 0 } };
static EneSpawn spawns_157[1] = { { 0 } };
static EneSpawn spawns_158[1] = { { 0 } };
static EneSpawn spawns_159[1] = { { 0 } };
static EneSpawn spawns_160[1] = { { 0 } };
static EneSpawn spawns_161[1] = { { 0 } };
static EneSpawn spawns_162[1] = { { 0 } };
static EneSpawn spawns_163[1] = { { 0 } };
static EneSpawn spawns_164[1] = { { 0 } };
static EneSpawn spawns_165[1] = { { 0 } };
static EneSpawn spawns_166[1] = { { 0 } };
static EneSpawn spawns_167[1] = { { 0 } };
static EneSpawn spawns_168[1] = { { 0 } };
static EneSpawn spawns_169[1] = { { 0 } };
static EneSpawn spawns_170[1] = { { 0 } };
static EneSpawn spawns_171[1] = { { 0 } };
static EneSpawn spawns_172[1] = { { 0 } };
static EneSpawn spawns_173[1] = { { 0 } };
static EneSpawn spawns_174[1] = { { 0 } };
static EneSpawn spawns_175[1] = { { 0 } };
static EneSpawn spawns_176[1] = { { 0 } };
static EneSpawn spawns_177[1] = { { 0 } };
static EneSpawn spawns_178[1] = { { 0 } };
static EneSpawn spawns_179[1] = { { 0 } };
static EneSpawn spawns_180[1] = { { 0 } };
static EneSpawn spawns_181[1] = { { 0 } };
static EneSpawn spawns_182[1] = { { 0 } };
static EneSpawn spawns_183[1] = { { 0 } };
static EneSpawn spawns_184[1] = { { 0 } };
static EneSpawn spawns_185[1] = { { 0 } };
static EneSpawn spawns_186[1] = { { 0 } };
static EneSpawn spawns_187[1] = { { 0 } };
static EneSpawn spawns_188[1] = { { 0 } };
static EneSpawn spawns_189[1] = { { 0 } };
static EneSpawn spawns_190[1] = { { 0 } };
static EneSpawn spawns_191[1] = { { 0 } };
static EneSpawn spawns_192[1] = { { 0 } };
static EneSpawn spawns_193[1] = { { 0 } };
static EneSpawn spawns_194[1] = { { 0 } };
static EneSpawn spawns_195[1] = { { 0 } };
static EneSpawn spawns_196[1] = { { 0 } };
static EneSpawn spawns_197[1] = { { 0 } };
static EneSpawn spawns_198[1] = { { 0 } };
static EneSpawn spawns_199[1] = { { 0 } };
static EneSpawn spawns_200[1] = { { 0 } };
static EneSpawn spawns_300[1] = { { 0 } };
static EneSpawn spawns_301[1] = { { 0 } };
static EneSpawn spawns_302[1] = { { 0 } };
static EneSpawn spawns_303[1] = { { 0 } };
static EneSpawn spawns_304[1] = { { 0 } };
#if defined(JAPAN_0) || defined(JAPAN_1)
static EneSpawn spawns_305[1] = { { 0 } };
#else
static EneSpawn spawns_305[6] = {
    { 145, -40, 450, 0, 0, 0, &otukitai_present_22, 0 },
    { 135, -40, 190, 0, 0, 0, &otukitai_normal_21, 0 },
    { 145, -40, -30, 0, 0x100, 0, &otukitai_present_22, 0 },
    { -125, -40, -30, 0, 0x200, 0, &otukitai_normal_21, 0 },
    { -370, -40, -50, 0, 0x300, 0, &otukitai_present_22, 0 },
    { 0 },
};
#endif
static EneSpawn spawns_306[1] = { { 0 } };
static EneSpawn spawns_307[1] = { { 0 } };
static EneSpawn spawns_308[1] = { { 0 } };
static EneSpawn spawns_309[1] = { { 0 } };
static EneSpawn spawns_310[1] = { { 0 } };
static EneSpawn spawns_311[1] = { { 0 } };
static EneSpawn spawns_312[1] = { { 0 } };
static EneSpawn spawns_313[1] = { { 0 } };
static EneSpawn spawns_314[1] = { { 0 } };
static EneSpawn spawns_315[1] = { { 0 } };
static EneSpawn spawns_316[1] = { { 0 } };
static EneSpawn spawns_317[1] = { { 0 } };
static EneSpawn spawns_318[1] = { { 0 } };
static EneSpawn spawns_319[1] = { { 0 } };
static EneSpawn spawns_320[1] = { { 0 } };
static EneSpawn spawns_321[1] = { { 0 } };
static EneSpawn spawns_322[1] = { { 0 } };
static EneSpawn spawns_323[1] = { { 0 } };
static EneSpawn spawns_324[1] = { { 0 } };
static EneSpawn spawns_325[1] = { { 0 } };
static EneSpawn spawns_326[1] = { { 0 } };
static EneSpawn spawns_327[1] = { { 0 } };
static EneSpawn spawns_328[1] = { { 0 } };
static EneSpawn spawns_329[1] = { { 0 } };
static EneSpawn spawns_330[1] = { { 0 } };
static EneSpawn spawns_331[1] = { { 0 } };
static EneSpawn spawns_332[1] = { { 0 } };
static EneSpawn spawns_333[1] = { { 0 } };
static EneSpawn spawns_334[1] = { { 0 } };
static EneSpawn spawns_335[1] = { { 0 } };
static EneSpawn spawns_336[1] = { { 0 } };
static EneSpawn spawns_337[1] = { { 0 } };
static EneSpawn spawns_338[1] = { { 0 } };
static EneSpawn spawns_339[1] = { { 0 } };
static EneSpawn spawns_340[1] = { { 0 } };
static EneSpawn spawns_341[1] = { { 0 } };
static EneSpawn spawns_342[1] = { { 0 } };
static EneSpawn spawns_343[1] = { { 0 } };
static EneSpawn spawns_344[1] = { { 0 } };
static EneSpawn spawns_345[1] = { { 0 } };
static EneSpawn spawns_346[1] = { { 0 } };
static EneSpawn spawns_347[1] = { { 0 } };
static EneSpawn spawns_348[1] = { { 0 } };
static EneSpawn spawns_350[1] = { { 0 } };
static EneSpawn spawns_351[1] = { { 0 } };
static EneSpawn spawns_352[1] = { { 0 } };
static EneSpawn spawns_353[1] = { { 0 } };
static EneSpawn spawns_354[1] = { { 0 } };
static EneSpawn spawns_355[1] = { { 0 } };
static EneSpawn spawns_356[1] = { { 0 } };
static EneSpawn spawns_357[1] = { { 0 } };
static EneSpawn spawns_358[1] = { { 0 } };
static EneSpawn spawns_359[1] = { { 0 } };
static EneSpawn spawns_360[1] = { { 0 } };
static EneSpawn spawns_361[1] = { { 0 } };
static EneSpawn spawns_362[1] = { { 0 } };
static EneSpawn spawns_363[1] = { { 0 } };
static EneSpawn spawns_364[1] = { { 0 } };
static EneSpawn spawns_365[1] = { { 0 } };
static EneSpawn spawns_366[1] = { { 0 } };
static EneSpawn spawns_367[1] = { { 0 } };
static EneSpawn spawns_368[1] = { { 0 } };
static EneSpawn spawns_369[1] = { { 0 } };
static EneSpawn spawns_370[1] = { { 0 } };
static EneSpawn spawns_371[1] = { { 0 } };
static EneSpawn spawns_372[1] = { { 0 } };
static EneSpawn spawns_373[1] = { { 0 } };
static EneSpawn spawns_374[1] = { { 0 } };
static EneSpawn spawns_375[1] = { { 0 } };
static EneSpawn spawns_376[1] = { { 0 } };
static EneSpawn spawns_377[1] = { { 0 } };
static EneSpawn spawns_378[1] = { { 0 } };
static EneSpawn spawns_379[1] = { { 0 } };
static EneSpawn spawns_380[1] = { { 0 } };
static EneSpawn spawns_381[1] = { { 0 } };
static EneSpawn spawns_382[1] = { { 0 } };
static EneSpawn spawns_383[1] = { { 0 } };
static EneSpawn spawns_384[1] = { { 0 } };
static EneSpawn spawns_385[1] = { { 0 } };
static EneSpawn spawns_386[1] = { { 0 } };
static EneSpawn spawns_387[1] = { { 0 } };
static EneSpawn spawns_388[1] = { { 0 } };
static EneSpawn spawns_389[1] = { { 0 } };
static EneSpawn spawns_400[1] = { { 0 } };
static EneSpawn spawns_401[1] = { { 0 } };
static EneSpawn spawns_402[1] = { { 0 } };
static EneSpawn spawns_403[1] = { { 0 } };
static EneSpawn spawns_404[1] = { { 0 } };
static EneSpawn spawns_405[1] = { { 0 } };
static EneSpawn spawns_406[1] = { { 0 } };
static EneSpawn spawns_407[1] = { { 0 } };
static EneSpawn spawns_408[1] = { { 0 } };
static EneSpawn spawns_409[1] = { { 0 } };
static EneSpawn spawns_410[1] = { { 0 } };
static EneSpawn spawns_411[1] = { { 0 } };
static EneSpawn spawns_412[1] = { { 0 } };
static EneSpawn spawns_413[1] = { { 0 } };
static EneSpawn spawns_414[1] = { { 0 } };
static EneSpawn spawns_415[1] = { { 0 } };
static EneSpawn spawns_416[1] = { { 0 } };
static EneSpawn spawns_417[1] = { { 0 } };
static EneSpawn spawns_418[1] = { { 0 } };
static EneSpawn spawns_419[1] = { { 0 } };
static EneSpawn spawns_420[1] = { { 0 } };
static EneSpawn spawns_421[1] = { { 0 } };
static EneSpawn spawns_422[1] = { { 0 } };
static EneSpawn spawns_423[1] = { { 0 } };
static EneSpawn spawns_424[1] = { { 0 } };
static EneSpawn spawns_425[1] = { { 0 } };
static EneSpawn spawns_426[1] = { { 0 } };
static EneSpawn spawns_427[1] = { { 0 } };
static EneSpawn spawns_428[1] = { { 0 } };
static EneSpawn spawns_429[1] = { { 0 } };
static EneSpawn spawns_430[1] = { { 0 } };
static EneSpawn spawns_431[1] = { { 0 } };
static EneSpawn spawns_432[1] = { { 0 } };
static EneSpawn spawns_433[1] = { { 0 } };
static EneSpawn spawns_434[1] = { { 0 } };
static EneSpawn spawns_435[1] = { { 0 } };
static EneSpawn spawns_436[1] = { { 0 } };
static EneSpawn spawns_437[1] = { { 0 } };
static EneSpawn spawns_438[1] = { { 0 } };
static EneSpawn spawns_439[1] = { { 0 } };
static EneSpawn spawns_440[1] = { { 0 } };
static EneSpawn spawns_441[1] = { { 0 } };
static EneSpawn spawns_442[1] = { { 0 } };
static EneSpawn spawns_443[1] = { { 0 } };
static EneSpawn spawns_444[1] = { { 0 } };
static EneSpawn spawns_445[1] = { { 0 } };
static EneSpawn spawns_446[1] = { { 0 } };
static EneSpawn spawns_447[1] = { { 0 } };
static EneSpawn spawns_448[1] = { { 0 } };
static EneSpawn spawns_449[1] = { { 0 } };
static EneSpawn spawns_450[1] = { { 0 } };
static EneSpawn spawns_451[1] = { { 0 } };
static EneSpawn spawns_452[1] = { { 0 } };
static EneSpawn spawns_453[1] = { { 0 } };
static EneSpawn spawns_454[1] = { { 0 } };
static EneSpawn spawns_455[1] = { { 0 } };
static EneSpawn spawns_456[1] = { { 0 } };
static EneSpawn spawns_457[1] = { { 0 } };
static EneSpawn spawns_458[1] = { { 0 } };
static EneSpawn spawns_459[1] = { { 0 } };
static EneSpawn spawns_460[1] = { { 0 } };
static EneSpawn spawns_461[1] = { { 0 } };
static EneSpawn spawns_462[1] = { { 0 } };
static EneSpawn spawns_463[1] = { { 0 } };
static EneSpawn spawns_464[1] = { { 0 } };
static EneSpawn spawns_465[1] = { { 0 } };
static EneSpawn spawns_466[1] = { { 0 } };
static EneSpawn spawns_467[1] = { { 0 } };
static EneSpawn spawns_468[1] = { { 0 } };
static EneSpawn spawns_469[1] = { { 0 } };
static EneSpawn spawns_470[1] = { { 0 } };
static EneSpawn spawns_471[1] = { { 0 } };
static EneSpawn spawns_472[1] = { { 0 } };
static EneSpawn spawns_473[1] = { { 0 } };
static EneSpawn spawns_474[1] = { { 0 } };
static EneSpawn spawns_475[1] = { { 0 } };
static EneSpawn spawns_476[1] = { { 0 } };
static EneSpawn spawns_477[1] = { { 0 } };
static EneSpawn spawns_478[1] = { { 0 } };
static EneSpawn spawns_479[1] = { { 0 } };
static EneSpawn spawns_480[1] = { { 0 } };
static EneSpawn spawns_481[1] = { { 0 } };
static EneSpawn spawns_482[1] = { { 0 } };
static EneSpawn spawns_483[1] = { { 0 } };

static char *spawn_source_text_26[] = {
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
static char *spawn_source_text_31[] = {
    "end of obj",
};

static unsigned short files_0[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_0, FILE_OCS_0, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT,
    FILE_OTUKITAI_UNI_TEX, FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_KAGI, FILE_ENEMIES_3_TLB, FILE_TATAMI, FILE_TATAMI_UNI_TEX, 0,
};
static unsigned short files_1[] = {
    FILE_OBJECTS_1, FILE_OCS_1, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_DOOR_TLB,
    FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, 0,
};
static unsigned short files_2[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_2, FILE_OCS_2, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI,
    FILE_OTUKITAI_UNI_TEX, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_DEMO_TEST_TLB, FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_3[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_3, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX,
    FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_KAGI, FILE_HANATABA_OTUKITAI_TLB, FILE_HANATABA_OTUKITAI, 0,
};
static unsigned short files_4[] = {
    FILE_OBJECTS_4, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_POT_TLB, FILE_TUBO,
    FILE_PICKUPS_TLB, FILE_DANGO2, 0,
};
static unsigned short files_5[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_5, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX,
    FILE_OTUKITAI, FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_GIMMICKS_1_TLB, FILE_MANJI_BLOCK, 0,
};
static unsigned short files_6[] = {
    FILE_OBJECTS_6, FILE_OCS_3, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_OTUKITAI_PRESENT,
    FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, 0,
};
static unsigned short files_7[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_7, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX,
    FILE_OTUKITAI_PRESENT, FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_KAGI, FILE_GIMMICKS_1_TLB, FILE_MANJI_BLOCK, 0,
};
static unsigned short files_8[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_8, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX,
    FILE_KAGI, FILE_HANATABA_OTUKITAI_TLB, FILE_HANATABA_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_JUMP, 0,
};
static unsigned short files_9[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_9, FILE_OCS_4, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA,
    FILE_KABUTOGANI_UNI_TEX, FILE_ZYOUMAE, FILE_WATER_9, FILE_WATER_ST1_TEX, FILE_WATER_9_2, FILE_WATER_ST1_2_TEX, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX,
    FILE_KAKASI, FILE_PICKUPS_TLB, FILE_KOREZOU, FILE_GIMMICKS_1_TLB, FILE_KABUTOGANI, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_10[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_10, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_NORMAL_TOBIRA,
    FILE_KABUTOGANI_UNI_TEX, FILE_KAGI, FILE_GIMMICKS_1_TLB, FILE_HANGING_CEILING, FILE_TOGE_UNI_TEX, 0,
};
static unsigned short files_11[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_11, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX,
    FILE_ENEMIES_4_TLB, FILE_SIKAODORI, FILE_PICKUPS_TLB, 0,
};
static unsigned short files_12[] = {
    FILE_OBJECTS_12, FILE_OCS_5, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_TRAP_TLB, FILE_SANSYOKU_DANGO, FILE_PLATFORMS_TLB, FILE_LIFT,
    FILE_LIFT_UNI_TEX, FILE_WATER_12, FILE_WATER_ST1_TEX, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_STAGE_EFFECTS_TLB,
    0,
};
static unsigned short files_13[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_13, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX,
    FILE_ZYOUMAE, FILE_WATER_9, FILE_WATER_ST1_TEX, FILE_ENEMIES_4_TLB, FILE_KAKASI, FILE_GIMMICKS_1_TLB, FILE_KABUTOGANI, FILE_TRAP_TLB, FILE_TOGE, FILE_TOGE_UNI_TEX,
    FILE_PICKUPS_TLB, FILE_YAJIRUSHI, FILE_DANGO2, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_14[] = {
    FILE_OBJECTS_14, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_9, FILE_WATER_ST1_TEX, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX,
    FILE_ENEMIES_3_TLB, FILE_TENJOU_NINJA, FILE_TRAP_TLB, FILE_SANSYOKU_DANGO, 0,
};
static unsigned short files_15[] = {
    FILE_OBJECTS_15, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_POT_TLB, FILE_TUBO,
    FILE_ENEMIES_3_TLB, FILE_TENJOU_NINJA, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, 0,
};
static unsigned short files_16[] = {
    FILE_OBJECTS_16, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_POT_TLB, FILE_TUBO,
    FILE_GIMMICKS_1_TLB, FILE_HANGING_CEILING, FILE_TOGE_UNI_TEX, 0,
};
static unsigned short files_17[] = {
    FILE_OBJECTS_17, FILE_OCS_6, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_OTUKITAI_PRESENT,
    FILE_WATER_9, FILE_WATER_ST1_TEX, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_GIMMICKS_1_TLB, FILE_MANJI_BLOCK, 0,
};
static unsigned short files_18[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_18, FILE_ITEM_EFFECT, FILE_BAKUHATU, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX,
    FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, FILE_OTUKITAI_JUMP, FILE_SIKAODORI, FILE_KAGI, 0,
};
static unsigned short files_19[] = {
    FILE_OBJECTS_19, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, 0,
};
static unsigned short files_20[] = {
    FILE_OBJECTS_20, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_GIMMICKS_1_TLB, FILE_DAIBUTU_HAND,
    FILE_NIOU_TEX, FILE_ENEMIES_3_TLB, FILE_TENJOU_NINJA, FILE_ENEMIES_4_TLB, FILE_SIKAODORI, FILE_MANJI_BLOCK, 0,
};
static unsigned short files_21[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_21, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX,
    FILE_PICKUPS_TLB, 0,
};
static unsigned short files_22[] = {
    FILE_SC_BOSSNAME_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_22, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB,
    FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_SHOW_ATARI, FILE_MIRACLE_ITEM, FILE_HUSUMA, FILE_HUSUMA_TEX, FILE_GIMMICKS_1_TLB, FILE_CONGO_TSURAMI_TLB, FILE_NIOU,
    FILE_NIOU_TEX, 0,
};
static unsigned short files_23[] = {
    FILE_OBJECTS_23, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_24[] = {
    FILE_OBJECTS_24, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ZYOUMAE, 0,
};
static unsigned short files_25[] = {
    FILE_OBJECTS_25, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_BOMB, 0,
};
static unsigned short files_26[] = {
    FILE_SC_AGITO_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_26, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB,
    FILE_BOMB, FILE_MONOSHIRI_HOUSE_DEMO_TLB, FILE_BARON, FILE_BARON_TEX, FILE_PLATFORMS_TLB, FILE_LIFT, FILE_LIFT_UNI_TEX, FILE_SC_FACE_BARON, FILE_SC_FACE_PLAYER,
    FILE_HUSUMA, FILE_HUSUMA_TEX, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_PICKUPS_TLB, FILE_CONGO_TSURAMI_TLB, 0,
};
static unsigned short files_27[] = {
    FILE_OBJECTS_27, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_28[] = {
    FILE_OBJECTS_28, FILE_ITEM_EFFECT, FILE_BAKUHATU, FILE_PICKUPS_TLB, FILE_DANGO2, FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_29[] = {
    FILE_OBJECTS_29, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ZYOUMAE, 0,
};
static unsigned short files_30[] = {
    FILE_OBJECTS_30, FILE_ITEM_EFFECT, FILE_BAKUHATU, FILE_DOOR_TLB, FILE_ZYOUMAE, 0,
};
static unsigned short files_31[] = {
    FILE_OBJECTS_31, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ZYOUMAE, 0,
};
static unsigned short files_32[] = {
    FILE_OBJECTS_32, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_33[] = {
    FILE_OBJECTS_33, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_34[] = {
    FILE_OBJECTS_34, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_35[] = {
    FILE_OBJECTS_35, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_36[] = {
    FILE_OBJECTS_36, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_37[] = {
    FILE_OBJECTS_37, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_38[] = {
    FILE_OBJECTS_38, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_39[] = {
    FILE_OBJECTS_39, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_40[] = {
    FILE_SC_AGITO_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_40, FILE_OCS_7, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_TONOSAMA, FILE_TONOSAMA_UNI_TEX, FILE_YUKIHIME, FILE_TRAP_TLB, FILE_TEGATA, FILE_SC_FACE_PLAYER, FILE_DOOR_TLB, FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX, FILE_TONOSAMA_DEMO_TLB,
    0,
};
static unsigned short files_41[] = {
    FILE_OBJECTS_41, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_42[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_43[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_44[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_45[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_46[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_47[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_AGITO_TLB, FILE_OBJECTS_47, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB,
    FILE_ST2_DOOR, FILE_SHOW_ATARI, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_GIMMICKS_2_TLB, FILE_TAIMATU, FILE_TAIMATU_UNI_TEX, FILE_ENEMIES_1_TLB, FILE_OBA, 0,
};
static unsigned short files_48[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_48, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_48, FILE_WATER_ST2_TEX, FILE_WATER_EF_48,
    FILE_WATER_EF_TEX, FILE_PLATFORMS_TLB, FILE_LIFT, FILE_LIFT_UNI_TEX, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_SYOUGI, FILE_TAIMATU_UNI_TEX, FILE_POT_TLB,
    FILE_TUBO, FILE_PICKUPS_TLB, 0,
};
static unsigned short files_49[] = {
#ifdef JAPAN_0
    FILE_SC_KYOTU_TLB, FILE_SC_AGITO_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_49, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_GIMMICKS_1_TLB, FILE_EBISU_CAMERA,
    FILE_CAMERA_TEX, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_UFO_GAME, FILE_UFO_TEX, FILE_UFO_POWER, FILE_UFO_PANEL, FILE_KAGI,
    FILE_PICKUPS_TLB, FILE_POT_TLB, FILE_TUBO, 0,
#else
    FILE_SC_KYOTU_TLB, FILE_SC_AGITO_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_49, FILE_BAKUHATU,
    FILE_ITEM_EFFECT, FILE_GIMMICKS_1_TLB, FILE_EBISU_CAMERA, FILE_CAMERA_TEX, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_UFO_GAME, FILE_UFO_TEX, FILE_UFO_POWER,
    FILE_UFO_PANEL, FILE_KAGI, FILE_PICKUPS_TLB, 0,
#endif
};
static unsigned short files_50[] = {
    FILE_OBJECTS_50, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_TRAP_TLB, FILE_YARI, 0,
};
static unsigned short files_51[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_51, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_51,
    FILE_WATER_ST2_TEX, FILE_WATER_EF_51, FILE_WATER_EF_TEX, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, FILE_ENEMIES_4_TLB, FILE_KUBIDEKO, 0,
};
static unsigned short files_52[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_52, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_52, FILE_WATER_ST2_TEX, FILE_WATER_EF_52,
    FILE_WATER_EF_TEX, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_ENEMIES_4_TLB, FILE_KUBIDEKO, FILE_TRAP_TLB, FILE_YARI, FILE_GIMMICKS_1_TLB, FILE_YUSOU_ASIBA,
    FILE_PICKUPS_TLB, FILE_KOREZOU, 0,
};
static unsigned short files_53[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_53, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_ZYOUMAE,
    FILE_GIMMICKS_1_TLB, FILE_UFO_SEED, FILE_UFO_TEX, FILE_PLATFORMS_TLB, FILE_LIFT, FILE_LIFT_UNI_TEX, FILE_KAGI, FILE_ENEMIES_1_TLB, FILE_DARUMA_SAN, 0,
};
static unsigned short files_54[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_54, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_54, FILE_WATER_ST2_TEX, FILE_WATER_EF_54,
    FILE_WATER_EF_TEX, FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_ST2_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_PLATFORMS_TLB, FILE_SYOUGI, FILE_TAIMATU_UNI_TEX, FILE_PICKUPS_TLB, FILE_ENEMIES_4_TLB,
    FILE_KUBIDEKO, 0,
};
static unsigned short files_55[] = {
    FILE_OBJECTS_55, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST2_DOOR, 0,
};
static unsigned short files_56[] = {
    FILE_OBJECTS_56, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST2_DOOR, 0,
};
static unsigned short files_57[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_57, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_57, FILE_WATER_ST2_2_TEX, FILE_WATER_EF_57,
    FILE_WATER_EF_TEX, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, FILE_YAJIRUSHI, FILE_ENEMIES_1_TLB, FILE_OBA, 0,
};
static unsigned short files_58[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_58, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_ZYOUMAE,
    FILE_WATER_58, FILE_WATER_ST2_2_TEX, FILE_WATER_EF_58, FILE_WATER_EF_TEX, FILE_TRAP_TLB, FILE_STAGE_EFFECTS_TLB, FILE_YARI, FILE_ENEMIES_1_TLB, FILE_DARUMA_SAN, 0,
};
static unsigned short files_59[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_59, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_59, FILE_WATER_ST2_2_TEX, FILE_WATER_EF_59,
    FILE_WATER_EF_TEX, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_ENEMIES_1_TLB, FILE_OBA, FILE_KAGI, 0,
};
static unsigned short files_60[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_60, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_PLATFORMS_TLB, FILE_LIFT, FILE_LIFT_UNI_TEX,
    FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_ST2_DOOR, FILE_ENEMIES_2_TLB, FILE_HANAFUDA, FILE_ENEMIES_1_TLB, FILE_DARUMA_SAN, 0,
};
static unsigned short files_61[] = {
    FILE_OBJECTS_61, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST2_DOOR, 0,
};
static unsigned short files_62[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_62, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_62, FILE_WATER_ST2_2_TEX, FILE_WATER_EF_62,
    FILE_WATER_EF_TEX, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_KAGI, FILE_GIMMICKS_2_TLB, FILE_UDON, FILE_TAIMATU_UNI_TEX, FILE_ENEMIES_1_TLB, FILE_DARUMA_SAN,
    FILE_ENEMIES_2_TLB, FILE_HANAFUDA, 0,
};
static unsigned short files_63[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_63, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB,
    FILE_ST2_DOOR, FILE_ZYOUMAE, FILE_WATER_63, FILE_WATER_ST2_2_TEX, FILE_WATER_EF_63, FILE_WATER_EF_TEX, FILE_STAGE_EFFECTS_TLB, FILE_GIMMICKS_2_TLB, FILE_UDON,
    FILE_TAIMATU_UNI_TEX, FILE_TURNER, FILE_PICKUPS_TLB, FILE_TRAP_TLB, FILE_TOGE, FILE_TOGE_UNI_TEX, FILE_DANGO2, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, 0,
};
static unsigned short files_64[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_64, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_ENEMIES_1_TLB,
    FILE_OBA, FILE_DARUMA_SAN, FILE_KAGI, 0,
};
static unsigned short files_65[] = {
    FILE_OBJECTS_65, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_ZYOUMAE, FILE_TRAP_TLB, FILE_SKIPPING, 0,
};
static unsigned short files_66[] = {
    FILE_OBJECTS_66, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_67[] = {
    FILE_SC_AGITO_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_67, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_67,
    FILE_WATER_ST2_2_TEX, FILE_WATER_EF_67, FILE_WATER_EF_TEX, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_ENEMIES_1_TLB, FILE_OBA, FILE_GIMMICKS_2_TLB, FILE_USO_ASIBA,
    FILE_KAGI, FILE_PICKUPS_TLB, FILE_OOIRI, 0,
};
static unsigned short files_68[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_68, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_ZYOUMAE,
    FILE_ENEMIES_1_TLB, FILE_DARUMA_SAN, FILE_ENEMIES_2_TLB, FILE_HANAFUDA, 0,
};
static unsigned short files_69[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_69, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENE_WACT31_TLB, FILE_BIRRIYARD_BALL, FILE_DOOR_TLB,
    FILE_ZYOUMAE, FILE_ST2_DOOR, FILE_KAGI, 0,
};
static unsigned short files_70[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_70, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_70, FILE_WATER_ST2_2_TEX, FILE_WATER_EF_70,
    FILE_WATER_EF_TEX, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_TRAP_TLB, FILE_TOGE, FILE_TOGE_UNI_TEX, FILE_PICKUPS_TLB, FILE_DANGO2, FILE_ENEMIES_1_TLB,
    FILE_OBA, FILE_ENEMIES_4_TLB, FILE_KUBIDEKO, FILE_KAGI, 0,
};
static unsigned short files_71[] = {
    FILE_OBJECTS_71, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_72[] = {
    FILE_OBJECTS_72, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_PLATFORMS_TLB, FILE_LIFT, FILE_LIFT_UNI_TEX, 0,
};
static unsigned short files_73[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_AGITO_TLB, FILE_SC_BOSSNAME_TLB, FILE_SC_FACE_COLON, FILE_SC_FACE_DANSHIN, FILE_SC_FACE_PLAYER,
    FILE_OBJECTS_73, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_PLATFORMS_TLB, FILE_LIFT, FILE_LIFT_UNI_TEX, FILE_MIRACLE_ITEM, FILE_COLON,
    FILE_DANSHIN, FILE_DANSHIN_RANKO_TEX, FILE_WATER_EF_73, FILE_WATER_EF_TEX, FILE_WATER_73, FILE_WATER_ST2_2_TEX, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_SIGNBOARD,
    FILE_DARUMA_TLB, FILE_DARUMA, FILE_MIRACLE_FLOWER_DEMO_TLB, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_74[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_75[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_76[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_77[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_78[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_79[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_80[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_81[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_82[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_CONGO_TSURAMI_TLB, FILE_YUUREI, FILE_TONOSAMA_UNI_TEX, FILE_MIRACLE_ITEM, FILE_COLON, 0,
};
static unsigned short files_83[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_84[] = {
    FILE_OBJECTS_84, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_OTUKITAI_PRESENT, FILE_GIMMICKS_1_TLB,
    FILE_MANJI_BLOCK, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_85[] = {
    FILE_OBJECTS_85, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST2_DOOR, FILE_SHOW_ATARI, FILE_GIMMICKS_2_TLB, FILE_TAIMATU,
    FILE_TAIMATU_UNI_TEX, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_86[] = {
    FILE_OBJECTS_86, FILE_OCS_5, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_TRAP_TLB, FILE_SANSYOKU_DANGO, FILE_PLATFORMS_TLB, FILE_LIFT,
    FILE_LIFT_UNI_TEX, FILE_WATER_12, FILE_WATER_ST1_TEX, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, FILE_OTUKITAI, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_87[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_88[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_89[] = {
    FILE_OBJECTS_89, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENE_WACT31_TLB, FILE_BIRRIYARD_BALL, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_90[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_90, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ST3_ASIBA, FILE_ST3_TEX, FILE_GIMMICKS_2_TLB,
    FILE_CYOUTIN, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_SIKAODORI, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_GIMMICKS_1_TLB, FILE_HANGING_CEILING, FILE_TOGE_UNI_TEX,
    FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_91[] = {
    FILE_OTUKITAI, FILE_SC_KYOTU_TLB, FILE_OBJECTS_91, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_GIMMICKS_2_TLB, FILE_CYOUTIN,
    FILE_ST3_TEX, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX, FILE_PICKUPS_TLB, FILE_DANGO2, FILE_POT_TLB, FILE_TUBO,
    FILE_ROLLING_OBJECTS_TLB, FILE_ENEMIES_3_TLB, FILE_KADOMATU, 0,
};
static unsigned short files_92[] = {
    FILE_SC_AGITO_TLB, FILE_OBJECTS_92, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_GIMMICKS_2_TLB, FILE_CYOUTIN, FILE_ST3_TEX,
    FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_ST3_ASIBA, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_SIGNBOARD, FILE_ENEMIES_3_TLB, FILE_KITUNE_OMEN, FILE_PLATFORMS_TLB,
    FILE_SIKAODORI, 0,
};
static unsigned short files_93[] = {
    FILE_OBJECTS_93, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ST3_ASIBA, FILE_ST3_TEX, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_PLATFORMS_TLB,
    FILE_PICKUPS_TLB, FILE_DANGO2, FILE_ENEMIES_2_TLB, FILE_YOROI, 0,
};
static unsigned short files_94[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_94, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ST3_ASIBA, FILE_ST3_TEX, FILE_DOOR_TLB,
    FILE_ST3_DOOR, FILE_KAGI, FILE_POT_TLB, FILE_TUBO, FILE_PLATFORMS_TLB, FILE_ENEMIES_1_TLB, FILE_HIKESHI, 0,
};
static unsigned short files_95[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_95, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_95, FILE_WATER_ST3_TEX, FILE_WATER_95_2,
    FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ST3_TEX, FILE_TRAP_TLB, FILE_TOGE, FILE_TOGE_UNI_TEX, FILE_PICKUPS_TLB, FILE_KOREZOU,
    FILE_POT_TLB, FILE_TUBO, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_96[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_96, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ST3_TEX,
    FILE_ZYOUMAE, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX, FILE_PICKUPS_TLB, FILE_OOIRI, FILE_SENSHA_TLB, FILE_SENSHA, FILE_ENEMIES_3_TLB, FILE_KADOMATU,
    0,
};
static unsigned short files_97[] = {
    FILE_OBJECTS_97, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_97, FILE_WATER_ST3_TEX, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ST3_TEX,
    FILE_STAGE_EFFECTS_TLB, FILE_GIMMICKS_1_TLB, FILE_MANJI_BLOCK, FILE_SENSHA_TLB, FILE_SENSHA, FILE_ENEMIES_3_TLB, FILE_KADOMATU, FILE_ENEMIES_5_TLB, FILE_TATUNOOTOSIGO, 0,
};
static unsigned short files_98[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_98, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_98, FILE_WATER_ST3_TEX, FILE_ST3_ASIBA,
    FILE_ST3_TEX, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_PLATFORMS_TLB, FILE_GIMMICKS_1_TLB, FILE_MEAT_HAMMER, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_99[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_99, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_GIMMICKS_2_TLB, FILE_CYOUTIN, FILE_ST3_TEX,
    FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ROLLING_OBJECTS_TLB, FILE_ENEMIES_2_TLB, FILE_YOROI, FILE_PICKUPS_TLB, FILE_YAJIRUSHI, FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_100[] = {
    FILE_SC_AGITO_TLB, FILE_OBJECTS_100, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_100, FILE_WATER_ST3_TEX, FILE_DOOR_TLB,
    FILE_ST3_DOOR, FILE_ST3_TEX, FILE_SIGNBOARD, FILE_PLATFORMS_TLB, FILE_DRUM, FILE_ASIBA5_UNI_TEX, FILE_ENEMIES_1_TLB, FILE_HIKESHI, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_101[] = {
    FILE_OBJECTS_101, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ST3_TEX, FILE_GIMMICKS_2_TLB, FILE_FALL_BOMB,
    FILE_ENEMIES_2_TLB, FILE_YOROI, 0,
};
static unsigned short files_102[] = {
    FILE_OBJECTS_102, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ST3_TEX, FILE_PICKUPS_TLB, FILE_DANGO2,
    FILE_ENEMIES_3_TLB, FILE_KADOMATU, FILE_GIMMICKS_2_TLB, FILE_FALL_BOMB, 0,
};
static unsigned short files_103[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_103, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB,
    FILE_ZYOUMAE, FILE_ST3_DOOR, FILE_ST3_TEX, FILE_GIMMICKS_1_TLB, FILE_LADDER_LONG, FILE_DOOR_DOTYU_UNI_TEX, FILE_PICKUPS_TLB, FILE_POT_TLB, FILE_TUBO, FILE_DANGO2,
    0,
};
static unsigned short files_104[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_104, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ST3_TEX,
    FILE_ZYOUMAE, FILE_ENEMIES_1_TLB, FILE_HIKESHI, FILE_ENEMIES_2_TLB, FILE_YOROI, 0,
};
static unsigned short files_105[] = {
    FILE_OBJECTS_105, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_105, FILE_WATER_ST3_TEX, FILE_ST3_ASIBA, FILE_ST3_TEX, FILE_DOOR_TLB,
    FILE_ST3_DOOR, FILE_ENEMIES_3_TLB, FILE_KITUNE_OMEN, FILE_SENSHA_TLB, FILE_SENSHA, FILE_ENEMIES_1_TLB, FILE_HIKESHI, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_106[] = {
    FILE_OBJECTS_106, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ST3_TEX, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID,
    FILE_DOOR_DOTYU_UNI_TEX, FILE_MANJI_BLOCK, FILE_ENEMIES_3_TLB, FILE_KADOMATU, FILE_ENEMIES_2_TLB, FILE_YOROI, FILE_SENSHA_TLB, FILE_SENSHA, 0,
};
static unsigned short files_107[] = {
    FILE_OBJECTS_107, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ST3_TEX, FILE_ENEMIES_3_TLB, FILE_KADOMATU,
    FILE_GIMMICKS_2_TLB, FILE_HINA, 0,
};
static unsigned short files_108[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_108, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ST3_ASIBA,
    FILE_ST3_TEX, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_KAGI, FILE_POT_TLB,
    FILE_TUBO, FILE_PICKUPS_TLB, 0,
};
static unsigned short files_109[] = {
    FILE_OBJECTS_109, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ST3_TEX,
    FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX, FILE_ENEMIES_2_TLB, FILE_YOROI, FILE_ENEMIES_3_TLB, FILE_KADOMATU, FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_110[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_110, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_110,
    FILE_WATER_ST3_TEX, FILE_WATER_110_2, FILE_ST3_ASIBA, FILE_ST3_TEX, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_GIMMICKS_1_TLB, FILE_ICE_KUNAI, FILE_KUNAI_TEX,
    FILE_LADDER_LONG, FILE_DOOR_DOTYU_UNI_TEX, FILE_ENEMIES_1_TLB, FILE_HIKESHI, FILE_ENEMIES_3_TLB, FILE_KADOMATU, FILE_POT_TLB, FILE_TUBO, FILE_PICKUPS_TLB, FILE_STAGE_EFFECTS_TLB,
    0,
};
static unsigned short files_111[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_111, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_111, FILE_WATER_ST3_TEX, FILE_WATER_111_2,
    FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_STAGE_EFFECTS_TLB, FILE_WATER_RING, FILE_WATER_RING_UNI_TEX, FILE_SHOW_ATARI, FILE_DOOR_TLB,
    FILE_ST3_DOOR, FILE_ST3_TEX, FILE_PICKUPS_TLB, FILE_DANGO2, FILE_GIMMICKS_1_TLB, FILE_LADDER_LONG, FILE_DOOR_DOTYU_UNI_TEX, FILE_LADDER_MID, FILE_GIMMICKS_2_TLB, FILE_KOI,
    FILE_ENEMIES_1_TLB, FILE_HIKESHI, FILE_ENEMIES_3_TLB, FILE_KADOMATU, 0,
};
static unsigned short files_112[] = {
    FILE_OBJECTS_112, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_112, FILE_WATER_ST3_TEX, FILE_SHOW_ATARI, FILE_ENEMIES_4_TLB, FILE_OTUKITAI,
    FILE_OTUKITAI_UNI_TEX, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ST3_TEX, FILE_STAGE_EFFECTS_TLB, FILE_ENEMIES_3_TLB, FILE_KADOMATU, FILE_ENEMIES_1_TLB, FILE_HIKESHI, 0,
};
static unsigned short files_113[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_AGITO_TLB, FILE_SC_BOSSNAME_TLB, FILE_SC_IGA_TLB, FILE_SC_FACE_SHALON, FILE_SC_FACE_PLAYER,
    FILE_SC_FACE_RANKO, FILE_OBJECTS_113, FILE_OCS_8, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_MIRACLE_ITEM, FILE_SHALON, FILE_RANKO,
    FILE_DANSHIN_RANKO_TEX, FILE_DOOR_TLB, FILE_ST3_DOOR, FILE_ST3_TEX, FILE_SIGNBOARD, FILE_CONGO_TSURAMI_TLB, FILE_YUUREI, FILE_TONOSAMA_UNI_TEX, FILE_MIRACLE_STAR_DEMO_TLB, 0,
};
static unsigned short files_114[] = {
    FILE_OBJECTS_114, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_115[] = {
    FILE_OBJECTS_115, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_116[] = {
    FILE_OBJECTS_116, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_117[] = {
    FILE_OBJECTS_117, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_118[] = {
    FILE_OBJECTS_118, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_119[] = {
    FILE_OBJECTS_119, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_120[] = {
    FILE_OBJECTS_120, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_121[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_122[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_123[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_124[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_125[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_126[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_127[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_128[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_128, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_129[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_129, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_KAGI,
    FILE_STEAM_TLB, FILE_GIMMICKS_1_TLB, FILE_ST4_SHADE, FILE_YAE_BAZOOKA, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_130[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_130, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_ENEMIES_4_TLB,
    FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_ST4_DOOR, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX, FILE_ST4_SHADE, FILE_PICKUPS_TLB, FILE_OOIRI,
    FILE_KAGI, FILE_ENEMIES_2_TLB, FILE_KANI, FILE_POWER_OTUKITAI_TLB, FILE_ENTRANCE_SIGN, FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_131[] = {
    FILE_OBJECTS_131, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_131, FILE_WATER_ST4_TEX, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_STAGE_EFFECTS_TLB,
    FILE_ENEMIES_5_TLB, FILE_TATUNOOTOSIGO, FILE_GIMMICKS_1_TLB, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_132[] = {
    FILE_OBJECTS_132, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_GIMMICKS_1_TLB, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_133[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_133, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_ST3_ASIBA,
    FILE_ST3_TEX, FILE_ST4_DOOR, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX, FILE_ENEMIES_3_TLB, FILE_KITUNE_OMEN, FILE_BELCON4, FILE_STEAM_TLB, FILE_KAGI,
    FILE_PICKUPS_TLB, FILE_DANGO2, FILE_ENTRANCE_SIGN, FILE_PLATFORMS_TLB, 0,
};
static unsigned short files_134[] = {
    FILE_OBJECTS_134, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_134, FILE_WATER_ST4_TEX, FILE_GIMMICKS_1_TLB, FILE_TOFU, FILE_DOOR_TLB,
    FILE_ST4_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX, FILE_ST4_SHADE, FILE_ENEMIES_4_TLB, FILE_KUBIDEKO, FILE_ENEMIES_5_TLB, FILE_TATUNOOTOSIGO, FILE_MANJI_BLOCK,
    FILE_ENTRANCE_SIGN, FILE_ENEMIES_1_TLB, 0,
};
static unsigned short files_135[] = {
    FILE_OBJECTS_135, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SOUP_135, FILE_SOUP_TEX, FILE_GIMMICKS_1_TLB, FILE_TOFU, FILE_DOOR_TLB,
    FILE_ST4_DOOR, FILE_ENEMIES_1_TLB, FILE_STAGE_EFFECTS_TLB, FILE_ENEMIES_5_TLB, FILE_D_UNI, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_136[] = {
    FILE_OBJECTS_136, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SOUP_136, FILE_SOUP_TEX, FILE_STAGE_EFFECTS_TLB, FILE_GIMMICKS_1_TLB, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_137[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_137, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_WATER_137,
    FILE_WATER_ST4_TEX, FILE_ST4_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_KAGI, FILE_ENEMIES_3_TLB, FILE_SYOUYU_UO, FILE_ENEMIES_5_TLB, FILE_D_UNI, FILE_GIMMICKS_1_TLB, FILE_ENTRANCE_SIGN,
    0,
};
static unsigned short files_138[] = {
    FILE_OBJECTS_138, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ST4_ASIBA, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_STEAM_TLB, FILE_PLATFORMS_TLB,
    FILE_LIFT, FILE_LIFT_UNI_TEX, FILE_ENEMIES_4_TLB, FILE_KUBIDEKO, FILE_GIMMICKS_1_TLB, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_139[] = {
    FILE_SC_AJITO2_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_139, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_GIMMICKS_2_TLB,
    FILE_APPEAR_ASIBA, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_STEAM_TLB, FILE_KAGI, FILE_GIMMICKS_1_TLB, FILE_ENTRANCE_SIGN, FILE_SIGNBOARD, 0,
};
static unsigned short files_140[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_140, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_GIMMICKS_2_TLB,
    FILE_APPEAR_ASIBA, FILE_ST4_DOOR, FILE_ENEMIES_2_TLB, FILE_KANI, FILE_GIMMICKS_1_TLB, FILE_ST4_SHADE, FILE_LADDER_LONG, FILE_DOOR_DOTYU_UNI_TEX, FILE_ENEMIES_3_TLB, FILE_KITUNE_OMEN,
    FILE_ST3_TEX, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_141[] = {
    FILE_OBJECTS_141, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_SIKAODORI, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_POT_TLB,
    FILE_TUBO, FILE_PICKUPS_TLB, FILE_DANGO2, FILE_GIMMICKS_1_TLB, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_142[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_142, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_ENEMIES_2_TLB,
    FILE_WAGASHI, FILE_KAGI, FILE_GIMMICKS_1_TLB, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_143[] = {
    FILE_OBJECTS_143, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_144[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_144, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX,
    FILE_HANATABA_OTUKITAI_TLB, FILE_D_KTE_B_BOMB, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_PICKUPS_TLB, FILE_OOIRI, FILE_POT_TLB, FILE_TUBO, FILE_GIMMICKS_1_TLB, FILE_ST4_SHADE,
    FILE_ENEMIES_2_TLB, FILE_KANI, FILE_POWER_OTUKITAI_TLB, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_145[] = {
    FILE_SC_AJITO2_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_145, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_145,
    FILE_WATER_ST4_TEX, FILE_WATER_145_2, FILE_SOUP_145, FILE_SOUP_TEX, FILE_GIMMICKS_2_TLB, FILE_APPEAR_ASIBA, FILE_ST4_ASIBA, FILE_ENEMIES_5_TLB, FILE_D_UNI,
    FILE_SHOW_ATARI, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_SIGNBOARD, FILE_GIMMICKS_1_TLB, FILE_ST4_SHADE, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, FILE_KOREZOU, FILE_DANGO2,
    FILE_PLATFORMS_TLB, FILE_LIFT, FILE_LIFT_UNI_TEX, FILE_PROPELLER, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_146[] = {
    FILE_OBJECTS_146, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_147[] = {
    FILE_OBJECTS_147, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_148[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_148, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_148, FILE_WATER_ST4_TEX, FILE_GIMMICKS_2_TLB,
    FILE_JTORO, FILE_SUSI_TEX, FILE_ENEMIES_2_TLB, FILE_JGYOKU, FILE_JEBI, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_STAGE_EFFECTS_TLB, FILE_KAGI, FILE_ST4_SUSI,
    FILE_GIMMICKS_1_TLB, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_149[] = {
    FILE_OBJECTS_149, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_STEAM_TLB, FILE_ENEMIES_4_TLB, FILE_SISIGASIRA,
    FILE_GIMMICKS_1_TLB, FILE_MANJI_BLOCK, FILE_POT_TLB, FILE_TUBO, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_150[] = {
    FILE_OBJECTS_150, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, FILE_HANATABA_OTUKITAI_TLB, FILE_D_KTE_B_BOMB,
    FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_ENEMIES_2_TLB, FILE_WAGASHI, FILE_POWER_OTUKITAI_TLB, FILE_GIMMICKS_1_TLB, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_151[] = {
    FILE_OBJECTS_151, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ST3_ASIBA, FILE_ST3_TEX, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_STEAM_TLB,
    FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX, FILE_MANJI_BLOCK, FILE_ENTRANCE_SIGN, FILE_PLATFORMS_TLB, 0,
};
static unsigned short files_152[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_152, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SOUP_152, FILE_SOUP_TEX, FILE_SOUP_136,
    FILE_GIMMICKS_1_TLB, FILE_TOFU, FILE_ST4_ASIBA, FILE_PLATFORMS_TLB, FILE_DOOR_TLB, FILE_ST4_DOOR, FILE_LIFT, FILE_LIFT_UNI_TEX, FILE_ENTRANCE_SIGN, FILE_STAGE_EFFECTS_TLB,
    FILE_PICKUPS_TLB, FILE_YAJIRUSHI, FILE_ENEMIES_1_TLB, 0,
};
static unsigned short files_153[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_153, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_153, FILE_WATER_ST4_TEX, FILE_DOOR_TLB,
    FILE_ZYOUMAE, FILE_ENEMIES_4_TLB, FILE_SIKAODORI, FILE_GIMMICKS_1_TLB, FILE_TOFU, FILE_ST4_DOOR, FILE_LADDER_LONG, FILE_DOOR_DOTYU_UNI_TEX, FILE_ST4_SHADE, FILE_STAGE_EFFECTS_TLB,
    FILE_PICKUPS_TLB, FILE_DANGO2, FILE_KAKASI, FILE_PLATFORMS_TLB, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_154[] = {
    FILE_OBJECTS_154, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_155[] = {
    FILE_OBJECTS_155, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_156[] = {
    FILE_OBJECTS_156, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_157[] = {
    FILE_SC_AJITO2_TLB, FILE_SC_IGA_TLB, FILE_OBJECTS_157, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DANSHIN,
    FILE_DANSHIN_RANKO_TEX, FILE_RANKO, FILE_POLON, FILE_SC_FACE_DANSHIN, FILE_SC_FACE_RANKO, FILE_SC_FACE_PLAYER, FILE_SC_FACE_POLON, FILE_SC_FACE_KOREZOU, FILE_DOOR_TLB,
    FILE_ST4_DOOR, FILE_DEMO_WACT7_TLB, FILE_GIMMICKS_1_TLB, FILE_ENTRANCE_SIGN, 0,
};
static unsigned short files_158[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_159[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_160[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_161[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_162[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_163[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_164[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_165[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_166[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_167[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_168[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_168, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX,
    FILE_ZYOUMAE, FILE_ENEMIES_2_TLB, FILE_HANNYA, 0,
};
static unsigned short files_169[] = {
    FILE_OBJECTS_169, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, FILE_HANATABA_OTUKITAI_TLB, FILE_D_KTE_B_BOMB,
    FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_PICKUPS_TLB, FILE_DANGO2, FILE_ENEMIES_3_TLB, FILE_KABUKIMONO, 0,
};
static unsigned short files_170[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_170, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX,
    FILE_ZYOUMAE, FILE_WATER_170, FILE_WATER_TEX, FILE_STAGE_EFFECTS_TLB, FILE_KAGI, FILE_POT_TLB, FILE_TUBO, FILE_PICKUPS_TLB, FILE_DANGO2, FILE_ENEMIES_4_TLB,
    FILE_KUBIDEKO, 0,
};
static unsigned short files_171[] = {
    FILE_OBJECTS_171, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_GIMMICKS_1_TLB, FILE_BLADE, FILE_METAL_TEX, FILE_DOOR_TLB, FILE_TOBIRA5,
    FILE_TOBIRA5_UNI_TEX, 0,
};
static unsigned short files_172[] = {
    FILE_OBJECTS_172, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_GIMMICKS_1_TLB, FILE_BLADE, FILE_METAL_TEX, FILE_DOOR_TLB, FILE_TOBIRA5,
    FILE_TOBIRA5_UNI_TEX, 0,
};
static unsigned short files_173[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_173, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_MAGMA_173, FILE_MAGMA5_TEX, FILE_GIMMICKS_2_TLB,
    FILE_SENSU, FILE_ASIBA5_UNI_TEX, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_GIMMICKS_1_TLB, FILE_LADDER_LONG, FILE_DOOR_DOTYU_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB,
    FILE_DANGO2, FILE_KAGI, 0,
};
static unsigned short files_174[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_174, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ZABUTON, FILE_ASIBA5_UNI_TEX, FILE_WAVE_174,
    FILE_WAVE_TEX, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_ENEMIES_4_TLB, FILE_KUBIDEKO, FILE_STAGE_EFFECTS_TLB, FILE_PLATFORMS_TLB, FILE_GIMMICKS_1_TLB, FILE_IRON_BOX,
    FILE_BOX_TEX, FILE_KAGI, FILE_MANJI_BLOCK, FILE_PICKUPS_TLB, FILE_KOREZOU, 0,
};
static unsigned short files_175[] = {
    FILE_OBJECTS_175, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WAVE_175, FILE_WAVE_TEX, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX,
    FILE_STAGE_EFFECTS_TLB, FILE_PLATFORMS_TLB, FILE_DRUM, FILE_ASIBA5_UNI_TEX, FILE_ENEMIES_4_TLB, FILE_KUBIDEKO, 0,
};
static unsigned short files_176[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_176, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX,
    FILE_ZYOUMAE, FILE_MAGMA_173, FILE_MAGMA5_TEX, FILE_STAGE_EFFECTS_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER_LONG, FILE_DOOR_DOTYU_UNI_TEX, FILE_GIMMICKS_2_TLB, FILE_SENSU, FILE_ASIBA5_UNI_TEX,
    FILE_PICKUPS_TLB, 0,
};
static unsigned short files_177[] = {
    FILE_OBJECTS_177, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WAVE_177, FILE_WAVE_TEX, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX,
    FILE_STAGE_EFFECTS_TLB, FILE_ENEMIES_4_TLB, FILE_KUBIDEKO, 0,
};
static unsigned short files_178[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_178, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB,
    FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_ZYOUMAE, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_ASIBA5, FILE_ASIBA5_UNI_TEX, FILE_GIMMICKS_1_TLB,
    FILE_LADDER_LONG, FILE_DOOR_DOTYU_UNI_TEX, FILE_SWITCHES_TLB, FILE_SWITCH, FILE_PICKUPS_TLB, 0,
};
static unsigned short files_179[] = {
    FILE_OBJECTS_179, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_179, FILE_WATER_TEX, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX,
    FILE_ENEMIES_2_TLB, FILE_HANNYA, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_180[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_180, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_GIMMICKS_1_TLB, FILE_DOOR_TLB, FILE_TOBIRA5,
    FILE_TOBIRA5_UNI_TEX, FILE_ASIBA5, FILE_ASIBA5_UNI_TEX, FILE_KAGI, FILE_PLATFORMS_TLB, 0,
};
static unsigned short files_181[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_181, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ASIBA5_UNI_TEX, FILE_WAVE_181, FILE_WAVE_TEX,
    FILE_WAVE_181_2, FILE_WAVE5, FILE_ASIBA5_UNI_TEX, FILE_WAVE_181_3, FILE_ASIBA5, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_DOOR_TLB, FILE_TOBIRA5,
    FILE_TOBIRA5_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_KAGI, 0,
};
static unsigned short files_182[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_182, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_TOBIRA5,
    FILE_TOBIRA5_UNI_TEX, FILE_ASIBA5, FILE_ASIBA5_UNI_TEX, FILE_WATER_182, FILE_WATER_TEX, FILE_ENEMIES_5_TLB, FILE_TATUNOOTOSIGO, FILE_SWITCHES_TLB, FILE_SWITCH, FILE_GIMMICKS_1_TLB,
    FILE_STAGE_EFFECTS_TLB, FILE_GLASS5, FILE_PICKUPS_TLB, FILE_OOIRI, FILE_YAJIRUSHI, FILE_DANGO2, FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_183[] = {
#if defined(JAPAN_0) || defined(JAPAN_1)
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_183, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_ST5_BOMB_DOOR,
    FILE_ASIBA5_UNI_TEX, FILE_HANATABA_OTUKITAI_TLB, FILE_HANATABA_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_D_KTE_C_SHADOW, FILE_ENEMIES_3_TLB, FILE_MUSICAL, FILE_POWER_OTUKITAI_TLB, 0,
#else
    FILE_SC_KYOTU_TLB, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_ST5_BOMB_DOOR, FILE_ASIBA5_UNI_TEX,
    FILE_HANATABA_OTUKITAI_TLB, FILE_HANATABA_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_D_KTE_C_SHADOW, FILE_ENEMIES_3_TLB, FILE_MUSICAL, FILE_POWER_OTUKITAI_TLB, FILE_OBJECTS_183, 0,
#endif
};
static unsigned short files_184[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_184, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_ZYOUMAE, FILE_TOBIRA5,
    FILE_TOBIRA5_UNI_TEX, FILE_MIRROR, FILE_ASIBA5_UNI_TEX, FILE_ENEMIES_1_TLB, FILE_DANSER_LEGS, 0,
};
static unsigned short files_185[] = {
    FILE_OBJECTS_185, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ASIBA5, FILE_ASIBA5_UNI_TEX, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX,
    FILE_GIMMICKS_1_TLB, FILE_LADDER_LONG, FILE_DOOR_DOTYU_UNI_TEX, FILE_PLATFORMS_TLB, FILE_GLASS5, 0,
};
static unsigned short files_186[] = {
    FILE_OBJECTS_186, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ASIBA5, FILE_ASIBA5_UNI_TEX, FILE_SHOW_ATARI, FILE_DOOR_TLB, FILE_TOBIRA5,
    FILE_TOBIRA5_UNI_TEX, FILE_PLATFORMS_TLB, FILE_BELCON5, FILE_SWITCHES_TLB, FILE_SWITCH, FILE_GIMMICKS_1_TLB, FILE_MANJI_BLOCK, FILE_GLASS5, FILE_PICKUPS_TLB, FILE_DANGO2,
    FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_187[] = {
    FILE_OBJECTS_187, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ASIBA5, FILE_ASIBA5_UNI_TEX, FILE_GIMMICKS_1_TLB, FILE_IRON_BOX, FILE_BOX_TEX,
    FILE_MAGMA_173, FILE_MAGMA5_TEX, FILE_SHOW_ATARI, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_GLASS5, FILE_ENEMIES_5_TLB, FILE_SWITCHES_TLB,
    FILE_SWITCH, 0,
};
static unsigned short files_188[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_188, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX,
    FILE_OTUKITAI_JUMP, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_MIRROR, FILE_ASIBA5_UNI_TEX, FILE_POWER_OTUKITAI_TLB, FILE_PICKUPS_TLB, FILE_POT_TLB, FILE_TUBO,
    FILE_GIMMICKS_1_TLB, FILE_GLASS5, 0,
};
static unsigned short files_189[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_189, FILE_OCS_0, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ASIBA5, FILE_ASIBA5_UNI_TEX,
    FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, FILE_HANATABA_OTUKITAI_TLB, FILE_D_KTE_B_BOMB, FILE_SHOW_ATARI, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_POWER_OTUKITAI_TLB,
    FILE_SWITCHES_TLB, FILE_SWITCH, FILE_GIMMICKS_1_TLB, FILE_PILLAR5, FILE_KAGI, 0,
};
static unsigned short files_190[] = {
    FILE_OBJECTS_190, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_GIMMICKS_1_TLB, FILE_GLASS5,
    FILE_PICKUPS_TLB, FILE_DANGO2, FILE_ENEMIES_3_TLB, FILE_MUSICAL, FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_191[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_191, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX,
    FILE_HANATABA_OTUKITAI_TLB, FILE_D_KTE_B_BOMB, FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_PICKUPS_TLB, FILE_POWER_OTUKITAI_TLB, FILE_ENEMIES_3_TLB, FILE_MUSICAL, 0,
};
static unsigned short files_192[] = {
    FILE_HAIKEI_SPACE, FILE_SC_KYOTU_TLB, FILE_SC_AJITO2_TLB, FILE_OBJECTS_192, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_DOOR_TLB, FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX, FILE_SIGNBOARD, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX, FILE_ROTATING_ROOM, FILE_ROTATING_ROOM_UNI_TEX, FILE_ENEMIES_4_TLB,
    FILE_SYANSYAN, 0,
};
static unsigned short files_193[] = {
    FILE_SC_AJITO2_TLB, FILE_SC_DANSHIN_TLB, FILE_SC_IGA_TLB, FILE_SC_FACE_DANSHIN, FILE_SC_FACE_RANKO, FILE_SC_FACE_PLAYER,
    FILE_OBJECTS_193, FILE_OCS_9, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_KUNAI_TEX, FILE_CAMERA_TEX, FILE_DOOR_TLB, FILE_TOBIRA5,
    FILE_TOBIRA5_UNI_TEX, FILE_SONG_DEMO_TLB, FILE_DEMO_WACT6_TLB, 0,
};
static unsigned short files_194[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_195[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_196[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_197[] = {
    FILE_HAIKEI_SPACE, FILE_OBJECTS_197, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SIGNBOARD, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_ROTATING_ROOM, FILE_ROTATING_ROOM_UNI_TEX, FILE_ENEMIES_4_TLB, FILE_SYANSYAN, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_198[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_199[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_200[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_300[] = {
    FILE_TREE, FILE_TREE_DOUCHU_0, FILE_SC_KAI_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_300, FILE_BAKUHATU,
    FILE_ITEM_EFFECT, FILE_WATER_300, FILE_WATER_TEX, FILE_WATER_300_2, FILE_MINIMAP_300, FILE_SAKURA, FILE_SAKURA_UNI_TEX, FILE_DOOR_TLB, FILE_DOOR_DOTYU,
    FILE_DOOR_DOTYU_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, FILE_OTUKITAI, FILE_SISIGASIRA, FILE_POT_TLB, FILE_TUBO,
    0,
};
static unsigned short files_301[] = {
    FILE_SC_FUJI_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_301, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ROLLING_OBJECTS_TLB,
    FILE_ROLLING_ROCK, FILE_MINIMAP_301, FILE_LOG_ASIBA, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_PICKUPS_TLB, FILE_ENEMIES_4_TLB, FILE_SISIGASIRA, FILE_GIMMICKS_1_TLB,
    FILE_LADDER_MID, FILE_LADDER_LONG, FILE_PLATFORMS_TLB, FILE_KAKASI, FILE_DANGO2, FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_302[] = {
    FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_302, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_MINIMAP_302, FILE_LOG_ASIBA, FILE_PLATFORMS_TLB,
    FILE_ROLLING_OBJECTS_TLB, FILE_SYAKU, 0,
};
static unsigned short files_303[] = {
    FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_303, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_MINIMAP_303, FILE_DOOR_TLB, FILE_DOOR_DOTYU,
    FILE_DOOR_DOTYU_UNI_TEX, 0,
};
static unsigned short files_304[] = {
#ifdef JAPAN_0
    FILE_OCS_0, FILE_SC_MUSASHI_TLB, FILE_SC_KUNIMEI_TLB, FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_304, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_WATER_304, FILE_WATER_TEX, FILE_WATER_304_2, FILE_MINIMAP_304, FILE_DOOR_TLB,
    FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_SC_FACE_PLAYER, FILE_SIGNBOARD, FILE_PICKUPS_TLB, FILE_STAGE_EFFECTS_TLB,
    FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_IRON_BOX, FILE_BOX_TEX, 0,
#else
    FILE_OCS_0, FILE_SC_MUSASHI_TLB, FILE_SC_KUNIMEI_TLB, FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB,
    FILE_OBJECTS_304, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_WATER_304, FILE_WATER_TEX,
    FILE_WATER_304_2, FILE_MINIMAP_304, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_SHOW_ATARI, FILE_SC_FACE_PLAYER,
    FILE_SIGNBOARD, FILE_PICKUPS_TLB, FILE_STAGE_EFFECTS_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_IRON_BOX, FILE_BOX_TEX, 0,
#endif
};
static unsigned short files_305[] = {
#if defined(JAPAN_0) || defined(JAPAN_1)
    FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_305, FILE_OCS_EMPTY, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX,
    FILE_OTUKITAI_PRESENT, FILE_MINIMAP_305, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, 0,
#else
    FILE_SC_KUNIMEI_TLB, FILE_OCS_EMPTY, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX,
    FILE_OTUKITAI_PRESENT, FILE_MINIMAP_305, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_OBJECTS_305, 0,
#endif
};
static unsigned short files_306[] = {
    FILE_TREE, FILE_TREE_DOUCHU_6, FILE_SC_IGA_TLB, FILE_SC_FACE_PLAYER, FILE_SC_FACE_BARON, FILE_SC_FACE_IMPACT, FILE_OBJECTS_306,
    FILE_OCS_10, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_MINIMAP_306, FILE_COMEBACK_DEMO_TLB, FILE_MONOSHIRI_HOUSE_DEMO_TLB, FILE_DEBRIS, FILE_BARON_TEX,
    FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_PICKUPS_TLB, FILE_DANGO2, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, 0,
};
static unsigned short files_307[] = {
    FILE_TREE, FILE_TREE_DOUCHU_7, FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_307, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_WATER_307, FILE_WATER_TEX, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_307, FILE_SHOW_ATARI, FILE_GIMMICKS_1_TLB, FILE_LADDER_LONG,
    FILE_SIGNBOARD, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_308[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_308, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_MINIMAP_308,
    FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_GIMMICKS_1_TLB, FILE_LADDER_LONG, FILE_LADDER_MID, FILE_PICKUPS_TLB, FILE_OOIRI, 0,
};
static unsigned short files_309[] = {
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_309, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_309, FILE_WATER_TEX, FILE_MINIMAP_309,
    FILE_PICKUPS_TLB, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_310[] = {
    FILE_TREE, FILE_TREE_DOUCHU_10, FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_310, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_MINIMAP_310, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_OTUKITAI_PRESENT, FILE_SYANSYAN, 0,
};
static unsigned short files_311[] = {
    FILE_TREE, FILE_TREE_DOUCHU_11, FILE_SC_KUNIMEI_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_311,
    FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_VRAM_STONE, FILE_MINIMAP_311, FILE_SIGNBOARD, FILE_KAMEISI_TLB, 0,
};
static unsigned short files_312[] = {
    FILE_TREE, FILE_TREE_DOUCHU_12, FILE_SC_KUNIMEI_TLB, FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB,
    FILE_OBJECTS_312, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_312, FILE_WATER_TEX, FILE_VRAM_TELEPO, FILE_MINIMAP_312, FILE_DOOR_TLB,
    FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_PICKUPS_TLB, FILE_OOIRI, FILE_STONE_PILLAR, FILE_STAGE_EFFECTS_TLB, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, FILE_SISIGASIRA,
    0,
};
static unsigned short files_313[] = {
    FILE_SC_MEOTO_TLB, FILE_OBJECTS_313, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_MINIMAP_313, FILE_VRAM_TELEPO, FILE_WATER_313,
    FILE_WATER_TEX, FILE_ENEMIES_5_TLB, FILE_D_UNI, FILE_SIGNBOARD, FILE_STAGE_EFFECTS_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX, FILE_PICKUPS_TLB, FILE_RIPPLE_SAMPLE_TLB,
    FILE_DOOR_TLB, FILE_TRAP_TLB, FILE_ENEMIES_4_TLB, FILE_SISIGASIRA, 0,
};
static unsigned short files_314[] = {
    FILE_TREE, FILE_TREE_DOUCHU_14, FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_314, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_WATER_314, FILE_WATER_TEX, FILE_MINIMAP_314, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_POT_TLB, FILE_TUBO, FILE_GIMMICKS_1_TLB,
    FILE_LADDER_MID, FILE_ENEMIES_4_TLB, FILE_KAKASI, 0,
};
static unsigned short files_315[] = {
#if defined(JAPAN_0) || defined(JAPAN_1)
    FILE_TREE, FILE_TREE_DOUCHU_15, FILE_SC_KAZURA_TLB, FILE_SC_MEOTO_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_315, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_BRIDGE_ASIBA, FILE_WATER_315, FILE_WATER_TEX, FILE_MINIMAP_315, FILE_SC_FACE_KOREZOU, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_SIGNBOARD, FILE_PLATFORMS_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, FILE_POT_TLB, FILE_TUBO,
    FILE_ENEMIES_2_TLB, FILE_BURIKIN, FILE_ENEMIES_4_TLB, FILE_SYANSYAN, FILE_SIKAODORI, 0,
#else
    FILE_TREE, FILE_TREE_DOUCHU_15, FILE_SC_KAZURA_TLB, FILE_SC_MEOTO_TLB, FILE_SC_KYOTU_TLB,
    FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_BRIDGE_ASIBA, FILE_WATER_315, FILE_WATER_TEX, FILE_MINIMAP_315, FILE_SC_FACE_KOREZOU, FILE_DOOR_TLB, FILE_DOOR_DOTYU,
    FILE_DOOR_DOTYU_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_SIGNBOARD, FILE_PLATFORMS_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_PICKUPS_TLB, FILE_POT_TLB, FILE_TUBO, FILE_ENEMIES_4_TLB,
    FILE_SYANSYAN, FILE_SIKAODORI, FILE_ENEMIES_2_TLB, FILE_BURIKIN, FILE_OBJECTS_315, 0,
#endif
};
static unsigned short files_316[] = {
    FILE_TREE, FILE_TREE_DOUCHU_16, FILE_SC_KUNIMEI_TLB, FILE_SC_DOUTYU_TLB, FILE_OBJECTS_316,
    FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_KORYUUTA_FLUTE, FILE_SC_FACE_PLAYER, FILE_SC_FACE_KORYUTA, FILE_SC_FACE_KOREZOU, FILE_MINIMAP_316, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_JUMP,
    FILE_OTUKITAI_UNI_TEX, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_STONE_PILLAR, FILE_RYU_OCHI_DEMO_TLB, FILE_KORYUUTA, FILE_CHARA_UNI_TEX, 0,
};
static unsigned short files_317[] = {
    FILE_TREE, FILE_TREE_DOUCHU_17, FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_317, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_ENEMIES_4_TLB, FILE_SYANSYAN, FILE_MINIMAP_317, FILE_ROLLING_OBJECTS_TLB, FILE_ROLLING_ROCK, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_ENE_WACT31_TLB, 0,
};
static unsigned short files_318[] = {
    FILE_TREE, FILE_TREE_DOUCHU_18, FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_318, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_318, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_ENEMIES_4_TLB, FILE_KUBIDEKO, 0,
};
static unsigned short files_319[] = {
    FILE_TREE, FILE_TREE_DOUCHU_19, FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_319, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_ENEMIES_4_TLB, FILE_SYANSYAN, FILE_MINIMAP_319, FILE_ROLLING_OBJECTS_TLB, FILE_ROLLING_ROCK, FILE_ENE_WACT31_TLB, FILE_KUBIDEKO,
    0,
};
static unsigned short files_320[] = {
    FILE_TREE, FILE_TREE_DOUCHU_20, FILE_SC_KUNIMEI_TLB, FILE_SC_DOUTYU_TLB, FILE_SC_KYOTU_TLB,
    FILE_OBJECTS_320, FILE_OCS_11, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_TOWNSFOLK_TLB, FILE_DOG, FILE_MINIMAP_320, FILE_DOOR_TLB,
    FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_SIGNBOARD, FILE_KOBAN_ATARI_TLB, 0,
};
static unsigned short files_321[] = {
    FILE_TREE, FILE_TREE_DOUCHU_21, FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_321, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_MINIMAP_321, FILE_SHOW_ATARI, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_SIGNBOARD, FILE_ENEMIES_4_TLB, FILE_SIKAODORI, FILE_SISIGASIRA, 0,
};
static unsigned short files_322[] = {
    FILE_TREE, FILE_TREE_DOUCHU_22, FILE_SC_IYO2_TLB, FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB,
    FILE_OBJECTS_322, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_322, FILE_WATER_MACHI_TEX, FILE_MINIMAP_322, FILE_DOOR_TLB, FILE_DOOR_DOTYU,
    FILE_DOOR_DOTYU_UNI_TEX, FILE_SIGNBOARD, FILE_STAGE_EFFECTS_TLB, FILE_STEAM_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_PICKUPS_TLB, FILE_ENEMIES_3_TLB, FILE_KABUKIMONO, FILE_MANJI_BLOCK,
    FILE_ENEMIES_4_TLB, FILE_KAKASI, 0,
};
static unsigned short files_323[] = {
    FILE_TREE, FILE_TREE_DOUCHU_23, FILE_SC_KUNIMEI_TLB, FILE_SC_KYOTU_TLB, FILE_SC_KURASHIKI_TLB,
    FILE_OBJECTS_323, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_323, FILE_WATER_TEX, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_ZYOUMAE, FILE_MINIMAP_323, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, FILE_POT_TLB, FILE_TUBO, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, FILE_KAKASI,
    FILE_SISIGASIRA, 0,
};
static unsigned short files_324[] = {
    FILE_SC_AKI_TLB, FILE_SC_MEOTO_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_324, FILE_BAKUHATU,
    FILE_ITEM_EFFECT, FILE_WATER_312, FILE_WATER_TEX, FILE_MINIMAP_324, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_STAGE_EFFECTS_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_POT_TLB, FILE_TUBO, FILE_PICKUPS_TLB, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_SIKAODORI,
    0,
};
static unsigned short files_325[] = {
    FILE_TREE, FILE_TREE_DOUCHU_25, FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_325, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_MINIMAP_325, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_STONE_PILLAR, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_OTUKITAI_JUMP, FILE_HANATABA_OTUKITAI_TLB,
    FILE_HANATABA_OTUKITAI, FILE_SYANSYAN, 0,
};
static unsigned short files_326[] = {
    FILE_SC_AKIYOSHI_TLB, FILE_OBJECTS_326, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_MINIMAP_326, FILE_DOOR_TLB, FILE_DOOR_DOTYU,
    FILE_DOOR_DOTYU_UNI_TEX, FILE_STONE_PILLAR, FILE_ENEMIES_5_TLB, FILE_TAKOSANBA, FILE_ENEMIES_1_TLB, FILE_SUMOTAKO, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_JUMP, FILE_OTUKITAI_UNI_TEX, FILE_OTUKITAI_PRESENT,
    0,
};
static unsigned short files_327[] = {
    FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_327, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_MINIMAP_327, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_SIGNBOARD, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, 0,
};
static unsigned short files_328[] = {
    FILE_TREE, FILE_TREE_DOUCHU_28, FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_328, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_MINIMAP_328, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_SIGNBOARD, FILE_ENEMIES_4_TLB, FILE_SYANSYAN, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_HANATABA_OTUKITAI_TLB,
    FILE_HANATABA_OTUKITAI, 0,
};
static unsigned short files_329[] = {
    FILE_SC_KUNIMEI_TLB, FILE_SC_DOUTYU_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_329, FILE_OCS_12,
    FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_329, FILE_WATER_TEX, FILE_KUNAI_TEX, FILE_MINIMAP_329, FILE_SC_FACE_KOREZOU, FILE_SC_FACE_PLAYER, FILE_DOOR_TLB,
    FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_SASUKE_JOIN_DEMO_TLB, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_330[] = {
#if defined(JAPAN_0) || defined(JAPAN_1)
    FILE_SC_INABA_TLB, FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_330, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_330, FILE_WATER_TEX,
    FILE_SASUKE_BATTERY, FILE_MINIMAP_330, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, FILE_DANGO2,
    FILE_SASUKE_JOIN_DEMO_TLB, FILE_ENEMIES_5_TLB, FILE_TAKOSANBA, FILE_ENEMIES_1_TLB, FILE_SUMOTAKO, 0,
#else
    FILE_SC_INABA_TLB, FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_330,
    FILE_WATER_TEX, FILE_SASUKE_BATTERY, FILE_MINIMAP_330, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, FILE_DANGO2, FILE_SASUKE_JOIN_DEMO_TLB,
    FILE_ENEMIES_5_TLB, FILE_TAKOSANBA, FILE_ENEMIES_1_TLB, FILE_SUMOTAKO, FILE_OBJECTS_330, 0,
#endif
};
static unsigned short files_331[] = {
#ifdef EUROPE
    FILE_TREE, FILE_TREE_DOUCHU_31, FILE_SC_OSORE_TLB, FILE_BAKUHATU, FILE_ITEM_EFFECT,
#else
    FILE_TREE, FILE_TREE_DOUCHU_31, FILE_SC_OSORE_TLB, FILE_OBJECTS_331, FILE_BAKUHATU, FILE_ITEM_EFFECT,
#endif
    FILE_SNOW, FILE_SNOW_UNI_TEX, FILE_VRAM_STONE, FILE_MINIMAP_331, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER_LONG,
#ifdef EUROPE
    FILE_LADDER_MID, FILE_STONE_PILLAR, FILE_KYOSEKI_TLB, FILE_ENEMIES_1_TLB, FILE_OBA, FILE_OBJECTS_331, 0,
#else
    FILE_LADDER_MID, FILE_STONE_PILLAR, FILE_KYOSEKI_TLB, FILE_ENEMIES_1_TLB, FILE_OBA, 0,
#endif
};
static unsigned short files_332[] = {
    FILE_KIRAKIRA, FILE_TREE, FILE_TREE_DOUCHU_32, FILE_SC_KUNIMEI_TLB, FILE_SC_DOUTYU_TLB, FILE_SC_FACE_PLAYER,
    FILE_OBJECTS_332, FILE_OCS_13, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SNOW, FILE_SNOW_UNI_TEX, FILE_DOGU_DEMO_TLB, FILE_DOGU,
    FILE_STAGE_EFFECTS_TLB, FILE_WATER_RING, FILE_WATER_RING_UNI_TEX, FILE_MINIMAP_332, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, 0,
};
static unsigned short files_333[] = {
    FILE_TREE, FILE_TREE_DOUCHU_33, FILE_SC_KAIGAN_TLB, FILE_SC_FACE_IMPACT, FILE_SC_DOUTYU_TLB,
#ifdef EUROPE
    FILE_SC_IGA_TLB, FILE_OCS_14, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_333, FILE_WATER_TEX,
#else
    FILE_SC_IGA_TLB, FILE_OBJECTS_333, FILE_OCS_14, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_333, FILE_WATER_TEX,
#endif
    FILE_SNOW, FILE_SNOW_UNI_TEX, FILE_MINIMAP_333, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_SIGNBOARD_TWO_LEGS, FILE_STAGE_EFFECTS_TLB, FILE_SWITCHES_TLB, FILE_SWITCH,
#ifdef EUROPE
    FILE_SUIMON, FILE_COMEBACK_DEMO_TLB, FILE_ENEMIES_2_TLB, FILE_TURU_BOMBER, FILE_OBJECTS_333, 0,
#else
    FILE_SUIMON, FILE_COMEBACK_DEMO_TLB, FILE_ENEMIES_2_TLB, FILE_TURU_BOMBER, 0,
#endif
};
static unsigned short files_334[] = {
    FILE_SC_KUNIMEI_TLB, FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_334, FILE_BAKUHATU,
    FILE_ITEM_EFFECT, FILE_MINIMAP_334, FILE_SHOW_ATARI, FILE_WATER_334, FILE_WATER_TEX, FILE_VRAM_STONE, FILE_DOOR_TLB, FILE_ENEMIES_5_TLB, FILE_D_UNI,
    FILE_TATUNOOTOSIGO, FILE_GIMMICKS_1_TLB, FILE_PICKUPS_TLB, FILE_DANGO2, FILE_OOIRI, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_335[] = {
    FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_335, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_335, FILE_WATER_TEX, FILE_MINIMAP_335,
    FILE_LOG_ASIBA, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_STAGE_EFFECTS_TLB, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX,
    FILE_SIKAODORI, FILE_ENEMIES_1_TLB, FILE_TAKE_HEBI, FILE_PICKUPS_TLB, FILE_DANGO2, FILE_POT_TLB, FILE_TUBO, 0,
};
static unsigned short files_336[] = {
#ifdef JAPAN_0
    FILE_SC_KUNIMEI_TLB, FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_336, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_335, FILE_WATER_TEX,
    FILE_MINIMAP_336, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_LOG_ASIBA, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_SWITCHES_TLB,
    FILE_SWITCH, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, FILE_POT_TLB, FILE_TUBO, FILE_DANGO2,
    FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, FILE_SIKAODORI, FILE_ENEMIES_1_TLB, FILE_TAKE_HEBI, 0,
#else
    FILE_SC_KUNIMEI_TLB, FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_336, FILE_BAKUHATU,
    FILE_ITEM_EFFECT, FILE_WATER_335, FILE_WATER_TEX, FILE_MINIMAP_336, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_LOG_ASIBA, FILE_DOOR_TLB, FILE_DOOR_DOTYU,
    FILE_DOOR_DOTYU_UNI_TEX, FILE_SWITCHES_TLB, FILE_SWITCH, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_STAGE_EFFECTS_TLB, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX, FILE_SIKAODORI,
    FILE_ENEMIES_1_TLB, FILE_TAKE_HEBI, FILE_PICKUPS_TLB, FILE_POT_TLB, FILE_TUBO, FILE_DANGO2, 0,
#endif
};
static unsigned short files_337[] = {
#if defined(JAPAN_0) || defined(JAPAN_1)
    FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_337, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_MINIMAP_337, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_HANATABA_OTUKITAI_TLB, FILE_HANATABA_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_ENEMIES_2_TLB, FILE_TURU_BOMBER, FILE_ENEMIES_4_TLB, FILE_SYANSYAN, FILE_SIKAODORI, 0,
#else
    FILE_SC_KUNIMEI_TLB, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_MINIMAP_337, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_HANATABA_OTUKITAI_TLB,
    FILE_HANATABA_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_ENEMIES_2_TLB, FILE_TURU_BOMBER, FILE_ENEMIES_4_TLB, FILE_SYANSYAN, FILE_SIKAODORI, FILE_OBJECTS_337, 0,
#endif
};
static unsigned short files_338[] = {
#ifdef JAPAN_0
    FILE_SC_KUNIMEI_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_338, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_338, FILE_WATER_TEX, FILE_WATER_338_2,
    FILE_WATER_338_3, FILE_WATER_338_4, FILE_MINIMAP_338, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_GIMMICKS_1_TLB, FILE_LADDER_LONG,
    FILE_LADDER_MID, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_HANATABA_OTUKITAI_TLB, FILE_HANATABA_OTUKITAI,
    FILE_STAGE_EFFECTS_TLB, FILE_KUBIDEKO, FILE_SISIGASIRA, FILE_POT_TLB, FILE_TUBO, FILE_PICKUPS_TLB, 0,
#elif defined(JAPAN_1)
    FILE_SC_KUNIMEI_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_338, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_338, FILE_WATER_TEX, FILE_WATER_338_2,
    FILE_WATER_338_3, FILE_WATER_338_4, FILE_MINIMAP_338, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_GIMMICKS_1_TLB,
    FILE_LADDER_LONG, FILE_LADDER_MID, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_POT_TLB, FILE_TUBO, FILE_PICKUPS_TLB, FILE_ENEMIES_4_TLB,
    FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_HANATABA_OTUKITAI_TLB, FILE_HANATABA_OTUKITAI, FILE_KUBIDEKO, FILE_SISIGASIRA, 0,
#else
    FILE_SC_KUNIMEI_TLB, FILE_SC_KYOTU_TLB, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_338, FILE_WATER_TEX,
    FILE_WATER_338_2, FILE_WATER_338_3, FILE_WATER_338_4, FILE_MINIMAP_338, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_STAGE_EFFECTS_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER_LONG,
    FILE_LADDER_MID, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_POT_TLB, FILE_TUBO, FILE_PICKUPS_TLB, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_HANATABA_OTUKITAI_TLB,
    FILE_HANATABA_OTUKITAI, FILE_KUBIDEKO, FILE_SISIGASIRA, FILE_OBJECTS_338, 0,
#endif
};
static unsigned short files_339[] = {
    FILE_SC_KANMON_TLB, FILE_SC_KUNIMEI_TLB, FILE_OBJECTS_339, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_339,
    FILE_WATER_TEX, FILE_KYUSHU_DEMO_TLB, FILE_KYUSHU_BRIDGE, FILE_OMITCHAN, FILE_KYUSHU_SIGNBOARD, FILE_MINIMAP_339, FILE_SC_FACE_PLAYER, FILE_SC_FACE_OMITSU, FILE_DOOR_TLB,
    FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_STONE_PILLAR, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_340[] = {
    FILE_SC_KUNIMEI_TLB, FILE_SC_SYUGYO_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_340, FILE_BAKUHATU,
    FILE_ITEM_EFFECT, FILE_WATER_340, FILE_WATER_TEX, FILE_WATERFALL_340, FILE_WATERFALL_TEX, FILE_STAGE_EFFECTS_TLB, FILE_WATER_RING, FILE_WATER_RING_UNI_TEX, FILE_SIGNBOARD_TWO_LEGS,
    FILE_MINIMAP_340, FILE_SC_FACE_KOREZOU, FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_PICKUPS_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_SHUGYO4_TLB, FILE_SOYAKATA,
    FILE_OYAKATA_UNI_TEX, FILE_ENEMIES_1_TLB, FILE_TAKE_HEBI, 0,
};
static unsigned short files_341[] = {
    FILE_SC_DRAGON_TLB, FILE_OBJECTS_341, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_341, FILE_ENEMIES_4_TLB, FILE_SISIGASIRA,
    FILE_SYANSYAN, FILE_SC_FACE_PLAYER, FILE_SHOW_ATARI, FILE_STONE_PILLAR, FILE_STAGE_EFFECTS_TLB, FILE_RYU_DEMO_TLB, FILE_ENE_WACT31_TLB, FILE_RYU, 0,
};
static unsigned short files_342[] = {
    FILE_SC_FACE_PLAYER, FILE_OBJECTS_342, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_343[] = {
    FILE_OBJECTS_343, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_340, FILE_WATER_TEX, FILE_WATERFALL_340, FILE_WATERFALL_TEX, FILE_STAGE_EFFECTS_TLB,
    FILE_WATER_RING, FILE_WATER_RING_UNI_TEX, FILE_SIGNBOARD_TWO_LEGS, FILE_GIMMICKS_1_TLB, FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_344[] = {
    FILE_OBJECTS_344, FILE_OCS_13, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SNOW, FILE_SNOW_UNI_TEX, FILE_DOGU_DEMO_TLB, FILE_DOGU,
    FILE_STAGE_EFFECTS_TLB, FILE_WATER_RING, FILE_WATER_RING_UNI_TEX, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_345[] = {
    FILE_OBJECTS_345, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_LOG_ASIBA, FILE_PLATFORMS_TLB, FILE_ROLLING_OBJECTS_TLB, FILE_SYAKU, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_346[] = {
    FILE_TREE, FILE_TREE_DOUCHU_20, FILE_OBJECTS_346, FILE_OCS_11, FILE_BAKUHATU, FILE_ITEM_EFFECT,
    FILE_TOWNSFOLK_TLB, FILE_DOG, FILE_MINIMAP_320, FILE_SIGNBOARD, FILE_KOBAN_ATARI_TLB, 0,
};
static unsigned short files_347[] = {
    FILE_TREE, FILE_TREE_DOUCHU_23, FILE_OBJECTS_347, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_WATER_323, FILE_WATER_TEX,
    FILE_DOOR_TLB, FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_323, FILE_STAGE_EFFECTS_TLB, FILE_POT_TLB, FILE_TUBO, FILE_ENEMIES_4_TLB, FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX,
    FILE_KUBIDEKO, FILE_KAKASI, FILE_SISIGASIRA, 0,
};
static unsigned short files_348[] = {
    FILE_OBJECTS_348, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOW_ATARI, FILE_WATER_334, FILE_WATER_TEX, FILE_ENEMIES_5_TLB, FILE_D_UNI,
    FILE_TATUNOOTOSIGO, FILE_GIMMICKS_1_TLB, FILE_STAGE_EFFECTS_TLB, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_350[] = {
    FILE_SC_MISE00_TLB, FILE_SC_KYOTU_TLB, FILE_SC_HAGURE_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_350,
    FILE_OCS_15, FILE_ITEM_EFFECT, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_GUARD, FILE_GUARD_TEX, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_WATER_350, FILE_WATER_MACHI_TEX, FILE_MINIMAP_350, FILE_DOOR_TLB, FILE_EDO_TOBIRA_WALL, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_PICKUPS_TLB, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_351[] = {
    FILE_SC_HAGURE_TLB, FILE_TREE, FILE_TREE_MACHI_1, FILE_OBJECTS_351, FILE_OCS_16, FILE_ITEM_EFFECT,
    FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_351, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_MIDDLE_AGED_MAN, FILE_TOWNSFOLK_BLUE_MAN,
    FILE_DOG, FILE_TOWNSFOLK_PURPLE_WOMAN, FILE_TOWNSFOLK_GIRL, FILE_TOWNSFOLK_BOY, FILE_TOWNSFOLK_RUNNING_MAN, 0,
};
static unsigned short files_352[] = {
    FILE_SC_HAGURE_TLB, FILE_TREE, FILE_TREE_MACHI_2, FILE_OBJECTS_352, FILE_OCS_17, FILE_ITEM_EFFECT,
    FILE_BAKUHATU, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_352, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_SIGNBOARD, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_OLD_MAN,
    FILE_TOWNSFOLK_MIDDLE_AGED_MAN, FILE_TOWNSFOLK_BLUE_MAN, FILE_TOWNSFOLK_RONIN, FILE_SURI, FILE_TOWNSFOLK_GUARD, FILE_GUARD_TEX, 0,
};
static unsigned short files_353[] = {
    FILE_SC_HAGURE_TLB, FILE_TREE, FILE_TREE_MACHI_3, FILE_OBJECTS_353, FILE_OCS_18, FILE_ITEM_EFFECT,
    FILE_WATER_353, FILE_WATER_MACHI_TEX, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_353, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_RED_WOMAN,
    FILE_TOWNSFOLK_OLD_MAN, FILE_TOWNSFOLK_GIRL, FILE_TOWNSFOLK_BOY, FILE_SIGNBOARD, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_354[] = {
    FILE_TREE, FILE_TREE_MACHI_4, FILE_SC_HAGURE_TLB, FILE_OBJECTS_354, FILE_OCS_19, FILE_ITEM_EFFECT,
    FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_WATER_354, FILE_WATER_MACHI_TEX, FILE_MINIMAP_354, FILE_DOOR_TLB, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_YOUNG_WOMAN, FILE_TOWNSFOLK_HIKER,
    FILE_GIMMICKS_1_TLB, FILE_LADDER, FILE_SIGNBOARD, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_355[] = {
    FILE_TREE, FILE_TREE_MACHI_5, FILE_SC_HAGURE_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_355,
    FILE_OCS_20, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_355, FILE_DOOR_TLB, FILE_TOWNSFOLK_TLB,
    FILE_TOWNSFOLK_BROWN_MAN, FILE_DOG, FILE_TOWNSFOLK_MIDDLE_AGED_MAN, FILE_TOWNSFOLK_OLD_MAN, FILE_SIGNBOARD, 0,
};
static unsigned short files_356[] = {
    FILE_SC_HAGURE_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_356, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA,
    FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_356, FILE_WATER_356, FILE_WATER_MACHI_TEX, FILE_DOOR_TLB, FILE_SIGNBOARD, FILE_GIMMICKS_1_TLB, FILE_MANJI_BLOCK, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA,
    FILE_PICKUPS_TLB, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_357[] = {
    FILE_OBJECTS_357, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_357, FILE_DOOR_TLB, 0,
};
static unsigned short files_358[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_HAGURE_TLB, FILE_OBJECTS_358, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA,
    FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_358, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_SIGNBOARD, FILE_GAUGE_RESTORE_TLB, 0,
};
static unsigned short files_359[] = {
    FILE_SC_FACE_PLAYER, FILE_SC_FACE_KOREZOU, FILE_SC_ZAZEN_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_359, FILE_ITEM_EFFECT,
    FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_YAE_DEMO, FILE_MINIMAP_359, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_YAESANNYUU_DEMO_TLB, 0,
};
static unsigned short files_360[] = {
    FILE_TREE, FILE_TREE_MACHI_10, FILE_SC_KYOTU_TLB, FILE_OBJECTS_360, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB,
    FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_WATER_360, FILE_WATER_MACHI_TEX, FILE_MINIMAP_360, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_FISH_TLB, FILE_FISH, FILE_STAGE_EFFECTS_TLB,
    0,
};
static unsigned short files_361[] = {
    FILE_SC_ZAZEN_TLB, FILE_OBJECTS_361, FILE_OCS_21, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_MINIMAP_361, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_OLD_MAN, FILE_TOWNSFOLK_RUNNING_MAN, FILE_TOWNSFOLK_BLUE_MAN, FILE_TOWNSFOLK_PURPLE_WOMAN, FILE_DOG,
    FILE_TOWNSFOLK_RED_WOMAN, FILE_SIGNBOARD, 0,
};
static unsigned short files_362[] = {
    FILE_SC_ZAZEN_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_362, FILE_OCS_22, FILE_ITEM_EFFECT, FILE_WATER_322,
    FILE_WATER_MACHI_TEX, FILE_PICKUPS_TLB, FILE_MINIMAP_362, FILE_HANATABA_OTUKITAI_TLB, FILE_D_KTE_B_BOMB, FILE_SC_FACE_PLAYER, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_KIHACHI_DEMO_TLB,
    FILE_KIHACHI, FILE_CHARA_UNI_TEX, FILE_SISIODOSI, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_363[] = {
#ifdef JAPAN_0
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_363, FILE_ITEM_EFFECT, FILE_WATER_363, FILE_WATER_MACHI_TEX, FILE_MINIMAP_363, FILE_SC_FACE_PLAYER, FILE_FISH_TLB,
    FILE_FISH, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, 0,
#else
    FILE_SC_KYOTU_TLB, FILE_OBJECTS_363, FILE_ITEM_EFFECT, FILE_WATER_363, FILE_WATER_MACHI_TEX, FILE_MINIMAP_363, FILE_SC_FACE_PLAYER,
    FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_FISH_TLB, FILE_FISH, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, 0,
#endif
};
static unsigned short files_364[] = {
    FILE_SC_ZAZEN_TLB, FILE_OBJECTS_364, FILE_OCS_23, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_MINIMAP_364, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BROWN_MAN, FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_MIDDLE_AGED_MAN, FILE_TOWNSFOLK_BOY, FILE_SURI,
    FILE_SIGNBOARD, 0,
};
static unsigned short files_365[] = {
    FILE_SC_ZAZEN_TLB, FILE_TREE, FILE_TREE_MACHI_15, FILE_OBJECTS_365, FILE_ITEM_EFFECT, FILE_WATER_365,
    FILE_WATER_MACHI_TEX, FILE_CHARA_UNI_TEX, FILE_USHIWAKA_TLB, FILE_USHIWAKA, FILE_CHARA_UNI_TEX, FILE_SHOP_TLB, FILE_SHOP_PRIEST, FILE_SHOP_CHARA_TEX, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA,
    FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_365, FILE_SHOW_ATARI, FILE_SC_FACE_KOREZOU, FILE_SC_FACE_PLAYER, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_366[] = {
    FILE_SC_ZAZEN_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_366, FILE_OCS_24, FILE_ITEM_EFFECT, FILE_WATER_366,
    FILE_WATER_MACHI_TEX, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_SHOW_ATARI, FILE_MINIMAP_366, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_HIKER, FILE_TOWNSFOLK_BOY, FILE_DOOR_TLB,
    FILE_FISH_TLB, FILE_FISH, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_367[] = {
    FILE_SC_ZAZEN_TLB, FILE_OBJECTS_367, FILE_OCS_25, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_MINIMAP_367, FILE_DOOR_TLB, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_RONIN, FILE_SIGNBOARD, 0,
};
static unsigned short files_368[] = {
    FILE_SC_ZAZEN_TLB, FILE_OBJECTS_368, FILE_ITEM_EFFECT, FILE_BAKUHATU, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_MINIMAP_368, FILE_PLATFORMS_TLB, FILE_WOOD_ASIBA, FILE_DOOR_TLB, FILE_SHOP_TLB, FILE_SHOP_PRIEST, FILE_SHOP_CHARA_TEX, FILE_USHIWAKA_TLB, 0,
};
static unsigned short files_369[] = {
    FILE_SC_GOJYO_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_369, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA,
    FILE_DOOR_DOTYU_UNI_TEX, FILE_WATER_369, FILE_WATER_MACHI_TEX, FILE_BAKUHATU, FILE_MINIMAP_369, FILE_SC_FACE_PLAYER, FILE_SC_FACE_KOREZOU, FILE_DOOR_TLB, FILE_GIMMICKS_1_TLB,
    FILE_LADDER, FILE_BENKEI_TLB, FILE_BENKEI, FILE_CHARA_UNI_TEX, FILE_FISH_TLB, FILE_FISH, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_370[] = {
    FILE_SC_ZAZEN_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_370, FILE_OCS_26, FILE_ITEM_EFFECT, FILE_WATER_370,
    FILE_WATER_MACHI_TEX, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_370, FILE_DOOR_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER, FILE_TOWNSFOLK_TLB, FILE_DOG,
    FILE_FISH_TLB, FILE_FISH, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_371[] = {
    FILE_SC_ZAZEN_TLB, FILE_TREE, FILE_TREE_MACHI_21, FILE_SC_KYOTU_TLB, FILE_OBJECTS_371,
    FILE_ITEM_EFFECT, FILE_WATER_371, FILE_WATER_MACHI_TEX, FILE_BENKEI_TLB, FILE_KORO, FILE_FISH_TLB, FILE_FISH, FILE_MINIMAP_371, FILE_SC_FACE_PLAYER,
    FILE_GIMMICKS_1_TLB, FILE_LADDER, FILE_DOOR_DOTYU_UNI_TEX, FILE_SIGNBOARD, FILE_USHIWAKA_TLB, FILE_USHIWAKA, FILE_CHARA_UNI_TEX, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_372[] = {
    FILE_OBJECTS_372, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_373[] = {
    FILE_SC_ERAYA_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_373, FILE_OCS_27, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB,
    FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_373, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BOY, FILE_TOWNSFOLK_GIRL, FILE_DOOR_TLB, FILE_TOWNSFOLK_OLD_MAN, FILE_TOWNSFOLK_FARMER, FILE_PICKUPS_TLB,
    0,
};
static unsigned short files_374[] = {
    FILE_SC_ERAYA_TLB, FILE_OBJECTS_374, FILE_OCS_28, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_MINIMAP_374, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BOY, FILE_TOWNSFOLK_GIRL, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_TOWNSFOLK_RED_WOMAN, FILE_DOG, FILE_TOWNSFOLK_FARMER, 0,
};
static unsigned short files_375[] = {
    FILE_SC_ERAYA_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_375, FILE_OCS_29, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB,
    FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_375, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BOY, FILE_TOWNSFOLK_GIRL, FILE_DOOR_TLB, FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_FARMER,
    FILE_DOG, 0,
};
static unsigned short files_376[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_ERAYA_TLB, FILE_OBJECTS_376, FILE_OCS_30, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB,
    FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_376, FILE_DOOR_TLB, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_FARMER, FILE_TOWNSFOLK_MIDDLE_AGED_MAN, 0,
};
static unsigned short files_377[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_OMATU_TLB, FILE_TREE, FILE_TREE_MACHI_27, FILE_OBJECTS_377,
    FILE_OCS_31, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_377, FILE_DOOR_TLB, FILE_TOWNSFOLK_TLB,
    FILE_TOWNSFOLK_BOY, FILE_TOWNSFOLK_MIDDLE_AGED_MAN, FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_OLD_MAN, FILE_TOWNSFOLK_BLUE_MAN, 0,
};
static unsigned short files_378[] = {
    FILE_TREE, FILE_TREE_MACHI_28, FILE_SC_OMATU_TLB, FILE_OBJECTS_378, FILE_OCS_32, FILE_ITEM_EFFECT,
    FILE_WATER_378, FILE_WATER_MACHI_TEX, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_378, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BOY,
    FILE_DOG, FILE_TOWNSFOLK_GIRL, FILE_TOWNSFOLK_MIDDLE_AGED_MAN, FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_OLD_MAN, FILE_STAGE_EFFECTS_TLB, 0,
};
static unsigned short files_379[] = {
    FILE_SC_OMATU_TLB, FILE_OBJECTS_379, FILE_OCS_33, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_MINIMAP_379, FILE_DOOR_TLB, FILE_GIMMICKS_1_TLB, FILE_LADDER, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_OLD_MAN, FILE_DOG, FILE_TOWNSFOLK_YOUNG_WOMAN, FILE_TOWNSFOLK_BLUE_MAN, FILE_TOWNSFOLK_MIDDLE_AGED_MAN,
    FILE_TOWNSFOLK_BOY, 0,
};
static unsigned short files_380[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_OMATU_TLB, FILE_TREE, FILE_TREE_MACHI_30, FILE_OBJECTS_380,
    FILE_OCS_34, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_MINIMAP_380, FILE_DOOR_TLB, FILE_OOEDO_TOBIRA,
    FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_YOUNG_WOMAN, FILE_TOWNSFOLK_BLUE_MAN, FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_BOY, 0,
};
static unsigned short files_381[] = {
    FILE_SC_KYOTU_TLB, FILE_SC_MEOTO_TLB, FILE_OBJECTS_381, FILE_ITEM_EFFECT, FILE_WATER_381, FILE_WATER_MACHI_TEX,
    FILE_MINIMAP_381, FILE_STAGE_EFFECTS_TLB, FILE_PICKUPS_TLB, 0,
};
static unsigned short files_382[] = {
    FILE_TREE, FILE_TREE_MACHI_10, FILE_OBJECTS_382, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX,
    FILE_WATER_360, FILE_WATER_MACHI_TEX, FILE_FISH_TLB, FILE_FISH, FILE_STAGE_EFFECTS_TLB, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_383[] = {
    FILE_OBJECTS_383, FILE_OCS_30, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_RED_WOMAN,
    FILE_TOWNSFOLK_FARMER, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_384[] = {
    FILE_OBJECTS_384, FILE_ITEM_EFFECT, FILE_WATER_363, FILE_WATER_MACHI_TEX, FILE_MINIMAP_363, FILE_FISH_TLB, FILE_FISH, FILE_STAGE_EFFECTS_TLB,
    FILE_PICKUPS_TLB, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_385[] = {
    FILE_OBJECTS_385, FILE_OCS_33, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_GIMMICKS_1_TLB, FILE_LADDER,
    FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_OLD_MAN, FILE_DOG, FILE_TOWNSFOLK_YOUNG_WOMAN, FILE_TOWNSFOLK_BLUE_MAN, FILE_TOWNSFOLK_MIDDLE_AGED_MAN, FILE_TOWNSFOLK_BOY, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_386[] = {
    FILE_OBJECTS_386, FILE_OCS_22, FILE_ITEM_EFFECT, FILE_WATER_322, FILE_WATER_MACHI_TEX, FILE_PICKUPS_TLB, FILE_HANATABA_OTUKITAI_TLB, FILE_D_KTE_B_BOMB,
    FILE_KIHACHI_DEMO_TLB, FILE_KIHACHI, FILE_CHARA_UNI_TEX, FILE_SISIODOSI, FILE_STAGE_EFFECTS_TLB, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_387[] = {
    FILE_OBJECTS_387, FILE_OCS_23, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BROWN_MAN,
    FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_MIDDLE_AGED_MAN, FILE_TOWNSFOLK_BOY, FILE_SIGNBOARD, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_388[] = {
    FILE_TREE, FILE_TREE_MACHI_28, FILE_OBJECTS_388, FILE_OCS_32, FILE_ITEM_EFFECT, FILE_WATER_378,
    FILE_WATER_MACHI_TEX, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BOY, FILE_DOG, FILE_TOWNSFOLK_GIRL, FILE_TOWNSFOLK_MIDDLE_AGED_MAN,
    FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_OLD_MAN, FILE_STAGE_EFFECTS_TLB, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_389[] = {
    FILE_OBJECTS_389, FILE_OCS_16, FILE_ITEM_EFFECT, FILE_EDO_TOBIRA_TLB, FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_RED_WOMAN,
    FILE_TOWNSFOLK_MIDDLE_AGED_MAN, FILE_TOWNSFOLK_BLUE_MAN, FILE_TOWNSFOLK_RUNNING_MAN, FILE_STAFF_ROLL_TLB, 0,
};
static unsigned short files_400[] = {
    FILE_SC_FACE_OMITSU, FILE_SC_MISE00_TLB, FILE_OBJECTS_400, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_RESTAURANT_TABLE,
    FILE_DANGO_PLATE, FILE_YADOYA_OYAJI, FILE_SHOP_CHARA_TEX, FILE_SHOP_GUARD, FILE_SHOP_DRUNK, FILE_SHOP_RESTAURANT, FILE_SHOP_HOSTESS, 0,
};
static unsigned short files_401[] = {
    FILE_SC_MISE01_TLB, FILE_OBJECTS_401, FILE_ITEM_EFFECT, FILE_BAKUHATU, FILE_SHOP_TLB, FILE_SHOP_RESTAURANT_TABLE, FILE_DANGO_PLATE,
    FILE_YADOYA_OYAJI, FILE_SHOP_CHARA_TEX, FILE_EBISUMARU_DEMO, FILE_CAMERA_TEX, FILE_SHOP_DRUNK, FILE_SHOP_RESTAURANT, FILE_SHOP_HOSTESS, 0,
};
static unsigned short files_402[] = {
    FILE_SC_MISE02_TLB, FILE_OBJECTS_402, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_RESTAURANT_TABLE, FILE_DANGO_PLATE,
    FILE_SHOP_DRUNK, FILE_SHOP_CHARA_TEX, FILE_SHOP_PRIEST, FILE_SHOP_BASKET, FILE_METAL_TEX, FILE_SHOP_RESTAURANT, FILE_SHOP_HOSTESS, 0,
};
static unsigned short files_403[] = {
    FILE_SC_MISE03_TLB, FILE_OBJECTS_403, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_RESTAURANT_TABLE, FILE_YADOYA_OYAJI,
    FILE_SHOP_CHARA_TEX, FILE_DANGO_PLATE, FILE_SHOP_GUARD, FILE_SHOP_YOROZUYA, FILE_SHOP_RESTAURANT, FILE_SHOP_HOSTESS, 0,
};
static unsigned short files_404[] = {
    FILE_SC_MISE04_TLB, FILE_SC_SOGEN_TLB, FILE_OBJECTS_404, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_RESTAURANT_TABLE, FILE_DANGO_PLATE, FILE_MMIMIC, FILE_CHARA_UNI_TEX, FILE_SHOP_DRUNK, FILE_SHOP_CHARA_TEX, FILE_METAL_KISERU, FILE_METAL_TEX, FILE_METAL_KOZUCHI,
    FILE_METAL_KUNAI, FILE_METAL_KATANA, FILE_SC_FACE_MONOSHIRI, FILE_SC_FACE_PLAYER, FILE_WPN_UPGRADE_TLB, FILE_SHOP_RESTAURANT, FILE_SHOP_HOSTESS, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_MIDDLE_AGED_MAN, 0,
};
static unsigned short files_405[] = {
    FILE_OBJECTS_405, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_406[] = {
    FILE_SC_MISE00_TLB, FILE_OBJECTS_406, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_BASKET, FILE_METAL_TEX, FILE_SHOP_TLB,
    FILE_SHOP_YOROZUYA_TABLE, FILE_SHOP_YOROZUYA, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_407[] = {
    FILE_SC_MISE00_TLB, FILE_OBJECTS_407, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_YOROZUYA_TABLE, FILE_SHOP_BASKET,
    FILE_METAL_TEX, FILE_SHOP_YOROZUYA, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_408[] = {
    FILE_SC_MISE01_TLB, FILE_OBJECTS_408, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_YOROZUYA_TABLE, FILE_SHOP_BASKET,
    FILE_METAL_TEX, FILE_SHOP_YOROZUYA, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_409[] = {
    FILE_SC_MISE01_TLB, FILE_OBJECTS_409, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_YOROZUYA_TABLE, FILE_SHOP_BASKET,
    FILE_METAL_TEX, FILE_SHOP_YOROZUYA, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_410[] = {
    FILE_SC_MISE02_TLB, FILE_OBJECTS_410, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_YOROZUYA_TABLE, FILE_SHOP_BASKET,
    FILE_METAL_TEX, FILE_PICKUPS_TLB, FILE_OOIRI, FILE_SHOP_YOROZUYA, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_411[] = {
    FILE_SC_MISE02_TLB, FILE_OBJECTS_411, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_YOROZUYA_TABLE, FILE_SHOP_BASKET,
    FILE_METAL_TEX, FILE_SHOP_YOROZUYA, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_412[] = {
    FILE_SC_MISE03_TLB, FILE_SC_OMATU_TLB, FILE_OBJECTS_412, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_YOROZUYA_TABLE, FILE_SHOP_BASKET, FILE_METAL_TEX, FILE_SHOP_YOROZUYA, FILE_SHOP_CHARA_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BLUE_MAN, 0,
};
static unsigned short files_413[] = {
    FILE_SC_MISE03_TLB, FILE_OBJECTS_413, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_YOROZUYA_TABLE, FILE_SHOP_BASKET,
    FILE_METAL_TEX, FILE_PICKUPS_TLB, FILE_OOIRI, FILE_SHOP_YOROZUYA, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_414[] = {
    FILE_SC_MISE04_TLB, FILE_SC_SOGEN_TLB, FILE_OBJECTS_414, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_YOROZUYA_TABLE, FILE_SHOP_BASKET, FILE_METAL_TEX, FILE_PICKUPS_TLB, FILE_OOIRI, FILE_SHOP_YOROZUYA, FILE_SHOP_CHARA_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BLUE_MAN,
    FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_BOY, 0,
};
static unsigned short files_415[] = {
    FILE_SC_MISE04_TLB, FILE_SC_SOGEN_TLB, FILE_OBJECTS_415, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_YOROZUYA_TABLE, FILE_SHOP_BASKET, FILE_METAL_TEX, FILE_KYUSHU_DEMO_TLB, FILE_OMITCHAN, FILE_SC_FACE_OMITSU, FILE_SC_FACE_PLAYER, FILE_SHOP_YOROZUYA, FILE_SHOP_CHARA_TEX,
    FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_GIRL, FILE_TOWNSFOLK_OLD_MAN, 0,
};
static unsigned short files_416[] = {
    FILE_OBJECTS_416, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_YOROZUYA_TABLE, FILE_DANGO_PLATE, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_417[] = {
    FILE_SC_MISE00_TLB, FILE_SC_IGA_TLB, FILE_OBJECTS_417, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_PART_OYAJI, FILE_YADOYA_OYAJI, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_418[] = {
    FILE_SC_IGA_TLB, FILE_SC_MISE01_TLB, FILE_SC_MISE00_TLB, FILE_OBJECTS_418, FILE_BAKUHATU,
    FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_OYAJI, FILE_YADOYA_OYAJI, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_419[] = {
    FILE_SC_IGA_TLB, FILE_SC_MISE02_TLB, FILE_SC_MISE00_TLB, FILE_OBJECTS_419, FILE_BAKUHATU,
    FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_OYAJI, FILE_YADOYA_OYAJI, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_420[] = {
    FILE_SC_IGA_TLB, FILE_SC_MISE03_TLB, FILE_OBJECTS_420, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_PART_OYAJI, FILE_YADOYA_OYAJI, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_421[] = {
    FILE_SC_IGA_TLB, FILE_SC_MISE04_TLB, FILE_SC_SOGEN_TLB, FILE_SC_MISE00_TLB, FILE_OBJECTS_421,
    FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_OYAJI, FILE_YADOYA_OYAJI, FILE_SHOP_CHARA_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BLUE_MAN, FILE_TOWNSFOLK_RED_WOMAN,
    FILE_TOWNSFOLK_BROWN_MAN, 0,
};
static unsigned short files_422[] = {
    FILE_OBJECTS_422, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_423[] = {
    FILE_SC_MISE00_TLB, FILE_SC_URANAI_TLB, FILE_OBJECTS_423, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_PART_OYAJI, FILE_SHOP_URANAI, FILE_SHOP_CHARA_TEX, FILE_SHOP_URANAI_DANCER, 0,
};
static unsigned short files_424[] = {
    FILE_SC_URANAI_TLB, FILE_OBJECTS_424, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_OYAJI, FILE_SHOP_URANAI,
    FILE_SHOP_CHARA_TEX, FILE_SHOP_URANAI_DANCER, 0,
};
static unsigned short files_425[] = {
    FILE_SC_URANAI_TLB, FILE_OBJECTS_425, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_OYAJI, FILE_SHOP_URANAI,
    FILE_SHOP_CHARA_TEX, FILE_SHOP_URANAI_DANCER, 0,
};
static unsigned short files_426[] = {
    FILE_SC_URANAI_TLB, FILE_OBJECTS_426, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_OYAJI, FILE_SHOP_URANAI,
    FILE_SHOP_CHARA_TEX, FILE_SHOP_URANAI_DANCER, 0,
};
static unsigned short files_427[] = {
    FILE_SC_URANAI_TLB, FILE_OBJECTS_427, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_OYAJI, FILE_SHOP_URANAI,
    FILE_SHOP_CHARA_TEX, FILE_SHOP_URANAI_DANCER, 0,
};
static unsigned short files_428[] = {
    FILE_OBJECTS_428, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_429[] = {
    FILE_SC_HAGURE_TLB, FILE_OBJECTS_429, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_6, FILE_SHOP_YOROZUYA_TABLE,
    FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_GUARD, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_430[] = {
    FILE_SC_MISE01_TLB, FILE_SC_ZAZEN_TLB, FILE_OBJECTS_430, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_PART_OYAJI, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_GUARD, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_431[] = {
    FILE_OBJECTS_431, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_432[] = {
    FILE_SC_HAGURE_TLB, FILE_SC_KYOTU_TLB, FILE_SC_FACE_OMITSU, FILE_SC_FACE_PLAYER, FILE_OBJECTS_432, FILE_BAKUHATU,
    FILE_ITEM_EFFECT, FILE_KYUSHU_DEMO_TLB, FILE_OMITCHAN, FILE_SHOP_TLB, FILE_SHOP_GLASS, FILE_SHOP_OLD_WOMAN, FILE_SHOP_CHARA_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_OLD_MAN,
    FILE_TOWNSFOLK_MIDDLE_AGED_MAN, FILE_TOWNSFOLK_BLUE_MAN, 0,
};
static unsigned short files_433[] = {
    FILE_SC_TYAMISE_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_433, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_SHOP_OLD_WOMAN, FILE_SHOP_CHARA_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BLUE_MAN, FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_HIKER, 0,
};
static unsigned short files_434[] = {
    FILE_SC_TYAMISE_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_434, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, 0,
};
static unsigned short files_435[] = {
    FILE_SC_TYAMISE_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_435, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_SHOP_OLD_WOMAN, FILE_SHOP_CHARA_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_YOUNG_WOMAN, FILE_TOWNSFOLK_OLD_MAN, FILE_TOWNSFOLK_RUNNING_MAN, 0,
};
static unsigned short files_436[] = {
    FILE_SC_TYAMISE_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_436, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_SHOP_OLD_WOMAN, FILE_SHOP_CHARA_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_OLD_MAN, FILE_TOWNSFOLK_HIKER, FILE_TOWNSFOLK_YOUNG_WOMAN, 0,
};
static unsigned short files_437[] = {
    FILE_SC_TYAMISE_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_437, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_SHOP_OLD_WOMAN, FILE_SHOP_CHARA_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_HIKER, FILE_TOWNSFOLK_RONIN, FILE_TOWNSFOLK_OLD_MAN, FILE_TOWNSFOLK_RED_WOMAN, 0,
};
static unsigned short files_438[] = {
    FILE_SC_TYAMISE_TLB, FILE_SC_KYOTU_TLB, FILE_OBJECTS_438, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_SHOP_OLD_WOMAN, FILE_SHOP_CHARA_TEX, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_OLD_MAN, FILE_TOWNSFOLK_YOUNG_WOMAN, FILE_TOWNSFOLK_HIKER, 0,
};
static unsigned short files_439[] = {
    FILE_OBJECTS_439, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_440[] = {
    FILE_SC_MISE02_TLB, FILE_OBJECTS_440, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_TENSOUKI_BLOCK, FILE_TENSOUKI,
    FILE_TENSOUKI_RECEPTIONIST, FILE_SHOP_CHARA_TEX, FILE_SHOP_PRIEST, 0,
};
static unsigned short files_441[] = {
    FILE_SC_MISE02_TLB, FILE_OBJECTS_441, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_TENSOUKI_BLOCK, FILE_TENSOUKI,
    FILE_TENSOUKI_RECEPTIONIST, FILE_SHOP_CHARA_TEX, FILE_SHOP_TOURISM_WOMAN, 0,
};
static unsigned short files_442[] = {
    FILE_OBJECTS_442, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_443[] = {
    FILE_SC_HAGURE_TLB, FILE_OBJECTS_443, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_SHOP_DRUNK, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_444[] = {
    FILE_SC_HAGURE_TLB, FILE_OBJECTS_444, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BOY, 0,
};
static unsigned short files_445[] = {
    FILE_SC_HAGURE_TLB, FILE_OBJECTS_445, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_RED_WOMAN, 0,
};
static unsigned short files_446[] = {
    FILE_SC_ZAZEN_TLB, FILE_OBJECTS_446, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_SHOP_OLD_WOMAN, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_447[] = {
    FILE_SC_TYAMISE_TLB, FILE_OBJECTS_447, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_MIDDLE_AGED_MAN, 0,
};
static unsigned short files_448[] = {
    FILE_OBJECTS_448, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_449[] = {
    FILE_SC_HAGURE_TLB, FILE_OBJECTS_449, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_SHOP_OLD_WOMAN, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_450[] = {
    FILE_SC_HAGURE_TLB, FILE_OBJECTS_450, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_YOUNG_WOMAN, 0,
};
static unsigned short files_451[] = {
    FILE_SC_HAGURE_TLB, FILE_OBJECTS_451, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BLUE_MAN, 0,
};
static unsigned short files_452[] = {
    FILE_SC_HAGURE_TLB, FILE_OBJECTS_452, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, 0,
};
static unsigned short files_453[] = {
    FILE_SC_HAGURE_TLB, FILE_OBJECTS_453, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BLUE_MAN, 0,
};
static unsigned short files_454[] = {
    FILE_SC_ERAYA_TLB, FILE_OBJECTS_454, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_BOY, 0,
};
static unsigned short files_455[] = {
    FILE_SC_ERAYA_TLB, FILE_OBJECTS_455, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_SHOP_OLD_WOMAN, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_456[] = {
    FILE_SC_ERAYA_TLB, FILE_OBJECTS_456, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_SHOP_DRUNK, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_457[] = {
    FILE_SC_ERAYA_TLB, FILE_OBJECTS_457, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_RED_WOMAN, 0,
};
static unsigned short files_458[] = {
    FILE_SC_OMATU_TLB, FILE_OBJECTS_458, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_TOWNSFOLK_TLB, FILE_DOG, 0,
};
static unsigned short files_459[] = {
    FILE_SC_OMATU_TLB, FILE_OBJECTS_459, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_RED_WOMAN, 0,
};
static unsigned short files_460[] = {
    FILE_SC_OMATU_TLB, FILE_OBJECTS_460, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_SHOP_DRUNK, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_461[] = {
    FILE_SC_OMATU_TLB, FILE_OBJECTS_461, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_TLB,
    FILE_SHOP_GLASS, FILE_TOWNSFOLK_TLB, FILE_TOWNSFOLK_OLD_MAN, 0,
};
static unsigned short files_462[] = {
    FILE_OBJECTS_462, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_463[] = {
#ifdef JAPAN_0
    FILE_SC_MISE00_TLB, FILE_SC_SYUGYO_TLB, FILE_OBJECTS_463, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_OYAJI, FILE_DOOR_TLB,
    FILE_TENNAI_TOBIRA, FILE_SHOP_GLASS, FILE_SHOP_GYM_TRAINER, FILE_SHOP_CHARA_TEX, FILE_SHOP_SLEEPING_WOMAN, 0,
#else
    FILE_SC_MISE00_TLB, FILE_SC_SYUGYO_TLB, FILE_OBJECTS_463, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB,
    FILE_SHOP_PART_OYAJI, FILE_SHOW_ATARI, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_GLASS, FILE_SHOP_GYM_TRAINER, FILE_SHOP_CHARA_TEX, FILE_SHOP_SLEEPING_WOMAN, 0,
#endif
};
static unsigned short files_464[] = {
#ifdef JAPAN_0
    FILE_SC_SYUGYO_TLB, FILE_OBJECTS_464, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_OYAJI, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA,
    FILE_SHOP_GLASS, FILE_SHOP_GYM_TRAINER, FILE_SHOP_CHARA_TEX, FILE_SHOP_SLEEPING_WOMAN, 0,
#else
    FILE_SC_SYUGYO_TLB, FILE_OBJECTS_464, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_OYAJI, FILE_SHOW_ATARI,
    FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_GLASS, FILE_SHOP_GYM_TRAINER, FILE_SHOP_CHARA_TEX, FILE_SHOP_SLEEPING_WOMAN, 0,
#endif
};
static unsigned short files_465[] = {
    FILE_SC_HAGURE_TLB, FILE_SC_ERAYA_TLB, FILE_OBJECTS_465, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_TONOSAMA,
    FILE_TONOSAMA_UNI_TEX, FILE_YUKIHIME, FILE_ENEMIES_1_TLB, FILE_DARUMA_SAN, FILE_SIGNBOARD, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA,
    FILE_TONOSAMA_DEMO_TLB, FILE_SHOP_TLB, FILE_INN_AND_HOUSE_TLB, 0,
};
static unsigned short files_466[] = {
    FILE_SC_DOUTYU_TLB, FILE_OBJECTS_466, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_YOROZUYA_TABLE, FILE_SHOP_PART_OYAJI,
    FILE_METAL_KISERU, FILE_METAL_TEX, FILE_METAL_KOZUCHI, FILE_METAL_KUNAI, FILE_METAL_KATANA, FILE_SC_FACE_PLAYER, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_GLASS,
    FILE_WPN_UPGRADE_TLB, FILE_SHOP_MOKUBEI, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_467[] = {
    FILE_SC_TYAMISE_TLB, FILE_OBJECTS_467, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_YOROZUYA_TABLE, FILE_DOOR_TLB,
    FILE_TENNAI_TOBIRA, FILE_SHOP_EBOSHI_PRIEST, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_468[] = {
    FILE_SC_DOUTYU_TLB, FILE_OBJECTS_468, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_PART_OYAJI, FILE_MMIMIC,
    FILE_CHARA_UNI_TEX, FILE_SC_FACE_PLAYER, FILE_SC_FACE_MONOSHIRI, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA, FILE_SHOP_GLASS, FILE_ITAKO_DEMO_TLB, FILE_SHOP_WITCH, FILE_SHOP_CHARA_TEX, 0,
};
static unsigned short files_469[] = {
    FILE_OBJECTS_469, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_470[] = {
    FILE_OBJECTS_470, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_GLASS, 0,
};
static unsigned short files_471[] = {
    FILE_OBJECTS_471, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_GLASS, 0,
};
static unsigned short files_472[] = {
    FILE_OBJECTS_472, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_GLASS, 0,
};
static unsigned short files_473[] = {
    FILE_OBJECTS_473, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_474[] = {
    FILE_OBJECTS_474, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SHOP_TLB, FILE_SHOP_FAN_WOMAN, FILE_SHOP_CHARA_TEX, FILE_INN_SLEEP, FILE_SHOP_GLASS,
    FILE_INN_AND_HOUSE_TLB, 0,
};
static unsigned short files_475[] = {
    FILE_OBJECTS_475, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_INN_SLEEP, FILE_SHOP_TLB, FILE_SHOP_GLASS, FILE_INN_AND_HOUSE_TLB, 0,
};
static unsigned short files_476[] = {
    FILE_OBJECTS_476, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_INN_SLEEP, FILE_SHOP_TLB, FILE_SHOP_GLASS, FILE_INN_AND_HOUSE_TLB, 0,
};
static unsigned short files_477[] = {
    FILE_OBJECTS_477, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_478[] = {
    FILE_OBJECTS_478, FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_479[] = {
    FILE_BAKUHATU, FILE_ITEM_EFFECT, 0,
};
static unsigned short files_480[] = {
    FILE_SC_SYUGYO_TLB, FILE_OBJECTS_480, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SC_FACE_KOREZOU, FILE_SHUGYO1_TLB, FILE_EGOE_ANGRY, 0,
};
static unsigned short files_481[] = {
    FILE_OBJECTS_481, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_ENEMIES_4_TLB, FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX, FILE_SHUGYO2_TLB, FILE_MIZUYA_SHADOW,
    FILE_OYAKATA_BOMB, FILE_OYAKATA_MANJUU, FILE_OYAKATA_DOOR, FILE_SC_FACE_KOREZOU, FILE_OYAKATA, FILE_OYAKATA_UNI_TEX, 0,
};
static unsigned short files_482[] = {
    FILE_SC_SYUGYO_TLB, FILE_OBJECTS_482, FILE_BAKUHATU, FILE_ITEM_EFFECT, FILE_SC_FACE_KOREZOU, FILE_SHUGYO3_TLB, FILE_SHUGYO3_ASIBA, 0,
};
static unsigned short files_483[] = {
    FILE_SC_HAGURE_TLB, FILE_SC_ERAYA_TLB, FILE_OBJECTS_483, FILE_ITEM_EFFECT, FILE_DOOR_TLB, FILE_TENNAI_TOBIRA,
    FILE_SHOP_TLB, FILE_INN_AND_HOUSE_TLB, FILE_STAFF_ROLL_TLB, 0,
};

static StageDef def_0 = {
    spawns_0, NULL, g_objects_0_spawns, g_objects_0_cells, &g_objects_0_grid,
    FILE_OBJECTS_0, ene_stage_load_0,
};
static StageDef def_1 = {
    spawns_1, NULL, g_objects_1_spawns, g_objects_1_cells, &g_objects_1_grid,
    FILE_OBJECTS_1, ene_stage_load_1,
};
static StageDef def_2 = {
    spawns_2, NULL, g_objects_2_spawns, g_objects_2_cells, &g_objects_2_grid,
    FILE_OBJECTS_2, ene_stage_load_2,
};
static StageDef def_3 = {
    spawns_3, NULL, g_objects_3_spawns, g_objects_3_cells, &g_objects_3_grid,
    FILE_OBJECTS_3, ene_stage_load_3,
};
static StageDef def_4 = {
    spawns_4, NULL, g_objects_4_spawns, g_objects_4_cells, &g_objects_4_grid,
    FILE_OBJECTS_4, ene_stage_load_4,
};
static StageDef def_5 = {
    spawns_5, NULL, g_objects_5_spawns, g_objects_5_cells, &g_objects_5_grid,
    FILE_OBJECTS_5, ene_stage_load_5,
};
static StageDef def_6 = {
    spawns_6, NULL, g_objects_6_spawns, g_objects_6_cells, &g_objects_6_grid,
    FILE_OBJECTS_6, ene_stage_load_6,
};
static StageDef def_7 = {
    spawns_7, NULL, g_objects_7_spawns, g_objects_7_cells, &g_objects_7_grid,
    FILE_OBJECTS_7, ene_stage_load_7,
};
static StageDef def_8 = {
    spawns_8, NULL, g_objects_8_spawns, g_objects_8_cells, &g_objects_8_grid,
    FILE_OBJECTS_8, ene_stage_load_8,
};
static StageDef def_9 = {
    spawns_9, NULL, g_objects_9_spawns, g_objects_9_cells, &g_objects_9_grid,
    FILE_OBJECTS_9, ene_stage_load_9,
};
static StageDef def_10 = {
    spawns_10, NULL, g_objects_10_spawns, g_objects_10_cells, &g_objects_10_grid,
    FILE_OBJECTS_10, ene_stage_load_10,
};
static StageDef def_11 = {
    spawns_11, NULL, g_objects_11_spawns, g_objects_11_cells, &g_objects_11_grid,
    FILE_OBJECTS_11, ene_stage_load_11,
};
static StageDef def_12 = {
    spawns_12, NULL, g_objects_12_spawns, g_objects_12_cells, &g_objects_12_grid,
    FILE_OBJECTS_12, ene_stage_load_12,
};
static StageDef def_13 = {
    spawns_13, NULL, g_objects_13_spawns, g_objects_13_cells, &g_objects_13_grid,
    FILE_OBJECTS_13, ene_stage_load_13,
};
static StageDef def_14 = {
    spawns_14, NULL, g_objects_14_spawns, g_objects_14_cells, &g_objects_14_grid,
    FILE_OBJECTS_14, ene_stage_load_14,
};
static StageDef def_15 = {
    spawns_15, NULL, g_objects_15_spawns, g_objects_15_cells, &g_objects_15_grid,
    FILE_OBJECTS_15, ene_stage_load_15,
};
static StageDef def_16 = {
    spawns_16, NULL, g_objects_16_spawns, g_objects_16_cells, &g_objects_16_grid,
    FILE_OBJECTS_16, ene_stage_load_16,
};
static StageDef def_17 = {
    spawns_17, NULL, g_objects_17_spawns, g_objects_17_cells, &g_objects_17_grid,
    FILE_OBJECTS_17, ene_stage_load_17,
};
static StageDef def_18 = {
    spawns_18, NULL, g_objects_18_spawns, g_objects_18_cells, &g_objects_18_grid,
    FILE_OBJECTS_18, ene_stage_load_18,
};
static StageDef def_19 = {
    spawns_19, NULL, g_objects_19_spawns, g_objects_19_cells, &g_objects_19_grid,
    FILE_OBJECTS_19, ene_stage_load_19,
};
static StageDef def_20 = {
    spawns_20, NULL, g_objects_20_spawns, g_objects_20_cells, &g_objects_20_grid,
    FILE_OBJECTS_20, ene_stage_load_20,
};
static StageDef def_21 = {
    spawns_21, NULL, g_objects_21_spawns, g_objects_21_cells, &g_objects_21_grid,
    FILE_OBJECTS_21, ene_stage_load_21,
};
static StageDef def_22 = {
    spawns_22, NULL, g_objects_22_spawns, g_objects_22_cells, &g_objects_22_grid,
    FILE_OBJECTS_22, ene_stage_load_22,
};
static StageDef def_23 = {
    spawns_23, NULL, g_objects_23_spawns, g_objects_23_cells, &g_objects_23_grid,
    FILE_OBJECTS_23, ene_stage_load_23,
};
static StageDef def_24 = {
    spawns_24, NULL, g_objects_24_spawns, g_objects_24_cells, &g_objects_24_grid,
    FILE_OBJECTS_24, ene_stage_load_24,
};
static StageDef def_25 = {
    spawns_25, NULL, g_objects_25_spawns, g_objects_25_cells, &g_objects_25_grid,
    FILE_OBJECTS_25, ene_stage_load_25,
};
static StageDef def_26 = {
    spawns_26, spawn_source_text_26, g_objects_26_spawns, g_objects_26_cells, &g_objects_26_grid,
    FILE_OBJECTS_26, ene_stage_load_26,
};
static StageDef def_27 = {
    spawns_27, NULL, g_objects_27_spawns, g_objects_27_cells, &g_objects_27_grid,
    FILE_OBJECTS_27, ene_stage_load_27,
};
static StageDef def_28 = {
    spawns_28, NULL, g_objects_28_spawns, g_objects_28_cells, &g_objects_28_grid,
    FILE_OBJECTS_28, ene_stage_load_28,
};
static StageDef def_29 = {
    spawns_29, NULL, g_objects_29_spawns, g_objects_29_cells, &g_objects_29_grid,
    FILE_OBJECTS_29, ene_stage_load_29,
};
static StageDef def_30 = {
    spawns_30, NULL, g_objects_30_spawns, g_objects_30_cells, &g_objects_30_grid,
    FILE_OBJECTS_30, ene_stage_load_30,
};
static StageDef def_31 = {
    spawns_31, spawn_source_text_31, g_objects_31_spawns, g_objects_31_cells, &g_objects_31_grid,
    FILE_OBJECTS_31, ene_stage_load_31,
};
static StageDef def_32 = {
    spawns_32, NULL, g_objects_32_spawns, g_objects_32_cells, &g_objects_32_grid,
    FILE_OBJECTS_32, ene_stage_load_32,
};
static StageDef def_33 = {
    spawns_33, NULL, g_objects_33_spawns, g_objects_33_cells, &g_objects_33_grid,
    FILE_OBJECTS_33, ene_stage_load_33,
};
static StageDef def_34 = {
    spawns_34, NULL, g_objects_34_spawns, g_objects_34_cells, &g_objects_34_grid,
    FILE_OBJECTS_34, ene_stage_load_34,
};
static StageDef def_35 = {
    spawns_35, NULL, g_objects_35_spawns, g_objects_35_cells, &g_objects_35_grid,
    FILE_OBJECTS_35, ene_stage_load_35,
};
static StageDef def_36 = {
    spawns_36, NULL, g_objects_36_spawns, g_objects_36_cells, &g_objects_36_grid,
    FILE_OBJECTS_36, ene_stage_load_36,
};
static StageDef def_37 = {
    spawns_37, NULL, g_objects_37_spawns, g_objects_37_cells, &g_objects_37_grid,
    FILE_OBJECTS_37, ene_stage_load_37,
};
static StageDef def_38 = {
    spawns_38, NULL, g_objects_38_spawns, g_objects_38_cells, &g_objects_38_grid,
    FILE_OBJECTS_38, ene_stage_load_38,
};
static StageDef def_39 = {
    spawns_39, NULL, g_objects_39_spawns, g_objects_39_cells, &g_objects_39_grid,
    FILE_OBJECTS_39, ene_stage_load_39,
};
static StageDef def_40 = {
    spawns_40, NULL, g_objects_40_spawns, g_objects_40_cells, &g_objects_40_grid,
    FILE_OBJECTS_40, ene_stage_load_40,
};
static StageDef def_41 = {
    spawns_41, NULL, g_objects_41_spawns, g_objects_41_cells, &g_objects_41_grid,
    FILE_OBJECTS_41, ene_stage_load_41,
};
static StageDef def_42 = {
    spawns_42, NULL, NULL, NULL, NULL,
    0, ene_stage_load_42,
};
static StageDef def_43 = {
    spawns_43, NULL, NULL, NULL, NULL,
    0, ene_stage_load_43,
};
static StageDef def_44 = {
    spawns_44, NULL, NULL, NULL, NULL,
    0, ene_stage_load_44,
};
static StageDef def_45 = {
    spawns_45, NULL, NULL, NULL, NULL,
    0, ene_stage_load_45,
};
static StageDef def_46 = {
    spawns_46, NULL, NULL, NULL, NULL,
    0, ene_stage_load_46,
};
static StageDef def_47 = {
    spawns_47, NULL, g_objects_47_spawns, g_objects_47_cells, &g_objects_47_grid,
    FILE_OBJECTS_47, ene_stage_load_47,
};
static StageDef def_48 = {
    spawns_48, NULL, g_objects_48_spawns, g_objects_48_cells, &g_objects_48_grid,
    FILE_OBJECTS_48, ene_stage_load_48,
};
static StageDef def_49 = {
    spawns_49, NULL, g_objects_49_spawns, g_objects_49_cells, &g_objects_49_grid,
    FILE_OBJECTS_49, ene_stage_load_49,
};
static StageDef def_50 = {
    spawns_50, NULL, g_objects_50_spawns, g_objects_50_cells, &g_objects_50_grid,
    FILE_OBJECTS_50, ene_stage_load_50,
};
static StageDef def_51 = {
    spawns_51, NULL, g_objects_51_spawns, g_objects_51_cells, &g_objects_51_grid,
    FILE_OBJECTS_51, ene_stage_load_51,
};
static StageDef def_52 = {
    spawns_52, NULL, g_objects_52_spawns, g_objects_52_cells, &g_objects_52_grid,
    FILE_OBJECTS_52, ene_stage_load_52,
};
static StageDef def_53 = {
    spawns_53, NULL, g_objects_53_spawns, g_objects_53_cells, &g_objects_53_grid,
    FILE_OBJECTS_53, ene_stage_load_53,
};
static StageDef def_54 = {
    spawns_54, NULL, g_objects_54_spawns, g_objects_54_cells, &g_objects_54_grid,
    FILE_OBJECTS_54, ene_stage_load_54,
};
static StageDef def_55 = {
    spawns_55, NULL, g_objects_55_spawns, g_objects_55_cells, &g_objects_55_grid,
    FILE_OBJECTS_55, ene_stage_load_55,
};
static StageDef def_56 = {
    spawns_56, NULL, g_objects_56_spawns, g_objects_56_cells, &g_objects_56_grid,
    FILE_OBJECTS_56, ene_stage_load_56,
};
static StageDef def_57 = {
    spawns_57, NULL, g_objects_57_spawns, g_objects_57_cells, &g_objects_57_grid,
    FILE_OBJECTS_57, ene_stage_load_57,
};
static StageDef def_58 = {
    spawns_58, NULL, g_objects_58_spawns, g_objects_58_cells, &g_objects_58_grid,
    FILE_OBJECTS_58, ene_stage_load_58,
};
static StageDef def_59 = {
    spawns_59, NULL, g_objects_59_spawns, g_objects_59_cells, &g_objects_59_grid,
    FILE_OBJECTS_59, ene_stage_load_59,
};
static StageDef def_60 = {
    spawns_60, NULL, g_objects_60_spawns, g_objects_60_cells, &g_objects_60_grid,
    FILE_OBJECTS_60, ene_stage_load_60,
};
static StageDef def_61 = {
    spawns_61, NULL, g_objects_61_spawns, g_objects_61_cells, &g_objects_61_grid,
    FILE_OBJECTS_61, ene_stage_load_61,
};
static StageDef def_62 = {
    spawns_62, NULL, g_objects_62_spawns, g_objects_62_cells, &g_objects_62_grid,
    FILE_OBJECTS_62, ene_stage_load_62,
};
static StageDef def_63 = {
    spawns_63, NULL, g_objects_63_spawns, g_objects_63_cells, &g_objects_63_grid,
    FILE_OBJECTS_63, ene_stage_load_63,
};
static StageDef def_64 = {
    spawns_64, NULL, g_objects_64_spawns, g_objects_64_cells, &g_objects_64_grid,
    FILE_OBJECTS_64, ene_stage_load_64,
};
static StageDef def_65 = {
    spawns_65, NULL, g_objects_65_spawns, g_objects_65_cells, &g_objects_65_grid,
    FILE_OBJECTS_65, ene_stage_load_65,
};
static StageDef def_66 = {
    spawns_66, NULL, g_objects_66_spawns, g_objects_66_cells, &g_objects_66_grid,
    FILE_OBJECTS_66, ene_stage_load_66,
};
static StageDef def_67 = {
    spawns_67, NULL, g_objects_67_spawns, g_objects_67_cells, &g_objects_67_grid,
    FILE_OBJECTS_67, ene_stage_load_67,
};
static StageDef def_68 = {
    spawns_68, NULL, g_objects_68_spawns, g_objects_68_cells, &g_objects_68_grid,
    FILE_OBJECTS_68, ene_stage_load_68,
};
static StageDef def_69 = {
    spawns_69, NULL, g_objects_69_spawns, g_objects_69_cells, &g_objects_69_grid,
    FILE_OBJECTS_69, ene_stage_load_69,
};
static StageDef def_70 = {
    spawns_70, NULL, g_objects_70_spawns, g_objects_70_cells, &g_objects_70_grid,
    FILE_OBJECTS_70, ene_stage_load_70,
};
static StageDef def_71 = {
    spawns_71, NULL, g_objects_71_spawns, g_objects_71_cells, &g_objects_71_grid,
    FILE_OBJECTS_71, ene_stage_load_71,
};
static StageDef def_72 = {
    spawns_72, NULL, g_objects_72_spawns, g_objects_72_cells, &g_objects_72_grid,
    FILE_OBJECTS_72, ene_stage_load_72,
};
static StageDef def_73 = {
    spawns_73, NULL, g_objects_73_spawns, g_objects_73_cells, &g_objects_73_grid,
    FILE_OBJECTS_73, ene_stage_load_73,
};
static StageDef def_74 = {
    spawns_74, NULL, NULL, NULL, NULL,
    0, ene_stage_load_74,
};
static StageDef def_75 = {
    spawns_75, NULL, NULL, NULL, NULL,
    0, ene_stage_load_75,
};
static StageDef def_76 = {
    spawns_76, NULL, NULL, NULL, NULL,
    0, ene_stage_load_76,
};
static StageDef def_77 = {
    spawns_77, NULL, NULL, NULL, NULL,
    0, ene_stage_load_77,
};
static StageDef def_78 = {
    spawns_78, NULL, NULL, NULL, NULL,
    0, ene_stage_load_78,
};
static StageDef def_79 = {
    spawns_79, NULL, NULL, NULL, NULL,
    0, ene_stage_load_79,
};
static StageDef def_80 = {
    spawns_80, NULL, NULL, NULL, NULL,
    0, ene_stage_load_80,
};
static StageDef def_81 = {
    spawns_81, NULL, NULL, NULL, NULL,
    0, ene_stage_load_81,
};
static StageDef def_82 = {
    spawns_82, NULL, NULL, NULL, NULL,
    0, ene_stage_load_82,
};
static StageDef def_83 = {
    spawns_83, NULL, NULL, NULL, NULL,
    0, ene_stage_load_83,
};
static StageDef def_84 = {
    spawns_84, NULL, g_objects_84_spawns, g_objects_84_cells, &g_objects_84_grid,
    FILE_OBJECTS_84, ene_stage_load_84,
};
static StageDef def_85 = {
    spawns_85, NULL, g_objects_85_spawns, g_objects_85_cells, &g_objects_85_grid,
    FILE_OBJECTS_85, ene_stage_load_85,
};
static StageDef def_86 = {
    spawns_86, NULL, g_objects_86_spawns, g_objects_86_cells, &g_objects_86_grid,
    FILE_OBJECTS_86, ene_stage_load_86,
};
static StageDef def_87 = {
    spawns_87, NULL, NULL, NULL, NULL,
    0, ene_stage_load_87,
};
static StageDef def_88 = {
    spawns_88, NULL, NULL, NULL, NULL,
    0, ene_stage_load_88,
};
static StageDef def_89 = {
    spawns_89, NULL, g_objects_89_spawns, g_objects_89_cells, &g_objects_89_grid,
    FILE_OBJECTS_89, ene_stage_load_89,
};
static StageDef def_90 = {
    spawns_90, NULL, g_objects_90_spawns, g_objects_90_cells, &g_objects_90_grid,
    FILE_OBJECTS_90, ene_stage_load_90,
};
static StageDef def_91 = {
    spawns_91, NULL, g_objects_91_spawns, g_objects_91_cells, &g_objects_91_grid,
    FILE_OBJECTS_91, ene_stage_load_91,
};
static StageDef def_92 = {
    spawns_92, NULL, g_objects_92_spawns, g_objects_92_cells, &g_objects_92_grid,
    FILE_OBJECTS_92, ene_stage_load_92,
};
static StageDef def_93 = {
    spawns_93, NULL, g_objects_93_spawns, g_objects_93_cells, &g_objects_93_grid,
    FILE_OBJECTS_93, ene_stage_load_93,
};
static StageDef def_94 = {
    spawns_94, NULL, g_objects_94_spawns, g_objects_94_cells, &g_objects_94_grid,
    FILE_OBJECTS_94, ene_stage_load_94,
};
static StageDef def_95 = {
    spawns_95, NULL, g_objects_95_spawns, g_objects_95_cells, &g_objects_95_grid,
    FILE_OBJECTS_95, ene_stage_load_95,
};
static StageDef def_96 = {
    spawns_96, NULL, g_objects_96_spawns, g_objects_96_cells, &g_objects_96_grid,
    FILE_OBJECTS_96, ene_stage_load_96,
};
static StageDef def_97 = {
    spawns_97, NULL, g_objects_97_spawns, g_objects_97_cells, &g_objects_97_grid,
    FILE_OBJECTS_97, ene_stage_load_97,
};
static StageDef def_98 = {
    spawns_98, NULL, g_objects_98_spawns, g_objects_98_cells, &g_objects_98_grid,
    FILE_OBJECTS_98, ene_stage_load_98,
};
static StageDef def_99 = {
    spawns_99, NULL, g_objects_99_spawns, g_objects_99_cells, &g_objects_99_grid,
    FILE_OBJECTS_99, ene_stage_load_99,
};
static StageDef def_100 = {
    spawns_100, NULL, g_objects_100_spawns, g_objects_100_cells, &g_objects_100_grid,
    FILE_OBJECTS_100, ene_stage_load_100,
};
static StageDef def_101 = {
    spawns_101, NULL, g_objects_101_spawns, g_objects_101_cells, &g_objects_101_grid,
    FILE_OBJECTS_101, ene_stage_load_101,
};
static StageDef def_102 = {
    spawns_102, NULL, g_objects_102_spawns, g_objects_102_cells, &g_objects_102_grid,
    FILE_OBJECTS_102, ene_stage_load_102,
};
static StageDef def_103 = {
    spawns_103, NULL, g_objects_103_spawns, g_objects_103_cells, &g_objects_103_grid,
    FILE_OBJECTS_103, ene_stage_load_103,
};
static StageDef def_104 = {
    spawns_104, NULL, g_objects_104_spawns, g_objects_104_cells, &g_objects_104_grid,
    FILE_OBJECTS_104, ene_stage_load_104,
};
static StageDef def_105 = {
    spawns_105, NULL, g_objects_105_spawns, g_objects_105_cells, &g_objects_105_grid,
    FILE_OBJECTS_105, ene_stage_load_105,
};
static StageDef def_106 = {
    spawns_106, NULL, g_objects_106_spawns, g_objects_106_cells, &g_objects_106_grid,
    FILE_OBJECTS_106, ene_stage_load_106,
};
static StageDef def_107 = {
    spawns_107, NULL, g_objects_107_spawns, g_objects_107_cells, &g_objects_107_grid,
    FILE_OBJECTS_107, ene_stage_load_107,
};
static StageDef def_108 = {
    spawns_108, NULL, g_objects_108_spawns, g_objects_108_cells, &g_objects_108_grid,
    FILE_OBJECTS_108, ene_stage_load_108,
};
static StageDef def_109 = {
    spawns_109, NULL, g_objects_109_spawns, g_objects_109_cells, &g_objects_109_grid,
    FILE_OBJECTS_109, ene_stage_load_109,
};
static StageDef def_110 = {
    spawns_110, NULL, g_objects_110_spawns, g_objects_110_cells, &g_objects_110_grid,
    FILE_OBJECTS_110, ene_stage_load_110,
};
static StageDef def_111 = {
    spawns_111, NULL, g_objects_111_spawns, g_objects_111_cells, &g_objects_111_grid,
    FILE_OBJECTS_111, ene_stage_load_111,
};
static StageDef def_112 = {
    spawns_112, NULL, g_objects_112_spawns, g_objects_112_cells, &g_objects_112_grid,
    FILE_OBJECTS_112, ene_stage_load_112,
};
static StageDef def_113 = {
    spawns_113, NULL, g_objects_113_spawns, g_objects_113_cells, &g_objects_113_grid,
    FILE_OBJECTS_113, ene_stage_load_113,
};
static StageDef def_114 = {
    spawns_114, NULL, g_objects_114_spawns, g_objects_114_cells, &g_objects_114_grid,
    FILE_OBJECTS_114, ene_stage_load_114,
};
static StageDef def_115 = {
    spawns_115, NULL, g_objects_115_spawns, g_objects_115_cells, &g_objects_115_grid,
    FILE_OBJECTS_115, ene_stage_load_115,
};
static StageDef def_116 = {
    spawns_116, NULL, g_objects_116_spawns, g_objects_116_cells, &g_objects_116_grid,
    FILE_OBJECTS_116, ene_stage_load_116,
};
static StageDef def_117 = {
    spawns_117, NULL, g_objects_117_spawns, g_objects_117_cells, &g_objects_117_grid,
    FILE_OBJECTS_117, ene_stage_load_117,
};
static StageDef def_118 = {
    spawns_118, NULL, g_objects_118_spawns, g_objects_118_cells, &g_objects_118_grid,
    FILE_OBJECTS_118, ene_stage_load_118,
};
static StageDef def_119 = {
    spawns_119, NULL, g_objects_119_spawns, g_objects_119_cells, &g_objects_119_grid,
    FILE_OBJECTS_119, ene_stage_load_119,
};
static StageDef def_120 = {
    spawns_120, NULL, g_objects_120_spawns, g_objects_120_cells, &g_objects_120_grid,
    FILE_OBJECTS_120, ene_stage_load_120,
};
static StageDef def_121 = {
    spawns_121, NULL, NULL, NULL, NULL,
    0, ene_stage_load_121,
};
static StageDef def_122 = {
    spawns_122, NULL, NULL, NULL, NULL,
    0, ene_stage_load_122,
};
static StageDef def_123 = {
    spawns_123, NULL, NULL, NULL, NULL,
    0, ene_stage_load_123,
};
static StageDef def_124 = {
    spawns_124, NULL, NULL, NULL, NULL,
    0, ene_stage_load_124,
};
static StageDef def_125 = {
    spawns_125, NULL, NULL, NULL, NULL,
    0, ene_stage_load_125,
};
static StageDef def_126 = {
    spawns_126, NULL, NULL, NULL, NULL,
    0, ene_stage_load_126,
};
static StageDef def_127 = {
    spawns_127, NULL, NULL, NULL, NULL,
    0, ene_stage_load_127,
};
static StageDef def_128 = {
    spawns_128, NULL, g_objects_128_spawns, g_objects_128_cells, &g_objects_128_grid,
    FILE_OBJECTS_128, ene_stage_load_128,
};
static StageDef def_129 = {
    spawns_129, NULL, g_objects_129_spawns, g_objects_129_cells, &g_objects_129_grid,
    FILE_OBJECTS_129, ene_stage_load_129,
};
static StageDef def_130 = {
    spawns_130, NULL, g_objects_130_spawns, g_objects_130_cells, &g_objects_130_grid,
    FILE_OBJECTS_130, ene_stage_load_130,
};
static StageDef def_131 = {
    spawns_131, NULL, g_objects_131_spawns, g_objects_131_cells, &g_objects_131_grid,
    FILE_OBJECTS_131, ene_stage_load_131,
};
static StageDef def_132 = {
    spawns_132, NULL, g_objects_132_spawns, g_objects_132_cells, &g_objects_132_grid,
    FILE_OBJECTS_132, ene_stage_load_132,
};
static StageDef def_133 = {
    spawns_133, NULL, g_objects_133_spawns, g_objects_133_cells, &g_objects_133_grid,
    FILE_OBJECTS_133, ene_stage_load_133,
};
static StageDef def_134 = {
    spawns_134, NULL, g_objects_134_spawns, g_objects_134_cells, &g_objects_134_grid,
    FILE_OBJECTS_134, ene_stage_load_134,
};
static StageDef def_135 = {
    spawns_135, NULL, g_objects_135_spawns, g_objects_135_cells, &g_objects_135_grid,
    FILE_OBJECTS_135, ene_stage_load_135,
};
static StageDef def_136 = {
    spawns_136, NULL, g_objects_136_spawns, g_objects_136_cells, &g_objects_136_grid,
    FILE_OBJECTS_136, ene_stage_load_136,
};
static StageDef def_137 = {
    spawns_137, NULL, g_objects_137_spawns, g_objects_137_cells, &g_objects_137_grid,
    FILE_OBJECTS_137, ene_stage_load_137,
};
static StageDef def_138 = {
    spawns_138, NULL, g_objects_138_spawns, g_objects_138_cells, &g_objects_138_grid,
    FILE_OBJECTS_138, ene_stage_load_138,
};
static StageDef def_139 = {
    spawns_139, NULL, g_objects_139_spawns, g_objects_139_cells, &g_objects_139_grid,
    FILE_OBJECTS_139, ene_stage_load_139,
};
static StageDef def_140 = {
    spawns_140, NULL, g_objects_140_spawns, g_objects_140_cells, &g_objects_140_grid,
    FILE_OBJECTS_140, ene_stage_load_140,
};
static StageDef def_141 = {
    spawns_141, NULL, g_objects_141_spawns, g_objects_141_cells, &g_objects_141_grid,
    FILE_OBJECTS_141, ene_stage_load_141,
};
static StageDef def_142 = {
    spawns_142, NULL, g_objects_142_spawns, g_objects_142_cells, &g_objects_142_grid,
    FILE_OBJECTS_142, ene_stage_load_142,
};
static StageDef def_143 = {
    spawns_143, NULL, g_objects_143_spawns, g_objects_143_cells, &g_objects_143_grid,
    FILE_OBJECTS_143, ene_stage_load_143,
};
static StageDef def_144 = {
    spawns_144, NULL, g_objects_144_spawns, g_objects_144_cells, &g_objects_144_grid,
    FILE_OBJECTS_144, ene_stage_load_144,
};
static StageDef def_145 = {
    spawns_145, NULL, g_objects_145_spawns, g_objects_145_cells, &g_objects_145_grid,
    FILE_OBJECTS_145, ene_stage_load_145,
};
static StageDef def_146 = {
    spawns_146, NULL, g_objects_146_spawns, g_objects_146_cells, &g_objects_146_grid,
    FILE_OBJECTS_146, ene_stage_load_146,
};
static StageDef def_147 = {
    spawns_147, NULL, g_objects_147_spawns, g_objects_147_cells, &g_objects_147_grid,
    FILE_OBJECTS_147, ene_stage_load_147,
};
static StageDef def_148 = {
    spawns_148, NULL, g_objects_148_spawns, g_objects_148_cells, &g_objects_148_grid,
    FILE_OBJECTS_148, ene_stage_load_148,
};
static StageDef def_149 = {
    spawns_149, NULL, g_objects_149_spawns, g_objects_149_cells, &g_objects_149_grid,
    FILE_OBJECTS_149, ene_stage_load_149,
};
static StageDef def_150 = {
    spawns_150, NULL, g_objects_150_spawns, g_objects_150_cells, &g_objects_150_grid,
    FILE_OBJECTS_150, ene_stage_load_150,
};
static StageDef def_151 = {
    spawns_151, NULL, g_objects_151_spawns, g_objects_151_cells, &g_objects_151_grid,
    FILE_OBJECTS_151, ene_stage_load_151,
};
static StageDef def_152 = {
    spawns_152, NULL, g_objects_152_spawns, g_objects_152_cells, &g_objects_152_grid,
    FILE_OBJECTS_152, ene_stage_load_152,
};
static StageDef def_153 = {
    spawns_153, NULL, g_objects_153_spawns, g_objects_153_cells, &g_objects_153_grid,
    FILE_OBJECTS_153, ene_stage_load_153,
};
static StageDef def_154 = {
    spawns_154, NULL, g_objects_154_spawns, g_objects_154_cells, &g_objects_154_grid,
    FILE_OBJECTS_154, ene_stage_load_154,
};
static StageDef def_155 = {
    spawns_155, NULL, g_objects_155_spawns, g_objects_155_cells, &g_objects_155_grid,
    FILE_OBJECTS_155, ene_stage_load_155,
};
static StageDef def_156 = {
    spawns_156, NULL, g_objects_156_spawns, g_objects_156_cells, &g_objects_156_grid,
    FILE_OBJECTS_156, ene_stage_load_156,
};
static StageDef def_157 = {
    spawns_157, NULL, g_objects_157_spawns, g_objects_157_cells, &g_objects_157_grid,
    FILE_OBJECTS_157, ene_stage_load_157,
};
static StageDef def_158 = {
    spawns_158, NULL, NULL, NULL, NULL,
    0, ene_stage_load_158,
};
static StageDef def_159 = {
    spawns_159, NULL, NULL, NULL, NULL,
    0, ene_stage_load_159,
};
static StageDef def_160 = {
    spawns_160, NULL, NULL, NULL, NULL,
    0, ene_stage_load_160,
};
static StageDef def_161 = {
    spawns_161, NULL, NULL, NULL, NULL,
    0, ene_stage_load_161,
};
static StageDef def_162 = {
    spawns_162, NULL, NULL, NULL, NULL,
    0, ene_stage_load_162,
};
static StageDef def_163 = {
    spawns_163, NULL, NULL, NULL, NULL,
    0, ene_stage_load_163,
};
static StageDef def_164 = {
    spawns_164, NULL, NULL, NULL, NULL,
    0, ene_stage_load_164,
};
static StageDef def_165 = {
    spawns_165, NULL, NULL, NULL, NULL,
    0, ene_stage_load_165,
};
static StageDef def_166 = {
    spawns_166, NULL, NULL, NULL, NULL,
    0, ene_stage_load_166,
};
static StageDef def_167 = {
    spawns_167, NULL, NULL, NULL, NULL,
    0, ene_stage_load_167,
};
static StageDef def_168 = {
    spawns_168, NULL, g_objects_168_spawns, g_objects_168_cells, &g_objects_168_grid,
    FILE_OBJECTS_168, ene_stage_load_168,
};
static StageDef def_169 = {
    spawns_169, NULL, g_objects_169_spawns, g_objects_169_cells, &g_objects_169_grid,
    FILE_OBJECTS_169, ene_stage_load_169,
};
static StageDef def_170 = {
    spawns_170, NULL, g_objects_170_spawns, g_objects_170_cells, &g_objects_170_grid,
    FILE_OBJECTS_170, ene_stage_load_170,
};
static StageDef def_171 = {
    spawns_171, NULL, g_objects_171_spawns, g_objects_171_cells, &g_objects_171_grid,
    FILE_OBJECTS_171, ene_stage_load_171,
};
static StageDef def_172 = {
    spawns_172, NULL, g_objects_172_spawns, g_objects_172_cells, &g_objects_172_grid,
    FILE_OBJECTS_172, ene_stage_load_172,
};
static StageDef def_173 = {
    spawns_173, NULL, g_objects_173_spawns, g_objects_173_cells, &g_objects_173_grid,
    FILE_OBJECTS_173, ene_stage_load_173,
};
static StageDef def_174 = {
    spawns_174, NULL, g_objects_174_spawns, g_objects_174_cells, &g_objects_174_grid,
    FILE_OBJECTS_174, ene_stage_load_174,
};
static StageDef def_175 = {
    spawns_175, NULL, g_objects_175_spawns, g_objects_175_cells, &g_objects_175_grid,
    FILE_OBJECTS_175, ene_stage_load_175,
};
static StageDef def_176 = {
    spawns_176, NULL, g_objects_176_spawns, g_objects_176_cells, &g_objects_176_grid,
    FILE_OBJECTS_176, ene_stage_load_176,
};
static StageDef def_177 = {
    spawns_177, NULL, g_objects_177_spawns, g_objects_177_cells, &g_objects_177_grid,
    FILE_OBJECTS_177, ene_stage_load_177,
};
static StageDef def_178 = {
    spawns_178, NULL, g_objects_178_spawns, g_objects_178_cells, &g_objects_178_grid,
    FILE_OBJECTS_178, ene_stage_load_178,
};
static StageDef def_179 = {
    spawns_179, NULL, g_objects_179_spawns, g_objects_179_cells, &g_objects_179_grid,
    FILE_OBJECTS_179, ene_stage_load_179,
};
static StageDef def_180 = {
    spawns_180, NULL, g_objects_180_spawns, g_objects_180_cells, &g_objects_180_grid,
    FILE_OBJECTS_180, ene_stage_load_180,
};
static StageDef def_181 = {
    spawns_181, NULL, g_objects_181_spawns, g_objects_181_cells, &g_objects_181_grid,
    FILE_OBJECTS_181, ene_stage_load_181,
};
static StageDef def_182 = {
    spawns_182, NULL, g_objects_182_spawns, g_objects_182_cells, &g_objects_182_grid,
    FILE_OBJECTS_182, ene_stage_load_182,
};
static StageDef def_183 = {
    spawns_183, NULL, g_objects_183_spawns, g_objects_183_cells, &g_objects_183_grid,
    FILE_OBJECTS_183, ene_stage_load_183,
};
static StageDef def_184 = {
    spawns_184, NULL, g_objects_184_spawns, g_objects_184_cells, &g_objects_184_grid,
    FILE_OBJECTS_184, ene_stage_load_184,
};
static StageDef def_185 = {
    spawns_185, NULL, g_objects_185_spawns, g_objects_185_cells, &g_objects_185_grid,
    FILE_OBJECTS_185, ene_stage_load_185,
};
static StageDef def_186 = {
    spawns_186, NULL, g_objects_186_spawns, g_objects_186_cells, &g_objects_186_grid,
    FILE_OBJECTS_186, ene_stage_load_186,
};
static StageDef def_187 = {
    spawns_187, NULL, g_objects_187_spawns, g_objects_187_cells, &g_objects_187_grid,
    FILE_OBJECTS_187, ene_stage_load_187,
};
static StageDef def_188 = {
    spawns_188, NULL, g_objects_188_spawns, g_objects_188_cells, &g_objects_188_grid,
    FILE_OBJECTS_188, ene_stage_load_188,
};
static StageDef def_189 = {
    spawns_189, NULL, g_objects_189_spawns, g_objects_189_cells, &g_objects_189_grid,
    FILE_OBJECTS_189, ene_stage_load_189,
};
static StageDef def_190 = {
    spawns_190, NULL, g_objects_190_spawns, g_objects_190_cells, &g_objects_190_grid,
    FILE_OBJECTS_190, ene_stage_load_190,
};
static StageDef def_191 = {
    spawns_191, NULL, g_objects_191_spawns, g_objects_191_cells, &g_objects_191_grid,
    FILE_OBJECTS_191, ene_stage_load_191,
};
static StageDef def_192 = {
    spawns_192, NULL, g_objects_192_spawns, g_objects_192_cells, &g_objects_192_grid,
    FILE_OBJECTS_192, ene_stage_load_192,
};
static StageDef def_193 = {
    spawns_193, NULL, g_objects_193_spawns, g_objects_193_cells, &g_objects_193_grid,
    FILE_OBJECTS_193, ene_stage_load_193,
};
static StageDef def_194 = {
    spawns_194, NULL, NULL, NULL, NULL,
    0, ene_stage_load_194,
};
static StageDef def_195 = {
    spawns_195, NULL, NULL, NULL, NULL,
    0, ene_stage_load_195,
};
static StageDef def_196 = {
    spawns_196, NULL, NULL, NULL, NULL,
    0, ene_stage_load_196,
};
static StageDef def_197 = {
    spawns_197, NULL, g_objects_197_spawns, g_objects_197_cells, &g_objects_197_grid,
    FILE_OBJECTS_197, ene_stage_load_197,
};
static StageDef def_198 = {
    spawns_198, NULL, NULL, NULL, NULL,
    0, ene_stage_load_198,
};
static StageDef def_199 = {
    spawns_199, NULL, NULL, NULL, NULL,
    0, ene_stage_load_199,
};
static StageDef def_200 = {
    spawns_200, NULL, NULL, NULL, NULL,
    0, ene_stage_load_200,
};
static StageDef def_300 = {
    spawns_300, NULL, g_objects_300_spawns, g_objects_300_cells, &g_objects_300_grid,
    FILE_OBJECTS_300, ene_stage_load_300,
};
static StageDef def_301 = {
    spawns_301, NULL, g_objects_301_spawns, g_objects_301_cells, &g_objects_301_grid,
    FILE_OBJECTS_301, ene_stage_load_301,
};
static StageDef def_302 = {
    spawns_302, NULL, g_objects_302_spawns, g_objects_302_cells, &g_objects_302_grid,
    FILE_OBJECTS_302, ene_stage_load_302,
};
static StageDef def_303 = {
    spawns_303, NULL, g_objects_303_spawns, g_objects_303_cells, &g_objects_303_grid,
    FILE_OBJECTS_303, ene_stage_load_303,
};
static StageDef def_304 = {
    spawns_304, NULL, g_objects_304_spawns, g_objects_304_cells, &g_objects_304_grid,
    FILE_OBJECTS_304, ene_stage_load_304,
};
static StageDef def_305 = {
    spawns_305, NULL, g_objects_305_spawns, g_objects_305_cells, &g_objects_305_grid,
    FILE_OBJECTS_305, ene_stage_load_305,
};
static StageDef def_306 = {
    spawns_306, NULL, g_objects_306_spawns, g_objects_306_cells, &g_objects_306_grid,
    FILE_OBJECTS_306, ene_stage_load_306,
};
static StageDef def_307 = {
    spawns_307, NULL, g_objects_307_spawns, g_objects_307_cells, &g_objects_307_grid,
    FILE_OBJECTS_307, ene_stage_load_307,
};
static StageDef def_308 = {
    spawns_308, NULL, g_objects_308_spawns, g_objects_308_cells, &g_objects_308_grid,
    FILE_OBJECTS_308, ene_stage_load_308,
};
static StageDef def_309 = {
    spawns_309, NULL, g_objects_309_spawns, g_objects_309_cells, &g_objects_309_grid,
    FILE_OBJECTS_309, ene_stage_load_309,
};
static StageDef def_310 = {
    spawns_310, NULL, g_objects_310_spawns, g_objects_310_cells, &g_objects_310_grid,
    FILE_OBJECTS_310, ene_stage_load_310,
};
static StageDef def_311 = {
    spawns_311, NULL, g_objects_311_spawns, g_objects_311_cells, &g_objects_311_grid,
    FILE_OBJECTS_311, ene_stage_load_311,
};
static StageDef def_312 = {
    spawns_312, NULL, g_objects_312_spawns, g_objects_312_cells, &g_objects_312_grid,
    FILE_OBJECTS_312, ene_stage_load_312,
};
static StageDef def_313 = {
    spawns_313, NULL, g_objects_313_spawns, g_objects_313_cells, &g_objects_313_grid,
    FILE_OBJECTS_313, ene_stage_load_313,
};
static StageDef def_314 = {
    spawns_314, NULL, g_objects_314_spawns, g_objects_314_cells, &g_objects_314_grid,
    FILE_OBJECTS_314, ene_stage_load_314,
};
static StageDef def_315 = {
    spawns_315, NULL, g_objects_315_spawns, g_objects_315_cells, &g_objects_315_grid,
    FILE_OBJECTS_315, ene_stage_load_315,
};
static StageDef def_316 = {
    spawns_316, NULL, g_objects_316_spawns, g_objects_316_cells, &g_objects_316_grid,
    FILE_OBJECTS_316, ene_stage_load_316,
};
static StageDef def_317 = {
    spawns_317, NULL, g_objects_317_spawns, g_objects_317_cells, &g_objects_317_grid,
    FILE_OBJECTS_317, ene_stage_load_317,
};
static StageDef def_318 = {
    spawns_318, NULL, g_objects_318_spawns, g_objects_318_cells, &g_objects_318_grid,
    FILE_OBJECTS_318, ene_stage_load_318,
};
static StageDef def_319 = {
    spawns_319, NULL, g_objects_319_spawns, g_objects_319_cells, &g_objects_319_grid,
    FILE_OBJECTS_319, ene_stage_load_319,
};
static StageDef def_320 = {
    spawns_320, NULL, g_objects_320_spawns, g_objects_320_cells, &g_objects_320_grid,
    FILE_OBJECTS_320, ene_stage_load_320,
};
static StageDef def_321 = {
    spawns_321, NULL, g_objects_321_spawns, g_objects_321_cells, &g_objects_321_grid,
    FILE_OBJECTS_321, ene_stage_load_321,
};
static StageDef def_322 = {
    spawns_322, NULL, g_objects_322_spawns, g_objects_322_cells, &g_objects_322_grid,
    FILE_OBJECTS_322, ene_stage_load_322,
};
static StageDef def_323 = {
    spawns_323, NULL, g_objects_323_spawns, g_objects_323_cells, &g_objects_323_grid,
    FILE_OBJECTS_323, ene_stage_load_323,
};
static StageDef def_324 = {
    spawns_324, NULL, g_objects_324_spawns, g_objects_324_cells, &g_objects_324_grid,
    FILE_OBJECTS_324, ene_stage_load_324,
};
static StageDef def_325 = {
    spawns_325, NULL, g_objects_325_spawns, g_objects_325_cells, &g_objects_325_grid,
    FILE_OBJECTS_325, ene_stage_load_325,
};
static StageDef def_326 = {
    spawns_326, NULL, g_objects_326_spawns, g_objects_326_cells, &g_objects_326_grid,
    FILE_OBJECTS_326, ene_stage_load_326,
};
static StageDef def_327 = {
    spawns_327, NULL, g_objects_327_spawns, g_objects_327_cells, &g_objects_327_grid,
    FILE_OBJECTS_327, ene_stage_load_327,
};
static StageDef def_328 = {
    spawns_328, NULL, g_objects_328_spawns, g_objects_328_cells, &g_objects_328_grid,
    FILE_OBJECTS_328, ene_stage_load_328,
};
static StageDef def_329 = {
    spawns_329, NULL, g_objects_329_spawns, g_objects_329_cells, &g_objects_329_grid,
    FILE_OBJECTS_329, ene_stage_load_329,
};
static StageDef def_330 = {
    spawns_330, NULL, g_objects_330_spawns, g_objects_330_cells, &g_objects_330_grid,
    FILE_OBJECTS_330, ene_stage_load_330,
};
static StageDef def_331 = {
    spawns_331, NULL, g_objects_331_spawns, g_objects_331_cells, &g_objects_331_grid,
    FILE_OBJECTS_331, ene_stage_load_331,
};
static StageDef def_332 = {
    spawns_332, NULL, g_objects_332_spawns, g_objects_332_cells, &g_objects_332_grid,
    FILE_OBJECTS_332, ene_stage_load_332,
};
static StageDef def_333 = {
    spawns_333, NULL, g_objects_333_spawns, g_objects_333_cells, &g_objects_333_grid,
    FILE_OBJECTS_333, ene_stage_load_333,
};
static StageDef def_334 = {
    spawns_334, NULL, g_objects_334_spawns, g_objects_334_cells, &g_objects_334_grid,
    FILE_OBJECTS_334, ene_stage_load_334,
};
static StageDef def_335 = {
    spawns_335, NULL, g_objects_335_spawns, g_objects_335_cells, &g_objects_335_grid,
    FILE_OBJECTS_335, ene_stage_load_335,
};
static StageDef def_336 = {
    spawns_336, NULL, g_objects_336_spawns, g_objects_336_cells, &g_objects_336_grid,
    FILE_OBJECTS_336, ene_stage_load_336,
};
static StageDef def_337 = {
    spawns_337, NULL, g_objects_337_spawns, g_objects_337_cells, &g_objects_337_grid,
    FILE_OBJECTS_337, ene_stage_load_337,
};
static StageDef def_338 = {
    spawns_338, NULL, g_objects_338_spawns, g_objects_338_cells, &g_objects_338_grid,
    FILE_OBJECTS_338, ene_stage_load_338,
};
static StageDef def_339 = {
    spawns_339, NULL, g_objects_339_spawns, g_objects_339_cells, &g_objects_339_grid,
    FILE_OBJECTS_339, ene_stage_load_339,
};
static StageDef def_340 = {
    spawns_340, NULL, g_objects_340_spawns, g_objects_340_cells, &g_objects_340_grid,
    FILE_OBJECTS_340, ene_stage_load_340,
};
static StageDef def_341 = {
    spawns_341, NULL, g_objects_341_spawns, g_objects_341_cells, &g_objects_341_grid,
    FILE_OBJECTS_341, ene_stage_load_341,
};
static StageDef def_342 = {
    spawns_342, NULL, g_objects_342_spawns, g_objects_342_cells, &g_objects_342_grid,
    FILE_OBJECTS_342, ene_stage_load_342,
};
static StageDef def_343 = {
    spawns_343, NULL, g_objects_343_spawns, g_objects_343_cells, &g_objects_343_grid,
    FILE_OBJECTS_343, ene_stage_load_343,
};
static StageDef def_344 = {
    spawns_344, NULL, g_objects_344_spawns, g_objects_344_cells, &g_objects_344_grid,
    FILE_OBJECTS_344, ene_stage_load_344,
};
static StageDef def_345 = {
    spawns_345, NULL, g_objects_345_spawns, g_objects_345_cells, &g_objects_345_grid,
    FILE_OBJECTS_345, ene_stage_load_345,
};
static StageDef def_346 = {
    spawns_346, NULL, g_objects_346_spawns, g_objects_346_cells, &g_objects_346_grid,
    FILE_OBJECTS_346, ene_stage_load_346,
};
static StageDef def_347 = {
    spawns_347, NULL, g_objects_347_spawns, g_objects_347_cells, &g_objects_347_grid,
    FILE_OBJECTS_347, ene_stage_load_347,
};
static StageDef def_348 = {
    spawns_348, NULL, g_objects_348_spawns, g_objects_348_cells, &g_objects_348_grid,
    FILE_OBJECTS_348, ene_stage_load_348,
};
static StageDef def_350 = {
    spawns_350, NULL, g_objects_350_spawns, g_objects_350_cells, &g_objects_350_grid,
    FILE_OBJECTS_350, ene_stage_load_350,
};
static StageDef def_351 = {
    spawns_351, NULL, g_objects_351_spawns, g_objects_351_cells, &g_objects_351_grid,
    FILE_OBJECTS_351, ene_stage_load_351,
};
static StageDef def_352 = {
    spawns_352, NULL, g_objects_352_spawns, g_objects_352_cells, &g_objects_352_grid,
    FILE_OBJECTS_352, ene_stage_load_352,
};
static StageDef def_353 = {
    spawns_353, NULL, g_objects_353_spawns, g_objects_353_cells, &g_objects_353_grid,
    FILE_OBJECTS_353, ene_stage_load_353,
};
static StageDef def_354 = {
    spawns_354, NULL, g_objects_354_spawns, g_objects_354_cells, &g_objects_354_grid,
    FILE_OBJECTS_354, ene_stage_load_354,
};
static StageDef def_355 = {
    spawns_355, NULL, g_objects_355_spawns, g_objects_355_cells, &g_objects_355_grid,
    FILE_OBJECTS_355, ene_stage_load_355,
};
static StageDef def_356 = {
    spawns_356, NULL, g_objects_356_spawns, g_objects_356_cells, &g_objects_356_grid,
    FILE_OBJECTS_356, ene_stage_load_356,
};
static StageDef def_357 = {
    spawns_357, NULL, g_objects_357_spawns, g_objects_357_cells, &g_objects_357_grid,
    FILE_OBJECTS_357, ene_stage_load_357,
};
static StageDef def_358 = {
    spawns_358, NULL, g_objects_358_spawns, g_objects_358_cells, &g_objects_358_grid,
    FILE_OBJECTS_358, ene_stage_load_358,
};
static StageDef def_359 = {
    spawns_359, NULL, g_objects_359_spawns, g_objects_359_cells, &g_objects_359_grid,
    FILE_OBJECTS_359, ene_stage_load_359,
};
static StageDef def_360 = {
    spawns_360, NULL, g_objects_360_spawns, g_objects_360_cells, &g_objects_360_grid,
    FILE_OBJECTS_360, ene_stage_load_360,
};
static StageDef def_361 = {
    spawns_361, NULL, g_objects_361_spawns, g_objects_361_cells, &g_objects_361_grid,
    FILE_OBJECTS_361, ene_stage_load_361,
};
static StageDef def_362 = {
    spawns_362, NULL, g_objects_362_spawns, g_objects_362_cells, &g_objects_362_grid,
    FILE_OBJECTS_362, ene_stage_load_362,
};
static StageDef def_363 = {
    spawns_363, NULL, g_objects_363_spawns, g_objects_363_cells, &g_objects_363_grid,
    FILE_OBJECTS_363, ene_stage_load_363,
};
static StageDef def_364 = {
    spawns_364, NULL, g_objects_364_spawns, g_objects_364_cells, &g_objects_364_grid,
    FILE_OBJECTS_364, ene_stage_load_364,
};
static StageDef def_365 = {
    spawns_365, NULL, g_objects_365_spawns, g_objects_365_cells, &g_objects_365_grid,
    FILE_OBJECTS_365, ene_stage_load_365,
};
static StageDef def_366 = {
    spawns_366, NULL, g_objects_366_spawns, g_objects_366_cells, &g_objects_366_grid,
    FILE_OBJECTS_366, ene_stage_load_366,
};
static StageDef def_367 = {
    spawns_367, NULL, g_objects_367_spawns, g_objects_367_cells, &g_objects_367_grid,
    FILE_OBJECTS_367, ene_stage_load_367,
};
static StageDef def_368 = {
    spawns_368, NULL, g_objects_368_spawns, g_objects_368_cells, &g_objects_368_grid,
    FILE_OBJECTS_368, ene_stage_load_368,
};
static StageDef def_369 = {
    spawns_369, NULL, g_objects_369_spawns, g_objects_369_cells, &g_objects_369_grid,
    FILE_OBJECTS_369, ene_stage_load_369,
};
static StageDef def_370 = {
    spawns_370, NULL, g_objects_370_spawns, g_objects_370_cells, &g_objects_370_grid,
    FILE_OBJECTS_370, ene_stage_load_370,
};
static StageDef def_371 = {
    spawns_371, NULL, g_objects_371_spawns, g_objects_371_cells, &g_objects_371_grid,
    FILE_OBJECTS_371, ene_stage_load_371,
};
static StageDef def_372 = {
    spawns_372, NULL, g_objects_372_spawns, g_objects_372_cells, &g_objects_372_grid,
    FILE_OBJECTS_372, ene_stage_load_372,
};
static StageDef def_373 = {
    spawns_373, NULL, g_objects_373_spawns, g_objects_373_cells, &g_objects_373_grid,
    FILE_OBJECTS_373, ene_stage_load_373,
};
static StageDef def_374 = {
    spawns_374, NULL, g_objects_374_spawns, g_objects_374_cells, &g_objects_374_grid,
    FILE_OBJECTS_374, ene_stage_load_374,
};
static StageDef def_375 = {
    spawns_375, NULL, g_objects_375_spawns, g_objects_375_cells, &g_objects_375_grid,
    FILE_OBJECTS_375, ene_stage_load_375,
};
static StageDef def_376 = {
    spawns_376, NULL, g_objects_376_spawns, g_objects_376_cells, &g_objects_376_grid,
    FILE_OBJECTS_376, ene_stage_load_376,
};
static StageDef def_377 = {
    spawns_377, NULL, g_objects_377_spawns, g_objects_377_cells, &g_objects_377_grid,
    FILE_OBJECTS_377, ene_stage_load_377,
};
static StageDef def_378 = {
    spawns_378, NULL, g_objects_378_spawns, g_objects_378_cells, &g_objects_378_grid,
    FILE_OBJECTS_378, ene_stage_load_378,
};
static StageDef def_379 = {
    spawns_379, NULL, g_objects_379_spawns, g_objects_379_cells, &g_objects_379_grid,
    FILE_OBJECTS_379, ene_stage_load_379,
};
static StageDef def_380 = {
    spawns_380, NULL, g_objects_380_spawns, g_objects_380_cells, &g_objects_380_grid,
    FILE_OBJECTS_380, ene_stage_load_380,
};
static StageDef def_381 = {
    spawns_381, NULL, g_objects_381_spawns, g_objects_381_cells, &g_objects_381_grid,
    FILE_OBJECTS_381, ene_stage_load_381,
};
static StageDef def_382 = {
    spawns_382, NULL, g_objects_382_spawns, g_objects_382_cells, &g_objects_382_grid,
    FILE_OBJECTS_382, ene_stage_load_382,
};
static StageDef def_383 = {
    spawns_383, NULL, g_objects_383_spawns, g_objects_383_cells, &g_objects_383_grid,
    FILE_OBJECTS_383, ene_stage_load_383,
};
static StageDef def_384 = {
    spawns_384, NULL, g_objects_384_spawns, g_objects_384_cells, &g_objects_384_grid,
    FILE_OBJECTS_384, ene_stage_load_384,
};
static StageDef def_385 = {
    spawns_385, NULL, g_objects_385_spawns, g_objects_385_cells, &g_objects_385_grid,
    FILE_OBJECTS_385, ene_stage_load_385,
};
static StageDef def_386 = {
    spawns_386, NULL, g_objects_386_spawns, g_objects_386_cells, &g_objects_386_grid,
    FILE_OBJECTS_386, ene_stage_load_386,
};
static StageDef def_387 = {
    spawns_387, NULL, g_objects_387_spawns, g_objects_387_cells, &g_objects_387_grid,
    FILE_OBJECTS_387, ene_stage_load_387,
};
static StageDef def_388 = {
    spawns_388, NULL, g_objects_388_spawns, g_objects_388_cells, &g_objects_388_grid,
    FILE_OBJECTS_388, ene_stage_load_388,
};
static StageDef def_389 = {
    spawns_389, NULL, g_objects_389_spawns, g_objects_389_cells, &g_objects_389_grid,
    FILE_OBJECTS_389, ene_stage_load_389,
};
static StageDef def_400 = {
    spawns_400, NULL, g_objects_400_spawns, g_objects_400_cells, &g_objects_400_grid,
    FILE_OBJECTS_400, ene_stage_load_400,
};
static StageDef def_401 = {
    spawns_401, NULL, g_objects_401_spawns, g_objects_401_cells, &g_objects_401_grid,
    FILE_OBJECTS_401, ene_stage_load_401,
};
static StageDef def_402 = {
    spawns_402, NULL, g_objects_402_spawns, g_objects_402_cells, &g_objects_402_grid,
    FILE_OBJECTS_402, ene_stage_load_402,
};
static StageDef def_403 = {
    spawns_403, NULL, g_objects_403_spawns, g_objects_403_cells, &g_objects_403_grid,
    FILE_OBJECTS_403, ene_stage_load_403,
};
static StageDef def_404 = {
    spawns_404, NULL, g_objects_404_spawns, g_objects_404_cells, &g_objects_404_grid,
    FILE_OBJECTS_404, ene_stage_load_404,
};
static StageDef def_405 = {
    spawns_405, NULL, g_objects_405_spawns, g_objects_405_cells, &g_objects_405_grid,
    FILE_OBJECTS_405, ene_stage_load_405,
};
static StageDef def_406 = {
    spawns_406, NULL, g_objects_406_spawns, g_objects_406_cells, &g_objects_406_grid,
    FILE_OBJECTS_406, ene_stage_load_406,
};
static StageDef def_407 = {
    spawns_407, NULL, g_objects_407_spawns, g_objects_407_cells, &g_objects_407_grid,
    FILE_OBJECTS_407, ene_stage_load_407,
};
static StageDef def_408 = {
    spawns_408, NULL, g_objects_408_spawns, g_objects_408_cells, &g_objects_408_grid,
    FILE_OBJECTS_408, ene_stage_load_408,
};
static StageDef def_409 = {
    spawns_409, NULL, g_objects_409_spawns, g_objects_409_cells, &g_objects_409_grid,
    FILE_OBJECTS_409, ene_stage_load_409,
};
static StageDef def_410 = {
    spawns_410, NULL, g_objects_410_spawns, g_objects_410_cells, &g_objects_410_grid,
    FILE_OBJECTS_410, ene_stage_load_410,
};
static StageDef def_411 = {
    spawns_411, NULL, g_objects_411_spawns, g_objects_411_cells, &g_objects_411_grid,
    FILE_OBJECTS_411, ene_stage_load_411,
};
static StageDef def_412 = {
    spawns_412, NULL, g_objects_412_spawns, g_objects_412_cells, &g_objects_412_grid,
    FILE_OBJECTS_412, ene_stage_load_412,
};
static StageDef def_413 = {
    spawns_413, NULL, g_objects_413_spawns, g_objects_413_cells, &g_objects_413_grid,
    FILE_OBJECTS_413, ene_stage_load_413,
};
static StageDef def_414 = {
    spawns_414, NULL, g_objects_414_spawns, g_objects_414_cells, &g_objects_414_grid,
    FILE_OBJECTS_414, ene_stage_load_414,
};
static StageDef def_415 = {
    spawns_415, NULL, g_objects_415_spawns, g_objects_415_cells, &g_objects_415_grid,
    FILE_OBJECTS_415, ene_stage_load_415,
};
static StageDef def_416 = {
    spawns_416, NULL, g_objects_416_spawns, g_objects_416_cells, &g_objects_416_grid,
    FILE_OBJECTS_416, ene_stage_load_416,
};
static StageDef def_417 = {
    spawns_417, NULL, g_objects_417_spawns, g_objects_417_cells, &g_objects_417_grid,
    FILE_OBJECTS_417, ene_stage_load_417,
};
static StageDef def_418 = {
    spawns_418, NULL, g_objects_418_spawns, g_objects_418_cells, &g_objects_418_grid,
    FILE_OBJECTS_418, ene_stage_load_418,
};
static StageDef def_419 = {
    spawns_419, NULL, g_objects_419_spawns, g_objects_419_cells, &g_objects_419_grid,
    FILE_OBJECTS_419, ene_stage_load_419,
};
static StageDef def_420 = {
    spawns_420, NULL, g_objects_420_spawns, g_objects_420_cells, &g_objects_420_grid,
    FILE_OBJECTS_420, ene_stage_load_420,
};
static StageDef def_421 = {
    spawns_421, NULL, g_objects_421_spawns, g_objects_421_cells, &g_objects_421_grid,
    FILE_OBJECTS_421, ene_stage_load_421,
};
static StageDef def_422 = {
    spawns_422, NULL, g_objects_422_spawns, g_objects_422_cells, &g_objects_422_grid,
    FILE_OBJECTS_422, ene_stage_load_422,
};
static StageDef def_423 = {
    spawns_423, NULL, g_objects_423_spawns, g_objects_423_cells, &g_objects_423_grid,
    FILE_OBJECTS_423, ene_stage_load_423,
};
static StageDef def_424 = {
    spawns_424, NULL, g_objects_424_spawns, g_objects_424_cells, &g_objects_424_grid,
    FILE_OBJECTS_424, ene_stage_load_424,
};
static StageDef def_425 = {
    spawns_425, NULL, g_objects_425_spawns, g_objects_425_cells, &g_objects_425_grid,
    FILE_OBJECTS_425, ene_stage_load_425,
};
static StageDef def_426 = {
    spawns_426, NULL, g_objects_426_spawns, g_objects_426_cells, &g_objects_426_grid,
    FILE_OBJECTS_426, ene_stage_load_426,
};
static StageDef def_427 = {
    spawns_427, NULL, g_objects_427_spawns, g_objects_427_cells, &g_objects_427_grid,
    FILE_OBJECTS_427, ene_stage_load_427,
};
static StageDef def_428 = {
    spawns_428, NULL, g_objects_428_spawns, g_objects_428_cells, &g_objects_428_grid,
    FILE_OBJECTS_428, ene_stage_load_428,
};
static StageDef def_429 = {
    spawns_429, NULL, g_objects_429_spawns, g_objects_429_cells, &g_objects_429_grid,
    FILE_OBJECTS_429, ene_stage_load_429,
};
static StageDef def_430 = {
    spawns_430, NULL, g_objects_430_spawns, g_objects_430_cells, &g_objects_430_grid,
    FILE_OBJECTS_430, ene_stage_load_430,
};
static StageDef def_431 = {
    spawns_431, NULL, g_objects_431_spawns, g_objects_431_cells, &g_objects_431_grid,
    FILE_OBJECTS_431, ene_stage_load_431,
};
static StageDef def_432 = {
    spawns_432, NULL, g_objects_432_spawns, g_objects_432_cells, &g_objects_432_grid,
    FILE_OBJECTS_432, ene_stage_load_432,
};
static StageDef def_433 = {
    spawns_433, NULL, g_objects_433_spawns, g_objects_433_cells, &g_objects_433_grid,
    FILE_OBJECTS_433, ene_stage_load_433,
};
static StageDef def_434 = {
    spawns_434, NULL, g_objects_434_spawns, g_objects_434_cells, &g_objects_434_grid,
    FILE_OBJECTS_434, ene_stage_load_434,
};
static StageDef def_435 = {
    spawns_435, NULL, g_objects_435_spawns, g_objects_435_cells, &g_objects_435_grid,
    FILE_OBJECTS_435, ene_stage_load_435,
};
static StageDef def_436 = {
    spawns_436, NULL, g_objects_436_spawns, g_objects_436_cells, &g_objects_436_grid,
    FILE_OBJECTS_436, ene_stage_load_436,
};
static StageDef def_437 = {
    spawns_437, NULL, g_objects_437_spawns, g_objects_437_cells, &g_objects_437_grid,
    FILE_OBJECTS_437, ene_stage_load_437,
};
static StageDef def_438 = {
    spawns_438, NULL, g_objects_438_spawns, g_objects_438_cells, &g_objects_438_grid,
    FILE_OBJECTS_438, ene_stage_load_438,
};
static StageDef def_439 = {
    spawns_439, NULL, g_objects_439_spawns, g_objects_439_cells, &g_objects_439_grid,
    FILE_OBJECTS_439, ene_stage_load_439,
};
static StageDef def_440 = {
    spawns_440, NULL, g_objects_440_spawns, g_objects_440_cells, &g_objects_440_grid,
    FILE_OBJECTS_440, ene_stage_load_440,
};
static StageDef def_441 = {
    spawns_441, NULL, g_objects_441_spawns, g_objects_441_cells, &g_objects_441_grid,
    FILE_OBJECTS_441, ene_stage_load_441,
};
static StageDef def_442 = {
    spawns_442, NULL, g_objects_442_spawns, g_objects_442_cells, &g_objects_442_grid,
    FILE_OBJECTS_442, ene_stage_load_442,
};
static StageDef def_443 = {
    spawns_443, NULL, g_objects_443_spawns, g_objects_443_cells, &g_objects_443_grid,
    FILE_OBJECTS_443, ene_stage_load_443,
};
static StageDef def_444 = {
    spawns_444, NULL, g_objects_444_spawns, g_objects_444_cells, &g_objects_444_grid,
    FILE_OBJECTS_444, ene_stage_load_444,
};
static StageDef def_445 = {
    spawns_445, NULL, g_objects_445_spawns, g_objects_445_cells, &g_objects_445_grid,
    FILE_OBJECTS_445, ene_stage_load_445,
};
static StageDef def_446 = {
    spawns_446, NULL, g_objects_446_spawns, g_objects_446_cells, &g_objects_446_grid,
    FILE_OBJECTS_446, ene_stage_load_446,
};
static StageDef def_447 = {
    spawns_447, NULL, g_objects_447_spawns, g_objects_447_cells, &g_objects_447_grid,
    FILE_OBJECTS_447, ene_stage_load_447,
};
static StageDef def_448 = {
    spawns_448, NULL, g_objects_448_spawns, g_objects_448_cells, &g_objects_448_grid,
    FILE_OBJECTS_448, ene_stage_load_448,
};
static StageDef def_449 = {
    spawns_449, NULL, g_objects_449_spawns, g_objects_449_cells, &g_objects_449_grid,
    FILE_OBJECTS_449, ene_stage_load_449,
};
static StageDef def_450 = {
    spawns_450, NULL, g_objects_450_spawns, g_objects_450_cells, &g_objects_450_grid,
    FILE_OBJECTS_450, ene_stage_load_450,
};
static StageDef def_451 = {
    spawns_451, NULL, g_objects_451_spawns, g_objects_451_cells, &g_objects_451_grid,
    FILE_OBJECTS_451, ene_stage_load_451,
};
static StageDef def_452 = {
    spawns_452, NULL, g_objects_452_spawns, g_objects_452_cells, &g_objects_452_grid,
    FILE_OBJECTS_452, ene_stage_load_452,
};
static StageDef def_453 = {
    spawns_453, NULL, g_objects_453_spawns, g_objects_453_cells, &g_objects_453_grid,
    FILE_OBJECTS_453, ene_stage_load_453,
};
static StageDef def_454 = {
    spawns_454, NULL, g_objects_454_spawns, g_objects_454_cells, &g_objects_454_grid,
    FILE_OBJECTS_454, ene_stage_load_454,
};
static StageDef def_455 = {
    spawns_455, NULL, g_objects_455_spawns, g_objects_455_cells, &g_objects_455_grid,
    FILE_OBJECTS_455, ene_stage_load_455,
};
static StageDef def_456 = {
    spawns_456, NULL, g_objects_456_spawns, g_objects_456_cells, &g_objects_456_grid,
    FILE_OBJECTS_456, ene_stage_load_456,
};
static StageDef def_457 = {
    spawns_457, NULL, g_objects_457_spawns, g_objects_457_cells, &g_objects_457_grid,
    FILE_OBJECTS_457, ene_stage_load_457,
};
static StageDef def_458 = {
    spawns_458, NULL, g_objects_458_spawns, g_objects_458_cells, &g_objects_458_grid,
    FILE_OBJECTS_458, ene_stage_load_458,
};
static StageDef def_459 = {
    spawns_459, NULL, g_objects_459_spawns, g_objects_459_cells, &g_objects_459_grid,
    FILE_OBJECTS_459, ene_stage_load_459,
};
static StageDef def_460 = {
    spawns_460, NULL, g_objects_460_spawns, g_objects_460_cells, &g_objects_460_grid,
    FILE_OBJECTS_460, ene_stage_load_460,
};
static StageDef def_461 = {
    spawns_461, NULL, g_objects_461_spawns, g_objects_461_cells, &g_objects_461_grid,
    FILE_OBJECTS_461, ene_stage_load_461,
};
static StageDef def_462 = {
    spawns_462, NULL, g_objects_462_spawns, g_objects_462_cells, &g_objects_462_grid,
    FILE_OBJECTS_462, ene_stage_load_462,
};
static StageDef def_463 = {
    spawns_463, NULL, g_objects_463_spawns, g_objects_463_cells, &g_objects_463_grid,
    FILE_OBJECTS_463, ene_stage_load_463,
};
static StageDef def_464 = {
    spawns_464, NULL, g_objects_464_spawns, g_objects_464_cells, &g_objects_464_grid,
    FILE_OBJECTS_464, ene_stage_load_464,
};
static StageDef def_465 = {
    spawns_465, NULL, g_objects_465_spawns, g_objects_465_cells, &g_objects_465_grid,
    FILE_OBJECTS_465, ene_stage_load_465,
};
static StageDef def_466 = {
    spawns_466, NULL, g_objects_466_spawns, g_objects_466_cells, &g_objects_466_grid,
    FILE_OBJECTS_466, ene_stage_load_466,
};
static StageDef def_467 = {
    spawns_467, NULL, g_objects_467_spawns, g_objects_467_cells, &g_objects_467_grid,
    FILE_OBJECTS_467, ene_stage_load_467,
};
static StageDef def_468 = {
    spawns_468, NULL, g_objects_468_spawns, g_objects_468_cells, &g_objects_468_grid,
    FILE_OBJECTS_468, ene_stage_load_468,
};
static StageDef def_469 = {
    spawns_469, NULL, g_objects_469_spawns, g_objects_469_cells, &g_objects_469_grid,
    FILE_OBJECTS_469, ene_stage_load_469,
};
static StageDef def_470 = {
    spawns_470, NULL, g_objects_470_spawns, g_objects_470_cells, &g_objects_470_grid,
    FILE_OBJECTS_470, ene_stage_load_470,
};
static StageDef def_471 = {
    spawns_471, NULL, g_objects_471_spawns, g_objects_471_cells, &g_objects_471_grid,
    FILE_OBJECTS_471, ene_stage_load_471,
};
static StageDef def_472 = {
    spawns_472, NULL, g_objects_472_spawns, g_objects_472_cells, &g_objects_472_grid,
    FILE_OBJECTS_472, ene_stage_load_472,
};
static StageDef def_473 = {
    spawns_473, NULL, g_objects_473_spawns, g_objects_473_cells, &g_objects_473_grid,
    FILE_OBJECTS_473, ene_stage_load_473,
};
static StageDef def_474 = {
    spawns_474, NULL, g_objects_474_spawns, g_objects_474_cells, &g_objects_474_grid,
    FILE_OBJECTS_474, ene_stage_load_474,
};
static StageDef def_475 = {
    spawns_475, NULL, g_objects_475_spawns, g_objects_475_cells, &g_objects_475_grid,
    FILE_OBJECTS_475, ene_stage_load_475,
};
static StageDef def_476 = {
    spawns_476, NULL, g_objects_476_spawns, g_objects_476_cells, &g_objects_476_grid,
    FILE_OBJECTS_476, ene_stage_load_476,
};
static StageDef def_477 = {
    spawns_477, NULL, g_objects_477_spawns, g_objects_477_cells, &g_objects_477_grid,
    FILE_OBJECTS_477, ene_stage_load_477,
};
static StageDef def_478 = {
    spawns_478, NULL, g_objects_478_spawns, g_objects_478_cells, &g_objects_478_grid,
    FILE_OBJECTS_478, ene_stage_load_478,
};
static StageDef def_479 = {
    spawns_479, NULL, NULL, NULL, NULL,
    0, ene_stage_load_479,
};
static StageDef def_480 = {
    spawns_480, NULL, g_objects_480_spawns, g_objects_480_cells, &g_objects_480_grid,
    FILE_OBJECTS_480, ene_stage_load_480,
};
static StageDef def_481 = {
    spawns_481, NULL, g_objects_481_spawns, g_objects_481_cells, &g_objects_481_grid,
    FILE_OBJECTS_481, ene_stage_load_481,
};
static StageDef def_482 = {
    spawns_482, NULL, g_objects_482_spawns, g_objects_482_cells, &g_objects_482_grid,
    FILE_OBJECTS_482, ene_stage_load_482,
};
static StageDef def_483 = {
    spawns_483, NULL, g_objects_483_spawns, g_objects_483_cells, &g_objects_483_grid,
    FILE_OBJECTS_483, ene_stage_load_483,
};

StageDef *g_ene_stage_defs[800] = {
    &def_0,
    &def_1,
    &def_2,
    &def_3,
    &def_4,
    &def_5,
    &def_6,
    &def_7,
    &def_8,
    &def_9,
    &def_10,
    &def_11,
    &def_12,
    &def_13,
    &def_14,
    &def_15,
    &def_16,
    &def_17,
    &def_18,
    &def_19,
    &def_20,
    &def_21,
    &def_22,
    &def_23,
    &def_24,
    &def_25,
    &def_26,
    &def_27,
    &def_28,
    &def_29,
    &def_30,
    &def_31,
    &def_32,
    &def_33,
    &def_34,
    &def_35,
    &def_36,
    &def_37,
    &def_38,
    &def_39,
    &def_40,
    &def_41,
    &def_42,
    &def_43,
    &def_44,
    &def_45,
    &def_46,
    &def_47,
    &def_48,
    &def_49,
    &def_50,
    &def_51,
    &def_52,
    &def_53,
    &def_54,
    &def_55,
    &def_56,
    &def_57,
    &def_58,
    &def_59,
    &def_60,
    &def_61,
    &def_62,
    &def_63,
    &def_64,
    &def_65,
    &def_66,
    &def_67,
    &def_68,
    &def_69,
    &def_70,
    &def_71,
    &def_72,
    &def_73,
    &def_74,
    &def_75,
    &def_76,
    &def_77,
    &def_78,
    &def_79,
    &def_80,
    &def_81,
    &def_82,
    &def_83,
    &def_84,
    &def_85,
    &def_86,
    &def_87,
    &def_88,
    &def_89,
    &def_90,
    &def_91,
    &def_92,
    &def_93,
    &def_94,
    &def_95,
    &def_96,
    &def_97,
    &def_98,
    &def_99,
    &def_100,
    &def_101,
    &def_102,
    &def_103,
    &def_104,
    &def_105,
    &def_106,
    &def_107,
    &def_108,
    &def_109,
    &def_110,
    &def_111,
    &def_112,
    &def_113,
    &def_114,
    &def_115,
    &def_116,
    &def_117,
    &def_118,
    &def_119,
    &def_120,
    &def_121,
    &def_122,
    &def_123,
    &def_124,
    &def_125,
    &def_126,
    &def_127,
    &def_128,
    &def_129,
    &def_130,
    &def_131,
    &def_132,
    &def_133,
    &def_134,
    &def_135,
    &def_136,
    &def_137,
    &def_138,
    &def_139,
    &def_140,
    &def_141,
    &def_142,
    &def_143,
    &def_144,
    &def_145,
    &def_146,
    &def_147,
    &def_148,
    &def_149,
    &def_150,
    &def_151,
    &def_152,
    &def_153,
    &def_154,
    &def_155,
    &def_156,
    &def_157,
    &def_158,
    &def_159,
    &def_160,
    &def_161,
    &def_162,
    &def_163,
    &def_164,
    &def_165,
    &def_166,
    &def_167,
    &def_168,
    &def_169,
    &def_170,
    &def_171,
    &def_172,
    &def_173,
    &def_174,
    &def_175,
    &def_176,
    &def_177,
    &def_178,
    &def_179,
    &def_180,
    &def_181,
    &def_182,
    &def_183,
    &def_184,
    &def_185,
    &def_186,
    &def_187,
    &def_188,
    &def_189,
    &def_190,
    &def_191,
    &def_192,
    &def_193,
    &def_194,
    &def_195,
    &def_196,
    &def_197,
    &def_198,
    &def_199,
    &def_200,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &def_300,
    &def_301,
    &def_302,
    &def_303,
    &def_304,
    &def_305,
    &def_306,
    &def_307,
    &def_308,
    &def_309,
    &def_310,
    &def_311,
    &def_312,
    &def_313,
    &def_314,
    &def_315,
    &def_316,
    &def_317,
    &def_318,
    &def_319,
    &def_320,
    &def_321,
    &def_322,
    &def_323,
    &def_324,
    &def_325,
    &def_326,
    &def_327,
    &def_328,
    &def_329,
    &def_330,
    &def_331,
    &def_332,
    &def_333,
    &def_334,
    &def_335,
    &def_336,
    &def_337,
    &def_338,
    &def_339,
    &def_340,
    &def_341,
    &def_342,
    &def_343,
    &def_344,
    &def_345,
    &def_346,
    &def_347,
    &def_348,
    NULL,
    &def_350,
    &def_351,
    &def_352,
    &def_353,
    &def_354,
    &def_355,
    &def_356,
    &def_357,
    &def_358,
    &def_359,
    &def_360,
    &def_361,
    &def_362,
    &def_363,
    &def_364,
    &def_365,
    &def_366,
    &def_367,
    &def_368,
    &def_369,
    &def_370,
    &def_371,
    &def_372,
    &def_373,
    &def_374,
    &def_375,
    &def_376,
    &def_377,
    &def_378,
    &def_379,
    &def_380,
    &def_381,
    &def_382,
    &def_383,
    &def_384,
    &def_385,
    &def_386,
    &def_387,
    &def_388,
    &def_389,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &def_400,
    &def_401,
    &def_402,
    &def_403,
    &def_404,
    &def_405,
    &def_406,
    &def_407,
    &def_408,
    &def_409,
    &def_410,
    &def_411,
    &def_412,
    &def_413,
    &def_414,
    &def_415,
    &def_416,
    &def_417,
    &def_418,
    &def_419,
    &def_420,
    &def_421,
    &def_422,
    &def_423,
    &def_424,
    &def_425,
    &def_426,
    &def_427,
    &def_428,
    &def_429,
    &def_430,
    &def_431,
    &def_432,
    &def_433,
    &def_434,
    &def_435,
    &def_436,
    &def_437,
    &def_438,
    &def_439,
    &def_440,
    &def_441,
    &def_442,
    &def_443,
    &def_444,
    &def_445,
    &def_446,
    &def_447,
    &def_448,
    &def_449,
    &def_450,
    &def_451,
    &def_452,
    &def_453,
    &def_454,
    &def_455,
    &def_456,
    &def_457,
    &def_458,
    &def_459,
    &def_460,
    &def_461,
    &def_462,
    &def_463,
    &def_464,
    &def_465,
    &def_466,
    &def_467,
    &def_468,
    &def_469,
    &def_470,
    &def_471,
    &def_472,
    &def_473,
    &def_474,
    &def_475,
    &def_476,
    &def_477,
    &def_478,
    &def_479,
    &def_480,
    &def_481,
    &def_482,
    &def_483,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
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
    wave_uty_load_list(files_0);
}

void ene_stage_load_1(void)
{
    wave_uty_load_list(files_1);
}

void ene_stage_load_2(void)
{
    wave_uty_load_list(files_2);
}

void ene_stage_load_3(void)
{
    wave_uty_load_list(files_3);
}

void ene_stage_load_4(void)
{
    wave_uty_load_list(files_4);
}

void ene_stage_load_5(void)
{
    wave_uty_load_list(files_5);
}

void ene_stage_load_6(void)
{
    wave_uty_load_list(files_6);
}

void ene_stage_load_7(void)
{
    wave_uty_load_list(files_7);
}

void ene_stage_load_8(void)
{
    wave_uty_load_list(files_8);
}

void ene_stage_load_9(void)
{
    wave_uty_load_list(files_9);
}

void ene_stage_load_10(void)
{
    wave_uty_load_list(files_10);
}

void ene_stage_load_11(void)
{
    wave_uty_load_list(files_11);
}

void ene_stage_load_12(void)
{
    wave_uty_load_list(files_12);
}

void ene_stage_load_13(void)
{
    wave_uty_load_list(files_13);
}

void ene_stage_load_14(void)
{
    wave_uty_load_list(files_14);
}

void ene_stage_load_15(void)
{
    wave_uty_load_list(files_15);
}

void ene_stage_load_16(void)
{
    wave_uty_load_list(files_16);
}

void ene_stage_load_17(void)
{
    wave_uty_load_list(files_17);
}

void ene_stage_load_18(void)
{
    wave_uty_load_list(files_18);
}

void ene_stage_load_19(void)
{
    wave_uty_load_list(files_19);
}

void ene_stage_load_20(void)
{
    wave_uty_load_list(files_20);
}

void ene_stage_load_21(void)
{
    wave_uty_load_list(files_21);
}

void ene_stage_load_22(void)
{
    wave_uty_load_list(files_22);
}

void ene_stage_load_23(void)
{
    wave_uty_load_list(files_23);
}

void ene_stage_load_24(void)
{
    wave_uty_load_list(files_24);
}

void ene_stage_load_25(void)
{
    wave_uty_load_list(files_25);
}

void ene_stage_load_26(void)
{
    wave_uty_load_list(files_26);
}

void ene_stage_load_27(void)
{
    wave_uty_load_list(files_27);
}

void ene_stage_load_28(void)
{
    wave_uty_load_list(files_28);
}

void ene_stage_load_29(void)
{
    wave_uty_load_list(files_29);
}

void ene_stage_load_30(void)
{
    wave_uty_load_list(files_30);
}

void ene_stage_load_31(void)
{
    wave_uty_load_list(files_31);
}

void ene_stage_load_32(void)
{
    wave_uty_load_list(files_32);
}

void ene_stage_load_33(void)
{
    wave_uty_load_list(files_33);
}

void ene_stage_load_34(void)
{
    wave_uty_load_list(files_34);
}

void ene_stage_load_35(void)
{
    wave_uty_load_list(files_35);
}

void ene_stage_load_36(void)
{
    wave_uty_load_list(files_36);
}

void ene_stage_load_37(void)
{
    wave_uty_load_list(files_37);
}

void ene_stage_load_38(void)
{
    wave_uty_load_list(files_38);
}

void ene_stage_load_39(void)
{
    wave_uty_load_list(files_39);
}

void ene_stage_load_40(void)
{
    wave_uty_load_list(files_40);
}

void ene_stage_load_41(void)
{
    wave_uty_load_list(files_41);
}

void ene_stage_load_42(void)
{
    wave_uty_load_list(files_42);
}

void ene_stage_load_43(void)
{
    wave_uty_load_list(files_43);
}

void ene_stage_load_44(void)
{
    wave_uty_load_list(files_44);
}

void ene_stage_load_45(void)
{
    wave_uty_load_list(files_45);
}

void ene_stage_load_46(void)
{
    wave_uty_load_list(files_46);
}

void ene_stage_load_47(void)
{
    wave_uty_load_list(files_47);
}

void ene_stage_load_48(void)
{
    wave_uty_load_list(files_48);
}

void ene_stage_load_49(void)
{
    wave_uty_load_list(files_49);
}

void ene_stage_load_50(void)
{
    wave_uty_load_list(files_50);
}

void ene_stage_load_51(void)
{
    wave_uty_load_list(files_51);
}

void ene_stage_load_52(void)
{
    wave_uty_load_list(files_52);
}

void ene_stage_load_53(void)
{
    wave_uty_load_list(files_53);
}

void ene_stage_load_54(void)
{
    wave_uty_load_list(files_54);
}

void ene_stage_load_55(void)
{
    wave_uty_load_list(files_55);
}

void ene_stage_load_56(void)
{
    wave_uty_load_list(files_56);
}

void ene_stage_load_57(void)
{
    wave_uty_load_list(files_57);
}

void ene_stage_load_58(void)
{
    wave_uty_load_list(files_58);
}

void ene_stage_load_59(void)
{
    wave_uty_load_list(files_59);
}

void ene_stage_load_60(void)
{
    wave_uty_load_list(files_60);
}

void ene_stage_load_61(void)
{
    wave_uty_load_list(files_61);
}

void ene_stage_load_62(void)
{
    wave_uty_load_list(files_62);
}

void ene_stage_load_63(void)
{
    wave_uty_load_list(files_63);
}

void ene_stage_load_64(void)
{
    wave_uty_load_list(files_64);
}

void ene_stage_load_65(void)
{
    wave_uty_load_list(files_65);
}

void ene_stage_load_66(void)
{
    wave_uty_load_list(files_66);
}

void ene_stage_load_67(void)
{
    wave_uty_load_list(files_67);
}

void ene_stage_load_68(void)
{
    wave_uty_load_list(files_68);
}

void ene_stage_load_69(void)
{
    wave_uty_load_list(files_69);
}

void ene_stage_load_70(void)
{
    wave_uty_load_list(files_70);
}

void ene_stage_load_71(void)
{
    wave_uty_load_list(files_71);
}

void ene_stage_load_72(void)
{
    wave_uty_load_list(files_72);
}

void ene_stage_load_73(void)
{
    wave_uty_load_list(files_73);
}

void ene_stage_load_74(void)
{
    wave_uty_load_list(files_74);
}

void ene_stage_load_75(void)
{
    wave_uty_load_list(files_75);
}

void ene_stage_load_76(void)
{
    wave_uty_load_list(files_76);
}

void ene_stage_load_77(void)
{
    wave_uty_load_list(files_77);
}

void ene_stage_load_78(void)
{
    wave_uty_load_list(files_78);
}

void ene_stage_load_79(void)
{
    wave_uty_load_list(files_79);
}

void ene_stage_load_80(void)
{
    wave_uty_load_list(files_80);
}

void ene_stage_load_81(void)
{
    wave_uty_load_list(files_81);
}

void ene_stage_load_82(void)
{
    wave_uty_load_list(files_82);
}

void ene_stage_load_83(void)
{
    wave_uty_load_list(files_83);
}

void ene_stage_load_84(void)
{
    wave_uty_load_list(files_84);
}

void ene_stage_load_85(void)
{
    wave_uty_load_list(files_85);
}

void ene_stage_load_86(void)
{
    wave_uty_load_list(files_86);
}

void ene_stage_load_87(void)
{
    wave_uty_load_list(files_87);
}

void ene_stage_load_88(void)
{
    wave_uty_load_list(files_88);
}

void ene_stage_load_89(void)
{
    wave_uty_load_list(files_89);
}

void ene_stage_load_90(void)
{
    wave_uty_load_list(files_90);
}

void ene_stage_load_91(void)
{
    wave_uty_load_list(files_91);
}

void ene_stage_load_92(void)
{
    wave_uty_load_list(files_92);
}

void ene_stage_load_93(void)
{
    wave_uty_load_list(files_93);
}

void ene_stage_load_94(void)
{
    wave_uty_load_list(files_94);
}

void ene_stage_load_95(void)
{
    wave_uty_load_list(files_95);
}

void ene_stage_load_96(void)
{
    wave_uty_load_list(files_96);
}

void ene_stage_load_97(void)
{
    wave_uty_load_list(files_97);
}

void ene_stage_load_98(void)
{
    wave_uty_load_list(files_98);
}

void ene_stage_load_99(void)
{
    wave_uty_load_list(files_99);
}

void ene_stage_load_100(void)
{
    wave_uty_load_list(files_100);
}

void ene_stage_load_101(void)
{
    wave_uty_load_list(files_101);
}

void ene_stage_load_102(void)
{
    wave_uty_load_list(files_102);
}

void ene_stage_load_103(void)
{
    wave_uty_load_list(files_103);
}

void ene_stage_load_104(void)
{
    wave_uty_load_list(files_104);
}

void ene_stage_load_105(void)
{
    wave_uty_load_list(files_105);
}

void ene_stage_load_106(void)
{
    wave_uty_load_list(files_106);
}

void ene_stage_load_107(void)
{
    wave_uty_load_list(files_107);
}

void ene_stage_load_108(void)
{
    wave_uty_load_list(files_108);
}

void ene_stage_load_109(void)
{
    wave_uty_load_list(files_109);
}

void ene_stage_load_110(void)
{
    wave_uty_load_list(files_110);
}

void ene_stage_load_111(void)
{
    wave_uty_load_list(files_111);
}

void ene_stage_load_112(void)
{
    wave_uty_load_list(files_112);
}

void ene_stage_load_113(void)
{
    wave_uty_load_list(files_113);
}

void ene_stage_load_114(void)
{
    wave_uty_load_list(files_114);
}

void ene_stage_load_115(void)
{
    wave_uty_load_list(files_115);
}

void ene_stage_load_116(void)
{
    wave_uty_load_list(files_116);
}

void ene_stage_load_117(void)
{
    wave_uty_load_list(files_117);
}

void ene_stage_load_118(void)
{
    wave_uty_load_list(files_118);
}

void ene_stage_load_119(void)
{
    wave_uty_load_list(files_119);
}

void ene_stage_load_120(void)
{
    wave_uty_load_list(files_120);
}

void ene_stage_load_121(void)
{
    wave_uty_load_list(files_121);
}

void ene_stage_load_122(void)
{
    wave_uty_load_list(files_122);
}

void ene_stage_load_123(void)
{
    wave_uty_load_list(files_123);
}

void ene_stage_load_124(void)
{
    wave_uty_load_list(files_124);
}

void ene_stage_load_125(void)
{
    wave_uty_load_list(files_125);
}

void ene_stage_load_126(void)
{
    wave_uty_load_list(files_126);
}

void ene_stage_load_127(void)
{
    wave_uty_load_list(files_127);
}

void ene_stage_load_128(void)
{
    wave_uty_load_list(files_128);
}

void ene_stage_load_129(void)
{
    wave_uty_load_list(files_129);
}

void ene_stage_load_130(void)
{
    wave_uty_load_list(files_130);
}

void ene_stage_load_131(void)
{
    wave_uty_load_list(files_131);
}

void ene_stage_load_132(void)
{
    wave_uty_load_list(files_132);
}

void ene_stage_load_133(void)
{
    wave_uty_load_list(files_133);
}

void ene_stage_load_134(void)
{
    wave_uty_load_list(files_134);
}

void ene_stage_load_135(void)
{
    wave_uty_load_list(files_135);
}

void ene_stage_load_136(void)
{
    wave_uty_load_list(files_136);
}

void ene_stage_load_137(void)
{
    wave_uty_load_list(files_137);
}

void ene_stage_load_138(void)
{
    wave_uty_load_list(files_138);
}

void ene_stage_load_139(void)
{
    wave_uty_load_list(files_139);
}

void ene_stage_load_140(void)
{
    wave_uty_load_list(files_140);
}

void ene_stage_load_141(void)
{
    wave_uty_load_list(files_141);
}

void ene_stage_load_142(void)
{
    wave_uty_load_list(files_142);
}

void ene_stage_load_143(void)
{
    wave_uty_load_list(files_143);
}

void ene_stage_load_144(void)
{
    wave_uty_load_list(files_144);
}

void ene_stage_load_145(void)
{
    wave_uty_load_list(files_145);
}

void ene_stage_load_146(void)
{
    wave_uty_load_list(files_146);
}

void ene_stage_load_147(void)
{
    wave_uty_load_list(files_147);
}

void ene_stage_load_148(void)
{
    wave_uty_load_list(files_148);
}

void ene_stage_load_149(void)
{
    wave_uty_load_list(files_149);
}

void ene_stage_load_150(void)
{
    wave_uty_load_list(files_150);
}

void ene_stage_load_151(void)
{
    wave_uty_load_list(files_151);
}

void ene_stage_load_152(void)
{
    wave_uty_load_list(files_152);
}

void ene_stage_load_153(void)
{
    wave_uty_load_list(files_153);
}

void ene_stage_load_154(void)
{
    wave_uty_load_list(files_154);
}

void ene_stage_load_155(void)
{
    wave_uty_load_list(files_155);
}

void ene_stage_load_156(void)
{
    wave_uty_load_list(files_156);
}

void ene_stage_load_157(void)
{
    wave_uty_load_list(files_157);
}

void ene_stage_load_158(void)
{
    wave_uty_load_list(files_158);
}

void ene_stage_load_159(void)
{
    wave_uty_load_list(files_159);
}

void ene_stage_load_160(void)
{
    wave_uty_load_list(files_160);
}

void ene_stage_load_161(void)
{
    wave_uty_load_list(files_161);
}

void ene_stage_load_162(void)
{
    wave_uty_load_list(files_162);
}

void ene_stage_load_163(void)
{
    wave_uty_load_list(files_163);
}

void ene_stage_load_164(void)
{
    wave_uty_load_list(files_164);
}

void ene_stage_load_165(void)
{
    wave_uty_load_list(files_165);
}

void ene_stage_load_166(void)
{
    wave_uty_load_list(files_166);
}

void ene_stage_load_167(void)
{
    wave_uty_load_list(files_167);
}

void ene_stage_load_168(void)
{
    wave_uty_load_list(files_168);
}

void ene_stage_load_169(void)
{
    wave_uty_load_list(files_169);
}

void ene_stage_load_170(void)
{
    wave_uty_load_list(files_170);
}

void ene_stage_load_171(void)
{
    wave_uty_load_list(files_171);
}

void ene_stage_load_172(void)
{
    wave_uty_load_list(files_172);
}

void ene_stage_load_173(void)
{
    wave_uty_load_list(files_173);
}

void ene_stage_load_174(void)
{
    wave_uty_load_list(files_174);
}

void ene_stage_load_175(void)
{
    wave_uty_load_list(files_175);
}

void ene_stage_load_176(void)
{
    wave_uty_load_list(files_176);
}

void ene_stage_load_177(void)
{
    wave_uty_load_list(files_177);
}

void ene_stage_load_178(void)
{
    wave_uty_load_list(files_178);
}

void ene_stage_load_179(void)
{
    wave_uty_load_list(files_179);
}

void ene_stage_load_180(void)
{
    wave_uty_load_list(files_180);
}

void ene_stage_load_181(void)
{
    wave_uty_load_list(files_181);
}

void ene_stage_load_182(void)
{
    wave_uty_load_list(files_182);
}

void ene_stage_load_183(void)
{
    wave_uty_load_list(files_183);
}

void ene_stage_load_184(void)
{
    wave_uty_load_list(files_184);
}

void ene_stage_load_185(void)
{
    wave_uty_load_list(files_185);
}

void ene_stage_load_186(void)
{
    wave_uty_load_list(files_186);
}

void ene_stage_load_187(void)
{
    wave_uty_load_list(files_187);
}

void ene_stage_load_188(void)
{
    wave_uty_load_list(files_188);
}

void ene_stage_load_189(void)
{
    wave_uty_load_list(files_189);
}

void ene_stage_load_190(void)
{
    wave_uty_load_list(files_190);
}

void ene_stage_load_191(void)
{
    wave_uty_load_list(files_191);
}

void ene_stage_load_192(void)
{
    wave_uty_load_list(files_192);
}

void ene_stage_load_193(void)
{
    wave_uty_load_list(files_193);
}

void ene_stage_load_194(void)
{
    wave_uty_load_list(files_194);
}

void ene_stage_load_195(void)
{
    wave_uty_load_list(files_195);
}

void ene_stage_load_196(void)
{
    wave_uty_load_list(files_196);
}

void ene_stage_load_197(void)
{
    wave_uty_load_list(files_197);
}

void ene_stage_load_198(void)
{
    wave_uty_load_list(files_198);
}

void ene_stage_load_199(void)
{
    wave_uty_load_list(files_199);
}

void ene_stage_load_200(void)
{
    wave_uty_load_list(files_200);
}

void ene_stage_load_300(void)
{
    wave_uty_load_list(files_300);
}

void ene_stage_load_301(void)
{
    wave_uty_load_list(files_301);
}

void ene_stage_load_302(void)
{
    wave_uty_load_list(files_302);
}

void ene_stage_load_303(void)
{
    wave_uty_load_list(files_303);
}

void ene_stage_load_304(void)
{
    wave_uty_load_list(files_304);
}

void ene_stage_load_305(void)
{
    wave_uty_load_list(files_305);
}

void ene_stage_load_306(void)
{
    wave_uty_load_list(files_306);
}

void ene_stage_load_307(void)
{
    wave_uty_load_list(files_307);
}

void ene_stage_load_308(void)
{
    wave_uty_load_list(files_308);
}

void ene_stage_load_309(void)
{
    wave_uty_load_list(files_309);
}

void ene_stage_load_310(void)
{
    wave_uty_load_list(files_310);
}

void ene_stage_load_311(void)
{
    wave_uty_load_list(files_311);
}

void ene_stage_load_312(void)
{
    wave_uty_load_list(files_312);
}

void ene_stage_load_313(void)
{
    wave_uty_load_list(files_313);
}

void ene_stage_load_314(void)
{
    wave_uty_load_list(files_314);
}

void ene_stage_load_315(void)
{
    wave_uty_load_list(files_315);
}

void ene_stage_load_316(void)
{
    wave_uty_load_list(files_316);
}

void ene_stage_load_317(void)
{
    wave_uty_load_list(files_317);
}

void ene_stage_load_318(void)
{
    wave_uty_load_list(files_318);
}

void ene_stage_load_319(void)
{
    wave_uty_load_list(files_319);
}

void ene_stage_load_320(void)
{
    wave_uty_load_list(files_320);
}

void ene_stage_load_321(void)
{
    wave_uty_load_list(files_321);
}

void ene_stage_load_322(void)
{
    wave_uty_load_list(files_322);
}

void ene_stage_load_323(void)
{
    wave_uty_load_list(files_323);
}

void ene_stage_load_324(void)
{
    wave_uty_load_list(files_324);
}

void ene_stage_load_325(void)
{
    wave_uty_load_list(files_325);
}

void ene_stage_load_326(void)
{
    wave_uty_load_list(files_326);
}

void ene_stage_load_327(void)
{
    wave_uty_load_list(files_327);
}

void ene_stage_load_328(void)
{
    wave_uty_load_list(files_328);
}

void ene_stage_load_329(void)
{
    wave_uty_load_list(files_329);
}

void ene_stage_load_330(void)
{
    wave_uty_load_list(files_330);
}

void ene_stage_load_331(void)
{
    wave_uty_load_list(files_331);
}

void ene_stage_load_332(void)
{
    wave_uty_load_list(files_332);
}

void ene_stage_load_333(void)
{
    wave_uty_load_list(files_333);
}

void ene_stage_load_334(void)
{
    wave_uty_load_list(files_334);
}

void ene_stage_load_335(void)
{
    wave_uty_load_list(files_335);
}

void ene_stage_load_336(void)
{
    wave_uty_load_list(files_336);
}

void ene_stage_load_337(void)
{
    wave_uty_load_list(files_337);
}

void ene_stage_load_338(void)
{
    wave_uty_load_list(files_338);
}

void ene_stage_load_339(void)
{
    wave_uty_load_list(files_339);
}

void ene_stage_load_340(void)
{
    wave_uty_load_list(files_340);
}

void ene_stage_load_341(void)
{
    wave_uty_load_list(files_341);
}

void ene_stage_load_342(void)
{
    wave_uty_load_list(files_342);
}

void ene_stage_load_343(void)
{
    wave_uty_load_list(files_343);
}

void ene_stage_load_344(void)
{
    wave_uty_load_list(files_344);
}

void ene_stage_load_345(void)
{
    wave_uty_load_list(files_345);
}

void ene_stage_load_346(void)
{
    wave_uty_load_list(files_346);
}

void ene_stage_load_347(void)
{
    wave_uty_load_list(files_347);
}

void ene_stage_load_348(void)
{
    wave_uty_load_list(files_348);
}

void ene_stage_load_350(void)
{
    wave_uty_load_list(files_350);
}

void ene_stage_load_351(void)
{
    wave_uty_load_list(files_351);
}

void ene_stage_load_352(void)
{
    wave_uty_load_list(files_352);
}

void ene_stage_load_353(void)
{
    wave_uty_load_list(files_353);
}

void ene_stage_load_354(void)
{
    wave_uty_load_list(files_354);
}

void ene_stage_load_355(void)
{
    wave_uty_load_list(files_355);
}

void ene_stage_load_356(void)
{
    wave_uty_load_list(files_356);
}

void ene_stage_load_357(void)
{
    wave_uty_load_list(files_357);
}

void ene_stage_load_358(void)
{
    wave_uty_load_list(files_358);
}

void ene_stage_load_359(void)
{
    wave_uty_load_list(files_359);
}

void ene_stage_load_360(void)
{
    wave_uty_load_list(files_360);
}

void ene_stage_load_361(void)
{
    wave_uty_load_list(files_361);
}

void ene_stage_load_362(void)
{
    wave_uty_load_list(files_362);
}

void ene_stage_load_363(void)
{
    wave_uty_load_list(files_363);
}

void ene_stage_load_364(void)
{
    wave_uty_load_list(files_364);
}

void ene_stage_load_365(void)
{
    wave_uty_load_list(files_365);
}

void ene_stage_load_366(void)
{
    wave_uty_load_list(files_366);
}

void ene_stage_load_367(void)
{
    wave_uty_load_list(files_367);
}

void ene_stage_load_368(void)
{
    wave_uty_load_list(files_368);
}

void ene_stage_load_369(void)
{
    wave_uty_load_list(files_369);
}

void ene_stage_load_370(void)
{
    wave_uty_load_list(files_370);
}

void ene_stage_load_371(void)
{
    wave_uty_load_list(files_371);
}

void ene_stage_load_372(void)
{
    wave_uty_load_list(files_372);
}

void ene_stage_load_373(void)
{
    wave_uty_load_list(files_373);
}

void ene_stage_load_374(void)
{
    wave_uty_load_list(files_374);
}

void ene_stage_load_375(void)
{
    wave_uty_load_list(files_375);
}

void ene_stage_load_376(void)
{
    wave_uty_load_list(files_376);
}

void ene_stage_load_377(void)
{
    wave_uty_load_list(files_377);
}

void ene_stage_load_378(void)
{
    wave_uty_load_list(files_378);
}

void ene_stage_load_379(void)
{
    wave_uty_load_list(files_379);
}

void ene_stage_load_380(void)
{
    wave_uty_load_list(files_380);
}

void ene_stage_load_381(void)
{
    wave_uty_load_list(files_381);
}

void ene_stage_load_382(void)
{
    wave_uty_load_list(files_382);
}

void ene_stage_load_383(void)
{
    wave_uty_load_list(files_383);
}

void ene_stage_load_384(void)
{
    wave_uty_load_list(files_384);
}

void ene_stage_load_385(void)
{
    wave_uty_load_list(files_385);
}

void ene_stage_load_386(void)
{
    wave_uty_load_list(files_386);
}

void ene_stage_load_387(void)
{
    wave_uty_load_list(files_387);
}

void ene_stage_load_388(void)
{
    wave_uty_load_list(files_388);
}

void ene_stage_load_389(void)
{
    wave_uty_load_list(files_389);
}

void ene_stage_load_400(void)
{
    wave_uty_load_list(files_400);
}

void ene_stage_load_401(void)
{
    wave_uty_load_list(files_401);
}

void ene_stage_load_402(void)
{
    wave_uty_load_list(files_402);
}

void ene_stage_load_403(void)
{
    wave_uty_load_list(files_403);
}

void ene_stage_load_404(void)
{
    wave_uty_load_list(files_404);
}

void ene_stage_load_405(void)
{
    wave_uty_load_list(files_405);
}

void ene_stage_load_406(void)
{
    wave_uty_load_list(files_406);
}

void ene_stage_load_407(void)
{
    wave_uty_load_list(files_407);
}

void ene_stage_load_408(void)
{
    wave_uty_load_list(files_408);
}

void ene_stage_load_409(void)
{
    wave_uty_load_list(files_409);
}

void ene_stage_load_410(void)
{
    wave_uty_load_list(files_410);
}

void ene_stage_load_411(void)
{
    wave_uty_load_list(files_411);
}

void ene_stage_load_412(void)
{
    wave_uty_load_list(files_412);
}

void ene_stage_load_413(void)
{
    wave_uty_load_list(files_413);
}

void ene_stage_load_414(void)
{
    wave_uty_load_list(files_414);
}

void ene_stage_load_415(void)
{
    wave_uty_load_list(files_415);
}

void ene_stage_load_416(void)
{
    wave_uty_load_list(files_416);
}

void ene_stage_load_417(void)
{
    wave_uty_load_list(files_417);
}

void ene_stage_load_418(void)
{
    wave_uty_load_list(files_418);
}

void ene_stage_load_419(void)
{
    wave_uty_load_list(files_419);
}

void ene_stage_load_420(void)
{
    wave_uty_load_list(files_420);
}

void ene_stage_load_421(void)
{
    wave_uty_load_list(files_421);
}

void ene_stage_load_422(void)
{
    wave_uty_load_list(files_422);
}

void ene_stage_load_423(void)
{
    wave_uty_load_list(files_423);
}

void ene_stage_load_424(void)
{
    wave_uty_load_list(files_424);
}

void ene_stage_load_425(void)
{
    wave_uty_load_list(files_425);
}

void ene_stage_load_426(void)
{
    wave_uty_load_list(files_426);
}

void ene_stage_load_427(void)
{
    wave_uty_load_list(files_427);
}

void ene_stage_load_428(void)
{
    wave_uty_load_list(files_428);
}

void ene_stage_load_429(void)
{
    wave_uty_load_list(files_429);
}

void ene_stage_load_430(void)
{
    wave_uty_load_list(files_430);
}

void ene_stage_load_431(void)
{
    wave_uty_load_list(files_431);
}

void ene_stage_load_432(void)
{
    wave_uty_load_list(files_432);
}

void ene_stage_load_433(void)
{
    wave_uty_load_list(files_433);
}

void ene_stage_load_434(void)
{
    wave_uty_load_list(files_434);
}

void ene_stage_load_435(void)
{
    wave_uty_load_list(files_435);
}

void ene_stage_load_436(void)
{
    wave_uty_load_list(files_436);
}

void ene_stage_load_437(void)
{
    wave_uty_load_list(files_437);
}

void ene_stage_load_438(void)
{
    wave_uty_load_list(files_438);
}

void ene_stage_load_439(void)
{
    wave_uty_load_list(files_439);
}

void ene_stage_load_440(void)
{
    wave_uty_load_list(files_440);
}

void ene_stage_load_441(void)
{
    wave_uty_load_list(files_441);
}

void ene_stage_load_442(void)
{
    wave_uty_load_list(files_442);
}

void ene_stage_load_443(void)
{
    wave_uty_load_list(files_443);
}

void ene_stage_load_444(void)
{
    wave_uty_load_list(files_444);
}

void ene_stage_load_445(void)
{
    wave_uty_load_list(files_445);
}

void ene_stage_load_446(void)
{
    wave_uty_load_list(files_446);
}

void ene_stage_load_447(void)
{
    wave_uty_load_list(files_447);
}

void ene_stage_load_448(void)
{
    wave_uty_load_list(files_448);
}

void ene_stage_load_449(void)
{
    wave_uty_load_list(files_449);
}

void ene_stage_load_450(void)
{
    wave_uty_load_list(files_450);
}

void ene_stage_load_451(void)
{
    wave_uty_load_list(files_451);
}

void ene_stage_load_452(void)
{
    wave_uty_load_list(files_452);
}

void ene_stage_load_453(void)
{
    wave_uty_load_list(files_453);
}

void ene_stage_load_454(void)
{
    wave_uty_load_list(files_454);
}

void ene_stage_load_455(void)
{
    wave_uty_load_list(files_455);
}

void ene_stage_load_456(void)
{
    wave_uty_load_list(files_456);
}

void ene_stage_load_457(void)
{
    wave_uty_load_list(files_457);
}

void ene_stage_load_458(void)
{
    wave_uty_load_list(files_458);
}

void ene_stage_load_459(void)
{
    wave_uty_load_list(files_459);
}

void ene_stage_load_460(void)
{
    wave_uty_load_list(files_460);
}

void ene_stage_load_461(void)
{
    wave_uty_load_list(files_461);
}

void ene_stage_load_462(void)
{
    wave_uty_load_list(files_462);
}

void ene_stage_load_463(void)
{
    wave_uty_load_list(files_463);
}

void ene_stage_load_464(void)
{
    wave_uty_load_list(files_464);
}

void ene_stage_load_465(void)
{
    wave_uty_load_list(files_465);
}

void ene_stage_load_466(void)
{
    wave_uty_load_list(files_466);
}

void ene_stage_load_467(void)
{
    wave_uty_load_list(files_467);
}

void ene_stage_load_468(void)
{
    wave_uty_load_list(files_468);
}

void ene_stage_load_469(void)
{
    wave_uty_load_list(files_469);
}

void ene_stage_load_470(void)
{
    wave_uty_load_list(files_470);
}

void ene_stage_load_471(void)
{
    wave_uty_load_list(files_471);
}

void ene_stage_load_472(void)
{
    wave_uty_load_list(files_472);
}

void ene_stage_load_473(void)
{
    wave_uty_load_list(files_473);
}

void ene_stage_load_474(void)
{
    wave_uty_load_list(files_474);
}

void ene_stage_load_475(void)
{
    wave_uty_load_list(files_475);
}

void ene_stage_load_476(void)
{
    wave_uty_load_list(files_476);
}

void ene_stage_load_477(void)
{
    wave_uty_load_list(files_477);
}

void ene_stage_load_478(void)
{
    wave_uty_load_list(files_478);
}

void ene_stage_load_479(void)
{
    wave_uty_load_list(files_479);
}

void ene_stage_load_480(void)
{
    wave_uty_load_list(files_480);
}

void ene_stage_load_481(void)
{
    wave_uty_load_list(files_481);
}

void ene_stage_load_482(void)
{
    wave_uty_load_list(files_482);
}

void ene_stage_load_483(void)
{
    wave_uty_load_list(files_483);
}
