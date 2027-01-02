/*
 * Author: Katsuma Kashiwagi and Osamu Maruyama (likely)
 */

#include "enemy/ene_common.h"
#include "math_types.h"
#include "douchu/cam_main.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "enemy/ene_move.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/models.h"

// clang-format off

// <<<<< data >>>>>
unsigned short g_ene_common_tree_waves[34] = {
    WAVE_TREE_DOUCHU_0, WAVE_TREE_DOUCHU_6, WAVE_TREE_DOUCHU_7, WAVE_TREE_DOUCHU_12, WAVE_TREE_DOUCHU_16,
    WAVE_TREE_DOUCHU_17, WAVE_TREE_DOUCHU_18, WAVE_TREE_DOUCHU_19, WAVE_TREE_DOUCHU_20, WAVE_TREE_DOUCHU_14,
    WAVE_TREE_DOUCHU_15, WAVE_TREE_DOUCHU_21, WAVE_TREE_DOUCHU_22, WAVE_TREE_DOUCHU_23, WAVE_TREE_DOUCHU_28,
    WAVE_TREE_DOUCHU_25, WAVE_TREE_DOUCHU_37, WAVE_TREE_DOUCHU_32, WAVE_TREE_DOUCHU_33, WAVE_TREE_DOUCHU_31,
    WAVE_TREE_DOUCHU_10, WAVE_TREE_DOUCHU_11, WAVE_TREE_MACHI_1, WAVE_TREE_MACHI_2, WAVE_TREE_MACHI_3,
    WAVE_TREE_MACHI_4, WAVE_TREE_MACHI_5, WAVE_TREE_MACHI_10, WAVE_TREE_MACHI_15, WAVE_TREE_MACHI_19,
    WAVE_TREE_MACHI_21, WAVE_TREE_MACHI_27, WAVE_TREE_MACHI_28, WAVE_TREE_MACHI_30,
};

void *g_ene_common_tree_models[34] = {
    g_tree_douchu_0_anim,
    g_tree_douchu_6_anim,
    g_tree_douchu_7_anim,
    g_tree_douchu_12_anim,
    g_tree_douchu_16_anim,
    g_tree_douchu_17_anim,
    g_tree_douchu_18_anim,
    g_tree_douchu_19_anim,
    g_tree_douchu_20_anim,
    g_tree_douchu_14_anim,
    g_tree_douchu_15_anim,
    g_tree_douchu_21_anim,
    g_tree_douchu_22_anim,
    g_tree_douchu_23_anim,
    g_tree_douchu_28_anim,
    g_tree_douchu_25_anim,
    g_tree_douchu_37_anim,
    g_tree_douchu_32_anim,
    g_tree_douchu_33_anim,
    g_tree_douchu_31_anim,
    g_tree_douchu_10_anim,
    g_tree_douchu_11_anim,
    g_tree_machi_1_anim,
    g_tree_machi_2_anim,
    g_tree_machi_3_anim,
    g_tree_machi_4_anim,
    g_tree_machi_5_anim,
    g_tree_machi_10_anim,
    g_tree_machi_15_anim,
    g_tree_machi_19_anim,
    g_tree_machi_21_anim,
    g_tree_machi_27_anim,
    g_tree_machi_28_anim,
    g_tree_machi_30_anim,
};

unsigned short g_ene_common_waves_1[] = { WAVE_ITEM_EFFECT, 0 };

unsigned short g_ene_common_waves_2[] = { WAVE_HUSUMA_TEX, 0 };

unsigned short g_ene_common_waves_3[] = { WAVE_KABUTOGANI_UNI_TEX, 0 };

unsigned short g_ene_common_waves_4[] = { WAVE_TATAMI_UNI_TEX, 0 };

unsigned short g_ene_common_waves_5[] = { WAVE_BOX_TEX, 0 };

unsigned short g_ene_common_waves_6[] = { WAVE_NIOU_TEX, 0 };

unsigned short g_ene_common_waves_7[] = { WAVE_GUARD_TEX, 0 };

unsigned short g_ene_common_waves_8[] = { WAVE_OTUKITAI_UNI_TEX, 0 };

unsigned short g_ene_common_waves_9[] = { WAVE_TOGE_UNI_TEX, 0 };

unsigned short g_ene_common_waves_10[] = { WAVE_SUSI_TEX, 0 };

unsigned short g_ene_common_waves_11[] = { WAVE_TOBIRA5_UNI_TEX, 0 };

unsigned short g_ene_common_waves_12[] = { WAVE_ASIBA5_UNI_TEX, 0 };

unsigned short g_ene_common_waves_13[] = { WAVE_WATER_ST2_TEX, 0 };

unsigned short g_ene_common_waves_14[] = { WAVE_MAGMA5_TEX, 0 };

unsigned short g_ene_common_waves_15[] = { WAVE_ST3_TEX, 0 };

unsigned short g_ene_common_waves_16[] = { WAVE_WATER_TEX, 0 };

unsigned short g_ene_common_waves_17[] = { WAVE_WATER_MACHI_TEX, 0 };

unsigned short g_ene_common_waves_18[] = { WAVE_WATERFALL_TEX, 0 };

unsigned short g_ene_common_waves_19[] = { WAVE_WATER_ST1_TEX, 0 };

unsigned short g_ene_common_waves_20[] = { WAVE_WATER_ST1_2_TEX, 0 };

unsigned short g_ene_common_waves_21[] = { WAVE_358, 0 };

unsigned short g_ene_common_waves_22[] = { WAVE_WATER_ST3_TEX, 0 };

unsigned short g_ene_common_waves_23[] = { WAVE_TAIMATU_UNI_TEX, 0 };

unsigned short g_ene_common_waves_24[] = { WAVE_UFO_TEX, 0 };

unsigned short g_ene_common_waves_25[] = { WAVE_362, 0 };

unsigned short g_ene_common_waves_26[] = { WAVE_SAKURA_UNI_TEX, 0 };

unsigned short g_ene_common_waves_27[] = { WAVE_TONOSAMA_UNI_TEX, 0 };

unsigned short g_ene_common_waves_28[] = { WAVE_DANSHIN_RANKO_TEX, 0 };

unsigned short g_ene_common_waves_29[] = { WAVE_SNOW_UNI_TEX, 0 };

unsigned short g_ene_common_waves_30[] = { WAVE_DOOR_DOTYU_UNI_TEX, 0 };

unsigned short g_ene_common_waves_31[] = { WAVE_WATER_RING_UNI_TEX, 0 };

unsigned short g_ene_common_waves_32[] = { WAVE_BARON_TEX, 0 };

unsigned short g_ene_common_waves_33[] = { WAVE_CHARA_UNI_TEX, 0 };

unsigned short g_ene_common_waves_34[] = { WAVE_OYAKATA_UNI_TEX, 0 };

unsigned short g_ene_common_waves_35[] = { WAVE_WATER_ST2_2_TEX, 0 };

unsigned short g_ene_common_waves_36[] = { WAVE_LIFT_UNI_TEX, 0 };

unsigned short g_ene_common_waves_37[] = { WAVE_BUTAI_LIGHT_TEX, 0 };

unsigned short g_ene_common_waves_38[] = { WAVE_ROTATING_ROOM_UNI_TEX, 0 };

unsigned short g_ene_common_waves_39[] = { WAVE_WATER_ST4_TEX, 0 };

unsigned short g_ene_common_waves_40[] = { WAVE_377, 0 };

unsigned short g_ene_common_waves_41[] = { WAVE_SOUP_TEX, 0 };

unsigned short g_ene_common_waves_42[] = { WAVE_WATER_EF_TEX, 0 };

unsigned short g_ene_common_waves_43[] = { WAVE_KUNAI_TEX, 0 };

unsigned short g_ene_common_waves_44[] = { WAVE_CAMERA_TEX, 0 };

unsigned short g_ene_common_waves_45[] = { WAVE_SHOP_CHARA_TEX, 0 };

unsigned short g_ene_common_waves_46[] = { WAVE_WAVE_TEX, 0 };

unsigned short g_ene_common_waves_47[] = { WAVE_METAL_TEX, 0 };

unsigned short g_ene_common_waves_121[] = { WAVE_TEGATA, 0 };

unsigned short g_ene_common_waves_126[] = { WAVE_BAKUHATU, 0 };

unsigned short g_ene_common_waves_133[] = { WAVE_DANGO2, 0 };

unsigned short g_ene_common_waves_134[] = { WAVE_KOREZOU, 0 };

unsigned short g_ene_common_waves_135[] = { WAVE_YAJIRUSHI, 0 };

unsigned short g_ene_common_waves_139[] = { WAVE_SIGNBOARD, 0 };

unsigned short g_ene_common_waves_145[] = { WAVE_OOIRI, 0 };

unsigned short g_ene_common_waves_202[] = { WAVE_DAIBUTU_HAND, WAVE_NIOU_TEX };

unsigned short g_ene_common_waves_203[] = { WAVE_YUUREI, WAVE_TONOSAMA_UNI_TEX };

unsigned short g_ene_common_waves_204[] = { WAVE_DARUMA, 0 };

unsigned short g_ene_common_waves_250[] = { WAVE_SYANSYAN, 0 };

unsigned short g_ene_common_waves_251[] = { WAVE_OTUKITAI, WAVE_OTUKITAI_UNI_TEX };

unsigned short g_ene_common_waves_253[] = { WAVE_OTUKITAI_PRESENT, WAVE_OTUKITAI_UNI_TEX };

unsigned short g_ene_common_waves_255[] = { WAVE_HANATABA_OTUKITAI, WAVE_OTUKITAI_UNI_TEX };

unsigned short g_ene_common_waves_256[] = { WAVE_OTUKITAI_JUMP, WAVE_OTUKITAI_UNI_TEX };

unsigned short g_ene_common_waves_258[] = { WAVE_SYAKU, 0 };

unsigned short g_ene_common_waves_259[] = { WAVE_KAKASI, 0 };

unsigned short g_ene_common_waves_260[] = { WAVE_DANSER_LEGS, 0 };

unsigned short g_ene_common_waves_261[] = { WAVE_BURIKIN, 0 };

unsigned short g_ene_common_waves_262[] = { WAVE_HIKESHI, 0 };

unsigned short g_ene_common_waves_263[] = { WAVE_KADOMATU, 0 };

unsigned short g_ene_common_waves_268[] = { WAVE_WAGASHI, 0 };

unsigned short g_ene_common_waves_269[] = { WAVE_D_KTE_B_BOMB, 0 };

unsigned short g_ene_common_waves_270[] = { WAVE_D_KTE_C_SHADOW, 0 };

unsigned short g_ene_common_waves_300[] = { WAVE_KUBIDEKO, 0 };

unsigned short g_ene_common_waves_301[] = { WAVE_SISIGASIRA, 0 };

unsigned short g_ene_common_waves_302[] = { WAVE_TATUNOOTOSIGO, 0 };

unsigned short g_ene_common_waves_303[] = { WAVE_D_UNI, 0 };

unsigned short g_ene_common_waves_304[] = { WAVE_SIKAODORI, 0 };

unsigned short g_ene_common_waves_305[] = { WAVE_HANAFUDA, 0 };

unsigned short g_ene_common_waves_306[] = { WAVE_DARUMA_SAN, 0 };

unsigned short g_ene_common_waves_307[] = { WAVE_OBA, 0 };

unsigned short g_ene_common_waves_308[] = { WAVE_SANSYOKU_DANGO, 0 };

unsigned short g_ene_common_waves_309[] = { WAVE_HADOU_NINJA_UNI_TEX, 0 };

unsigned short g_ene_common_waves_310[] = { WAVE_SYOUYU_UO, 0 };

unsigned short g_ene_common_waves_311[] = { WAVE_JTORO, WAVE_SUSI_TEX };

unsigned short g_ene_common_waves_312[] = { WAVE_JGYOKU, WAVE_SUSI_TEX };

unsigned short g_ene_common_waves_313[] = { WAVE_JEBI, WAVE_SUSI_TEX };

unsigned short g_ene_common_waves_314[] = { WAVE_SENSHA, 0 };

unsigned short g_ene_common_waves_316[] = { WAVE_KANI, 0 };

unsigned short g_ene_common_waves_317[] = { WAVE_YOROI, 0 };

unsigned short g_ene_common_waves_318[] = { WAVE_MUSICAL, 0 };

unsigned short g_ene_common_waves_319[] = { WAVE_HANNYA, 0 };

unsigned short g_ene_common_waves_320[] = { WAVE_KABUKIMONO, 0 };

unsigned short g_ene_common_waves_321[] = { WAVE_TENJOU_NINJA, 0 };

unsigned short g_ene_common_waves_322[] = { WAVE_OYAKATA, WAVE_OYAKATA_UNI_TEX };

unsigned short g_ene_common_waves_323[] = { WAVE_BAMBOO_MASK, 0 };

unsigned short g_ene_common_waves_324[] = { WAVE_TAKOSANBA, 0 };

unsigned short g_ene_common_waves_325[] = { WAVE_SUMOTAKO, 0 };

unsigned short g_ene_common_waves_327[] = { WAVE_TURU_BOMBER, 0 };

unsigned short g_ene_common_waves_328[] = { WAVE_TAKE_HEBI, 0 };

unsigned short g_ene_common_waves_400[] = { WAVE_TATAMI, WAVE_TATAMI_UNI_TEX };

unsigned short g_ene_common_waves_401[] = { WAVE_ROLLING_ROCK, 0 };

unsigned short g_ene_common_waves_402[] = { WAVE_TUBO, 0 };

unsigned short g_ene_common_waves_403[] = { WAVE_KAGI, 0 };

unsigned short g_ene_common_waves_404[] = { WAVE_ZYOUMAE, 0 };

unsigned short g_ene_common_waves_405[] = { WAVE_TAIMATU, WAVE_TAIMATU_UNI_TEX };

unsigned short g_ene_common_waves_406[] = { WAVE_MANJI_BLOCK, 0 };

unsigned short g_ene_common_waves_407[] = { WAVE_HANGING_CEILING, WAVE_TOGE_UNI_TEX };

unsigned short g_ene_common_waves_408[] = { WAVE_TOGE, WAVE_TOGE_UNI_TEX };

unsigned short g_ene_common_waves_409[] = { WAVE_BOMB, 0 };

unsigned short g_ene_common_waves_411[] = { WAVE_WAVE5, WAVE_ASIBA5_UNI_TEX };

unsigned short g_ene_common_waves_413[] = { WAVE_BLADE, WAVE_METAL_TEX };

unsigned short g_ene_common_waves_414[] = { WAVE_SENSU, WAVE_ASIBA5_UNI_TEX };

unsigned short g_ene_common_waves_416[] = { WAVE_ZABUTON, WAVE_ASIBA5_UNI_TEX };

unsigned short g_ene_common_waves_417[] = { WAVE_DRUM, WAVE_ASIBA5_UNI_TEX };

unsigned short g_ene_common_waves_418[] = { WAVE_MIRROR, WAVE_ASIBA5_UNI_TEX };

unsigned short g_ene_common_waves_419[] = { WAVE_BELCON5, WAVE_ASIBA5_UNI_TEX };

unsigned short g_ene_common_waves_420[] = { WAVE_CYOUTIN, WAVE_ST3_TEX };

unsigned short g_ene_common_waves_422[] = { WAVE_KITUNE_OMEN, WAVE_ST3_TEX };

unsigned short g_ene_common_waves_425[] = { WAVE_FALL_BOMB, WAVE_ST3_TEX };

unsigned short g_ene_common_waves_426[] = { WAVE_SKIPPING, 0 };

unsigned short g_ene_common_waves_427[] = { WAVE_TOGE_CHAIN, WAVE_LIFT_UNI_TEX };

unsigned short g_ene_common_waves_428[] = { WAVE_OYAKATA_BOMB, 0 };

unsigned short g_ene_common_waves_429[] = { WAVE_OYAKATA_MANJUU, 0 };

unsigned short g_ene_common_waves_430[] = { WAVE_OYAKATA_DOOR, 0 };

unsigned short g_ene_common_waves_431[] = { WAVE_MONOSHIRI, 0 };

unsigned short g_ene_common_waves_432[] = { WAVE_RYU, 0 };

unsigned short g_ene_common_waves_433[] = { WAVE_MIZUYA_SHADOW, 0 };

unsigned short g_ene_common_waves_434[] = { WAVE_SHUGYO3_ASIBA, 0 };

unsigned short g_ene_common_waves_441[] = { WAVE_UFO_GAME, WAVE_UFO_TEX };

unsigned short g_ene_common_waves_442[] = { WAVE_UFO_POWER, WAVE_UFO_TEX };

unsigned short g_ene_common_waves_443[] = { WAVE_UFO_PANEL, WAVE_UFO_TEX };

unsigned short g_ene_common_waves_444[] = { WAVE_EGOE_ANGRY, 0 };

unsigned short g_ene_common_waves_446[] = { WAVE_BIRRIYARD_BALL, 0 };

unsigned short g_ene_common_waves_448[] = { WAVE_BENKEI, WAVE_CHARA_UNI_TEX };

unsigned short g_ene_common_waves_449[] = { WAVE_UFO_SEED, WAVE_UFO_TEX };

unsigned short g_ene_common_waves_451[] = { WAVE_KORO, 0 };

unsigned short g_ene_common_waves_500[] = { WAVE_WOOD_ASIBA, 0 };

unsigned short g_ene_common_waves_503[] = { WAVE_KABUTOGANI, WAVE_KABUTOGANI_UNI_TEX };

unsigned short g_ene_common_waves_504[] = { WAVE_LOG_ASIBA, 0 };

unsigned short g_ene_common_waves_505[] = { WAVE_ST3_ASIBA, WAVE_ST3_TEX };

unsigned short g_ene_common_waves_507[] = { WAVE_ASIBA5, WAVE_ASIBA5_UNI_TEX };

unsigned short g_ene_common_waves_508[] = { WAVE_LIFT, WAVE_LIFT_UNI_TEX };

unsigned short g_ene_common_waves_509[] = { WAVE_SYOUGI, WAVE_TAIMATU_UNI_TEX };

unsigned short g_ene_common_waves_550[] = { WAVE_SWITCH, 0 };

unsigned short g_ene_common_waves_570[] = { WAVE_HUSUMA, WAVE_HUSUMA_TEX };

unsigned short g_ene_common_waves_572[] = { WAVE_NORMAL_TOBIRA, WAVE_KABUTOGANI_UNI_TEX };

unsigned short g_ene_common_waves_575[] = { WAVE_TOBIRA5, WAVE_TOBIRA5_UNI_TEX };

unsigned short g_ene_common_waves_576[] = { WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX };

unsigned short g_ene_common_waves_578[] = { WAVE_DOOR_DOTYU, WAVE_DOOR_DOTYU_UNI_TEX };

unsigned short g_ene_common_waves_579[] = { WAVE_CARRY_BOX, WAVE_BOX_TEX };

unsigned short g_ene_common_waves_581[] = { WAVE_IRON_BOX, WAVE_BOX_TEX };

unsigned short g_ene_common_waves_583[] = { WAVE_510, 0 };

unsigned short g_ene_common_waves_589[] = { WAVE_OOEDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX };

unsigned short g_ene_common_waves_590[] = { WAVE_KYUSHU_BRIDGE, 0 };

unsigned short g_ene_common_waves_591[] = { WAVE_VRAM_STONE, 0 };

unsigned short g_ene_common_waves_592[] = { WAVE_VRAM_TELEPO, 0 };

unsigned short g_ene_common_waves_598[] = { WAVE_TENNAI_TOBIRA, 0 };

unsigned short g_ene_common_waves_600[] = { WAVE_WATER_300, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_601[] = { WAVE_WATER_300_2, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_602[] = { WAVE_WATER_304, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_603[] = { WAVE_WATER_304_2, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_604[] = { WAVE_WATER_307, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_605[] = { WAVE_WATER_309, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_606[] = { WAVE_WATER_312, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_607[] = { WAVE_WATER_314, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_608[] = { WAVE_WATER_315, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_609[] = { WAVE_WATER_323, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_610[] = { WAVE_WATER_UNUSED, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_611[] = { WAVE_WATER_329, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_612[] = { WAVE_WATER_330, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_613[] = { WAVE_WATER_333, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_615[] = { WAVE_WATER_335, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_616[] = { WAVE_WATER_338, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_617[] = { WAVE_WATER_338_2, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_618[] = { WAVE_WATER_338_3, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_619[] = { WAVE_WATER_339, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_620[] = { WAVE_WATER_350, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_621[] = { WAVE_WATER_353, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_622[] = { WAVE_WATER_354, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_623[] = { WAVE_WATER_356, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_624[] = { WAVE_WATER_360, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_625[] = { WAVE_WATER_322, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_626[] = { WAVE_WATER_363, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_627[] = { WAVE_WATER_365, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_628[] = { WAVE_WATER_366, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_629[] = { WAVE_WATER_369, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_630[] = { WAVE_WATER_370, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_631[] = { WAVE_WATER_371, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_632[] = { WAVE_WATERFALL_340, WAVE_WATERFALL_TEX };

unsigned short g_ene_common_waves_633[] = { WAVE_WATER_340, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_635[] = { WAVE_WATER_9, WAVE_WATER_ST1_TEX };

unsigned short g_ene_common_waves_636[] = { WAVE_WATER_9_2, WAVE_WATER_ST1_2_TEX };

unsigned short g_ene_common_waves_637[] = { WAVE_WATER_338_4, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_639[] = { WAVE_WATER_97, WAVE_WATER_ST3_TEX };

unsigned short g_ene_common_waves_640[] = { WAVE_WATER_98, WAVE_WATER_ST3_TEX };

unsigned short g_ene_common_waves_641[] = { WAVE_WATER_105, WAVE_WATER_ST3_TEX };

unsigned short g_ene_common_waves_642[] = { WAVE_WATER_112, WAVE_WATER_ST3_TEX };

unsigned short g_ene_common_waves_643[] = { WAVE_WATER_111, WAVE_WATER_ST3_TEX };

unsigned short g_ene_common_waves_644[] = { WAVE_WATER_111_2, WAVE_WATER_ST3_TEX };

unsigned short g_ene_common_waves_645[] = { WAVE_WATER_378, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_646[] = { WAVE_WATER_381, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_649[] = { WAVE_WATER_RING, WAVE_WATER_RING_UNI_TEX };

unsigned short g_ene_common_waves_650[] = { WAVE_SAKURA, WAVE_SAKURA_UNI_TEX };

unsigned short g_ene_common_waves_652[] = { WAVE_SNOW, WAVE_SNOW_UNI_TEX };

unsigned short g_ene_common_waves_654[] = { WAVE_WATER_341, 0 };

unsigned short g_ene_common_waves_655[] = { WAVE_USHIWAKA, WAVE_CHARA_UNI_TEX };

unsigned short g_ene_common_waves_658[] = { WAVE_WATER_95, WAVE_WATER_ST3_TEX };

unsigned short g_ene_common_waves_659[] = { WAVE_WATER_95_2, WAVE_WATER_ST3_TEX };

unsigned short g_ene_common_waves_660[] = { WAVE_WATER_100, WAVE_WATER_ST3_TEX };

unsigned short g_ene_common_waves_661[] = { WAVE_WATER_110, WAVE_WATER_ST3_TEX };

unsigned short g_ene_common_waves_662[] = { WAVE_WATER_110_2, WAVE_WATER_ST3_TEX };

unsigned short g_ene_common_waves_663[] = { WAVE_WATER_51, WAVE_WATER_ST2_TEX };

unsigned short g_ene_common_waves_664[] = { WAVE_WATER_52, WAVE_WATER_ST2_TEX };

unsigned short g_ene_common_waves_665[] = { WAVE_WATER_54, WAVE_WATER_ST2_TEX };

unsigned short g_ene_common_waves_666[] = { WAVE_WATER_57, WAVE_WATER_ST2_2_TEX };

unsigned short g_ene_common_waves_667[] = { WAVE_WATER_59, WAVE_WATER_ST2_2_TEX };

unsigned short g_ene_common_waves_668[] = { WAVE_WATER_62, WAVE_WATER_ST2_2_TEX };

unsigned short g_ene_common_waves_669[] = { WAVE_WATER_58, WAVE_WATER_ST2_2_TEX };

unsigned short g_ene_common_waves_670[] = { WAVE_WATER_48, WAVE_WATER_ST2_TEX };

unsigned short g_ene_common_waves_671[] = { WAVE_WATER_63, WAVE_WATER_ST2_2_TEX };

unsigned short g_ene_common_waves_673[] = { WAVE_WATER_182, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_674[] = { WAVE_WATER_170, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_675[] = { WAVE_WATER_179, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_676[] = { WAVE_WATER_12, WAVE_WATER_ST1_TEX };

unsigned short g_ene_common_waves_677[] = { WAVE_WATER_145, WAVE_WATER_ST4_TEX };

unsigned short g_ene_common_waves_678[] = { WAVE_WATER_131, WAVE_WATER_ST4_TEX };

unsigned short g_ene_common_waves_679[] = { WAVE_WATER_134, WAVE_WATER_ST4_TEX };

unsigned short g_ene_common_waves_680[] = { WAVE_WATER_148, WAVE_WATER_ST4_TEX };

unsigned short g_ene_common_waves_681[] = { WAVE_WATER_145_2, WAVE_WATER_ST4_TEX };

unsigned short g_ene_common_waves_682[] = { WAVE_SOUP_152, WAVE_SOUP_TEX };

unsigned short g_ene_common_waves_683[] = { WAVE_WATER_153, WAVE_WATER_ST4_TEX };

unsigned short g_ene_common_waves_684[] = { WAVE_SOUP_145, WAVE_SOUP_TEX };

unsigned short g_ene_common_waves_685[] = { WAVE_SOUP_136, WAVE_SOUP_TEX };

unsigned short g_ene_common_waves_686[] = { WAVE_SOUP_135, WAVE_SOUP_TEX };

unsigned short g_ene_common_waves_687[] = { WAVE_WATER_UNUSED_2, WAVE_WATER_ST2_2_TEX };

unsigned short g_ene_common_waves_688[] = { WAVE_WATER_67, WAVE_WATER_ST2_2_TEX };

unsigned short g_ene_common_waves_689[] = { WAVE_WATER_70, WAVE_WATER_ST2_2_TEX };

unsigned short g_ene_common_waves_690[] = { WAVE_WATER_137, WAVE_WATER_ST4_TEX };

unsigned short g_ene_common_waves_691[] = { WAVE_WATER_313, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_692[] = { WAVE_WATER_334, WAVE_WATER_TEX };

unsigned short g_ene_common_waves_693[] = { WAVE_WATER_73, WAVE_WATER_ST2_2_TEX };

unsigned short g_ene_common_waves_701[] = { WAVE_DOG, 0 };

unsigned short g_ene_common_waves_702[] = { WAVE_TOWNSFOLK_OLD_MAN, 0 };

unsigned short g_ene_common_waves_703[] = { WAVE_TOWNSFOLK_BOY, 0 };

unsigned short g_ene_common_waves_704[] = { WAVE_TOWNSFOLK_PURPLE_WOMAN, 0 };

unsigned short g_ene_common_waves_705[] = { WAVE_TOWNSFOLK_GIRL, 0 };

unsigned short g_ene_common_waves_706[] = { WAVE_TOWNSFOLK_BROWN_MAN, 0 };

unsigned short g_ene_common_waves_708[] = { WAVE_SURI, 0 };

unsigned short g_ene_common_waves_709[] = { WAVE_TOWNSFOLK_HIKER, 0 };

unsigned short g_ene_common_waves_710[] = { WAVE_TOWNSFOLK_MIDDLE_AGED_MAN, 0 };

unsigned short g_ene_common_waves_711[] = { WAVE_TOWNSFOLK_BLUE_MAN, 0 };

unsigned short g_ene_common_waves_712[] = { WAVE_TOWNSFOLK_RED_WOMAN, 0 };

unsigned short g_ene_common_waves_713[] = { WAVE_TOWNSFOLK_RUNNING_MAN, 0 };

unsigned short g_ene_common_waves_714[] = { WAVE_TOWNSFOLK_FARMER, 0 };

unsigned short g_ene_common_waves_715[] = { WAVE_TOWNSFOLK_RONIN, 0 };

unsigned short g_ene_common_waves_716[] = { WAVE_TOWNSFOLK_GUARD, WAVE_GUARD_TEX };

unsigned short g_ene_common_waves_717[] = { WAVE_TOWNSFOLK_LANTERN_GUARD, WAVE_GUARD_TEX };

unsigned short g_ene_common_waves_718[] = { WAVE_TOWNSFOLK_YOUNG_WOMAN, 0 };

unsigned short g_ene_common_waves_721[] = { WAVE_TONOSAMA, WAVE_TONOSAMA_UNI_TEX };

unsigned short g_ene_common_waves_722[] = { WAVE_YUKIHIME, 0 };

unsigned short g_ene_common_waves_726[] = { WAVE_YAE_DEMO, 0 };

unsigned short g_ene_common_waves_730[] = { WAVE_EBISUMARU_DEMO, WAVE_CAMERA_TEX };

unsigned short g_ene_common_waves_731[] = { WAVE_GOEMON_DEMO, WAVE_METAL_TEX };

unsigned short g_ene_common_waves_751[] = { WAVE_DANGO_PLATE, 0 };

unsigned short g_ene_common_waves_752[] = { WAVE_DANGO_GLOW, 0 };

unsigned short g_ene_common_waves_753[] = { WAVE_SHOP_YOROZUYA_TABLE, 0 };

unsigned short g_ene_common_waves_754[] = { WAVE_SHOP_PART_OYAJI, 0 };

unsigned short g_ene_common_waves_755[] = { WAVE_SHOP_RESTAURANT_TABLE, 0 };

unsigned short g_ene_common_waves_756[] = { WAVE_INN_SLEEP, 0 };

unsigned short g_ene_common_waves_757[] = { WAVE_SHOP_URANAI_DANCER, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_758[] = { WAVE_SHOP_RESTAURANT, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_759[] = { WAVE_SHOP_TOURISM_WOMAN, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_760[] = { WAVE_SHOP_DRUNK, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_761[] = { WAVE_SHOP_SLEEPING_WOMAN, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_762[] = { WAVE_SHOP_KNEELING_WOMAN, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_763[] = { WAVE_SHOP_FAN_WOMAN, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_764[] = { WAVE_SHOP_YOROZUYA, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_765[] = { WAVE_SHOP_OLD_WOMAN, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_766[] = { WAVE_TENSOUKI_RECEPTIONIST, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_767[] = { WAVE_SHOP_BLUE_KIMONO_MAN, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_768[] = { WAVE_SHOP_PRIEST, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_769[] = { WAVE_SHOP_HOSTESS, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_770[] = { WAVE_YADOYA_OYAJI, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_771[] = { WAVE_SHOP_IDLE, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_772[] = { WAVE_SHOP_GUARD, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_773[] = { WAVE_SHOP_MOKUBEI, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_774[] = { WAVE_SHOP_URANAI, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_775[] = { WAVE_SHOP_GYM_TRAINER, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_778[] = { WAVE_TENSOUKI, 0 };

unsigned short g_ene_common_waves_780[] = { WAVE_SHOP_PART_6, 0 };

unsigned short g_ene_common_waves_781[] = { WAVE_TENSOUKI_BLOCK, 0 };

unsigned short g_ene_common_waves_782[] = { WAVE_SHOP_SIGNBOARD, 0 };

unsigned short g_ene_common_waves_783[] = { WAVE_DANSHIN, WAVE_DANSHIN_RANKO_TEX };

unsigned short g_ene_common_waves_784[] = { WAVE_RANKO, WAVE_DANSHIN_RANKO_TEX };

unsigned short g_ene_common_waves_785[] = { WAVE_EDO_TOBIRA_WALL, 0 };

unsigned short g_ene_common_waves_786[] = { WAVE_SHOW_ATARI, 0 };

unsigned short g_ene_common_waves_788[] = { WAVE_SHOP_BASKET, WAVE_METAL_TEX };

unsigned short g_ene_common_waves_789[] = { WAVE_KIHACHI, WAVE_CHARA_UNI_TEX };

unsigned short g_ene_common_waves_791[] = { WAVE_DEBRIS, 0 };

unsigned short g_ene_common_waves_792[] = { WAVE_BARON, WAVE_BARON_TEX };

unsigned short g_ene_common_waves_794[] = { WAVE_SC_FACE_PLAYER, 0 };

unsigned short g_ene_common_waves_795[] = { WAVE_OMITCHAN, 0 };

unsigned short g_ene_common_waves_799[] = { WAVE_ST3_DOOR, WAVE_ST3_TEX };

unsigned short g_ene_common_waves_800[] = { WAVE_KOI, WAVE_ST3_TEX };

unsigned short g_ene_common_waves_801[] = { WAVE_ST2_DOOR, 0 };

unsigned short g_ene_common_waves_802[] = { WAVE_LADDER, WAVE_DOOR_DOTYU_UNI_TEX };

unsigned short g_ene_common_waves_803[] = { WAVE_NIOU, WAVE_NIOU_TEX };

unsigned short g_ene_common_waves_807[] = { WAVE_SIGNBOARD_TWO_LEGS, 0 };

unsigned short g_ene_common_waves_808[] = { WAVE_STONE_PILLAR, 0 };

unsigned short g_ene_common_waves_810[] = { WAVE_GLASS5, 0 };

unsigned short g_ene_common_waves_811[] = { WAVE_TOFU, 0 };

unsigned short g_ene_common_waves_812[] = { WAVE_SASUKE_DEMO, WAVE_KUNAI_TEX };

unsigned short g_ene_common_waves_815[] = { WAVE_ST4_DOOR, 0 };

unsigned short g_ene_common_waves_816[] = { WAVE_ENTRANCE_SIGN, 0 };

unsigned short g_ene_common_waves_817[] = { WAVE_PROPELLER, 0 };

unsigned short g_ene_common_waves_818[] = { WAVE_BELCON4, 0 };

unsigned short g_ene_common_waves_819[] = { WAVE_APPEAR_ASIBA, 0 };

unsigned short g_ene_common_waves_820[] = { WAVE_ST4_SUSI, 0 };

unsigned short g_ene_common_waves_822[] = { WAVE_DOGU, 0 };

unsigned short g_ene_common_waves_824[] = { WAVE_FISH, 0 };

unsigned short g_ene_common_waves_826[] = { WAVE_SOYAKATA, WAVE_OYAKATA_UNI_TEX };

unsigned short g_ene_common_waves_827[] = { WAVE_LADDER_MID, WAVE_DOOR_DOTYU_UNI_TEX };

unsigned short g_ene_common_waves_828[] = { WAVE_LADDER_LONG, WAVE_DOOR_DOTYU_UNI_TEX };

unsigned short g_ene_common_waves_831[] = { WAVE_KYUSHU_SIGNBOARD, 0 };

unsigned short g_ene_common_waves_838[] = { WAVE_SHOP_WITCH, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_839[] = { WAVE_SHOP_EBOSHI_PRIEST, WAVE_SHOP_CHARA_TEX };

unsigned short g_ene_common_waves_842[] = { WAVE_PILLAR5, 0 };

unsigned short g_ene_common_waves_848[] = { WAVE_MIRACLE_ITEM, 0 };

unsigned short g_ene_common_waves_849[] = { WAVE_COLON, 0 };

unsigned short g_ene_common_waves_850[] = { WAVE_SHALON, 0 };

unsigned short g_ene_common_waves_851[] = { WAVE_POLON, 0 };

unsigned short g_ene_common_waves_853[] = { WAVE_KORYUUTA, WAVE_CHARA_UNI_TEX };

unsigned short g_ene_common_waves_854[] = { WAVE_ROTATING_ROOM, WAVE_ROTATING_ROOM_UNI_TEX };

unsigned short g_ene_common_waves_857[] = { WAVE_KAIDAN, 0 };

unsigned short g_ene_common_waves_858[] = { WAVE_BUTAI_LIGHT_1, WAVE_BUTAI_LIGHT_TEX };

unsigned short g_ene_common_waves_859[] = { WAVE_BUTAI_LIGHT_2, WAVE_BUTAI_LIGHT_TEX };

unsigned short g_ene_common_waves_864[] = { WAVE_TITLE_TOWN, WAVE_WATER_MACHI_TEX };

unsigned short g_ene_common_waves_865[] = { WAVE_IMPACT_DEMO, 0 };

unsigned short g_ene_common_waves_869[] = { WAVE_UDON, WAVE_TAIMATU_UNI_TEX };

unsigned short g_ene_common_waves_870[] = { WAVE_TURNER, WAVE_TAIMATU_UNI_TEX };

unsigned short g_ene_common_waves_871[] = { WAVE_BUTAI, 0 };

unsigned short g_ene_common_waves_872[] = { WAVE_TITLE_KASHIWAGI, 0 };

unsigned short g_ene_common_waves_873[] = { WAVE_TITLE_FIELD, 0 };

unsigned short g_ene_common_waves_874[] = { WAVE_DANSHIN_RANKO, WAVE_DANSHIN_RANKO_TEX };

unsigned short g_ene_common_waves_878[] = { WAVE_TITLE_BACK_TEX, 0 };

unsigned short g_ene_common_waves_879[] = { WAVE_TITLE_HOUSE, 0 };

unsigned short g_ene_common_waves_880[] = { WAVE_MINIMAP_300, 0 };

unsigned short g_ene_common_waves_881[] = { WAVE_MINIMAP_304, 0 };

unsigned short g_ene_common_waves_882[] = { WAVE_MINIMAP_305, 0 };

unsigned short g_ene_common_waves_883[] = { WAVE_MINIMAP_306, 0 };

unsigned short g_ene_common_waves_884[] = { WAVE_MINIMAP_307, 0 };

unsigned short g_ene_common_waves_885[] = { WAVE_MINIMAP_310, 0 };

unsigned short g_ene_common_waves_886[] = { WAVE_MINIMAP_311, 0 };

unsigned short g_ene_common_waves_887[] = { WAVE_MINIMAP_312, 0 };

unsigned short g_ene_common_waves_888[] = { WAVE_MINIMAP_313, 0 };

unsigned short g_ene_common_waves_889[] = { WAVE_MINIMAP_314, 0 };

unsigned short g_ene_common_waves_890[] = { WAVE_MINIMAP_315, 0 };

unsigned short g_ene_common_waves_891[] = { WAVE_MINIMAP_316, 0 };

unsigned short g_ene_common_waves_892[] = { WAVE_MINIMAP_317, 0 };

unsigned short g_ene_common_waves_893[] = { WAVE_MINIMAP_318, 0 };

unsigned short g_ene_common_waves_894[] = { WAVE_MINIMAP_319, 0 };

unsigned short g_ene_common_waves_895[] = { WAVE_MINIMAP_320, 0 };

unsigned short g_ene_common_waves_896[] = { WAVE_MINIMAP_321, 0 };

unsigned short g_ene_common_waves_897[] = { WAVE_MINIMAP_322, 0 };

unsigned short g_ene_common_waves_898[] = { WAVE_MINIMAP_323, 0 };

unsigned short g_ene_common_waves_899[] = { WAVE_MINIMAP_324, 0 };

unsigned short g_ene_common_waves_900[] = { WAVE_MINIMAP_325, 0 };

unsigned short g_ene_common_waves_901[] = { WAVE_MINIMAP_326, 0 };

unsigned short g_ene_common_waves_902[] = { WAVE_MINIMAP_327, 0 };

unsigned short g_ene_common_waves_903[] = { WAVE_MINIMAP_328, 0 };

unsigned short g_ene_common_waves_904[] = { WAVE_MINIMAP_329, 0 };

unsigned short g_ene_common_waves_905[] = { WAVE_MINIMAP_330, 0 };

unsigned short g_ene_common_waves_906[] = { WAVE_MINIMAP_331, 0 };

unsigned short g_ene_common_waves_907[] = { WAVE_MINIMAP_332, 0 };

unsigned short g_ene_common_waves_908[] = { WAVE_MINIMAP_333, 0 };

unsigned short g_ene_common_waves_909[] = { WAVE_MINIMAP_334, 0 };

unsigned short g_ene_common_waves_910[] = { WAVE_MINIMAP_335, 0 };

unsigned short g_ene_common_waves_911[] = { WAVE_MINIMAP_336, 0 };

unsigned short g_ene_common_waves_912[] = { WAVE_MINIMAP_337, 0 };

unsigned short g_ene_common_waves_913[] = { WAVE_MINIMAP_338, 0 };

unsigned short g_ene_common_waves_914[] = { WAVE_MINIMAP_339, 0 };

unsigned short g_ene_common_waves_915[] = { WAVE_MINIMAP_340, 0 };

unsigned short g_ene_common_waves_916[] = { WAVE_MINIMAP_350, 0 };

unsigned short g_ene_common_waves_917[] = { WAVE_MINIMAP_351, 0 };

unsigned short g_ene_common_waves_918[] = { WAVE_MINIMAP_352, 0 };

unsigned short g_ene_common_waves_919[] = { WAVE_MINIMAP_353, 0 };

unsigned short g_ene_common_waves_920[] = { WAVE_MINIMAP_354, 0 };

unsigned short g_ene_common_waves_921[] = { WAVE_MINIMAP_355, 0 };

unsigned short g_ene_common_waves_922[] = { WAVE_MINIMAP_356, 0 };

unsigned short g_ene_common_waves_923[] = { WAVE_MINIMAP_357, 0 };

unsigned short g_ene_common_waves_924[] = { WAVE_MINIMAP_358, 0 };

unsigned short g_ene_common_waves_925[] = { WAVE_MINIMAP_359, 0 };

unsigned short g_ene_common_waves_926[] = { WAVE_MINIMAP_360, 0 };

unsigned short g_ene_common_waves_927[] = { WAVE_MINIMAP_361, 0 };

unsigned short g_ene_common_waves_928[] = { WAVE_MINIMAP_362, 0 };

unsigned short g_ene_common_waves_929[] = { WAVE_MINIMAP_363, 0 };

unsigned short g_ene_common_waves_930[] = { WAVE_MINIMAP_364, 0 };

unsigned short g_ene_common_waves_931[] = { WAVE_MINIMAP_365, 0 };

unsigned short g_ene_common_waves_932[] = { WAVE_MINIMAP_366, 0 };

unsigned short g_ene_common_waves_933[] = { WAVE_MINIMAP_367, 0 };

unsigned short g_ene_common_waves_934[] = { WAVE_MINIMAP_368, 0 };

unsigned short g_ene_common_waves_935[] = { WAVE_MINIMAP_369, 0 };

unsigned short g_ene_common_waves_936[] = { WAVE_MINIMAP_370, 0 };

unsigned short g_ene_common_waves_937[] = { WAVE_MINIMAP_371, 0 };

unsigned short g_ene_common_waves_938[] = { WAVE_MINIMAP_373, 0 };

unsigned short g_ene_common_waves_939[] = { WAVE_MINIMAP_374, 0 };

unsigned short g_ene_common_waves_940[] = { WAVE_MINIMAP_375, 0 };

unsigned short g_ene_common_waves_941[] = { WAVE_MINIMAP_376, 0 };

unsigned short g_ene_common_waves_942[] = { WAVE_MINIMAP_377, 0 };

unsigned short g_ene_common_waves_943[] = { WAVE_MINIMAP_378, 0 };

unsigned short g_ene_common_waves_944[] = { WAVE_MINIMAP_379, 0 };

unsigned short g_ene_common_waves_945[] = { WAVE_MINIMAP_380, 0 };

unsigned short g_ene_common_waves_946[] = { WAVE_MINIMAP_381, 0 };

unsigned short g_ene_common_waves_948[] = { WAVE_YUSOU_ASIBA, 0 };

unsigned short g_ene_common_waves_951[] = { WAVE_WATER_EF_51, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_952[] = { WAVE_WATER_EF_52, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_953[] = { WAVE_WATER_EF_54, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_954[] = { WAVE_WATER_EF_57, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_955[] = { WAVE_WATER_EF_59, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_956[] = { WAVE_WATER_EF_62, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_957[] = { WAVE_WATER_EF_UNUSED, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_958[] = { WAVE_WATER_EF_67, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_959[] = { WAVE_WATER_EF_70, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_960[] = { WAVE_WATER_EF_48, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_961[] = { WAVE_WATER_EF_58, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_962[] = { WAVE_WATER_EF_63, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_963[] = { WAVE_SASUKE_BATTERY, 0 };

unsigned short g_ene_common_waves_964[] = { WAVE_USO_ASIBA, 0 };

unsigned short g_ene_common_waves_969[] = { WAVE_SUIMON, 0 };

unsigned short g_ene_common_waves_970[] = { WAVE_YARI, 0 };

unsigned short g_ene_common_waves_971[] = { WAVE_HINA, WAVE_ST3_TEX };

unsigned short g_ene_common_waves_973[] = { WAVE_MINIMAP_301, 0 };

unsigned short g_ene_common_waves_974[] = { WAVE_MINIMAP_302, 0 };

unsigned short g_ene_common_waves_975[] = { WAVE_MINIMAP_303, 0 };

unsigned short g_ene_common_waves_978[] = { WAVE_MEAT_HAMMER, 0 };

unsigned short g_ene_common_waves_979[] = { WAVE_EBISU_CAMERA, WAVE_CAMERA_TEX };

unsigned short g_ene_common_waves_980[] = { WAVE_ICE_KUNAI, WAVE_KUNAI_TEX };

unsigned short g_ene_common_waves_981[] = { WAVE_YAE_BAZOOKA, 0 };

unsigned short g_ene_common_waves_982[] = { WAVE_SISIODOSI, 0 };

unsigned short g_ene_common_waves_983[] = { WAVE_ST5_BOMB_DOOR, WAVE_ASIBA5_UNI_TEX };

unsigned short g_ene_common_waves_984[] = { WAVE_MMIMIC, WAVE_CHARA_UNI_TEX };

unsigned short g_ene_common_waves_994[] = { WAVE_BRIDGE_ASIBA, 0 };

unsigned short g_ene_common_waves_995[] = { WAVE_ST4_ASIBA, 0 };

unsigned short g_ene_common_waves_996[] = { WAVE_WAVE_174, WAVE_WAVE_TEX };

unsigned short g_ene_common_waves_997[] = { WAVE_WAVE_175, WAVE_WAVE_TEX };

unsigned short g_ene_common_waves_998[] = { WAVE_WAVE_177, WAVE_WAVE_TEX };

unsigned short g_ene_common_waves_999[] = { WAVE_WAVE_181, WAVE_WAVE_TEX };

unsigned short g_ene_common_waves_1000[] = { WAVE_MAGMA_173, WAVE_MAGMA5_TEX };

unsigned short g_ene_common_waves_1001[] = { WAVE_KORYUUTA_FLUTE, 0 };

unsigned short g_ene_common_waves_1004[] = { WAVE_ST4_SHADE, 0 };

unsigned short g_ene_common_waves_1005[] = { WAVE_MINIMAP_308, 0 };

unsigned short g_ene_common_waves_1006[] = { WAVE_MINIMAP_309, 0 };

unsigned short g_ene_common_waves_1009[] = { WAVE_SC_FACE_SHALON, 0 };

unsigned short g_ene_common_waves_1010[] = { WAVE_SC_FACE_BARON, 0 };

unsigned short g_ene_common_waves_1011[] = { WAVE_SC_FACE_COLON, 0 };

unsigned short g_ene_common_waves_1012[] = { WAVE_SC_FACE_DANSHIN, 0 };

unsigned short g_ene_common_waves_1013[] = { WAVE_SC_FACE_POLON, 0 };

unsigned short g_ene_common_waves_1014[] = { WAVE_SC_FACE_IMPACT, 0 };

unsigned short g_ene_common_waves_1015[] = { WAVE_SC_FACE_KOREZOU, 0 };

unsigned short g_ene_common_waves_1016[] = { WAVE_SC_FACE_KORYUTA, 0 };

unsigned short g_ene_common_waves_1017[] = { WAVE_SC_FACE_MONOSHIRI, 0 };

unsigned short g_ene_common_waves_1018[] = { WAVE_SC_FACE_OMITSU, 0 };

unsigned short g_ene_common_waves_1019[] = { WAVE_SC_FACE_RANKO, 0 };

unsigned short g_ene_common_waves_1021[] = { WAVE_SHOP_GLASS, 0 };

unsigned short g_ene_common_waves_1022[] = { WAVE_WAVE_181_2, WAVE_WAVE_TEX };

unsigned short g_ene_common_waves_1023[] = { WAVE_WAVE_181_3, WAVE_WAVE_TEX };

unsigned short g_ene_common_waves_1026[] = { WAVE_WATER_EF_73, WAVE_WATER_EF_TEX };

unsigned short g_ene_common_waves_1027[] = { WAVE_METAL_KISERU, WAVE_METAL_TEX };

unsigned short g_ene_common_waves_1028[] = { WAVE_METAL_KOZUCHI, WAVE_METAL_TEX };

unsigned short g_ene_common_waves_1029[] = { WAVE_METAL_KUNAI, WAVE_METAL_TEX };

unsigned short g_ene_common_waves_1030[] = { WAVE_METAL_KATANA, WAVE_METAL_TEX };

void *g_ene_common_models_1[] = {
    g_item_effect_dl_40,
    g_item_effect_dl_138,
    g_item_effect_dl_248,
    g_item_effect_dl_358,
    g_item_effect_dl_468,
    g_item_effect_dl_560,
    g_item_effect_smoke_dl,
    g_item_effect_dl_720,
    g_item_effect_ripple_dl,
    g_item_effect_dl_8E0,
    NULL,
};

void *g_ene_common_models_2[] = { NULL };

void *g_ene_common_models_3[] = { NULL };

void *g_ene_common_models_4[] = { NULL };

void *g_ene_common_models_5[] = { NULL };

void *g_ene_common_models_6[] = { NULL };

void *g_ene_common_models_7[] = { NULL };

void *g_ene_common_models_8[] = { NULL };

void *g_ene_common_models_9[] = { NULL };

void *g_ene_common_models_10[] = { NULL };

void *g_ene_common_models_11[] = { NULL };

void *g_ene_common_models_12[] = { NULL };

void *g_ene_common_models_13[] = { NULL };

void *g_ene_common_models_14[] = { NULL };

void *g_ene_common_models_15[] = { NULL };

void *g_ene_common_models_16[] = { NULL };

void *g_ene_common_models_17[] = { NULL };

void *g_ene_common_models_18[] = { NULL };

void *g_ene_common_models_19[] = { NULL };

void *g_ene_common_models_20[] = { NULL };

void *g_ene_common_models_21[] = { NULL };

void *g_ene_common_models_22[] = { NULL };

void *g_ene_common_models_23[] = { NULL };

void *g_ene_common_models_24[] = { NULL };

void *g_ene_common_models_25[] = { NULL };

void *g_ene_common_models_26[] = { NULL };

void *g_ene_common_models_27[] = { NULL };

void *g_ene_common_models_28[] = { NULL };

void *g_ene_common_models_29[] = { NULL };

void *g_ene_common_models_30[] = { NULL };

void *g_ene_common_models_31[] = { NULL };

void *g_ene_common_models_32[] = { NULL };

void *g_ene_common_models_33[] = { NULL };

void *g_ene_common_models_34[] = { NULL };

void *g_ene_common_models_35[] = { NULL };

void *g_ene_common_models_36[] = { NULL };

void *g_ene_common_models_37[] = { NULL };

void *g_ene_common_models_38[] = { NULL };

void *g_ene_common_models_39[] = { NULL };

void *g_ene_common_models_40[] = { NULL };

void *g_ene_common_models_41[] = { NULL };

void *g_ene_common_models_42[] = { NULL };

void *g_ene_common_models_43[] = { NULL };

void *g_ene_common_models_44[] = { NULL };

void *g_ene_common_models_45[] = { NULL };

void *g_ene_common_models_46[] = { NULL };

void *g_ene_common_models_47[] = { NULL };

void *g_ene_common_models_121[] = { g_tegata_dl_1D8, NULL };

void *g_ene_common_models_126[] = {
    g_bakuhatu_dl_100,
    g_bakuhatu_dl_2C0,
    g_bakuhatu_dl_500,
    g_bakuhatu_dl_610,
    g_bakuhatu_dl_6F0,
    g_bakuhatu_dl_7D0,
    g_bakuhatu_dl_8B0,
    g_bakuhatu_dl_990,
    g_bakuhatu_dl_B60,
    g_bakuhatu_dl_DA0,
    NULL,
};

void *g_ene_common_models_133[] = { g_dango2_dl_40, NULL };

void *g_ene_common_models_134[] = { g_korezou_dl_40, NULL };

void *g_ene_common_models_135[] = { g_yajirushi_dl_40, NULL };

void *g_ene_common_models_139[] = { g_signboard_dl_250, g_signboard_dl_550, NULL };

void *g_ene_common_models_145[] = { g_ooiri_dl_B8, NULL };

void *g_ene_common_models_202[] = { g_daibutu_hand_dl_FD8, NULL };

void *g_ene_common_models_203[] = {
    g_yuurei_anim_1260,
    g_yuurei_anim_1994,
    g_yuurei_anim_2084,
    g_yuurei_anim_3218,
    g_yuurei_anim_3264,
    g_yuurei_anim_32A4,
    g_yuurei_dl_8EE0,
    g_yuurei_dl_90E0,
    NULL,
};

void *g_ene_common_models_204[] = {
    g_daruma_anim_8E0,
    g_daruma_hit_5778,
    g_daruma_anim_10A0,
    g_daruma_hit_5F0C,
    g_daruma_anim_161C,
    g_daruma_hit_6434,
    g_daruma_anim_1EC4,
    g_daruma_hit_6BAC,
    g_daruma_anim_26C4,
    g_daruma_hit_7408,
    g_daruma_anim_3050,
    g_daruma_hit_8104,
    g_daruma_anim_37C8,
    g_daruma_hit_886C,
    g_daruma_anim_3E04,
    g_daruma_hit_8E98,
    g_daruma_anim_45B8,
    g_daruma_hit_9788,
    g_daruma_anim_4DD4,
    g_daruma_hit_A318,
    g_daruma_dl_FD60,
    g_daruma_dl_FE30,
    NULL,
};

void *g_ene_common_models_250[] = { g_syansyan_anim_3E4, g_syansyan_anim_51C, NULL };

void *g_ene_common_models_251[] = {
    g_otukitai_anim_420,
    g_otukitai_anim_4F4,
    g_otukitai_anim_770,
    g_otukitai_dl_23F8,
    g_otukitai_dl_2E48,
    g_otukitai_dl_3818,
    NULL,
};

void *g_ene_common_models_253[] = {
    g_otukitai_present_anim_57C,
    g_otukitai_present_anim_7B8,
    g_otukitai_present_anim_8F4,
    g_otukitai_present_anim_BA8,
    g_otukitai_present_dl_3C28,
    g_otukitai_present_dl_48B8,
    g_otukitai_present_dl_5228,
    NULL,
};

void *g_ene_common_models_255[] = {
    g_hanataba_otukitai_anim_528,
    g_hanataba_otukitai_anim_9E4,
    g_hanataba_otukitai_anim_AD8,
    g_hanataba_otukitai_anim_DD0,
    g_hanataba_otukitai_dl_33E0,
    g_hanataba_otukitai_dl_3EF8,
    g_hanataba_otukitai_dl_4848,
    NULL,
};

void *g_ene_common_models_256[] = {
    g_otukitai_jump_anim_438,
    g_otukitai_jump_anim_708,
    g_otukitai_jump_anim_7E4,
    g_otukitai_jump_anim_A44,
    g_otukitai_jump_dl_26B8,
    g_otukitai_jump_dl_30A8,
    g_otukitai_jump_dl_3A18,
    NULL,
};

void *g_ene_common_models_258[] = {
    g_syaku_anim_708,
    g_syaku_anim_E00,
    g_syaku_hit_1004,
    g_syaku_hit_12E4,
    NULL,
};

void *g_ene_common_models_259[] = {
    g_kakasi_anim_210,
    g_kakasi_anim_438,
    g_kakasi_dl_1B88,
    g_kakasi_dl_2620,
    NULL,
};

void *g_ene_common_models_260[] = {
    g_danser_legs_anim_3E4,
    g_danser_legs_anim_988,
    g_danser_legs_dl_1BD0,
    g_danser_legs_dl_2730,
    NULL,
};

void *g_ene_common_models_261[] = { g_burikin_anim_10C, NULL };

void *g_ene_common_models_262[] = {
    g_hikeshi_anim_1044,
    g_hikeshi_dl_4EE0,
    g_hikeshi_dl_5CE0,
    g_hikeshi_dl_66F8,
    NULL,
};

void *g_ene_common_models_263[] = { g_kadomatu_anim_BC, g_kadomatu_dl_1A08, g_kadomatu_dl_2110, NULL };

void *g_ene_common_models_268[] = {
    g_wagashi_anim_9C8,
    g_wagashi_hit_2A40,
    g_wagashi_anim_1454,
    g_wagashi_hit_2ED4,
    g_wagashi_anim_1F60,
    g_wagashi_hit_3440,
    g_wagashi_anim_2724,
    g_wagashi_hit_347C,
    g_wagashi_dl_7A58,
    g_wagashi_dl_8FA8,
    NULL,
};

void *g_ene_common_models_269[] = { g_d_kte_b_bomb_dl_200, NULL };

void *g_ene_common_models_270[] = { g_d_kte_c_shadow_dl_AA0, NULL };

void *g_ene_common_models_300[] = { g_kubideko_anim_17C, g_kubideko_anim_46C, NULL };

void *g_ene_common_models_301[] = { g_sisigasira_anim_130, g_sisigasira_dl_1BD8, g_sisigasira_dl_2588, NULL };

void *g_ene_common_models_302[] = { g_tatunootosigo_anim_294, g_tatunootosigo_anim_6C0, g_tatunootosigo_anim_7DC, NULL };

void *g_ene_common_models_303[] = { g_d_uni_anim_9F8, NULL };

void *g_ene_common_models_304[] = {
    g_sikaodori_anim_448,
    g_sikaodori_anim_790,
    g_sikaodori_anim_894,
    g_sikaodori_dl_2338,
    g_sikaodori_dl_3000,
    NULL,
};

void *g_ene_common_models_305[] = { g_hanafuda_anim_30C, NULL };

void *g_ene_common_models_306[] = { g_daruma_san_anim_88, g_daruma_san_dl_1468, g_daruma_san_dl_1B98, NULL };

void *g_ene_common_models_307[] = { g_oba_anim_10F4, NULL };

void *g_ene_common_models_308[] = { g_sansyoku_dango_anim_40C, g_sansyoku_dango_hit_44C, NULL };

void *g_ene_common_models_309[] = { NULL };

void *g_ene_common_models_310[] = { g_syouyu_uo_anim_90, g_syouyu_uo_anim_188, NULL };

void *g_ene_common_models_311[] = {
    g_jtoro_anim_118,
    g_jtoro_anim_324,
    g_jtoro_anim_438,
    g_jtoro_dl_14B0,
    g_jtoro_dl_1D68,
    NULL,
};

void *g_ene_common_models_312[] = {
    g_jgyoku_anim_130,
    g_jgyoku_anim_3B8,
    g_jgyoku_anim_4E4,
    g_jgyoku_dl_1830,
    g_jgyoku_dl_24B0,
    NULL,
};

void *g_ene_common_models_313[] = {
    g_jebi_anim_150,
    g_jebi_anim_350,
    g_jebi_anim_494,
    g_jebi_dl_1788,
    g_jebi_dl_20C0,
    NULL,
};

void *g_ene_common_models_314[] = {
    g_sensha_anim_214,
    g_sensha_dl_2048,
    g_sensha_dl_2208,
    g_sensha_dl_2BD0,
    g_sensha_dl_36D0,
    NULL,
};

void *g_ene_common_models_316[] = {
    g_kani_anim_9AC,
    g_kani_hit_25D8,
    g_kani_anim_1B8C,
    g_kani_hit_2A38,
    g_kani_anim_2404,
    g_kani_hit_2A88,
    g_kani_dl_5C68,
    g_kani_dl_6FE8,
    NULL,
};

void *g_ene_common_models_317[] = {
    g_yoroi_anim_688,
    g_yoroi_hit_2560,
    g_yoroi_anim_162C,
    g_yoroi_hit_3244,
    g_yoroi_anim_20D8,
    g_yoroi_hit_396C,
    g_yoroi_dl_7F58,
    g_yoroi_dl_9098,
    NULL,
};

void *g_ene_common_models_318[] = {
    g_musical_anim_3C8,
    g_musical_dl_2BB0,
    g_musical_dl_34B0,
    g_musical_dl_44D0,
    g_musical_dl_4A08,
    NULL,
};

void *g_ene_common_models_319[] = {
    g_hannya_anim_5EC,
    g_hannya_anim_A94,
    g_hannya_anim_E3C,
    g_hannya_anim_1320,
    g_hannya_dl_39D0,
    g_hannya_dl_42B8,
    g_hannya_dl_5398,
    g_hannya_dl_5BA8,
    NULL,
};

void *g_ene_common_models_320[] = {
    g_kabukimono_anim_338,
    g_kabukimono_anim_754,
    g_kabukimono_dl_1BC8,
    g_kabukimono_dl_26A0,
    NULL,
};

void *g_ene_common_models_321[] = {
    g_tenjou_ninja_anim_5B4,
    g_tenjou_ninja_anim_9B0,
    g_tenjou_ninja_dl_2020,
    g_tenjou_ninja_dl_2B10,
    g_tenjou_ninja_dl_30A8,
    g_tenjou_ninja_dl_3480,
    g_tenjou_ninja_dl_3AF0,
    NULL,
};

void *g_ene_common_models_322[] = { g_oyakata_anim_1C4, g_oyakata_anim_4FC, g_oyakata_anim_6B0, NULL };

void *g_ene_common_models_323[] = { g_bamboo_mask_anim_114, NULL };

void *g_ene_common_models_324[] = {
    g_takosanba_anim_1FC,
    g_takosanba_anim_68C,
    g_takosanba_anim_9C0,
    g_takosanba_dl_2130,
    g_takosanba_dl_2730,
    NULL,
};

void *g_ene_common_models_325[] = { g_sumotako_anim_1A8, g_sumotako_dl_1BD8, g_sumotako_dl_2368, NULL };

void *g_ene_common_models_327[] = {
    g_turu_bomber_anim_550,
    g_turu_bomber_anim_A48,
    g_turu_bomber_anim_C08,
    g_turu_bomber_anim_10A4,
    g_turu_bomber_anim_10FC,
    g_turu_bomber_dl_27C0,
    g_turu_bomber_dl_30C0,
    NULL,
};

void *g_ene_common_models_328[] = { g_take_hebi_anim_264, g_take_hebi_hit_374, NULL };

void *g_ene_common_models_400[] = { g_tatami_dl_198, g_tatami_dl_408, g_tatami_dl_678, NULL };

void *g_ene_common_models_401[] = { g_rolling_rock_anim_44, NULL };

void *g_ene_common_models_402[] = { g_tubo_dl_178, NULL };

void *g_ene_common_models_403[] = { g_kagi_dl_2D8, g_kagi_dl_708, g_kagi_dl_D40, NULL };

void *g_ene_common_models_404[] = {
    g_zyoumae_dl_6B0,
    g_zyoumae_dl_A40,
    g_zyoumae_dl_12B0,
    g_zyoumae_dl_1D48,
    NULL,
};

void *g_ene_common_models_405[] = { g_taimatu_dl, NULL };

void *g_ene_common_models_406[] = { g_manji_block_dl_198, NULL };

void *g_ene_common_models_407[] = { g_hanging_ceiling_anim_64, g_hanging_ceiling_hit_14C, NULL };

void *g_ene_common_models_408[] = { g_toge_anim_1AC, g_toge_hit_278, NULL };

void *g_ene_common_models_409[] = { g_bomb_anim_34, NULL };

void *g_ene_common_models_411[] = { g_wave5_anim_1C, g_wave5_hit_48, NULL };

void *g_ene_common_models_413[] = { g_blade_anim_1C, g_blade_hit_1D8, NULL };

void *g_ene_common_models_414[] = { g_sensu_dl_138, NULL };

void *g_ene_common_models_416[] = { g_zabuton_dl_B8, NULL };

void *g_ene_common_models_417[] = { g_drum_dl_250, NULL };

void *g_ene_common_models_418[] = { g_mirror_dl_F0, NULL };

void *g_ene_common_models_419[] = { g_belcon5_dl_98, g_belcon5_dl_158, g_belcon5_dl_218, NULL };

void *g_ene_common_models_420[] = {
    g_cyoutin_anim_58,
    g_cyoutin_hit_1B4,
    g_cyoutin_anim_EC,
    g_cyoutin_anim_168,
    g_cyoutin_hit_398,
    NULL,
};

void *g_ene_common_models_422[] = { g_kitune_omen_dl_218, NULL };

void *g_ene_common_models_425[] = { g_fall_bomb_dl_198, NULL };

void *g_ene_common_models_426[] = { g_skipping_anim_64, g_skipping_hit_F0, NULL };

void *g_ene_common_models_427[] = { g_toge_chain_anim_29C, g_toge_chain_hit_480, NULL };

void *g_ene_common_models_428[] = { g_oyakata_bomb_dl_40, NULL };

void *g_ene_common_models_429[] = { g_oyakata_manjuu_dl_40, NULL };

void *g_ene_common_models_430[] = { g_oyakata_door_dl_380, NULL };

void *g_ene_common_models_431[] = { g_monoshiri_anim_AC, g_monoshiri_dl_1A88, NULL };

void *g_ene_common_models_432[] = {
    g_ryu_anim_4CC,
    g_ryu_anim_B0C,
    g_ryu_anim_D68,
    g_ryu_dl_D6A8,
    g_ryu_dl_DBB8,
    g_ryu_dl_E158,
    g_ryu_dl_E6D8,
    g_ryu_dl_EA28,
    g_ryu_dl_EB98,
    g_ryu_anim_E64,
    NULL,
};

void *g_ene_common_models_433[] = { g_mizuya_shadow_anim_DC, NULL };

void *g_ene_common_models_434[] = { g_shugyo3_asiba_dl_140, g_shugyo3_asiba_dl_530, NULL };

void *g_ene_common_models_441[] = {
    g_ufo_game_dl_1460,
    g_ufo_game_anim_B8,
    g_ufo_game_anim_18C,
    g_ufo_game_dl_15E0,
    g_ufo_game_dl_17E0,
    g_ufo_game_dl_18C0,
    g_ufo_game_dl_1AB0,
    NULL,
};

void *g_ene_common_models_442[] = { g_ufo_power_dl_2E0, g_ufo_power_dl_760, NULL };

void *g_ene_common_models_443[] = { g_ufo_panel_dl_200, g_ufo_panel_dl_510, g_ufo_panel_dl_AA0, NULL };

void *g_ene_common_models_444[] = {
    g_egoe_angry_dl_770,
    g_egoe_angry_dl_1190,
    g_egoe_angry_dl_1590,
    g_egoe_angry_dl_16A0,
    NULL,
};

void *g_ene_common_models_446[] = { g_birriyard_ball_anim_4C, g_birriyard_ball_anim_AC, g_birriyard_ball_anim_100, NULL };

void *g_ene_common_models_448[] = {
    g_benkei_anim_2FC,
    g_benkei_anim_7CC,
    g_benkei_anim_B70,
    g_benkei_anim_1474,
    g_benkei_anim_1B5C,
    g_benkei_anim_1F58,
    g_benkei_anim_23B4,
    NULL,
};

void *g_ene_common_models_449[] = { g_ufo_seed_dl_4430, g_ufo_seed_anim_23C, g_ufo_seed_anim_45C, NULL };

void *g_ene_common_models_451[] = { g_koro_anim_4C, NULL };

void *g_ene_common_models_500[] = { g_wood_asiba_dl_180, NULL };

void *g_ene_common_models_503[] = { g_kabutogani_dl, NULL };

void *g_ene_common_models_504[] = { g_log_asiba_dl_180, g_log_asiba_dl_460, NULL };

void *g_ene_common_models_505[] = { g_st3_asiba_dl_4C0, g_st3_asiba_dl_770, g_st3_asiba_anim_34, g_st3_asiba_hit_C0, NULL };

void *g_ene_common_models_507[] = {
    g_asiba5_dl_1B0,
    g_asiba5_dl_470,
    g_asiba5_dl_700,
    g_asiba5_dl_A00,
    g_asiba5_dl_C78,
    g_asiba5_dl_F10,
    NULL,
};

void *g_ene_common_models_508[] = {
    g_lift_dl_C70,
    g_lift_dl_1CA0,
    g_lift_dl_2108,
    g_lift_dl_30D0,
    NULL,
};

void *g_ene_common_models_509[] = { g_syougi_dl_1C0, g_syougi_dl_4A0, g_syougi_dl_7B0, NULL };

void *g_ene_common_models_550[] = { g_switch_anim_4C, g_switch_anim_AC, g_switch_anim_10C, NULL };

void *g_ene_common_models_570[] = {
    g_husuma_dl_D70,
    g_husuma_dl_1030,
    g_husuma_anim_54,
    g_husuma_anim_B4,
    NULL,
};

void *g_ene_common_models_572[] = {
    g_normal_tobira_dl_C28,
    g_normal_tobira_dl_E98,
    g_normal_tobira_anim_54,
    g_normal_tobira_dl_1108,
    g_normal_tobira_dl_1378,
    g_normal_tobira_anim_B8,
    NULL,
};

void *g_ene_common_models_575[] = {
    g_tobira5_dl_2200,
    g_tobira5_anim_38,
    g_tobira5_dl_24E0,
    g_tobira5_dl_27C0,
    g_tobira5_anim_A4,
    g_tobira5_dl_2AA0,
    g_tobira5_dl_2D80,
    g_tobira5_anim_108,
    g_tobira5_dl_3060,
    g_tobira5_dl_3340,
    g_tobira5_anim_178,
    g_tobira5_dl_3508,
    g_tobira5_dl_3658,
    g_tobira5_anim_214,
    g_tobira5_anim_274,
    NULL,
};

void *g_ene_common_models_576[] = {
    g_edo_tobira_anim_58,
    g_edo_tobira_dl_618,
    g_edo_tobira_dl_758,
    g_edo_tobira_anim_8C,
    g_edo_tobira_anim_BC,
    NULL,
};

void *g_ene_common_models_578[] = {
    g_door_dotyu_anim_74,
    g_door_dotyu_anim_E8,
    g_door_dotyu_anim_168,
    g_door_dotyu_anim_1E8,
    g_door_dotyu_anim_268,
    g_door_dotyu_anim_2C0,
    g_door_dotyu_anim_338,
    g_door_dotyu_anim_3A0,
    g_door_dotyu_anim_424,
    NULL,
};

void *g_ene_common_models_579[] = { g_carry_box_dl_180, NULL };

void *g_ene_common_models_581[] = { g_iron_box_dl_180, NULL };

void *g_ene_common_models_583[] = { g_wave_510_anim, NULL };

void *g_ene_common_models_589[] = {
    g_ooedo_tobira_anim_38,
    g_ooedo_tobira_anim_88,
    g_ooedo_tobira_anim_D8,
    g_ooedo_tobira_dl_E48,
    g_ooedo_tobira_anim_128,
    g_ooedo_tobira_anim_198,
    g_ooedo_tobira_anim_200,
    g_ooedo_tobira_anim_260,
    g_ooedo_tobira_anim_2A8,
    NULL,
};

void *g_ene_common_models_590[] = { g_kyushu_bridge_anim_1F4, g_kyushu_bridge_dl_48C8, g_kyushu_bridge_dl_6310, NULL };

void *g_ene_common_models_591[] = {
    g_vram_stone_dl_198,
    g_vram_stone_dl_5F0,
    g_vram_stone_dl_8C8,
    g_vram_stone_dl_BD8,
    g_vram_stone_dl_1690,
    NULL,
};

void *g_ene_common_models_592[] = { g_vram_telepo_dl_488, g_vram_telepo_dl_EA0, NULL };

void *g_ene_common_models_598[] = { g_tennai_tobira_anim_38, g_tennai_tobira_anim_88, NULL };

void *g_ene_common_models_600[] = { g_water_300_dl_40, NULL };

void *g_ene_common_models_601[] = { g_water_300_2_dl_120, NULL };

void *g_ene_common_models_602[] = { g_water_304_dl_40, NULL };

void *g_ene_common_models_603[] = { g_water_304_2_dl_40, NULL };

void *g_ene_common_models_604[] = { g_water_307_dl_30, NULL };

void *g_ene_common_models_605[] = { g_water_309_dl_40, NULL };

void *g_ene_common_models_606[] = { g_water_312_dl_40, NULL };

void *g_ene_common_models_607[] = { g_water_314_dl_40, NULL };

void *g_ene_common_models_608[] = { g_water_315_dl_40, NULL };

void *g_ene_common_models_609[] = { g_water_323_dl_40, NULL };

void *g_ene_common_models_610[] = { g_water_unused_dl_40, NULL };

void *g_ene_common_models_611[] = { g_water_329_dl_40, NULL };

void *g_ene_common_models_612[] = { g_water_330_dl_40, NULL };

void *g_ene_common_models_613[] = { g_water_333_dl_40, NULL };

void *g_ene_common_models_615[] = { g_water_335_dl_40, NULL };

void *g_ene_common_models_616[] = { g_water_338_dl_C0, NULL };

void *g_ene_common_models_617[] = { g_water_338_2_dl_60, NULL };

void *g_ene_common_models_618[] = { g_water_338_3_dl_40, NULL };

void *g_ene_common_models_619[] = { g_water_339_dl_40, NULL };

void *g_ene_common_models_620[] = { g_water_350_dl_60, NULL };

void *g_ene_common_models_621[] = { g_water_353_dl_40, NULL };

void *g_ene_common_models_622[] = { g_water_354_dl_40, NULL };

void *g_ene_common_models_623[] = { g_water_356_dl_40, NULL };

void *g_ene_common_models_624[] = { g_water_360_dl_40, NULL };

void *g_ene_common_models_625[] = { g_water_322_dl_40, NULL };

void *g_ene_common_models_626[] = { g_water_363_dl_40, NULL };

void *g_ene_common_models_627[] = { g_water_365_dl_40, NULL };

void *g_ene_common_models_628[] = { g_water_366_dl_40, NULL };

void *g_ene_common_models_629[] = { g_water_369_dl_40, NULL };

void *g_ene_common_models_630[] = { g_water_370_dl_140, NULL };

void *g_ene_common_models_631[] = { g_water_371_dl_80, NULL };

void *g_ene_common_models_632[] = { g_waterfall_340_dl_A0, NULL };

void *g_ene_common_models_633[] = { g_water_340_dl_40, NULL };

void *g_ene_common_models_635[] = { g_water_9_dl_40, NULL };

void *g_ene_common_models_636[] = { g_water_9_2_dl_40, NULL };

void *g_ene_common_models_637[] = { g_water_338_4_dl_40, NULL };

void *g_ene_common_models_639[] = { g_water_97_dl_40, NULL };

void *g_ene_common_models_640[] = { g_water_98_dl_40, NULL };

void *g_ene_common_models_641[] = { g_water_105_dl_60, NULL };

void *g_ene_common_models_642[] = { g_water_112_dl_40, NULL };

void *g_ene_common_models_643[] = { g_water_111_dl_40, NULL };

void *g_ene_common_models_644[] = { g_water_111_2_dl_A0, NULL };

void *g_ene_common_models_645[] = { g_water_378_dl_A0, NULL };

void *g_ene_common_models_646[] = { g_water_381_dl_40, NULL };

void *g_ene_common_models_649[] = { g_water_ring_dl_40, NULL };

void *g_ene_common_models_650[] = { g_sakura_anim_164, NULL };

void *g_ene_common_models_652[] = { g_snow_anim_118, g_snow_dl_6B0, NULL };

void *g_ene_common_models_654[] = { g_water_341_dl_40, NULL };

void *g_ene_common_models_655[] = { g_ushiwaka_anim_36C, g_ushiwaka_anim_914, g_ushiwaka_anim_BF4, NULL };

void *g_ene_common_models_658[] = { g_water_95_dl_40, NULL };

void *g_ene_common_models_659[] = { g_water_95_2_dl_80, NULL };

void *g_ene_common_models_660[] = { g_water_100_dl_40, NULL };

void *g_ene_common_models_661[] = { g_water_110_dl_40, NULL };

void *g_ene_common_models_662[] = { g_water_110_2_dl_80, NULL };

void *g_ene_common_models_663[] = { g_water_51_dl_40, NULL };

void *g_ene_common_models_664[] = { g_water_52_dl_40, NULL };

void *g_ene_common_models_665[] = { g_water_54_dl_40, NULL };

void *g_ene_common_models_666[] = { g_water_57_dl_40, NULL };

void *g_ene_common_models_667[] = { g_water_59_dl_40, NULL };

void *g_ene_common_models_668[] = { g_water_62_dl_40, NULL };

void *g_ene_common_models_669[] = { g_water_58_dl_40, NULL };

void *g_ene_common_models_670[] = { g_water_48_dl_3E0, NULL };

void *g_ene_common_models_671[] = { g_water_63_dl_40, NULL };

void *g_ene_common_models_673[] = { g_water_182_dl_70, NULL };

void *g_ene_common_models_674[] = { g_water_170_dl_40, NULL };

void *g_ene_common_models_675[] = { g_water_179_dl_40, NULL };

void *g_ene_common_models_676[] = { g_water_12_dl_40, NULL };

void *g_ene_common_models_677[] = { g_water_145_dl_40, NULL };

void *g_ene_common_models_678[] = { g_water_131_dl_40, NULL };

void *g_ene_common_models_679[] = { g_water_134_dl_40, NULL };

void *g_ene_common_models_680[] = { g_water_148_dl_40, NULL };

void *g_ene_common_models_681[] = { g_water_145_2_dl_40, NULL };

void *g_ene_common_models_682[] = { g_soup_152_dl_80, NULL };

void *g_ene_common_models_683[] = { g_water_153_dl_40, NULL };

void *g_ene_common_models_684[] = { g_soup_145_dl_80, NULL };

void *g_ene_common_models_685[] = { g_soup_136_dl_40, NULL };

void *g_ene_common_models_686[] = { g_soup_135_dl_40, NULL };

void *g_ene_common_models_687[] = { g_water_unused_2_dl_40, NULL };

void *g_ene_common_models_688[] = { g_water_67_dl_40, NULL };

void *g_ene_common_models_689[] = { g_water_70_dl_40, NULL };

void *g_ene_common_models_690[] = { g_water_137_dl_40, NULL };

void *g_ene_common_models_691[] = { g_water_313_dl_290, NULL };

void *g_ene_common_models_692[] = { g_water_334_dl_1C0, NULL };

void *g_ene_common_models_693[] = { g_water_73_dl_80, NULL };

void *g_ene_common_models_701[] = { g_dog_anim_754, g_dog_anim_E28, g_dog_anim_15BC, NULL };

void *g_ene_common_models_702[] = { g_townsfolk_old_man_anim_534, g_townsfolk_old_man_anim_960, g_townsfolk_old_man_anim_F80, NULL };

void *g_ene_common_models_703[] = { g_townsfolk_boy_anim_5B4, g_townsfolk_boy_anim_A68, NULL };

void *g_ene_common_models_704[] = { g_townsfolk_purple_woman_anim_3DC, g_townsfolk_purple_woman_anim_780, NULL };

void *g_ene_common_models_705[] = { g_townsfolk_girl_anim_380, g_townsfolk_girl_anim_680, NULL };

void *g_ene_common_models_706[] = { g_townsfolk_brown_man_anim_554, g_townsfolk_brown_man_anim_9B4, NULL };

void *g_ene_common_models_708[] = { g_suri_anim_574, g_suri_anim_AF4, g_suri_dl_1DD0, NULL };

void *g_ene_common_models_709[] = { g_townsfolk_hiker_anim_4E0, g_townsfolk_hiker_anim_8DC, NULL };

void *g_ene_common_models_710[] = { g_townsfolk_middle_aged_man_anim_3F4, g_townsfolk_middle_aged_man_anim_680, NULL };

void *g_ene_common_models_711[] = { g_townsfolk_blue_man_anim_5B0, g_townsfolk_blue_man_anim_B08, NULL };

void *g_ene_common_models_712[] = { g_townsfolk_red_woman_anim_3EC, g_townsfolk_red_woman_anim_7C4, NULL };

void *g_ene_common_models_713[] = { g_townsfolk_running_man_anim_5B4, g_townsfolk_running_man_anim_A54, NULL };

void *g_ene_common_models_714[] = { g_townsfolk_farmer_anim_514, g_townsfolk_farmer_anim_964, NULL };

void *g_ene_common_models_715[] = {
    g_townsfolk_ronin_anim_4A4,
    g_townsfolk_ronin_anim_7F4,
    g_townsfolk_ronin_anim_BEC,
    g_townsfolk_ronin_anim_1144,
    NULL,
};

void *g_ene_common_models_716[] = { g_townsfolk_guard_anim_61C, g_townsfolk_guard_anim_B90, g_townsfolk_guard_anim_11F0, NULL };

void *g_ene_common_models_717[] = { g_townsfolk_lantern_guard_anim_608, NULL };

void *g_ene_common_models_718[] = { g_townsfolk_young_woman_anim_3F8, g_townsfolk_young_woman_anim_814, NULL };

void *g_ene_common_models_721[] = { g_tonosama_anim_220, g_tonosama_anim_56C, g_tonosama_anim_7AC, NULL };

void *g_ene_common_models_722[] = { g_yukihime_anim_270, NULL };

void *g_ene_common_models_726[] = {
    g_yae_demo_anim_CFC,
    g_yae_demo_anim_1090,
    g_yae_demo_anim_1708,
    g_yae_demo_anim_2258,
    g_yae_demo_anim_2768,
    g_yae_demo_anim_2B80,
    g_yae_demo_anim_31DC,
    g_yae_demo_anim_3B8C,
    g_yae_demo_anim_4038,
    g_yae_demo_anim_5470,
    g_yae_demo_anim_5980,
    g_yae_demo_anim_6310,
    g_yae_demo_anim_7238,
    g_yae_demo_anim_7434,
    g_yae_demo_dl_D6D0,
    NULL,
};

void *g_ene_common_models_730[] = {
    g_ebisumaru_demo_anim_4B4,
    g_ebisumaru_demo_anim_834,
    g_ebisumaru_demo_anim_B84,
    g_ebisumaru_demo_anim_1200,
    g_ebisumaru_demo_anim_1660,
    g_ebisumaru_demo_anim_1D88,
    g_ebisumaru_demo_anim_2C30,
    g_ebisumaru_demo_anim_2FF8,
    g_ebisumaru_demo_anim_32FC,
    g_ebisumaru_demo_anim_37C8,
    g_ebisumaru_demo_anim_3DA0,
    g_ebisumaru_demo_anim_463C,
    g_ebisumaru_demo_anim_4D28,
    g_ebisumaru_demo_anim_4EAC,
    g_ebisumaru_demo_dl_B578,
    NULL,
};

void *g_ene_common_models_731[] = {
    g_goemon_demo_anim_58C,
    g_goemon_demo_anim_BDC,
    g_goemon_demo_anim_1338,
    g_goemon_demo_anim_17A8,
    g_goemon_demo_anim_272C,
    g_goemon_demo_anim_2894,
    g_goemon_demo_anim_2EE8,
    g_goemon_demo_anim_32E0,
    g_goemon_demo_anim_3918,
    g_goemon_demo_anim_4178,
    g_goemon_demo_anim_4E48,
    NULL,
};

void *g_ene_common_models_751[] = {
    g_dango_plate_anim_AC,
    g_dango_plate_dl_3240,
    g_dango_plate_dl_3880,
    g_dango_plate_dl_3EC0,
    g_dango_plate_dl_46B0,
    g_dango_plate_dl_4C70,
    g_dango_plate_dl_5A00,
    g_dango_plate_dl_65F0,
    g_dango_plate_anim_19C,
    g_dango_plate_anim_1FC,
    g_dango_plate_anim_28C,
    g_dango_plate_dl_7A60,
    g_dango_plate_dl_8540,
    g_dango_plate_dl_8B70,
    g_dango_plate_dl_8ED0,
    g_dango_plate_dl_90B0,
    g_dango_plate_dl_93B0,
    NULL,
};

void *g_ene_common_models_752[] = { g_dango_glow_dl_40, NULL };

void *g_ene_common_models_753[] = { g_shop_yorozuya_table_dl_180, NULL };

void *g_ene_common_models_754[] = { g_shop_part_oyaji_dl_180, NULL };

void *g_ene_common_models_755[] = { g_shop_restaurant_table_dl_180, NULL };

void *g_ene_common_models_756[] = {
    g_inn_sleep_anim_E4,
    g_inn_sleep_anim_330,
    g_inn_sleep_anim_49C,
    g_inn_sleep_anim_5A8,
    g_inn_sleep_anim_6A4,
    g_inn_sleep_anim_8B8,
    g_inn_sleep_anim_A2C,
    g_inn_sleep_anim_B38,
    g_inn_sleep_anim_CBC,
    g_inn_sleep_anim_EC0,
    g_inn_sleep_anim_109C,
    g_inn_sleep_anim_11C8,
    NULL,
};

void *g_ene_common_models_757[] = { g_shop_uranai_dancer_anim_1260, g_shop_uranai_dancer_anim_24D4, NULL };

void *g_ene_common_models_758[] = { g_shop_restaurant_anim_78, NULL };

void *g_ene_common_models_759[] = { g_shop_tourism_woman_anim_1B8, NULL };

void *g_ene_common_models_760[] = { g_shop_drunk_anim, NULL };

void *g_ene_common_models_761[] = { g_shop_sleeping_woman_anim_10C, NULL };

void *g_ene_common_models_762[] = { g_shop_kneeling_woman_anim_178, NULL };

void *g_ene_common_models_763[] = { g_shop_fan_woman_anim_21C, NULL };

void *g_ene_common_models_764[] = { g_shop_yorozuya_anim_B4, NULL };

void *g_ene_common_models_765[] = { g_shop_old_woman_anim_1CC, NULL };

void *g_ene_common_models_766[] = { g_tensouki_receptionist_anim_100, NULL };

void *g_ene_common_models_767[] = { g_shop_blue_kimono_man_anim_228, NULL };

void *g_ene_common_models_768[] = { g_shop_priest_anim_14C, NULL };

void *g_ene_common_models_769[] = { g_shop_hostess_anim_11C, NULL };

void *g_ene_common_models_770[] = { g_yadoya_oyaji_anim_CC, NULL };

void *g_ene_common_models_771[] = { g_shop_idle_anim_98, NULL };

void *g_ene_common_models_772[] = { g_shop_guard_anim_168, NULL };

void *g_ene_common_models_773[] = { g_shop_mokubei_anim_E4, NULL };

void *g_ene_common_models_774[] = { g_shop_uranai_anim_384, NULL };

void *g_ene_common_models_775[] = { g_shop_gym_trainer_anim_12C, NULL };

void *g_ene_common_models_778[] = { g_tensouki_anim_290, NULL };

void *g_ene_common_models_780[] = { g_shop_part_6_dl_180, NULL };

void *g_ene_common_models_781[] = { g_tensouki_block_dl_180, NULL };

void *g_ene_common_models_782[] = { g_shop_signboard_dl_180, NULL };

void *g_ene_common_models_783[] = { g_danshin_anim_51C, g_danshin_anim_D20, g_danshin_anim_1584, NULL };

void *g_ene_common_models_784[] = {
    g_ranko_anim_264,
    g_ranko_anim_4F4,
    g_ranko_anim_748,
    g_ranko_anim_A00,
    g_ranko_anim_D6C,
    g_ranko_anim_1064,
    NULL,
};

void *g_ene_common_models_785[] = { g_edo_tobira_wall_dl_180, NULL };

void *g_ene_common_models_786[] = { g_show_atari_dl_180, NULL };

void *g_ene_common_models_788[] = {
    g_shop_basket_dl_5B0,
    g_shop_basket_dl_1350,
    g_shop_basket_dl_2480,
    g_shop_basket_dl_2FC0,
    g_shop_basket_dl_3C00,
    g_shop_basket_dl_4B30,
    g_shop_basket_dl_56D0,
    g_shop_basket_dl_5FE0,
    g_shop_basket_dl_6740,
    NULL,
};

void *g_ene_common_models_789[] = {
    g_kihachi_anim_3D4,
    g_kihachi_anim_790,
    g_kihachi_anim_CB4,
    g_kihachi_anim_1134,
    NULL,
};

void *g_ene_common_models_791[] = {
    g_debris_dl_2B50,
    g_debris_anim_1D0,
    g_debris_anim_3B0,
    g_debris_anim_574,
    g_debris_anim_74C,
    NULL,
};

void *g_ene_common_models_792[] = {
    g_baron_anim_2A4,
    g_baron_anim_6A8,
    g_baron_anim_FB0,
    g_baron_anim_187C,
    g_baron_anim_1A88,
    NULL,
};

void *g_ene_common_models_794[] = { NULL };

void *g_ene_common_models_795[] = {
    g_omitchan_anim_3E4,
    g_omitchan_anim_9EC,
    g_omitchan_anim_D4C,
    g_omitchan_anim_1244,
    g_omitchan_anim_19C0,
    g_omitchan_anim_1E3C,
    NULL,
};

void *g_ene_common_models_799[] = {
    g_st3_door_anim_AC,
    g_st3_door_anim_120,
    g_st3_door_anim_188,
    g_st3_door_anim_1D8,
    g_st3_door_anim_228,
    NULL,
};

void *g_ene_common_models_800[] = { g_koi_dl_3C0, NULL };

void *g_ene_common_models_801[] = {
    g_st2_door_anim_38,
    g_st2_door_anim_88,
    g_st2_door_dl_3,
    g_st2_door_dl_4,
    g_st2_door_dl_5,
    g_st2_door_dl_6,
    NULL,
};

void *g_ene_common_models_802[] = { g_ladder_dl_198, NULL };

void *g_ene_common_models_803[] = {
    g_niou_anim_194,
    g_niou_anim_1F8,
    g_niou_anim_264,
    g_niou_anim_2C4,
    g_niou_anim_324,
    g_niou_anim_388,
    g_niou_anim_568,
    g_niou_anim_600,
    g_niou_anim_684,
    g_niou_anim_704,
    g_niou_anim_784,
    g_niou_anim_810,
    g_niou_anim_9B0,
    g_niou_anim_A08,
    g_niou_anim_A68,
    g_niou_anim_AC8,
    g_niou_anim_B28,
    g_niou_anim_B88,
    g_niou_dl_7C00,
    NULL,
};

void *g_ene_common_models_807[] = { g_signboard_two_legs_dl_428, NULL };

void *g_ene_common_models_808[] = { g_stone_pillar_dl_1B8, NULL };

void *g_ene_common_models_810[] = {
    g_glass5_dl_100,
    g_glass5_dl_2E0,
    g_glass5_dl_590,
    g_glass5_dl_6C0,
    g_glass5_dl_810,
    g_glass5_dl_A30,
    NULL,
};

void *g_ene_common_models_811[] = {
    g_tofu_dl_12A8,
    g_tofu_dl_1760,
    g_tofu_dl_1BF8,
    g_tofu_dl_22B8,
    g_tofu_dl_2618,
    g_tofu_anim_28C,
    NULL,
};

void *g_ene_common_models_812[] = {
    g_sasuke_demo_anim_758,
    g_sasuke_demo_anim_EF8,
    g_sasuke_demo_anim_1784,
    g_sasuke_demo_anim_1D18,
    g_sasuke_demo_anim_2040,
    g_sasuke_demo_anim_2558,
    g_sasuke_demo_anim_2CD8,
    g_sasuke_demo_anim_36F0,
    g_sasuke_demo_anim_3AF4,
    g_sasuke_demo_anim_4018,
    g_sasuke_demo_anim_43B4,
    g_sasuke_demo_anim_5520,
    g_sasuke_demo_anim_5C80,
    g_sasuke_demo_anim_638C,
    g_sasuke_demo_anim_6A10,
    g_sasuke_demo_anim_6BD4,
    g_sasuke_demo_dl_CA18,
    g_sasuke_demo_anim_6F5C,
    NULL,
};

void *g_ene_common_models_815[] = { g_st4_door_anim_54, NULL };

void *g_ene_common_models_816[] = { g_entrance_sign_dl_80, g_entrance_sign_dl_1E0, NULL };

void *g_ene_common_models_817[] = { g_propeller_dl_1D8, g_propeller_dl_3E8, NULL };

void *g_ene_common_models_818[] = {
    g_belcon4_dl_D88,
    g_belcon4_anim_74,
    g_belcon4_dl_EE8,
    g_belcon4_anim_F4,
    NULL,
};

void *g_ene_common_models_819[] = { g_appear_asiba_dl_2B8, g_appear_asiba_dl_6B8, g_appear_asiba_dl_BF8, NULL };

void *g_ene_common_models_820[] = {
    g_st4_susi_dl_218,
    g_st4_susi_dl_588,
    g_st4_susi_dl_8F8,
    g_st4_susi_dl_CE8,
    g_st4_susi_dl_10A8,
    g_st4_susi_dl_1398,
    NULL,
};

void *g_ene_common_models_822[] = { g_dogu_dl_9A8, NULL };

void *g_ene_common_models_824[] = { g_fish_anim_390, g_fish_anim_730, g_fish_anim_AD0, NULL };

void *g_ene_common_models_826[] = { g_soyakata_anim_21C, NULL };

void *g_ene_common_models_827[] = { g_ladder_mid_dl_198, NULL };

void *g_ene_common_models_828[] = { g_ladder_long_dl_198, NULL };

void *g_ene_common_models_831[] = { g_kyushu_signboard_dl_80, NULL };

void *g_ene_common_models_838[] = { g_shop_witch_anim_150, g_shop_witch_anim_2B4, g_shop_witch_anim_40C, NULL };

void *g_ene_common_models_839[] = { g_shop_eboshi_priest_anim_A8, NULL };

void *g_ene_common_models_842[] = { g_pillar5_dl_830, NULL };

void *g_ene_common_models_848[] = {
    g_miracle_item_dl_3F0,
    g_miracle_item_dl_DC0,
    g_miracle_item_dl_1420,
    g_miracle_item_dl_1B60,
    g_miracle_item_dl_2150,
    NULL,
};

void *g_ene_common_models_849[] = {
    g_colon_anim_2A4,
    g_colon_anim_524,
    g_colon_anim_83C,
    g_colon_anim_AC0,
    g_colon_anim_1350,
    g_colon_anim_1C1C,
    NULL,
};

void *g_ene_common_models_850[] = { g_shalon_anim_34C, g_shalon_anim_7A8, g_shalon_anim_128C, NULL };

void *g_ene_common_models_851[] = { g_polon_anim_2A4, g_polon_anim_9A0, g_polon_anim_1234, NULL };

void *g_ene_common_models_853[] = {
    g_koryuuta_anim_4CC,
    g_koryuuta_anim_C98,
    g_koryuuta_anim_FC0,
    g_koryuuta_anim_12C4,
    g_koryuuta_anim_179C,
    g_koryuuta_anim_1A50,
    g_koryuuta_anim_2128,
    NULL,
};

void *g_ene_common_models_854[] = { g_rotating_room_dl_12B8, NULL };

void *g_ene_common_models_857[] = { g_kaidan_dl_58, NULL };

void *g_ene_common_models_858[] = { g_butai_light_1_dl_80, NULL };

void *g_ene_common_models_859[] = { g_butai_light_2_dl_80, NULL };

void *g_ene_common_models_864[] = {
    g_title_town_anim_BB8,
    g_title_town_dl_A1B0,
    g_title_town_dl_B5D8,
    g_title_town_dl_D188,
    g_title_town_dl_E310,
    g_title_town_dl_E808,
    NULL,
};

void *g_ene_common_models_865[] = {
    g_impact_demo_anim_10A4,
    g_impact_demo_anim_123C,
    g_impact_demo_anim_1288,
    NULL,
};

void *g_ene_common_models_869[] = { g_udon_dl_348, NULL };

void *g_ene_common_models_870[] = { g_turner_dl_258, NULL };

void *g_ene_common_models_871[] = { g_butai_dl_D0, g_butai_dl_240, g_butai_dl_9D8, g_butai_dl_D68, NULL };

void *g_ene_common_models_872[] = { g_title_kashiwagi_anim_E64, NULL };

void *g_ene_common_models_873[] = { g_title_field_dl_50B0, NULL };

void *g_ene_common_models_874[] = {
    g_danshin_ranko_anim_54C,
    g_danshin_ranko_anim_894,
    g_danshin_ranko_anim_E9C,
    g_danshin_ranko_anim_1524,
    g_danshin_ranko_anim_2024,
    g_danshin_ranko_anim_2CE4,
    g_danshin_ranko_anim_34EC,
    g_danshin_ranko_anim_392C,
    g_danshin_ranko_anim_4E80,
    g_danshin_ranko_anim_5BA0,
    g_danshin_ranko_anim_6888,
    g_danshin_ranko_anim_71F4,
    NULL,
};

void *g_ene_common_models_878[] = { NULL };

void *g_ene_common_models_879[] = { g_title_house_dl_520, g_title_house_dl_E78, g_title_house_dl_1D48, NULL };

void *g_ene_common_models_880[] = { NULL };

void *g_ene_common_models_881[] = { NULL };

void *g_ene_common_models_882[] = { NULL };

void *g_ene_common_models_883[] = { NULL };

void *g_ene_common_models_884[] = { NULL };

void *g_ene_common_models_885[] = { NULL };

void *g_ene_common_models_886[] = { NULL };

void *g_ene_common_models_887[] = { NULL };

void *g_ene_common_models_888[] = { NULL };

void *g_ene_common_models_889[] = { NULL };

void *g_ene_common_models_890[] = { NULL };

void *g_ene_common_models_891[] = { NULL };

void *g_ene_common_models_892[] = { NULL };

void *g_ene_common_models_893[] = { NULL };

void *g_ene_common_models_894[] = { NULL };

void *g_ene_common_models_895[] = { NULL };

void *g_ene_common_models_896[] = { NULL };

void *g_ene_common_models_897[] = { NULL };

void *g_ene_common_models_898[] = { NULL };

void *g_ene_common_models_899[] = { NULL };

void *g_ene_common_models_900[] = { NULL };

void *g_ene_common_models_901[] = { NULL };

void *g_ene_common_models_902[] = { NULL };

void *g_ene_common_models_903[] = { NULL };

void *g_ene_common_models_904[] = { NULL };

void *g_ene_common_models_905[] = { NULL };

void *g_ene_common_models_906[] = { NULL };

void *g_ene_common_models_907[] = { NULL };

void *g_ene_common_models_908[] = { NULL };

void *g_ene_common_models_909[] = { NULL };

void *g_ene_common_models_910[] = { NULL };

void *g_ene_common_models_911[] = { NULL };

void *g_ene_common_models_912[] = { NULL };

void *g_ene_common_models_913[] = { NULL };

void *g_ene_common_models_914[] = { NULL };

void *g_ene_common_models_915[] = { NULL };

void *g_ene_common_models_916[] = { NULL };

void *g_ene_common_models_917[] = { NULL };

void *g_ene_common_models_918[] = { NULL };

void *g_ene_common_models_919[] = { NULL };

void *g_ene_common_models_920[] = { NULL };

void *g_ene_common_models_921[] = { NULL };

void *g_ene_common_models_922[] = { NULL };

void *g_ene_common_models_923[] = { NULL };

void *g_ene_common_models_924[] = { NULL };

void *g_ene_common_models_925[] = { NULL };

void *g_ene_common_models_926[] = { NULL };

void *g_ene_common_models_927[] = { NULL };

void *g_ene_common_models_928[] = { NULL };

void *g_ene_common_models_929[] = { NULL };

void *g_ene_common_models_930[] = { NULL };

void *g_ene_common_models_931[] = { NULL };

void *g_ene_common_models_932[] = { NULL };

void *g_ene_common_models_933[] = { NULL };

void *g_ene_common_models_934[] = { NULL };

void *g_ene_common_models_935[] = { NULL };

void *g_ene_common_models_936[] = { NULL };

void *g_ene_common_models_937[] = { NULL };

void *g_ene_common_models_938[] = { NULL };

void *g_ene_common_models_939[] = { NULL };

void *g_ene_common_models_940[] = { NULL };

void *g_ene_common_models_941[] = { NULL };

void *g_ene_common_models_942[] = { NULL };

void *g_ene_common_models_943[] = { NULL };

void *g_ene_common_models_944[] = { NULL };

void *g_ene_common_models_945[] = { NULL };

void *g_ene_common_models_946[] = { NULL };

void *g_ene_common_models_948[] = { g_yusou_asiba_dl_578, g_yusou_asiba_dl_7D8, NULL };

void *g_ene_common_models_951[] = { g_water_ef_51_dl_40, NULL };

void *g_ene_common_models_952[] = { g_water_ef_52_dl_40, NULL };

void *g_ene_common_models_953[] = { g_water_ef_54_dl_40, NULL };

void *g_ene_common_models_954[] = { g_water_ef_57_dl_40, NULL };

void *g_ene_common_models_955[] = { g_water_ef_59_dl_40, NULL };

void *g_ene_common_models_956[] = { g_water_ef_62_dl_40, NULL };

void *g_ene_common_models_957[] = { g_water_ef_unused_dl_40, NULL };

void *g_ene_common_models_958[] = { g_water_ef_67_dl_40, NULL };

void *g_ene_common_models_959[] = { g_water_ef_70_dl_40, NULL };

void *g_ene_common_models_960[] = { g_water_ef_48_dl_40, NULL };

void *g_ene_common_models_961[] = { g_water_ef_58_dl_40, NULL };

void *g_ene_common_models_962[] = { g_water_ef_63_dl_40, NULL };

void *g_ene_common_models_963[] = { g_sasuke_battery_dl_1D00, g_sasuke_battery_dl_2C18, g_sasuke_battery_dl_32C8, NULL };

void *g_ene_common_models_964[] = { g_uso_asiba_dl_CD8, NULL };

void *g_ene_common_models_969[] = { g_suimon_anim_1C, NULL };

void *g_ene_common_models_970[] = {
    g_yari_anim_50,
    g_yari_hit_140,
    g_yari_anim_B4,
    g_yari_hit_180,
    g_yari_dl_26C8,
    g_yari_dl_27D8,
    NULL,
};

void *g_ene_common_models_971[] = {
    g_hina_dl_198,
    g_hina_dl_4A8,
    g_hina_dl_798,
    g_hina_dl_A88,
    g_hina_dl_D78,
    g_hina_dl_10A8,
    NULL,
};

void *g_ene_common_models_973[] = { NULL };

void *g_ene_common_models_974[] = { NULL };

void *g_ene_common_models_975[] = { NULL };

void *g_ene_common_models_978[] = { g_meat_hammer_dl_4F0, NULL };

void *g_ene_common_models_979[] = { g_ebisu_camera_dl_5C0, NULL };

void *g_ene_common_models_980[] = { g_ice_kunai_dl_1B8, NULL };

void *g_ene_common_models_981[] = { g_yae_bazooka_dl_358, NULL };

void *g_ene_common_models_982[] = { g_sisiodosi_anim_1C, NULL };

void *g_ene_common_models_983[] = { g_st5_bomb_door_dl_3F0, NULL };

void *g_ene_common_models_984[] = {
    g_mmimic_anim_300,
    g_mmimic_anim_9E4,
    g_mmimic_anim_ECC,
    g_mmimic_anim_115C,
    NULL,
};

void *g_ene_common_models_994[] = { g_bridge_asiba_dl_180, NULL };

void *g_ene_common_models_995[] = { g_st4_asiba_dl_3B8, NULL };

void *g_ene_common_models_996[] = { g_wave_174_dl_40, NULL };

void *g_ene_common_models_997[] = { g_wave_175_dl_80, NULL };

void *g_ene_common_models_998[] = { g_wave_177_dl_40, NULL };

void *g_ene_common_models_999[] = { g_wave_181_dl_200, NULL };

void *g_ene_common_models_1000[] = { g_magma_173_dl_40, NULL };

void *g_ene_common_models_1001[] = { g_koryuuta_flute_dl_1D8, NULL };

void *g_ene_common_models_1004[] = {
    g_st4_shade_dl_300,
    g_st4_shade_dl_560,
    g_st4_shade_dl_6E0,
    g_st4_shade_dl_10F0,
    g_st4_shade_dl_13B0,
    g_st4_shade_dl_1490,
    g_st4_shade_dl_16F0,
    NULL,
};

void *g_ene_common_models_1005[] = { NULL };

void *g_ene_common_models_1006[] = { NULL };

void *g_ene_common_models_1009[] = { NULL };

void *g_ene_common_models_1010[] = { NULL };

void *g_ene_common_models_1011[] = { NULL };

void *g_ene_common_models_1012[] = { NULL };

void *g_ene_common_models_1013[] = { NULL };

void *g_ene_common_models_1014[] = { NULL };

void *g_ene_common_models_1015[] = { NULL };

void *g_ene_common_models_1016[] = { NULL };

void *g_ene_common_models_1017[] = { NULL };

void *g_ene_common_models_1018[] = { NULL };

void *g_ene_common_models_1019[] = { NULL };

void *g_ene_common_models_1021[] = {
    g_shop_glass_dl_120,
    g_shop_glass_dl_1E0,
    g_shop_glass_dl_2C0,
    g_shop_glass_dl_3C0,
    g_shop_glass_dl_670,
    g_shop_glass_dl_860,
    g_shop_glass_dl_980,
    g_shop_glass_dl_AE0,
    NULL,
};

void *g_ene_common_models_1022[] = { g_wave_181_2_dl_40, NULL };

void *g_ene_common_models_1023[] = { g_wave_181_3_dl_40, NULL };

void *g_ene_common_models_1026[] = { g_water_ef_73_dl_80, NULL };

void *g_ene_common_models_1027[] = { g_metal_kiseru_dl_630, g_metal_kiseru_dl_E80, NULL };

void *g_ene_common_models_1028[] = { g_metal_kozuchi_dl_360, g_metal_kozuchi_dl_830, NULL };

void *g_ene_common_models_1029[] = { g_metal_kunai_dl_3C0, g_metal_kunai_dl_900, NULL };

void *g_ene_common_models_1030[] = { g_metal_katana_dl_390, g_metal_katana_dl_8B0, NULL };

EneTexAnimFrame g_ene_common_tex_frames_1_1[] = {
    { g_item_effect_tex_koban_1, 5 },
    { g_item_effect_tex_koban_2, 5 },
    { g_item_effect_tex_koban_3, 5 },
    { g_item_effect_tex_koban_4, 5 },
    { g_item_effect_tex_koban_5, 5 },
    { g_item_effect_tex_koban_6, 5 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_1_2[] = {
    { g_item_effect_tex_smoke_1, 5 },
    { g_item_effect_tex_smoke_2, 5 },
    { g_item_effect_tex_smoke_3, 5 },
    { g_item_effect_tex_smoke_4, 5 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_1_3[] = {
    { g_item_effect_tex_smoke_1, 5 },
    { g_item_effect_tex_smoke_2, 5 },
    { g_item_effect_tex_smoke_3, 5 },
    { g_item_effect_tex_smoke_4, 5 },
    { g_item_effect_tex_smoke_5, 5 },
    { g_item_effect_tex_smoke_6, 5 },
    { g_item_effect_tex_smoke_7, 5 },
    { g_item_effect_tex_smoke_8, 5 },
    { g_item_effect_tex_smoke_9, 5 },
    { g_item_effect_tex_smoke_10, 5 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_1_4[] = {
    { g_item_effect_tex_ripple_1, 5 },
    { g_item_effect_tex_ripple_2, 5 },
    { g_item_effect_tex_ripple_3, 5 },
    { g_item_effect_tex_ripple_4, 5 },
    { g_item_effect_tex_ripple_5, 5 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_1_5[] = {
    { g_item_effect_tex_ripple_1, 5 },
    { g_item_effect_tex_ripple_2, 5 },
    { g_item_effect_tex_ripple_3, 5 },
    { g_item_effect_tex_ripple_4, 5 },
    { g_item_effect_tex_ripple_3, 5 },
    { g_item_effect_tex_ripple_2, 5 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_126_1[] = {
    { g_item_effect_tex_explosion_1, 5 },
    { g_item_effect_tex_explosion_2, 5 },
    { g_item_effect_tex_explosion_3, 5 },
    { g_item_effect_tex_explosion_4, 5 },
    { g_item_effect_tex_explosion_5, 5 },
    { g_item_effect_tex_explosion_6, 5 },
    { g_item_effect_tex_explosion_7, 5 },
    { g_item_effect_tex_explosion_8, 5 },
    { g_item_effect_tex_explosion_9, 5 },
    { g_item_effect_tex_explosion_10, 5 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_126_2[] = {
    { g_bakuhatu_tex_1, 5 },
    { g_bakuhatu_tex_2, 5 },
    { g_bakuhatu_tex_3, 5 },
    { g_bakuhatu_tex_4, 5 },
    { g_bakuhatu_tex_5, 5 },
    { g_bakuhatu_tex_6, 5 },
    { g_bakuhatu_tex_7, 5 },
    { g_bakuhatu_tex_8, 5 },
    { g_bakuhatu_tex_9, 5 },
    { g_bakuhatu_tex_10, 5 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_126_3[] = {
    { g_bakuhatu_tex_1, 5 },
    { g_bakuhatu_tex_2, 5 },
    { g_bakuhatu_tex_3, 5 },
    { g_bakuhatu_tex_4, 5 },
    { g_bakuhatu_tex_5, 5 },
    { g_bakuhatu_tex_6, 5 },
    { g_bakuhatu_tex_7, 5 },
    { g_bakuhatu_tex_8, 5 },
    { g_bakuhatu_tex_9, 5 },
    { g_bakuhatu_tex_10, 5 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_300[] = {
    { g_kubideko_tex_1, 30 },
    { g_kubideko_tex_2, 20 },
    { g_kubideko_tex_1, 40 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_301[] = {
    { g_sisigasira_tex_1, 60 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_303[] = {
    { g_d_uni_tex_1, 60 },
    { g_d_uni_tex_2, 60 },
    { g_d_uni_tex_1, 60 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_304[] = {
    { g_sikaodori_tex_1, 30 },
    { g_sikaodori_tex_2, 30 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_822[] = {
    { g_dogu_tex_1, 20 },
    { g_dogu_tex_2, 20 },
    { g_dogu_tex_3, 20 },
    { 0 },
};

EneTexAnimFrame g_ene_common_tex_frames_857[] = {
    { g_kaidan_tex_1, 5 },
    { g_kaidan_tex_2, 5 },
    { 0 },
};

EneTexAnimFrame *g_ene_common_tex_anims_1[] = {
    g_ene_common_tex_frames_1_1,
    g_ene_common_tex_frames_1_2,
    g_ene_common_tex_frames_1_3,
    g_ene_common_tex_frames_1_4,
    g_ene_common_tex_frames_1_5,
    NULL,
};

EneTexAnimFrame *g_ene_common_tex_anims_126[] = {
    g_ene_common_tex_frames_126_1,
    g_ene_common_tex_frames_126_2,
    g_ene_common_tex_frames_126_3,
    NULL,
};

EneTexAnimFrame *g_ene_common_tex_anims_300[] = { g_ene_common_tex_frames_300, NULL };

EneTexAnimFrame *g_ene_common_tex_anims_301[] = { g_ene_common_tex_frames_301, NULL };

EneTexAnimFrame *g_ene_common_tex_anims_303[] = { g_ene_common_tex_frames_303, NULL };

EneTexAnimFrame *g_ene_common_tex_anims_304[] = { g_ene_common_tex_frames_304, NULL };

EneTexAnimFrame *g_ene_common_tex_anims_822[] = { g_ene_common_tex_frames_822, NULL };

EneTexAnimFrame *g_ene_common_tex_anims_857[] = { g_ene_common_tex_frames_857, NULL };

ColEntry g_ene_common_cols_126[] = {
    { g_bakuhatu_tree_F78, g_bakuhatu_planes_EB0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_139[] = {
    { g_signboard_tree_6D8, g_signboard_planes_5C0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_202[] = {
    { g_daibutu_hand_tree_137C, g_daibutu_hand_planes_12A0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_402[] = {
    { g_tubo_tree_378, g_tubo_planes_2B0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_404[] = {
    { g_zyoumae_tree_2120, g_zyoumae_planes_2030 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_405[] = {
    { g_taimatu_tree, g_taimatu_planes },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_406[] = {
    { g_manji_block_tree_324, g_manji_block_planes_270 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_407[] = {
    { g_hanging_ceiling_tree_B04, g_hanging_ceiling_planes_910 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_409[] = {
    { g_bomb_tree_5DC, g_bomb_planes_460 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_414[] = {
    { g_sensu_tree_2A0, g_sensu_planes_200 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_416[] = {
    { g_zabuton_tree_270, g_zabuton_planes_180 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_417[] = {
    { g_drum_tree_518, g_drum_planes_3B0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_418[] = {
    { g_mirror_tree_2E0, g_mirror_planes_1F0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_419[] = {
    { g_belcon5_tree_420, g_belcon5_planes_240 },
    { g_belcon5_tree_77C, g_belcon5_planes_600 },
    { g_belcon5_tree_A9C, g_belcon5_planes_920 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_420[] = {
    { g_cyoutin_tree_1774, g_cyoutin_planes_15D0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_432[] = {
    { g_ryu_tree_EF4C, g_ryu_planes_EC40 },
    { g_ryu_tree_F598, g_ryu_planes_F2F0 },
    { g_ryu_tree_FAEC, g_ryu_planes_F8D0 },
    { g_ryu_tree_102C8, g_ryu_planes_FD50 },
    { g_ryu_tree_10A8C, g_ryu_planes_10780 },
    { g_ryu_tree_110CC, g_ryu_planes_10D20 },
    { g_ryu_tree_11774, g_ryu_planes_113A0 },
    { g_ryu_tree_11BF4, g_ryu_planes_11A50 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_434[] = {
    { g_shugyo3_asiba_tree_760, g_shugyo3_asiba_planes_670 },
    { g_shugyo3_asiba_tree_9D0, g_shugyo3_asiba_planes_840 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_441[] = {
    { g_ufo_game_tree_1DB4, g_ufo_game_planes_1B70 },
    { g_ufo_game_tree_20FC, g_ufo_game_planes_2020 },
    { g_ufo_game_tree_22B8, g_ufo_game_planes_21F0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_442[] = {
    { g_ufo_power_tree_A2C, g_ufo_power_planes_900 },
    { g_ufo_power_tree_C8C, g_ufo_power_planes_B60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_443[] = {
    { g_ufo_panel_tree_E18, g_ufo_panel_planes_C10 },
    { g_ufo_panel_tree_1240, g_ufo_panel_planes_1060 },
    { g_ufo_panel_tree_1768, g_ufo_panel_planes_1470 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_449[] = {
    { g_ufo_seed_tree_46E8, g_ufo_seed_planes_4620 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_500[] = {
    { g_wood_asiba_tree_324, g_wood_asiba_planes_270 },
    { g_wood_asiba_tree_474, g_wood_asiba_planes_3C0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_503[] = {
    { g_kabutogani_tree, g_kabutogani_planes },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_504[] = {
    { g_log_asiba_tree_6B8, g_log_asiba_planes_550 },
    { g_log_asiba_tree_914, g_log_asiba_planes_810 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_505[] = {
    { g_st3_asiba_tree_994, g_st3_asiba_planes_890 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_507[] = {
    { g_asiba5_tree_1154, g_asiba5_planes_1050 },
    { g_asiba5_tree_1334, g_asiba5_planes_1230 },
    { g_asiba5_tree_14F0, g_asiba5_planes_1400 },
    { g_asiba5_tree_16F8, g_asiba5_planes_15E0 },
    { g_asiba5_tree_1900, g_asiba5_planes_1860 },
    { g_asiba5_tree_1AA4, g_asiba5_planes_19A0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_508[] = {
    { g_lift_tree_3790, g_lift_planes_34C0 },
    { g_lift_tree_3DB8, g_lift_planes_3C00 },
    { g_lift_tree_40E8, g_lift_planes_3FD0 },
    { g_lift_tree_44A4, g_lift_planes_4210 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_509[] = {
    { g_syougi_tree_A2C, g_syougi_planes_900 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_550[] = {
    { g_switch_tree_C44, g_switch_planes_B40 },
    { g_switch_tree_EEC, g_switch_planes_D20 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_570[] = {
    { g_husuma_tree_1230, g_husuma_planes_1140 },
    { g_husuma_tree_1410, g_husuma_planes_1320 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_572[] = {
    { g_normal_tobira_tree_1554, g_normal_tobira_planes_1450 },
    { g_normal_tobira_tree_1714, g_normal_tobira_planes_1660 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_575[] = {
    { g_tobira5_tree_37EC, g_tobira5_planes_3710 },
    { g_tobira5_tree_39BC, g_tobira5_planes_38E0 },
    { g_tobira5_tree_3B8C, g_tobira5_planes_3AB0 },
    { g_tobira5_tree_3D4C, g_tobira5_planes_3C70 },
    { g_tobira5_tree_3F38, g_tobira5_planes_3E20 },
    { g_tobira5_tree_411C, g_tobira5_planes_4040 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_576[] = {
    { g_edo_tobira_tree_930, g_edo_tobira_planes_840 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_578[] = {
    { g_door_dotyu_tree_15D0, g_door_dotyu_planes_14E0 },
    { g_door_dotyu_tree_17B0, g_door_dotyu_planes_16C0 },
    { g_door_dotyu_tree_1990, g_door_dotyu_planes_18A0 },
    { g_door_dotyu_tree_1B70, g_door_dotyu_planes_1A80 },
    { g_door_dotyu_tree_1D78, g_door_dotyu_planes_1C60 },
    { g_door_dotyu_tree_1F6C, g_door_dotyu_planes_1E90 },
    { g_door_dotyu_tree_2150, g_door_dotyu_planes_2060 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_579[] = {
    { g_carry_box_tree_318, g_carry_box_planes_250 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_581[] = {
    { g_iron_box_tree_304, g_iron_box_planes_250 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_589[] = {
    { g_ooedo_tobira_tree_FF0, g_ooedo_tobira_planes_F00 },
    { g_ooedo_tobira_tree_11C0, g_ooedo_tobira_planes_10D0 },
    { g_ooedo_tobira_tree_13A0, g_ooedo_tobira_planes_12B0 },
    { g_ooedo_tobira_tree_15A8, g_ooedo_tobira_planes_1490 },
    { g_ooedo_tobira_tree_17D8, g_ooedo_tobira_planes_16C0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_591[] = {
    { g_vram_stone_tree_1B94, g_vram_stone_planes_1A90 },
    { g_vram_stone_tree_1F28, g_vram_stone_planes_1C80 },
    { g_vram_stone_tree_2BE4, g_vram_stone_planes_20E0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_592[] = {
    { g_vram_telepo_tree_16B4, g_vram_telepo_planes_1150 },
    { g_vram_telepo_tree_2110, g_vram_telepo_planes_1AD0 },
    { g_vram_telepo_tree_2820, g_vram_telepo_planes_26E0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_598[] = {
    { g_tennai_tobira_tree_494, g_tennai_tobira_planes_390 },
    { g_tennai_tobira_tree_694, g_tennai_tobira_planes_590 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_600[] = {
    { g_water_300_tree_164, g_water_300_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_601[] = {
    { g_water_300_2_tree_594, g_water_300_2_planes_170 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_602[] = {
    { g_water_304_tree_178, g_water_304_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_603[] = {
    { g_water_304_2_tree_178, g_water_304_2_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_604[] = {
    { g_water_307_tree_104, g_water_307_planes_50 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_605[] = {
    { g_water_309_tree_164, g_water_309_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_606[] = {
    { g_water_312_tree_164, g_water_312_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_607[] = {
    { g_water_314_tree_100, g_water_314_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_608[] = {
    { g_water_315_tree_178, g_water_315_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_609[] = {
    { g_water_323_tree_164, g_water_323_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_610[] = {
    { g_water_unused_tree_150, g_water_unused_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_611[] = {
    { g_water_329_tree_164, g_water_329_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_612[] = {
    { g_water_330_tree_164, g_water_330_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_613[] = {
    { g_water_333_tree_164, g_water_333_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_615[] = {
    { g_water_335_tree_150, g_water_335_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_616[] = {
    { g_water_338_tree_27C, g_water_338_planes_100 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_617[] = {
    { g_water_338_2_tree_1D4, g_water_338_2_planes_80 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_618[] = {
    { g_water_338_3_tree_164, g_water_338_3_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_620[] = {
    { g_water_350_tree_224, g_water_350_planes_80 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_621[] = {
    { g_water_353_tree_164, g_water_353_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_622[] = {
    { g_water_354_tree_178, g_water_354_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_623[] = {
    { g_water_356_tree_18C, g_water_356_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_624[] = {
    { g_water_360_tree_164, g_water_360_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_625[] = {
    { g_water_322_tree_164, g_water_322_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_626[] = {
    { g_water_363_tree_164, g_water_363_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_627[] = {
    { g_water_365_tree_EC, g_water_365_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_628[] = {
    { g_water_366_tree_164, g_water_366_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_629[] = {
    { g_water_369_tree_164, g_water_369_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_630[] = {
    { g_water_370_tree_48C, g_water_370_planes_180 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_631[] = {
    { g_water_371_tree_244, g_water_371_planes_A0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_633[] = {
    { g_water_340_tree_18C, g_water_340_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_635[] = {
    { g_water_9_tree_150, g_water_9_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_636[] = {
    { g_water_9_2_tree_204, g_water_9_2_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_637[] = {
    { g_water_338_4_tree_164, g_water_338_4_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_639[] = {
    { g_water_97_tree_13C, g_water_97_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_640[] = {
    { g_water_98_tree_150, g_water_98_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_641[] = {
    { g_water_105_tree_184, g_water_105_planes_80 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_642[] = {
    { g_water_112_tree_164, g_water_112_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_643[] = {
    { g_water_111_tree_164, g_water_111_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_644[] = {
    { g_water_111_2_tree_4A0, g_water_111_2_planes_E0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_645[] = {
    { g_water_378_tree_3F0, g_water_378_planes_D0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_646[] = {
    { g_water_381_tree_178, g_water_381_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_658[] = {
    { g_water_95_tree_1A0, g_water_95_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_659[] = {
    { g_water_95_2_tree_254, g_water_95_2_planes_B0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_660[] = {
    { g_water_100_tree_164, g_water_100_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_661[] = {
    { g_water_110_tree_150, g_water_110_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_662[] = {
    { g_water_110_2_tree_27C, g_water_110_2_planes_B0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_663[] = {
    { g_water_51_tree_150, g_water_51_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_664[] = {
    { g_water_52_tree_164, g_water_52_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_665[] = {
    { g_water_54_tree_150, g_water_54_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_666[] = {
    { g_water_57_tree_18C, g_water_57_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_667[] = {
    { g_water_59_tree_164, g_water_59_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_668[] = {
    { g_water_62_tree_178, g_water_62_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_669[] = {
    { g_water_58_tree_150, g_water_58_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_670[] = {
    { g_water_48_tree_5D4, g_water_48_planes_4D0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_671[] = {
    { g_water_63_tree_1A0, g_water_63_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_673[] = {
    { g_water_182_tree_244, g_water_182_planes_A0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_674[] = {
    { g_water_170_tree_1B4, g_water_170_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_675[] = {
    { g_water_179_tree_330, g_water_179_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_676[] = {
    { g_water_12_tree_13C, g_water_12_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_677[] = {
    { g_water_145_tree_150, g_water_145_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_678[] = {
    { g_water_131_tree_150, g_water_131_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_679[] = {
    { g_water_134_tree_150, g_water_134_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_680[] = {
    { g_water_148_tree_164, g_water_148_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_681[] = {
    { g_water_145_2_tree_164, g_water_145_2_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_682[] = {
    { g_soup_152_tree_268, g_soup_152_planes_B0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_683[] = {
    { g_water_153_tree_164, g_water_153_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_684[] = {
    { g_soup_145_tree_254, g_soup_145_planes_B0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_685[] = {
    { g_soup_136_tree_164, g_soup_136_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_686[] = {
    { g_soup_135_tree_164, g_soup_135_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_687[] = {
    { g_water_unused_2_tree_150, g_water_unused_2_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_688[] = {
    { g_water_67_tree_164, g_water_67_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_689[] = {
    { g_water_70_tree_164, g_water_70_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_690[] = {
    { g_water_137_tree_164, g_water_137_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_692[] = {
    { g_water_334_tree_394, g_water_334_planes_240 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_693[] = {
    { g_water_73_tree_2BC, g_water_73_planes_140 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_753[] = {
    { g_shop_yorozuya_table_tree_308, g_shop_yorozuya_table_planes_1F0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_754[] = {
    { g_shop_part_oyaji_tree_2E0, g_shop_part_oyaji_planes_1F0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_755[] = {
    { g_shop_restaurant_table_tree_2E0, g_shop_restaurant_table_planes_1F0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_778[] = {
    { g_tensouki_tree_35B8, g_tensouki_planes_3400 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_780[] = {
    { g_shop_part_6_tree_2E0, g_shop_part_6_planes_1F0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_781[] = {
    { g_tensouki_block_tree_2E0, g_tensouki_block_planes_1F0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_782[] = {
    { g_shop_signboard_tree_2F4, g_shop_signboard_planes_1F0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_785[] = {
    { g_edo_tobira_wall_tree_2CC, g_edo_tobira_wall_planes_1F0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_786[] = {
    { g_show_atari_tree_2B8, g_show_atari_planes_1F0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_799[] = {
    { g_st3_door_tree_11FC, g_st3_door_planes_1120 },
    { g_st3_door_tree_13DC, g_st3_door_planes_1300 },
    { g_st3_door_tree_15D0, g_st3_door_planes_14E0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_800[] = {
    { g_koi_tree_9A0, g_koi_planes_5E0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_801[] = {
    { g_st2_door_1_tree, g_st2_door_1_planes },
    { g_st2_door_2_tree, g_st2_door_2_planes },
    { g_st2_door_3_tree, g_st2_door_3_planes },
    { g_st2_door_4_tree, g_st2_door_4_planes },
    { g_st2_door_5_tree, g_st2_door_5_planes },
    { g_st2_door_6_tree, g_st2_door_6_planes },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_802[] = {
    { g_ladder_tree_3DC, g_ladder_planes_300 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_803[] = {
    { g_niou_tree_7F3C, g_niou_planes_7CD0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_807[] = {
    { g_signboard_two_legs_tree_6FC, g_signboard_two_legs_planes_5D0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_808[] = {
    { g_stone_pillar_tree_39C, g_stone_pillar_planes_2C0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_811[] = {
    { g_tofu_tree_27C4, g_tofu_planes_2710 },
    { g_tofu_tree_33B8, g_tofu_planes_2850 },
    { g_tofu_tree_3DA4, g_tofu_planes_3BB0 },
    { g_tofu_tree_43A0, g_tofu_planes_3FE0 },
    { g_tofu_tree_4A20, g_tofu_planes_4930 },
    { g_tofu_tree_4BEC, g_tofu_planes_4B10 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_815[] = {
    { g_st4_door_tree_56C, g_st4_door_planes_490 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_817[] = {
    { g_propeller_tree_6BC, g_propeller_planes_4F0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_818[] = {
    { g_belcon4_tree_1034, g_belcon4_planes_F30 },
    { g_belcon4_tree_1258, g_belcon4_planes_1140 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_819[] = {
    { g_appear_asiba_tree_1088, g_appear_asiba_planes_CF0 },
    { g_appear_asiba_tree_1B4C, g_appear_asiba_planes_14D0 },
    { g_appear_asiba_tree_257C, g_appear_asiba_planes_1FA0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_820[] = {
    { g_st4_susi_tree_1580, g_st4_susi_planes_1490 },
    { g_st4_susi_tree_172C, g_st4_susi_planes_1650 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_822[] = {
    { g_dogu_tree_1C30, g_dogu_planes_D30 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_827[] = {
    { g_ladder_mid_tree_3DC, g_ladder_mid_planes_300 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_828[] = {
    { g_ladder_long_tree_3DC, g_ladder_long_planes_300 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_842[] = {
    { g_pillar5_tree_CC0, g_pillar5_planes_AE0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_854[] = {
    { g_rotating_room_tree_22F8, g_rotating_room_planes_16A0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_869[] = {
    { g_udon_tree_8C4, g_udon_planes_590 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_870[] = {
    { g_turner_tree_5A0, g_turner_planes_370 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_948[] = {
    { g_yusou_asiba_tree_D54, g_yusou_asiba_planes_840 },
    { g_yusou_asiba_tree_144C, g_yusou_asiba_planes_1320 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_969[] = {
    { g_suimon_tree_248, g_suimon_planes_130 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_971[] = {
    { g_hina_tree_1378, g_hina_planes_1260 },
    { g_hina_tree_1580, g_hina_planes_1490 },
    { g_hina_tree_179C, g_hina_planes_1670 },
    { g_hina_tree_19DC, g_hina_planes_18B0 },
    { g_hina_tree_1BE0, g_hina_planes_1AF0 },
    { g_hina_tree_1DC0, g_hina_planes_1CD0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_983[] = {
    { g_st5_bomb_door_tree_62C, g_st5_bomb_door_planes_550 },
    { g_st5_bomb_door_tree_7FC, g_st5_bomb_door_planes_720 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_994[] = {
    { g_bridge_asiba_tree_374, g_bridge_asiba_planes_270 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_995[] = {
    { g_st4_asiba_tree_61C, g_st4_asiba_planes_540 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_996[] = {
    { g_wave_174_tree_164, g_wave_174_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_997[] = {
    { g_wave_175_tree_1B8, g_wave_175_planes_A0 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_998[] = {
    { g_wave_177_tree_1B4, g_wave_177_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_999[] = {
    { g_wave_181_tree_354, g_wave_181_planes_250 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_1022[] = {
    { g_wave_181_2_tree_164, g_wave_181_2_planes_60 },
    { NULL, NULL },
};

ColEntry g_ene_common_cols_1023[] = {
    { g_wave_181_3_tree_164, g_wave_181_3_planes_60 },
    { NULL, NULL },
};

EneKind g_ene_common_kind_1 = { g_ene_common_waves_1, g_ene_common_models_1, g_ene_common_tex_anims_1, NULL };

EneKind g_ene_common_kind_2 = { g_ene_common_waves_2, g_ene_common_models_2, NULL, NULL };

EneKind g_ene_common_kind_3 = { g_ene_common_waves_3, g_ene_common_models_3, NULL, NULL };

EneKind g_ene_common_kind_4 = { g_ene_common_waves_4, g_ene_common_models_4, NULL, NULL };

EneKind g_ene_common_kind_5 = { g_ene_common_waves_5, g_ene_common_models_5, NULL, NULL };

EneKind g_ene_common_kind_6 = { g_ene_common_waves_6, g_ene_common_models_6, NULL, NULL };

EneKind g_ene_common_kind_7 = { g_ene_common_waves_7, g_ene_common_models_7, NULL, NULL };

EneKind g_ene_common_kind_8 = { g_ene_common_waves_8, g_ene_common_models_8, NULL, NULL };

EneKind g_ene_common_kind_9 = { g_ene_common_waves_9, g_ene_common_models_9, NULL, NULL };

EneKind g_ene_common_kind_10 = { g_ene_common_waves_10, g_ene_common_models_10, NULL, NULL };

EneKind g_ene_common_kind_11 = { g_ene_common_waves_11, g_ene_common_models_11, NULL, NULL };

EneKind g_ene_common_kind_12 = { g_ene_common_waves_12, g_ene_common_models_12, NULL, NULL };

EneKind g_ene_common_kind_13 = { g_ene_common_waves_13, g_ene_common_models_13, NULL, NULL };

EneKind g_ene_common_kind_14 = { g_ene_common_waves_14, g_ene_common_models_14, NULL, NULL };

EneKind g_ene_common_kind_15 = { g_ene_common_waves_15, g_ene_common_models_15, NULL, NULL };

EneKind g_ene_common_kind_16 = { g_ene_common_waves_16, g_ene_common_models_16, NULL, NULL };

EneKind g_ene_common_kind_17 = { g_ene_common_waves_17, g_ene_common_models_17, NULL, NULL };

EneKind g_ene_common_kind_18 = { g_ene_common_waves_18, g_ene_common_models_18, NULL, NULL };

EneKind g_ene_common_kind_19 = { g_ene_common_waves_19, g_ene_common_models_19, NULL, NULL };

EneKind g_ene_common_kind_20 = { g_ene_common_waves_20, g_ene_common_models_20, NULL, NULL };

EneKind g_ene_common_kind_21 = { g_ene_common_waves_21, g_ene_common_models_21, NULL, NULL };

EneKind g_ene_common_kind_22 = { g_ene_common_waves_22, g_ene_common_models_22, NULL, NULL };

EneKind g_ene_common_kind_23 = { g_ene_common_waves_23, g_ene_common_models_23, NULL, NULL };

EneKind g_ene_common_kind_24 = { g_ene_common_waves_24, g_ene_common_models_24, NULL, NULL };

EneKind g_ene_common_kind_25 = { g_ene_common_waves_25, g_ene_common_models_25, NULL, NULL };

EneKind g_ene_common_kind_26 = { g_ene_common_waves_26, g_ene_common_models_26, NULL, NULL };

EneKind g_ene_common_kind_27 = { g_ene_common_waves_27, g_ene_common_models_27, NULL, NULL };

EneKind g_ene_common_kind_28 = { g_ene_common_waves_28, g_ene_common_models_28, NULL, NULL };

EneKind g_ene_common_kind_29 = { g_ene_common_waves_29, g_ene_common_models_29, NULL, NULL };

EneKind g_ene_common_kind_30 = { g_ene_common_waves_30, g_ene_common_models_30, NULL, NULL };

EneKind g_ene_common_kind_31 = { g_ene_common_waves_31, g_ene_common_models_31, NULL, NULL };

EneKind g_ene_common_kind_32 = { g_ene_common_waves_32, g_ene_common_models_32, NULL, NULL };

EneKind g_ene_common_kind_33 = { g_ene_common_waves_33, g_ene_common_models_33, NULL, NULL };

EneKind g_ene_common_kind_34 = { g_ene_common_waves_34, g_ene_common_models_34, NULL, NULL };

EneKind g_ene_common_kind_35 = { g_ene_common_waves_35, g_ene_common_models_35, NULL, NULL };

EneKind g_ene_common_kind_36 = { g_ene_common_waves_36, g_ene_common_models_36, NULL, NULL };

EneKind g_ene_common_kind_37 = { g_ene_common_waves_37, g_ene_common_models_37, NULL, NULL };

EneKind g_ene_common_kind_38 = { g_ene_common_waves_38, g_ene_common_models_38, NULL, NULL };

EneKind g_ene_common_kind_39 = { g_ene_common_waves_39, g_ene_common_models_39, NULL, NULL };

EneKind g_ene_common_kind_40 = { g_ene_common_waves_40, g_ene_common_models_40, NULL, NULL };

EneKind g_ene_common_kind_41 = { g_ene_common_waves_41, g_ene_common_models_41, NULL, NULL };

EneKind g_ene_common_kind_42 = { g_ene_common_waves_42, g_ene_common_models_42, NULL, NULL };

EneKind g_ene_common_kind_43 = { g_ene_common_waves_43, g_ene_common_models_43, NULL, NULL };

EneKind g_ene_common_kind_44 = { g_ene_common_waves_44, g_ene_common_models_44, NULL, NULL };

EneKind g_ene_common_kind_45 = { g_ene_common_waves_45, g_ene_common_models_45, NULL, NULL };

EneKind g_ene_common_kind_46 = { g_ene_common_waves_46, g_ene_common_models_46, NULL, NULL };

EneKind g_ene_common_kind_47 = { g_ene_common_waves_47, g_ene_common_models_47, NULL, NULL };

EneKind g_ene_common_kind_121 = { g_ene_common_waves_121, g_ene_common_models_121, NULL, NULL };

EneKind g_ene_common_kind_126 = {
    g_ene_common_waves_126, g_ene_common_models_126, g_ene_common_tex_anims_126, g_ene_common_cols_126,
};

EneKind g_ene_common_kind_133 = { g_ene_common_waves_133, g_ene_common_models_133, NULL, NULL };

EneKind g_ene_common_kind_134 = { g_ene_common_waves_134, g_ene_common_models_134, NULL, NULL };

EneKind g_ene_common_kind_135 = { g_ene_common_waves_135, g_ene_common_models_135, NULL, NULL };

EneKind g_ene_common_kind_139 = { g_ene_common_waves_139, g_ene_common_models_139, NULL, g_ene_common_cols_139 };

EneKind g_ene_common_kind_145 = { g_ene_common_waves_145, g_ene_common_models_145, NULL, NULL };

EneKind g_ene_common_kind_202 = { g_ene_common_waves_202, g_ene_common_models_202, NULL, g_ene_common_cols_202 };

EneKind g_ene_common_kind_203 = { g_ene_common_waves_203, g_ene_common_models_203, NULL, NULL };

EneKind g_ene_common_kind_204 = { g_ene_common_waves_204, g_ene_common_models_204, NULL, NULL };

EneKind g_ene_common_kind_250 = { g_ene_common_waves_250, g_ene_common_models_250, NULL, NULL };

EneKind g_ene_common_kind_251 = { g_ene_common_waves_251, g_ene_common_models_251, NULL, NULL };

EneKind g_ene_common_kind_253 = { g_ene_common_waves_253, g_ene_common_models_253, NULL, NULL };

EneKind g_ene_common_kind_255 = { g_ene_common_waves_255, g_ene_common_models_255, NULL, NULL };

EneKind g_ene_common_kind_256 = { g_ene_common_waves_256, g_ene_common_models_256, NULL, NULL };

EneKind g_ene_common_kind_258 = { g_ene_common_waves_258, g_ene_common_models_258, NULL, NULL };

EneKind g_ene_common_kind_259 = { g_ene_common_waves_259, g_ene_common_models_259, NULL, NULL };

EneKind g_ene_common_kind_260 = { g_ene_common_waves_260, g_ene_common_models_260, NULL, NULL };

EneKind g_ene_common_kind_261 = { g_ene_common_waves_261, g_ene_common_models_261, NULL, NULL };

EneKind g_ene_common_kind_262 = { g_ene_common_waves_262, g_ene_common_models_262, NULL, NULL };

EneKind g_ene_common_kind_263 = { g_ene_common_waves_263, g_ene_common_models_263, NULL, NULL };

EneKind g_ene_common_kind_268 = { g_ene_common_waves_268, g_ene_common_models_268, NULL, NULL };

EneKind g_ene_common_kind_269 = { g_ene_common_waves_269, g_ene_common_models_269, NULL, NULL };

EneKind g_ene_common_kind_270 = { g_ene_common_waves_270, g_ene_common_models_270, NULL, NULL };

EneKind g_ene_common_kind_300 = { g_ene_common_waves_300, g_ene_common_models_300, g_ene_common_tex_anims_300, NULL };

EneKind g_ene_common_kind_301 = { g_ene_common_waves_301, g_ene_common_models_301, g_ene_common_tex_anims_301, NULL };

EneKind g_ene_common_kind_302 = { g_ene_common_waves_302, g_ene_common_models_302, NULL, NULL };

EneKind g_ene_common_kind_303 = { g_ene_common_waves_303, g_ene_common_models_303, g_ene_common_tex_anims_303, NULL };

EneKind g_ene_common_kind_304 = { g_ene_common_waves_304, g_ene_common_models_304, g_ene_common_tex_anims_304, NULL };

EneKind g_ene_common_kind_305 = { g_ene_common_waves_305, g_ene_common_models_305, NULL, NULL };

EneKind g_ene_common_kind_306 = { g_ene_common_waves_306, g_ene_common_models_306, NULL, NULL };

EneKind g_ene_common_kind_307 = { g_ene_common_waves_307, g_ene_common_models_307, NULL, NULL };

EneKind g_ene_common_kind_308 = { g_ene_common_waves_308, g_ene_common_models_308, NULL, NULL };

EneKind g_ene_common_kind_309 = { g_ene_common_waves_309, g_ene_common_models_309, NULL, NULL };

EneKind g_ene_common_kind_310 = { g_ene_common_waves_310, g_ene_common_models_310, NULL, NULL };

EneKind g_ene_common_kind_311 = { g_ene_common_waves_311, g_ene_common_models_311, NULL, NULL };

EneKind g_ene_common_kind_312 = { g_ene_common_waves_312, g_ene_common_models_312, NULL, NULL };

EneKind g_ene_common_kind_313 = { g_ene_common_waves_313, g_ene_common_models_313, NULL, NULL };

EneKind g_ene_common_kind_314 = { g_ene_common_waves_314, g_ene_common_models_314, NULL, NULL };

EneKind g_ene_common_kind_316 = { g_ene_common_waves_316, g_ene_common_models_316, NULL, NULL };

EneKind g_ene_common_kind_317 = { g_ene_common_waves_317, g_ene_common_models_317, NULL, NULL };

EneKind g_ene_common_kind_318 = { g_ene_common_waves_318, g_ene_common_models_318, NULL, NULL };

EneKind g_ene_common_kind_319 = { g_ene_common_waves_319, g_ene_common_models_319, NULL, NULL };

EneKind g_ene_common_kind_320 = { g_ene_common_waves_320, g_ene_common_models_320, NULL, NULL };

EneKind g_ene_common_kind_321 = { g_ene_common_waves_321, g_ene_common_models_321, NULL, NULL };

EneKind g_ene_common_kind_322 = { g_ene_common_waves_322, g_ene_common_models_322, NULL, NULL };

EneKind g_ene_common_kind_323 = { g_ene_common_waves_323, g_ene_common_models_323, NULL, NULL };

EneKind g_ene_common_kind_324 = { g_ene_common_waves_324, g_ene_common_models_324, NULL, NULL };

EneKind g_ene_common_kind_325 = { g_ene_common_waves_325, g_ene_common_models_325, NULL, NULL };

EneKind g_ene_common_kind_327 = { g_ene_common_waves_327, g_ene_common_models_327, NULL, NULL };

EneKind g_ene_common_kind_328 = { g_ene_common_waves_328, g_ene_common_models_328, NULL, NULL };

EneKind g_ene_common_kind_400 = { g_ene_common_waves_400, g_ene_common_models_400, NULL, NULL };

EneKind g_ene_common_kind_401 = { g_ene_common_waves_401, g_ene_common_models_401, NULL, NULL };

EneKind g_ene_common_kind_402 = { g_ene_common_waves_402, g_ene_common_models_402, NULL, g_ene_common_cols_402 };

EneKind g_ene_common_kind_403 = { g_ene_common_waves_403, g_ene_common_models_403, NULL, NULL };

EneKind g_ene_common_kind_404 = { g_ene_common_waves_404, g_ene_common_models_404, NULL, g_ene_common_cols_404 };

EneKind g_ene_common_kind_405 = { g_ene_common_waves_405, g_ene_common_models_405, NULL, g_ene_common_cols_405 };

EneKind g_ene_common_kind_406 = { g_ene_common_waves_406, g_ene_common_models_406, NULL, g_ene_common_cols_406 };

EneKind g_ene_common_kind_407 = { g_ene_common_waves_407, g_ene_common_models_407, NULL, g_ene_common_cols_407 };

EneKind g_ene_common_kind_408 = { g_ene_common_waves_408, g_ene_common_models_408, NULL, NULL };

EneKind g_ene_common_kind_409 = { g_ene_common_waves_409, g_ene_common_models_409, NULL, g_ene_common_cols_409 };

EneKind g_ene_common_kind_411 = { g_ene_common_waves_411, g_ene_common_models_411, NULL, NULL };

EneKind g_ene_common_kind_413 = { g_ene_common_waves_413, g_ene_common_models_413, NULL, NULL };

EneKind g_ene_common_kind_414 = { g_ene_common_waves_414, g_ene_common_models_414, NULL, g_ene_common_cols_414 };

EneKind g_ene_common_kind_416 = { g_ene_common_waves_416, g_ene_common_models_416, NULL, g_ene_common_cols_416 };

EneKind g_ene_common_kind_417 = { g_ene_common_waves_417, g_ene_common_models_417, NULL, g_ene_common_cols_417 };

EneKind g_ene_common_kind_418 = { g_ene_common_waves_418, g_ene_common_models_418, NULL, g_ene_common_cols_418 };

EneKind g_ene_common_kind_419 = { g_ene_common_waves_419, g_ene_common_models_419, NULL, g_ene_common_cols_419 };

EneKind g_ene_common_kind_420 = { g_ene_common_waves_420, g_ene_common_models_420, NULL, g_ene_common_cols_420 };

EneKind g_ene_common_kind_422 = { g_ene_common_waves_422, g_ene_common_models_422, NULL, NULL };

EneKind g_ene_common_kind_425 = { g_ene_common_waves_425, g_ene_common_models_425, NULL, NULL };

EneKind g_ene_common_kind_426 = { g_ene_common_waves_426, g_ene_common_models_426, NULL, NULL };

EneKind g_ene_common_kind_427 = { g_ene_common_waves_427, g_ene_common_models_427, NULL, NULL };

EneKind g_ene_common_kind_428 = { g_ene_common_waves_428, g_ene_common_models_428, NULL, NULL };

EneKind g_ene_common_kind_429 = { g_ene_common_waves_429, g_ene_common_models_429, NULL, NULL };

EneKind g_ene_common_kind_430 = { g_ene_common_waves_430, g_ene_common_models_430, NULL, NULL };

EneKind g_ene_common_kind_431 = { g_ene_common_waves_431, g_ene_common_models_431, NULL, NULL };

EneKind g_ene_common_kind_432 = { g_ene_common_waves_432, g_ene_common_models_432, NULL, g_ene_common_cols_432 };

EneKind g_ene_common_kind_433 = { g_ene_common_waves_433, g_ene_common_models_433, NULL, NULL };

EneKind g_ene_common_kind_434 = { g_ene_common_waves_434, g_ene_common_models_434, NULL, g_ene_common_cols_434 };

EneKind g_ene_common_kind_441 = { g_ene_common_waves_441, g_ene_common_models_441, NULL, g_ene_common_cols_441 };

EneKind g_ene_common_kind_442 = { g_ene_common_waves_442, g_ene_common_models_442, NULL, g_ene_common_cols_442 };

EneKind g_ene_common_kind_443 = { g_ene_common_waves_443, g_ene_common_models_443, NULL, g_ene_common_cols_443 };

EneKind g_ene_common_kind_444 = { g_ene_common_waves_444, g_ene_common_models_444, NULL, NULL };

EneKind g_ene_common_kind_446 = { g_ene_common_waves_446, g_ene_common_models_446, NULL, NULL };

EneKind g_ene_common_kind_448 = { g_ene_common_waves_448, g_ene_common_models_448, NULL, NULL };

EneKind g_ene_common_kind_449 = { g_ene_common_waves_449, g_ene_common_models_449, NULL, g_ene_common_cols_449 };

EneKind g_ene_common_kind_451 = { g_ene_common_waves_451, g_ene_common_models_451, NULL, NULL };

EneKind g_ene_common_kind_500 = { g_ene_common_waves_500, g_ene_common_models_500, NULL, g_ene_common_cols_500 };

EneKind g_ene_common_kind_503 = { g_ene_common_waves_503, g_ene_common_models_503, NULL, g_ene_common_cols_503 };

EneKind g_ene_common_kind_504 = { g_ene_common_waves_504, g_ene_common_models_504, NULL, g_ene_common_cols_504 };

EneKind g_ene_common_kind_505 = { g_ene_common_waves_505, g_ene_common_models_505, NULL, g_ene_common_cols_505 };

EneKind g_ene_common_kind_507 = { g_ene_common_waves_507, g_ene_common_models_507, NULL, g_ene_common_cols_507 };

EneKind g_ene_common_kind_508 = { g_ene_common_waves_508, g_ene_common_models_508, NULL, g_ene_common_cols_508 };

EneKind g_ene_common_kind_509 = { g_ene_common_waves_509, g_ene_common_models_509, NULL, g_ene_common_cols_509 };

EneKind g_ene_common_kind_550 = { g_ene_common_waves_550, g_ene_common_models_550, NULL, g_ene_common_cols_550 };

EneKind g_ene_common_kind_570 = { g_ene_common_waves_570, g_ene_common_models_570, NULL, g_ene_common_cols_570 };

EneKind g_ene_common_kind_572 = { g_ene_common_waves_572, g_ene_common_models_572, NULL, g_ene_common_cols_572 };

EneKind g_ene_common_kind_575 = { g_ene_common_waves_575, g_ene_common_models_575, NULL, g_ene_common_cols_575 };

EneKind g_ene_common_kind_576 = { g_ene_common_waves_576, g_ene_common_models_576, NULL, g_ene_common_cols_576 };

EneKind g_ene_common_kind_578 = { g_ene_common_waves_578, g_ene_common_models_578, NULL, g_ene_common_cols_578 };

EneKind g_ene_common_kind_579 = { g_ene_common_waves_579, g_ene_common_models_579, NULL, g_ene_common_cols_579 };

EneKind g_ene_common_kind_581 = { g_ene_common_waves_581, g_ene_common_models_581, NULL, g_ene_common_cols_581 };

EneKind g_ene_common_kind_583 = { g_ene_common_waves_583, g_ene_common_models_583, NULL, NULL };

EneKind g_ene_common_kind_589 = { g_ene_common_waves_589, g_ene_common_models_589, NULL, g_ene_common_cols_589 };

EneKind g_ene_common_kind_590 = { g_ene_common_waves_590, g_ene_common_models_590, NULL, NULL };

EneKind g_ene_common_kind_591 = { g_ene_common_waves_591, g_ene_common_models_591, NULL, g_ene_common_cols_591 };

EneKind g_ene_common_kind_592 = { g_ene_common_waves_592, g_ene_common_models_592, NULL, g_ene_common_cols_592 };

EneKind g_ene_common_kind_598 = { g_ene_common_waves_598, g_ene_common_models_598, NULL, g_ene_common_cols_598 };

EneKind g_ene_common_kind_600 = { g_ene_common_waves_600, g_ene_common_models_600, NULL, g_ene_common_cols_600 };

EneKind g_ene_common_kind_601 = { g_ene_common_waves_601, g_ene_common_models_601, NULL, g_ene_common_cols_601 };

EneKind g_ene_common_kind_602 = { g_ene_common_waves_602, g_ene_common_models_602, NULL, g_ene_common_cols_602 };

EneKind g_ene_common_kind_603 = { g_ene_common_waves_603, g_ene_common_models_603, NULL, g_ene_common_cols_603 };

EneKind g_ene_common_kind_604 = { g_ene_common_waves_604, g_ene_common_models_604, NULL, g_ene_common_cols_604 };

EneKind g_ene_common_kind_605 = { g_ene_common_waves_605, g_ene_common_models_605, NULL, g_ene_common_cols_605 };

EneKind g_ene_common_kind_606 = { g_ene_common_waves_606, g_ene_common_models_606, NULL, g_ene_common_cols_606 };

EneKind g_ene_common_kind_607 = { g_ene_common_waves_607, g_ene_common_models_607, NULL, g_ene_common_cols_607 };

EneKind g_ene_common_kind_608 = { g_ene_common_waves_608, g_ene_common_models_608, NULL, g_ene_common_cols_608 };

EneKind g_ene_common_kind_609 = { g_ene_common_waves_609, g_ene_common_models_609, NULL, g_ene_common_cols_609 };

EneKind g_ene_common_kind_610 = { g_ene_common_waves_610, g_ene_common_models_610, NULL, g_ene_common_cols_610 };

EneKind g_ene_common_kind_611 = { g_ene_common_waves_611, g_ene_common_models_611, NULL, g_ene_common_cols_611 };

EneKind g_ene_common_kind_612 = { g_ene_common_waves_612, g_ene_common_models_612, NULL, g_ene_common_cols_612 };

EneKind g_ene_common_kind_613 = { g_ene_common_waves_613, g_ene_common_models_613, NULL, g_ene_common_cols_613 };

EneKind g_ene_common_kind_615 = { g_ene_common_waves_615, g_ene_common_models_615, NULL, g_ene_common_cols_615 };

EneKind g_ene_common_kind_616 = { g_ene_common_waves_616, g_ene_common_models_616, NULL, g_ene_common_cols_616 };

EneKind g_ene_common_kind_617 = { g_ene_common_waves_617, g_ene_common_models_617, NULL, g_ene_common_cols_617 };

EneKind g_ene_common_kind_618 = { g_ene_common_waves_618, g_ene_common_models_618, NULL, g_ene_common_cols_618 };

EneKind g_ene_common_kind_619 = { g_ene_common_waves_619, g_ene_common_models_619, NULL, NULL };

EneKind g_ene_common_kind_620 = { g_ene_common_waves_620, g_ene_common_models_620, NULL, g_ene_common_cols_620 };

EneKind g_ene_common_kind_621 = { g_ene_common_waves_621, g_ene_common_models_621, NULL, g_ene_common_cols_621 };

EneKind g_ene_common_kind_622 = { g_ene_common_waves_622, g_ene_common_models_622, NULL, g_ene_common_cols_622 };

EneKind g_ene_common_kind_623 = { g_ene_common_waves_623, g_ene_common_models_623, NULL, g_ene_common_cols_623 };

EneKind g_ene_common_kind_624 = { g_ene_common_waves_624, g_ene_common_models_624, NULL, g_ene_common_cols_624 };

EneKind g_ene_common_kind_625 = { g_ene_common_waves_625, g_ene_common_models_625, NULL, g_ene_common_cols_625 };

EneKind g_ene_common_kind_626 = { g_ene_common_waves_626, g_ene_common_models_626, NULL, g_ene_common_cols_626 };

EneKind g_ene_common_kind_627 = { g_ene_common_waves_627, g_ene_common_models_627, NULL, g_ene_common_cols_627 };

EneKind g_ene_common_kind_628 = { g_ene_common_waves_628, g_ene_common_models_628, NULL, g_ene_common_cols_628 };

EneKind g_ene_common_kind_629 = { g_ene_common_waves_629, g_ene_common_models_629, NULL, g_ene_common_cols_629 };

EneKind g_ene_common_kind_630 = { g_ene_common_waves_630, g_ene_common_models_630, NULL, g_ene_common_cols_630 };

EneKind g_ene_common_kind_631 = { g_ene_common_waves_631, g_ene_common_models_631, NULL, g_ene_common_cols_631 };

EneKind g_ene_common_kind_632 = { g_ene_common_waves_632, g_ene_common_models_632, NULL, NULL };

EneKind g_ene_common_kind_633 = { g_ene_common_waves_633, g_ene_common_models_633, NULL, g_ene_common_cols_633 };

EneKind g_ene_common_kind_635 = { g_ene_common_waves_635, g_ene_common_models_635, NULL, g_ene_common_cols_635 };

EneKind g_ene_common_kind_636 = { g_ene_common_waves_636, g_ene_common_models_636, NULL, g_ene_common_cols_636 };

EneKind g_ene_common_kind_637 = { g_ene_common_waves_637, g_ene_common_models_637, NULL, g_ene_common_cols_637 };

EneKind g_ene_common_kind_639 = { g_ene_common_waves_639, g_ene_common_models_639, NULL, g_ene_common_cols_639 };

EneKind g_ene_common_kind_640 = { g_ene_common_waves_640, g_ene_common_models_640, NULL, g_ene_common_cols_640 };

EneKind g_ene_common_kind_641 = { g_ene_common_waves_641, g_ene_common_models_641, NULL, g_ene_common_cols_641 };

EneKind g_ene_common_kind_642 = { g_ene_common_waves_642, g_ene_common_models_642, NULL, g_ene_common_cols_642 };

EneKind g_ene_common_kind_643 = { g_ene_common_waves_643, g_ene_common_models_643, NULL, g_ene_common_cols_643 };

EneKind g_ene_common_kind_644 = { g_ene_common_waves_644, g_ene_common_models_644, NULL, g_ene_common_cols_644 };

EneKind g_ene_common_kind_645 = { g_ene_common_waves_645, g_ene_common_models_645, NULL, g_ene_common_cols_645 };

EneKind g_ene_common_kind_646 = { g_ene_common_waves_646, g_ene_common_models_646, NULL, g_ene_common_cols_646 };

EneKind g_ene_common_kind_649 = { g_ene_common_waves_649, g_ene_common_models_649, NULL, NULL };

EneKind g_ene_common_kind_650 = { g_ene_common_waves_650, g_ene_common_models_650, NULL, NULL };

EneKind g_ene_common_kind_652 = { g_ene_common_waves_652, g_ene_common_models_652, NULL, NULL };

EneKind g_ene_common_kind_654 = { g_ene_common_waves_654, g_ene_common_models_654, NULL, NULL };

EneKind g_ene_common_kind_655 = { g_ene_common_waves_655, g_ene_common_models_655, NULL, NULL };

EneKind g_ene_common_kind_658 = { g_ene_common_waves_658, g_ene_common_models_658, NULL, g_ene_common_cols_658 };

EneKind g_ene_common_kind_659 = { g_ene_common_waves_659, g_ene_common_models_659, NULL, g_ene_common_cols_659 };

EneKind g_ene_common_kind_660 = { g_ene_common_waves_660, g_ene_common_models_660, NULL, g_ene_common_cols_660 };

EneKind g_ene_common_kind_661 = { g_ene_common_waves_661, g_ene_common_models_661, NULL, g_ene_common_cols_661 };

EneKind g_ene_common_kind_662 = { g_ene_common_waves_662, g_ene_common_models_662, NULL, g_ene_common_cols_662 };

EneKind g_ene_common_kind_663 = { g_ene_common_waves_663, g_ene_common_models_663, NULL, g_ene_common_cols_663 };

EneKind g_ene_common_kind_664 = { g_ene_common_waves_664, g_ene_common_models_664, NULL, g_ene_common_cols_664 };

EneKind g_ene_common_kind_665 = { g_ene_common_waves_665, g_ene_common_models_665, NULL, g_ene_common_cols_665 };

EneKind g_ene_common_kind_666 = { g_ene_common_waves_666, g_ene_common_models_666, NULL, g_ene_common_cols_666 };

EneKind g_ene_common_kind_667 = { g_ene_common_waves_667, g_ene_common_models_667, NULL, g_ene_common_cols_667 };

EneKind g_ene_common_kind_668 = { g_ene_common_waves_668, g_ene_common_models_668, NULL, g_ene_common_cols_668 };

EneKind g_ene_common_kind_669 = { g_ene_common_waves_669, g_ene_common_models_669, NULL, g_ene_common_cols_669 };

EneKind g_ene_common_kind_670 = { g_ene_common_waves_670, g_ene_common_models_670, NULL, g_ene_common_cols_670 };

EneKind g_ene_common_kind_671 = { g_ene_common_waves_671, g_ene_common_models_671, NULL, g_ene_common_cols_671 };

EneKind g_ene_common_kind_673 = { g_ene_common_waves_673, g_ene_common_models_673, NULL, g_ene_common_cols_673 };

EneKind g_ene_common_kind_674 = { g_ene_common_waves_674, g_ene_common_models_674, NULL, g_ene_common_cols_674 };

EneKind g_ene_common_kind_675 = { g_ene_common_waves_675, g_ene_common_models_675, NULL, g_ene_common_cols_675 };

EneKind g_ene_common_kind_676 = { g_ene_common_waves_676, g_ene_common_models_676, NULL, g_ene_common_cols_676 };

EneKind g_ene_common_kind_677 = { g_ene_common_waves_677, g_ene_common_models_677, NULL, g_ene_common_cols_677 };

EneKind g_ene_common_kind_678 = { g_ene_common_waves_678, g_ene_common_models_678, NULL, g_ene_common_cols_678 };

EneKind g_ene_common_kind_679 = { g_ene_common_waves_679, g_ene_common_models_679, NULL, g_ene_common_cols_679 };

EneKind g_ene_common_kind_680 = { g_ene_common_waves_680, g_ene_common_models_680, NULL, g_ene_common_cols_680 };

EneKind g_ene_common_kind_681 = { g_ene_common_waves_681, g_ene_common_models_681, NULL, g_ene_common_cols_681 };

EneKind g_ene_common_kind_682 = { g_ene_common_waves_682, g_ene_common_models_682, NULL, g_ene_common_cols_682 };

EneKind g_ene_common_kind_683 = { g_ene_common_waves_683, g_ene_common_models_683, NULL, g_ene_common_cols_683 };

EneKind g_ene_common_kind_684 = { g_ene_common_waves_684, g_ene_common_models_684, NULL, g_ene_common_cols_684 };

EneKind g_ene_common_kind_685 = { g_ene_common_waves_685, g_ene_common_models_685, NULL, g_ene_common_cols_685 };

EneKind g_ene_common_kind_686 = { g_ene_common_waves_686, g_ene_common_models_686, NULL, g_ene_common_cols_686 };

EneKind g_ene_common_kind_687 = { g_ene_common_waves_687, g_ene_common_models_687, NULL, g_ene_common_cols_687 };

EneKind g_ene_common_kind_688 = { g_ene_common_waves_688, g_ene_common_models_688, NULL, g_ene_common_cols_688 };

EneKind g_ene_common_kind_689 = { g_ene_common_waves_689, g_ene_common_models_689, NULL, g_ene_common_cols_689 };

EneKind g_ene_common_kind_690 = { g_ene_common_waves_690, g_ene_common_models_690, NULL, g_ene_common_cols_690 };

EneKind g_ene_common_kind_691 = { g_ene_common_waves_691, g_ene_common_models_691, NULL, NULL };

EneKind g_ene_common_kind_692 = { g_ene_common_waves_692, g_ene_common_models_692, NULL, g_ene_common_cols_692 };

EneKind g_ene_common_kind_693 = { g_ene_common_waves_693, g_ene_common_models_693, NULL, g_ene_common_cols_693 };

EneKind g_ene_common_kind_701 = { g_ene_common_waves_701, g_ene_common_models_701, NULL, NULL };

EneKind g_ene_common_kind_702 = { g_ene_common_waves_702, g_ene_common_models_702, NULL, NULL };

EneKind g_ene_common_kind_703 = { g_ene_common_waves_703, g_ene_common_models_703, NULL, NULL };

EneKind g_ene_common_kind_704 = { g_ene_common_waves_704, g_ene_common_models_704, NULL, NULL };

EneKind g_ene_common_kind_705 = { g_ene_common_waves_705, g_ene_common_models_705, NULL, NULL };

EneKind g_ene_common_kind_706 = { g_ene_common_waves_706, g_ene_common_models_706, NULL, NULL };

EneKind g_ene_common_kind_708 = { g_ene_common_waves_708, g_ene_common_models_708, NULL, NULL };

EneKind g_ene_common_kind_709 = { g_ene_common_waves_709, g_ene_common_models_709, NULL, NULL };

EneKind g_ene_common_kind_710 = { g_ene_common_waves_710, g_ene_common_models_710, NULL, NULL };

EneKind g_ene_common_kind_711 = { g_ene_common_waves_711, g_ene_common_models_711, NULL, NULL };

EneKind g_ene_common_kind_712 = { g_ene_common_waves_712, g_ene_common_models_712, NULL, NULL };

EneKind g_ene_common_kind_713 = { g_ene_common_waves_713, g_ene_common_models_713, NULL, NULL };

EneKind g_ene_common_kind_714 = { g_ene_common_waves_714, g_ene_common_models_714, NULL, NULL };

EneKind g_ene_common_kind_715 = { g_ene_common_waves_715, g_ene_common_models_715, NULL, NULL };

EneKind g_ene_common_kind_716 = { g_ene_common_waves_716, g_ene_common_models_716, NULL, NULL };

EneKind g_ene_common_kind_717 = { g_ene_common_waves_717, g_ene_common_models_717, NULL, NULL };

EneKind g_ene_common_kind_718 = { g_ene_common_waves_718, g_ene_common_models_718, NULL, NULL };

EneKind g_ene_common_kind_721 = { g_ene_common_waves_721, g_ene_common_models_721, NULL, NULL };

EneKind g_ene_common_kind_722 = { g_ene_common_waves_722, g_ene_common_models_722, NULL, NULL };

EneKind g_ene_common_kind_726 = { g_ene_common_waves_726, g_ene_common_models_726, NULL, NULL };

EneKind g_ene_common_kind_730 = { g_ene_common_waves_730, g_ene_common_models_730, NULL, NULL };

EneKind g_ene_common_kind_731 = { g_ene_common_waves_731, g_ene_common_models_731, NULL, NULL };

EneKind g_ene_common_kind_751 = { g_ene_common_waves_751, g_ene_common_models_751, NULL, NULL };

EneKind g_ene_common_kind_752 = { g_ene_common_waves_752, g_ene_common_models_752, NULL, NULL };

EneKind g_ene_common_kind_753 = { g_ene_common_waves_753, g_ene_common_models_753, NULL, g_ene_common_cols_753 };

EneKind g_ene_common_kind_754 = { g_ene_common_waves_754, g_ene_common_models_754, NULL, g_ene_common_cols_754 };

EneKind g_ene_common_kind_755 = { g_ene_common_waves_755, g_ene_common_models_755, NULL, g_ene_common_cols_755 };

EneKind g_ene_common_kind_756 = { g_ene_common_waves_756, g_ene_common_models_756, NULL, NULL };

EneKind g_ene_common_kind_757 = { g_ene_common_waves_757, g_ene_common_models_757, NULL, NULL };

EneKind g_ene_common_kind_758 = { g_ene_common_waves_758, g_ene_common_models_758, NULL, NULL };

EneKind g_ene_common_kind_759 = { g_ene_common_waves_759, g_ene_common_models_759, NULL, NULL };

EneKind g_ene_common_kind_760 = { g_ene_common_waves_760, g_ene_common_models_760, NULL, NULL };

EneKind g_ene_common_kind_761 = { g_ene_common_waves_761, g_ene_common_models_761, NULL, NULL };

EneKind g_ene_common_kind_762 = { g_ene_common_waves_762, g_ene_common_models_762, NULL, NULL };

EneKind g_ene_common_kind_763 = { g_ene_common_waves_763, g_ene_common_models_763, NULL, NULL };

EneKind g_ene_common_kind_764 = { g_ene_common_waves_764, g_ene_common_models_764, NULL, NULL };

EneKind g_ene_common_kind_765 = { g_ene_common_waves_765, g_ene_common_models_765, NULL, NULL };

EneKind g_ene_common_kind_766 = { g_ene_common_waves_766, g_ene_common_models_766, NULL, NULL };

EneKind g_ene_common_kind_767 = { g_ene_common_waves_767, g_ene_common_models_767, NULL, NULL };

EneKind g_ene_common_kind_768 = { g_ene_common_waves_768, g_ene_common_models_768, NULL, NULL };

EneKind g_ene_common_kind_769 = { g_ene_common_waves_769, g_ene_common_models_769, NULL, NULL };

EneKind g_ene_common_kind_770 = { g_ene_common_waves_770, g_ene_common_models_770, NULL, NULL };

EneKind g_ene_common_kind_771 = { g_ene_common_waves_771, g_ene_common_models_771, NULL, NULL };

EneKind g_ene_common_kind_772 = { g_ene_common_waves_772, g_ene_common_models_772, NULL, NULL };

EneKind g_ene_common_kind_773 = { g_ene_common_waves_773, g_ene_common_models_773, NULL, NULL };

EneKind g_ene_common_kind_774 = { g_ene_common_waves_774, g_ene_common_models_774, NULL, NULL };

EneKind g_ene_common_kind_775 = { g_ene_common_waves_775, g_ene_common_models_775, NULL, NULL };

EneKind g_ene_common_kind_778 = { g_ene_common_waves_778, g_ene_common_models_778, NULL, g_ene_common_cols_778 };

EneKind g_ene_common_kind_780 = { g_ene_common_waves_780, g_ene_common_models_780, NULL, g_ene_common_cols_780 };

EneKind g_ene_common_kind_781 = { g_ene_common_waves_781, g_ene_common_models_781, NULL, g_ene_common_cols_781 };

EneKind g_ene_common_kind_782 = { g_ene_common_waves_782, g_ene_common_models_782, NULL, g_ene_common_cols_782 };

EneKind g_ene_common_kind_783 = { g_ene_common_waves_783, g_ene_common_models_783, NULL, NULL };

EneKind g_ene_common_kind_784 = { g_ene_common_waves_784, g_ene_common_models_784, NULL, NULL };

EneKind g_ene_common_kind_785 = { g_ene_common_waves_785, g_ene_common_models_785, NULL, g_ene_common_cols_785 };

EneKind g_ene_common_kind_786 = { g_ene_common_waves_786, g_ene_common_models_786, NULL, g_ene_common_cols_786 };

EneKind g_ene_common_kind_788 = { g_ene_common_waves_788, g_ene_common_models_788, NULL, NULL };

EneKind g_ene_common_kind_789 = { g_ene_common_waves_789, g_ene_common_models_789, NULL, NULL };

EneKind g_ene_common_kind_791 = { g_ene_common_waves_791, g_ene_common_models_791, NULL, NULL };

EneKind g_ene_common_kind_792 = { g_ene_common_waves_792, g_ene_common_models_792, NULL, NULL };

EneKind g_ene_common_kind_794 = { g_ene_common_waves_794, g_ene_common_models_794, NULL, NULL };

EneKind g_ene_common_kind_795 = { g_ene_common_waves_795, g_ene_common_models_795, NULL, NULL };

EneKind g_ene_common_kind_799 = { g_ene_common_waves_799, g_ene_common_models_799, NULL, g_ene_common_cols_799 };

EneKind g_ene_common_kind_800 = { g_ene_common_waves_800, g_ene_common_models_800, NULL, g_ene_common_cols_800 };

EneKind g_ene_common_kind_801 = { g_ene_common_waves_801, g_ene_common_models_801, NULL, g_ene_common_cols_801 };

EneKind g_ene_common_kind_802 = { g_ene_common_waves_802, g_ene_common_models_802, NULL, g_ene_common_cols_802 };

EneKind g_ene_common_kind_803 = { g_ene_common_waves_803, g_ene_common_models_803, NULL, g_ene_common_cols_803 };

EneKind g_ene_common_kind_807 = { g_ene_common_waves_807, g_ene_common_models_807, NULL, g_ene_common_cols_807 };

EneKind g_ene_common_kind_808 = { g_ene_common_waves_808, g_ene_common_models_808, NULL, g_ene_common_cols_808 };

EneKind g_ene_common_kind_810 = { g_ene_common_waves_810, g_ene_common_models_810, NULL, NULL };

EneKind g_ene_common_kind_811 = { g_ene_common_waves_811, g_ene_common_models_811, NULL, g_ene_common_cols_811 };

EneKind g_ene_common_kind_812 = { g_ene_common_waves_812, g_ene_common_models_812, NULL, NULL };

EneKind g_ene_common_kind_815 = { g_ene_common_waves_815, g_ene_common_models_815, NULL, g_ene_common_cols_815 };

EneKind g_ene_common_kind_816 = { g_ene_common_waves_816, g_ene_common_models_816, NULL, NULL };

EneKind g_ene_common_kind_817 = { g_ene_common_waves_817, g_ene_common_models_817, NULL, g_ene_common_cols_817 };

EneKind g_ene_common_kind_818 = { g_ene_common_waves_818, g_ene_common_models_818, NULL, g_ene_common_cols_818 };

EneKind g_ene_common_kind_819 = { g_ene_common_waves_819, g_ene_common_models_819, NULL, g_ene_common_cols_819 };

EneKind g_ene_common_kind_820 = { g_ene_common_waves_820, g_ene_common_models_820, NULL, g_ene_common_cols_820 };

EneKind g_ene_common_kind_822 = {
    g_ene_common_waves_822, g_ene_common_models_822, g_ene_common_tex_anims_822, g_ene_common_cols_822,
};

EneKind g_ene_common_kind_824 = { g_ene_common_waves_824, g_ene_common_models_824, NULL, NULL };

EneKind g_ene_common_kind_826 = { g_ene_common_waves_826, g_ene_common_models_826, NULL, NULL };

EneKind g_ene_common_kind_827 = { g_ene_common_waves_827, g_ene_common_models_827, NULL, g_ene_common_cols_827 };

EneKind g_ene_common_kind_828 = { g_ene_common_waves_828, g_ene_common_models_828, NULL, g_ene_common_cols_828 };

EneKind g_ene_common_kind_831 = { g_ene_common_waves_831, g_ene_common_models_831, NULL, NULL };

EneKind g_ene_common_kind_838 = { g_ene_common_waves_838, g_ene_common_models_838, NULL, NULL };

EneKind g_ene_common_kind_839 = { g_ene_common_waves_839, g_ene_common_models_839, NULL, NULL };

EneKind g_ene_common_kind_842 = { g_ene_common_waves_842, g_ene_common_models_842, NULL, g_ene_common_cols_842 };

EneKind g_ene_common_kind_848 = { g_ene_common_waves_848, g_ene_common_models_848, NULL, NULL };

EneKind g_ene_common_kind_849 = { g_ene_common_waves_849, g_ene_common_models_849, NULL, NULL };

EneKind g_ene_common_kind_850 = { g_ene_common_waves_850, g_ene_common_models_850, NULL, NULL };

EneKind g_ene_common_kind_851 = { g_ene_common_waves_851, g_ene_common_models_851, NULL, NULL };

EneKind g_ene_common_kind_853 = { g_ene_common_waves_853, g_ene_common_models_853, NULL, NULL };

EneKind g_ene_common_kind_854 = { g_ene_common_waves_854, g_ene_common_models_854, NULL, g_ene_common_cols_854 };

EneKind g_ene_common_kind_857 = { g_ene_common_waves_857, g_ene_common_models_857, g_ene_common_tex_anims_857, NULL };

EneKind g_ene_common_kind_858 = { g_ene_common_waves_858, g_ene_common_models_858, NULL, NULL };

EneKind g_ene_common_kind_859 = { g_ene_common_waves_859, g_ene_common_models_859, NULL, NULL };

EneKind g_ene_common_kind_864 = { g_ene_common_waves_864, g_ene_common_models_864, NULL, NULL };

EneKind g_ene_common_kind_865 = { g_ene_common_waves_865, g_ene_common_models_865, NULL, NULL };

EneKind g_ene_common_kind_869 = { g_ene_common_waves_869, g_ene_common_models_869, NULL, g_ene_common_cols_869 };

EneKind g_ene_common_kind_870 = { g_ene_common_waves_870, g_ene_common_models_870, NULL, g_ene_common_cols_870 };

EneKind g_ene_common_kind_871 = { g_ene_common_waves_871, g_ene_common_models_871, NULL, NULL };

EneKind g_ene_common_kind_872 = { g_ene_common_waves_872, g_ene_common_models_872, NULL, NULL };

EneKind g_ene_common_kind_873 = { g_ene_common_waves_873, g_ene_common_models_873, NULL, NULL };

EneKind g_ene_common_kind_874 = { g_ene_common_waves_874, g_ene_common_models_874, NULL, NULL };

EneKind g_ene_common_kind_878 = { g_ene_common_waves_878, g_ene_common_models_878, NULL, NULL };

EneKind g_ene_common_kind_879 = { g_ene_common_waves_879, g_ene_common_models_879, NULL, NULL };

EneKind g_ene_common_kind_880 = { g_ene_common_waves_880, g_ene_common_models_880, NULL, NULL };

EneKind g_ene_common_kind_881 = { g_ene_common_waves_881, g_ene_common_models_881, NULL, NULL };

EneKind g_ene_common_kind_882 = { g_ene_common_waves_882, g_ene_common_models_882, NULL, NULL };

EneKind g_ene_common_kind_883 = { g_ene_common_waves_883, g_ene_common_models_883, NULL, NULL };

EneKind g_ene_common_kind_884 = { g_ene_common_waves_884, g_ene_common_models_884, NULL, NULL };

EneKind g_ene_common_kind_885 = { g_ene_common_waves_885, g_ene_common_models_885, NULL, NULL };

EneKind g_ene_common_kind_886 = { g_ene_common_waves_886, g_ene_common_models_886, NULL, NULL };

EneKind g_ene_common_kind_887 = { g_ene_common_waves_887, g_ene_common_models_887, NULL, NULL };

EneKind g_ene_common_kind_888 = { g_ene_common_waves_888, g_ene_common_models_888, NULL, NULL };

EneKind g_ene_common_kind_889 = { g_ene_common_waves_889, g_ene_common_models_889, NULL, NULL };

EneKind g_ene_common_kind_890 = { g_ene_common_waves_890, g_ene_common_models_890, NULL, NULL };

EneKind g_ene_common_kind_891 = { g_ene_common_waves_891, g_ene_common_models_891, NULL, NULL };

EneKind g_ene_common_kind_892 = { g_ene_common_waves_892, g_ene_common_models_892, NULL, NULL };

EneKind g_ene_common_kind_893 = { g_ene_common_waves_893, g_ene_common_models_893, NULL, NULL };

EneKind g_ene_common_kind_894 = { g_ene_common_waves_894, g_ene_common_models_894, NULL, NULL };

EneKind g_ene_common_kind_895 = { g_ene_common_waves_895, g_ene_common_models_895, NULL, NULL };

EneKind g_ene_common_kind_896 = { g_ene_common_waves_896, g_ene_common_models_896, NULL, NULL };

EneKind g_ene_common_kind_897 = { g_ene_common_waves_897, g_ene_common_models_897, NULL, NULL };

EneKind g_ene_common_kind_898 = { g_ene_common_waves_898, g_ene_common_models_898, NULL, NULL };

EneKind g_ene_common_kind_899 = { g_ene_common_waves_899, g_ene_common_models_899, NULL, NULL };

EneKind g_ene_common_kind_900 = { g_ene_common_waves_900, g_ene_common_models_900, NULL, NULL };

EneKind g_ene_common_kind_901 = { g_ene_common_waves_901, g_ene_common_models_901, NULL, NULL };

EneKind g_ene_common_kind_902 = { g_ene_common_waves_902, g_ene_common_models_902, NULL, NULL };

EneKind g_ene_common_kind_903 = { g_ene_common_waves_903, g_ene_common_models_903, NULL, NULL };

EneKind g_ene_common_kind_904 = { g_ene_common_waves_904, g_ene_common_models_904, NULL, NULL };

EneKind g_ene_common_kind_905 = { g_ene_common_waves_905, g_ene_common_models_905, NULL, NULL };

EneKind g_ene_common_kind_906 = { g_ene_common_waves_906, g_ene_common_models_906, NULL, NULL };

EneKind g_ene_common_kind_907 = { g_ene_common_waves_907, g_ene_common_models_907, NULL, NULL };

EneKind g_ene_common_kind_908 = { g_ene_common_waves_908, g_ene_common_models_908, NULL, NULL };

EneKind g_ene_common_kind_909 = { g_ene_common_waves_909, g_ene_common_models_909, NULL, NULL };

EneKind g_ene_common_kind_910 = { g_ene_common_waves_910, g_ene_common_models_910, NULL, NULL };

EneKind g_ene_common_kind_911 = { g_ene_common_waves_911, g_ene_common_models_911, NULL, NULL };

EneKind g_ene_common_kind_912 = { g_ene_common_waves_912, g_ene_common_models_912, NULL, NULL };

EneKind g_ene_common_kind_913 = { g_ene_common_waves_913, g_ene_common_models_913, NULL, NULL };

EneKind g_ene_common_kind_914 = { g_ene_common_waves_914, g_ene_common_models_914, NULL, NULL };

EneKind g_ene_common_kind_915 = { g_ene_common_waves_915, g_ene_common_models_915, NULL, NULL };

EneKind g_ene_common_kind_916 = { g_ene_common_waves_916, g_ene_common_models_916, NULL, NULL };

EneKind g_ene_common_kind_917 = { g_ene_common_waves_917, g_ene_common_models_917, NULL, NULL };

EneKind g_ene_common_kind_918 = { g_ene_common_waves_918, g_ene_common_models_918, NULL, NULL };

EneKind g_ene_common_kind_919 = { g_ene_common_waves_919, g_ene_common_models_919, NULL, NULL };

EneKind g_ene_common_kind_920 = { g_ene_common_waves_920, g_ene_common_models_920, NULL, NULL };

EneKind g_ene_common_kind_921 = { g_ene_common_waves_921, g_ene_common_models_921, NULL, NULL };

EneKind g_ene_common_kind_922 = { g_ene_common_waves_922, g_ene_common_models_922, NULL, NULL };

EneKind g_ene_common_kind_923 = { g_ene_common_waves_923, g_ene_common_models_923, NULL, NULL };

EneKind g_ene_common_kind_924 = { g_ene_common_waves_924, g_ene_common_models_924, NULL, NULL };

EneKind g_ene_common_kind_925 = { g_ene_common_waves_925, g_ene_common_models_925, NULL, NULL };

EneKind g_ene_common_kind_926 = { g_ene_common_waves_926, g_ene_common_models_926, NULL, NULL };

EneKind g_ene_common_kind_927 = { g_ene_common_waves_927, g_ene_common_models_927, NULL, NULL };

EneKind g_ene_common_kind_928 = { g_ene_common_waves_928, g_ene_common_models_928, NULL, NULL };

EneKind g_ene_common_kind_929 = { g_ene_common_waves_929, g_ene_common_models_929, NULL, NULL };

EneKind g_ene_common_kind_930 = { g_ene_common_waves_930, g_ene_common_models_930, NULL, NULL };

EneKind g_ene_common_kind_931 = { g_ene_common_waves_931, g_ene_common_models_931, NULL, NULL };

EneKind g_ene_common_kind_932 = { g_ene_common_waves_932, g_ene_common_models_932, NULL, NULL };

EneKind g_ene_common_kind_933 = { g_ene_common_waves_933, g_ene_common_models_933, NULL, NULL };

EneKind g_ene_common_kind_934 = { g_ene_common_waves_934, g_ene_common_models_934, NULL, NULL };

EneKind g_ene_common_kind_935 = { g_ene_common_waves_935, g_ene_common_models_935, NULL, NULL };

EneKind g_ene_common_kind_936 = { g_ene_common_waves_936, g_ene_common_models_936, NULL, NULL };

EneKind g_ene_common_kind_937 = { g_ene_common_waves_937, g_ene_common_models_937, NULL, NULL };

EneKind g_ene_common_kind_938 = { g_ene_common_waves_938, g_ene_common_models_938, NULL, NULL };

EneKind g_ene_common_kind_939 = { g_ene_common_waves_939, g_ene_common_models_939, NULL, NULL };

EneKind g_ene_common_kind_940 = { g_ene_common_waves_940, g_ene_common_models_940, NULL, NULL };

EneKind g_ene_common_kind_941 = { g_ene_common_waves_941, g_ene_common_models_941, NULL, NULL };

EneKind g_ene_common_kind_942 = { g_ene_common_waves_942, g_ene_common_models_942, NULL, NULL };

EneKind g_ene_common_kind_943 = { g_ene_common_waves_943, g_ene_common_models_943, NULL, NULL };

EneKind g_ene_common_kind_944 = { g_ene_common_waves_944, g_ene_common_models_944, NULL, NULL };

EneKind g_ene_common_kind_945 = { g_ene_common_waves_945, g_ene_common_models_945, NULL, NULL };

EneKind g_ene_common_kind_946 = { g_ene_common_waves_946, g_ene_common_models_946, NULL, NULL };

EneKind g_ene_common_kind_948 = { g_ene_common_waves_948, g_ene_common_models_948, NULL, g_ene_common_cols_948 };

EneKind g_ene_common_kind_951 = { g_ene_common_waves_951, g_ene_common_models_951, NULL, NULL };

EneKind g_ene_common_kind_952 = { g_ene_common_waves_952, g_ene_common_models_952, NULL, NULL };

EneKind g_ene_common_kind_953 = { g_ene_common_waves_953, g_ene_common_models_953, NULL, NULL };

EneKind g_ene_common_kind_954 = { g_ene_common_waves_954, g_ene_common_models_954, NULL, NULL };

EneKind g_ene_common_kind_955 = { g_ene_common_waves_955, g_ene_common_models_955, NULL, NULL };

EneKind g_ene_common_kind_956 = { g_ene_common_waves_956, g_ene_common_models_956, NULL, NULL };

EneKind g_ene_common_kind_957 = { g_ene_common_waves_957, g_ene_common_models_957, NULL, NULL };

EneKind g_ene_common_kind_958 = { g_ene_common_waves_958, g_ene_common_models_958, NULL, NULL };

EneKind g_ene_common_kind_959 = { g_ene_common_waves_959, g_ene_common_models_959, NULL, NULL };

EneKind g_ene_common_kind_960 = { g_ene_common_waves_960, g_ene_common_models_960, NULL, NULL };

EneKind g_ene_common_kind_961 = { g_ene_common_waves_961, g_ene_common_models_961, NULL, NULL };

EneKind g_ene_common_kind_962 = { g_ene_common_waves_962, g_ene_common_models_962, NULL, NULL };

EneKind g_ene_common_kind_963 = { g_ene_common_waves_963, g_ene_common_models_963, NULL, NULL };

EneKind g_ene_common_kind_964 = { g_ene_common_waves_964, g_ene_common_models_964, NULL, NULL };

EneKind g_ene_common_kind_969 = { g_ene_common_waves_969, g_ene_common_models_969, NULL, g_ene_common_cols_969 };

EneKind g_ene_common_kind_970 = { g_ene_common_waves_970, g_ene_common_models_970, NULL, NULL };

EneKind g_ene_common_kind_971 = { g_ene_common_waves_971, g_ene_common_models_971, NULL, g_ene_common_cols_971 };

EneKind g_ene_common_kind_973 = { g_ene_common_waves_973, g_ene_common_models_973, NULL, NULL };

EneKind g_ene_common_kind_974 = { g_ene_common_waves_974, g_ene_common_models_974, NULL, NULL };

EneKind g_ene_common_kind_975 = { g_ene_common_waves_975, g_ene_common_models_975, NULL, NULL };

EneKind g_ene_common_kind_978 = { g_ene_common_waves_978, g_ene_common_models_978, NULL, NULL };

EneKind g_ene_common_kind_979 = { g_ene_common_waves_979, g_ene_common_models_979, NULL, NULL };

EneKind g_ene_common_kind_980 = { g_ene_common_waves_980, g_ene_common_models_980, NULL, NULL };

EneKind g_ene_common_kind_981 = { g_ene_common_waves_981, g_ene_common_models_981, NULL, NULL };

EneKind g_ene_common_kind_982 = { g_ene_common_waves_982, g_ene_common_models_982, NULL, NULL };

EneKind g_ene_common_kind_983 = { g_ene_common_waves_983, g_ene_common_models_983, NULL, g_ene_common_cols_983 };

EneKind g_ene_common_kind_984 = { g_ene_common_waves_984, g_ene_common_models_984, NULL, NULL };

EneKind g_ene_common_kind_994 = { g_ene_common_waves_994, g_ene_common_models_994, NULL, g_ene_common_cols_994 };

EneKind g_ene_common_kind_995 = { g_ene_common_waves_995, g_ene_common_models_995, NULL, g_ene_common_cols_995 };

EneKind g_ene_common_kind_996 = { g_ene_common_waves_996, g_ene_common_models_996, NULL, g_ene_common_cols_996 };

EneKind g_ene_common_kind_997 = { g_ene_common_waves_997, g_ene_common_models_997, NULL, g_ene_common_cols_997 };

EneKind g_ene_common_kind_998 = { g_ene_common_waves_998, g_ene_common_models_998, NULL, g_ene_common_cols_998 };

EneKind g_ene_common_kind_999 = { g_ene_common_waves_999, g_ene_common_models_999, NULL, g_ene_common_cols_999 };

EneKind g_ene_common_kind_1000 = { g_ene_common_waves_1000, g_ene_common_models_1000, NULL, NULL };

EneKind g_ene_common_kind_1001 = { g_ene_common_waves_1001, g_ene_common_models_1001, NULL, NULL };

EneKind g_ene_common_kind_1004 = { g_ene_common_waves_1004, g_ene_common_models_1004, NULL, NULL };

EneKind g_ene_common_kind_1005 = { g_ene_common_waves_1005, g_ene_common_models_1005, NULL, NULL };

EneKind g_ene_common_kind_1006 = { g_ene_common_waves_1006, g_ene_common_models_1006, NULL, NULL };

EneKind g_ene_common_kind_1009 = { g_ene_common_waves_1009, g_ene_common_models_1009, NULL, NULL };

EneKind g_ene_common_kind_1010 = { g_ene_common_waves_1010, g_ene_common_models_1010, NULL, NULL };

EneKind g_ene_common_kind_1011 = { g_ene_common_waves_1011, g_ene_common_models_1011, NULL, NULL };

EneKind g_ene_common_kind_1012 = { g_ene_common_waves_1012, g_ene_common_models_1012, NULL, NULL };

EneKind g_ene_common_kind_1013 = { g_ene_common_waves_1013, g_ene_common_models_1013, NULL, NULL };

EneKind g_ene_common_kind_1014 = { g_ene_common_waves_1014, g_ene_common_models_1014, NULL, NULL };

EneKind g_ene_common_kind_1015 = { g_ene_common_waves_1015, g_ene_common_models_1015, NULL, NULL };

EneKind g_ene_common_kind_1016 = { g_ene_common_waves_1016, g_ene_common_models_1016, NULL, NULL };

EneKind g_ene_common_kind_1017 = { g_ene_common_waves_1017, g_ene_common_models_1017, NULL, NULL };

EneKind g_ene_common_kind_1018 = { g_ene_common_waves_1018, g_ene_common_models_1018, NULL, NULL };

EneKind g_ene_common_kind_1019 = { g_ene_common_waves_1019, g_ene_common_models_1019, NULL, NULL };

EneKind g_ene_common_kind_1021 = { g_ene_common_waves_1021, g_ene_common_models_1021, NULL, NULL };

EneKind g_ene_common_kind_1022 = { g_ene_common_waves_1022, g_ene_common_models_1022, NULL, g_ene_common_cols_1022 };

EneKind g_ene_common_kind_1023 = { g_ene_common_waves_1023, g_ene_common_models_1023, NULL, g_ene_common_cols_1023 };

EneKind g_ene_common_kind_1026 = { g_ene_common_waves_1026, g_ene_common_models_1026, NULL, NULL };

EneKind g_ene_common_kind_1027 = { g_ene_common_waves_1027, g_ene_common_models_1027, NULL, NULL };

EneKind g_ene_common_kind_1028 = { g_ene_common_waves_1028, g_ene_common_models_1028, NULL, NULL };

EneKind g_ene_common_kind_1029 = { g_ene_common_waves_1029, g_ene_common_models_1029, NULL, NULL };

EneKind g_ene_common_kind_1030 = { g_ene_common_waves_1030, g_ene_common_models_1030, NULL, NULL };

EneKind *g_ene_common_kinds[1030] = {
    &g_ene_common_kind_1,
    &g_ene_common_kind_2,
    &g_ene_common_kind_3,
    &g_ene_common_kind_4,
    &g_ene_common_kind_5,
    &g_ene_common_kind_6,
    &g_ene_common_kind_7,
    &g_ene_common_kind_8,
    &g_ene_common_kind_9,
    &g_ene_common_kind_10,
    &g_ene_common_kind_11,
    &g_ene_common_kind_12,
    &g_ene_common_kind_13,
    &g_ene_common_kind_14,
    &g_ene_common_kind_15,
    &g_ene_common_kind_16,
    &g_ene_common_kind_17,
    &g_ene_common_kind_18,
    &g_ene_common_kind_19,
    &g_ene_common_kind_20,
    &g_ene_common_kind_21,
    &g_ene_common_kind_22,
    &g_ene_common_kind_23,
    &g_ene_common_kind_24,
    &g_ene_common_kind_25,
    &g_ene_common_kind_26,
    &g_ene_common_kind_27,
    &g_ene_common_kind_28,
    &g_ene_common_kind_29,
    &g_ene_common_kind_30,
    &g_ene_common_kind_31,
    &g_ene_common_kind_32,
    &g_ene_common_kind_33,
    &g_ene_common_kind_34,
    &g_ene_common_kind_35,
    &g_ene_common_kind_36,
    &g_ene_common_kind_37,
    &g_ene_common_kind_38,
    &g_ene_common_kind_39,
    &g_ene_common_kind_40,
    &g_ene_common_kind_41,
    &g_ene_common_kind_42,
    &g_ene_common_kind_43,
    &g_ene_common_kind_44,
    &g_ene_common_kind_45,
    &g_ene_common_kind_46,
    &g_ene_common_kind_47,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_121,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_126,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_133,
    &g_ene_common_kind_134,
    &g_ene_common_kind_135,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_139,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_145,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_202,
    &g_ene_common_kind_203,
    &g_ene_common_kind_204,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_250,
    &g_ene_common_kind_251,
    NULL,
    &g_ene_common_kind_253,
    NULL,
    &g_ene_common_kind_255,
    &g_ene_common_kind_256,
    NULL,
    &g_ene_common_kind_258,
    &g_ene_common_kind_259,
    &g_ene_common_kind_260,
    &g_ene_common_kind_261,
    &g_ene_common_kind_262,
    &g_ene_common_kind_263,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_268,
    &g_ene_common_kind_269,
    &g_ene_common_kind_270,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_300,
    &g_ene_common_kind_301,
    &g_ene_common_kind_302,
    &g_ene_common_kind_303,
    &g_ene_common_kind_304,
    &g_ene_common_kind_305,
    &g_ene_common_kind_306,
    &g_ene_common_kind_307,
    &g_ene_common_kind_308,
    &g_ene_common_kind_309,
    &g_ene_common_kind_310,
    &g_ene_common_kind_311,
    &g_ene_common_kind_312,
    &g_ene_common_kind_313,
    &g_ene_common_kind_314,
    NULL,
    &g_ene_common_kind_316,
    &g_ene_common_kind_317,
    &g_ene_common_kind_318,
    &g_ene_common_kind_319,
    &g_ene_common_kind_320,
    &g_ene_common_kind_321,
    &g_ene_common_kind_322,
    &g_ene_common_kind_323,
    &g_ene_common_kind_324,
    &g_ene_common_kind_325,
    NULL,
    &g_ene_common_kind_327,
    &g_ene_common_kind_328,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_400,
    &g_ene_common_kind_401,
    &g_ene_common_kind_402,
    &g_ene_common_kind_403,
    &g_ene_common_kind_404,
    &g_ene_common_kind_405,
    &g_ene_common_kind_406,
    &g_ene_common_kind_407,
    &g_ene_common_kind_408,
    &g_ene_common_kind_409,
    NULL,
    &g_ene_common_kind_411,
    NULL,
    &g_ene_common_kind_413,
    &g_ene_common_kind_414,
    NULL,
    &g_ene_common_kind_416,
    &g_ene_common_kind_417,
    &g_ene_common_kind_418,
    &g_ene_common_kind_419,
    &g_ene_common_kind_420,
    NULL,
    &g_ene_common_kind_422,
    NULL,
    NULL,
    &g_ene_common_kind_425,
    &g_ene_common_kind_426,
    &g_ene_common_kind_427,
    &g_ene_common_kind_428,
    &g_ene_common_kind_429,
    &g_ene_common_kind_430,
    &g_ene_common_kind_431,
    &g_ene_common_kind_432,
    &g_ene_common_kind_433,
    &g_ene_common_kind_434,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_441,
    &g_ene_common_kind_442,
    &g_ene_common_kind_443,
    &g_ene_common_kind_444,
    NULL,
    &g_ene_common_kind_446,
    NULL,
    &g_ene_common_kind_448,
    &g_ene_common_kind_449,
    NULL,
    &g_ene_common_kind_451,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_500,
    NULL,
    NULL,
    &g_ene_common_kind_503,
    &g_ene_common_kind_504,
    &g_ene_common_kind_505,
    NULL,
    &g_ene_common_kind_507,
    &g_ene_common_kind_508,
    &g_ene_common_kind_509,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_550,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_570,
    NULL,
    &g_ene_common_kind_572,
    NULL,
    NULL,
    &g_ene_common_kind_575,
    &g_ene_common_kind_576,
    NULL,
    &g_ene_common_kind_578,
    &g_ene_common_kind_579,
    NULL,
    &g_ene_common_kind_581,
    NULL,
    &g_ene_common_kind_583,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_589,
    &g_ene_common_kind_590,
    &g_ene_common_kind_591,
    &g_ene_common_kind_592,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_598,
    NULL,
    &g_ene_common_kind_600,
    &g_ene_common_kind_601,
    &g_ene_common_kind_602,
    &g_ene_common_kind_603,
    &g_ene_common_kind_604,
    &g_ene_common_kind_605,
    &g_ene_common_kind_606,
    &g_ene_common_kind_607,
    &g_ene_common_kind_608,
    &g_ene_common_kind_609,
    &g_ene_common_kind_610,
    &g_ene_common_kind_611,
    &g_ene_common_kind_612,
    &g_ene_common_kind_613,
    NULL,
    &g_ene_common_kind_615,
    &g_ene_common_kind_616,
    &g_ene_common_kind_617,
    &g_ene_common_kind_618,
    &g_ene_common_kind_619,
    &g_ene_common_kind_620,
    &g_ene_common_kind_621,
    &g_ene_common_kind_622,
    &g_ene_common_kind_623,
    &g_ene_common_kind_624,
    &g_ene_common_kind_625,
    &g_ene_common_kind_626,
    &g_ene_common_kind_627,
    &g_ene_common_kind_628,
    &g_ene_common_kind_629,
    &g_ene_common_kind_630,
    &g_ene_common_kind_631,
    &g_ene_common_kind_632,
    &g_ene_common_kind_633,
    NULL,
    &g_ene_common_kind_635,
    &g_ene_common_kind_636,
    &g_ene_common_kind_637,
    NULL,
    &g_ene_common_kind_639,
    &g_ene_common_kind_640,
    &g_ene_common_kind_641,
    &g_ene_common_kind_642,
    &g_ene_common_kind_643,
    &g_ene_common_kind_644,
    &g_ene_common_kind_645,
    &g_ene_common_kind_646,
    NULL,
    NULL,
    &g_ene_common_kind_649,
    &g_ene_common_kind_650,
    NULL,
    &g_ene_common_kind_652,
    NULL,
    &g_ene_common_kind_654,
    &g_ene_common_kind_655,
    NULL,
    NULL,
    &g_ene_common_kind_658,
    &g_ene_common_kind_659,
    &g_ene_common_kind_660,
    &g_ene_common_kind_661,
    &g_ene_common_kind_662,
    &g_ene_common_kind_663,
    &g_ene_common_kind_664,
    &g_ene_common_kind_665,
    &g_ene_common_kind_666,
    &g_ene_common_kind_667,
    &g_ene_common_kind_668,
    &g_ene_common_kind_669,
    &g_ene_common_kind_670,
    &g_ene_common_kind_671,
    NULL,
    &g_ene_common_kind_673,
    &g_ene_common_kind_674,
    &g_ene_common_kind_675,
    &g_ene_common_kind_676,
    &g_ene_common_kind_677,
    &g_ene_common_kind_678,
    &g_ene_common_kind_679,
    &g_ene_common_kind_680,
    &g_ene_common_kind_681,
    &g_ene_common_kind_682,
    &g_ene_common_kind_683,
    &g_ene_common_kind_684,
    &g_ene_common_kind_685,
    &g_ene_common_kind_686,
    &g_ene_common_kind_687,
    &g_ene_common_kind_688,
    &g_ene_common_kind_689,
    &g_ene_common_kind_690,
    &g_ene_common_kind_691,
    &g_ene_common_kind_692,
    &g_ene_common_kind_693,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_701,
    &g_ene_common_kind_702,
    &g_ene_common_kind_703,
    &g_ene_common_kind_704,
    &g_ene_common_kind_705,
    &g_ene_common_kind_706,
    NULL,
    &g_ene_common_kind_708,
    &g_ene_common_kind_709,
    &g_ene_common_kind_710,
    &g_ene_common_kind_711,
    &g_ene_common_kind_712,
    &g_ene_common_kind_713,
    &g_ene_common_kind_714,
    &g_ene_common_kind_715,
    &g_ene_common_kind_716,
    &g_ene_common_kind_717,
    &g_ene_common_kind_718,
    NULL,
    NULL,
    &g_ene_common_kind_721,
    &g_ene_common_kind_722,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_726,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_730,
    &g_ene_common_kind_731,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_751,
    &g_ene_common_kind_752,
    &g_ene_common_kind_753,
    &g_ene_common_kind_754,
    &g_ene_common_kind_755,
    &g_ene_common_kind_756,
    &g_ene_common_kind_757,
    &g_ene_common_kind_758,
    &g_ene_common_kind_759,
    &g_ene_common_kind_760,
    &g_ene_common_kind_761,
    &g_ene_common_kind_762,
    &g_ene_common_kind_763,
    &g_ene_common_kind_764,
    &g_ene_common_kind_765,
    &g_ene_common_kind_766,
    &g_ene_common_kind_767,
    &g_ene_common_kind_768,
    &g_ene_common_kind_769,
    &g_ene_common_kind_770,
    &g_ene_common_kind_771,
    &g_ene_common_kind_772,
    &g_ene_common_kind_773,
    &g_ene_common_kind_774,
    &g_ene_common_kind_775,
    NULL,
    NULL,
    &g_ene_common_kind_778,
    NULL,
    &g_ene_common_kind_780,
    &g_ene_common_kind_781,
    &g_ene_common_kind_782,
    &g_ene_common_kind_783,
    &g_ene_common_kind_784,
    &g_ene_common_kind_785,
    &g_ene_common_kind_786,
    NULL,
    &g_ene_common_kind_788,
    &g_ene_common_kind_789,
    NULL,
    &g_ene_common_kind_791,
    &g_ene_common_kind_792,
    NULL,
    &g_ene_common_kind_794,
    &g_ene_common_kind_795,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_799,
    &g_ene_common_kind_800,
    &g_ene_common_kind_801,
    &g_ene_common_kind_802,
    &g_ene_common_kind_803,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_807,
    &g_ene_common_kind_808,
    NULL,
    &g_ene_common_kind_810,
    &g_ene_common_kind_811,
    &g_ene_common_kind_812,
    NULL,
    NULL,
    &g_ene_common_kind_815,
    &g_ene_common_kind_816,
    &g_ene_common_kind_817,
    &g_ene_common_kind_818,
    &g_ene_common_kind_819,
    &g_ene_common_kind_820,
    NULL,
    &g_ene_common_kind_822,
    NULL,
    &g_ene_common_kind_824,
    NULL,
    &g_ene_common_kind_826,
    &g_ene_common_kind_827,
    &g_ene_common_kind_828,
    NULL,
    NULL,
    &g_ene_common_kind_831,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_838,
    &g_ene_common_kind_839,
    NULL,
    NULL,
    &g_ene_common_kind_842,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_848,
    &g_ene_common_kind_849,
    &g_ene_common_kind_850,
    &g_ene_common_kind_851,
    NULL,
    &g_ene_common_kind_853,
    &g_ene_common_kind_854,
    NULL,
    NULL,
    &g_ene_common_kind_857,
    &g_ene_common_kind_858,
    &g_ene_common_kind_859,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_864,
    &g_ene_common_kind_865,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_869,
    &g_ene_common_kind_870,
    &g_ene_common_kind_871,
    &g_ene_common_kind_872,
    &g_ene_common_kind_873,
    &g_ene_common_kind_874,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_878,
    &g_ene_common_kind_879,
    &g_ene_common_kind_880,
    &g_ene_common_kind_881,
    &g_ene_common_kind_882,
    &g_ene_common_kind_883,
    &g_ene_common_kind_884,
    &g_ene_common_kind_885,
    &g_ene_common_kind_886,
    &g_ene_common_kind_887,
    &g_ene_common_kind_888,
    &g_ene_common_kind_889,
    &g_ene_common_kind_890,
    &g_ene_common_kind_891,
    &g_ene_common_kind_892,
    &g_ene_common_kind_893,
    &g_ene_common_kind_894,
    &g_ene_common_kind_895,
    &g_ene_common_kind_896,
    &g_ene_common_kind_897,
    &g_ene_common_kind_898,
    &g_ene_common_kind_899,
    &g_ene_common_kind_900,
    &g_ene_common_kind_901,
    &g_ene_common_kind_902,
    &g_ene_common_kind_903,
    &g_ene_common_kind_904,
    &g_ene_common_kind_905,
    &g_ene_common_kind_906,
    &g_ene_common_kind_907,
    &g_ene_common_kind_908,
    &g_ene_common_kind_909,
    &g_ene_common_kind_910,
    &g_ene_common_kind_911,
    &g_ene_common_kind_912,
    &g_ene_common_kind_913,
    &g_ene_common_kind_914,
    &g_ene_common_kind_915,
    &g_ene_common_kind_916,
    &g_ene_common_kind_917,
    &g_ene_common_kind_918,
    &g_ene_common_kind_919,
    &g_ene_common_kind_920,
    &g_ene_common_kind_921,
    &g_ene_common_kind_922,
    &g_ene_common_kind_923,
    &g_ene_common_kind_924,
    &g_ene_common_kind_925,
    &g_ene_common_kind_926,
    &g_ene_common_kind_927,
    &g_ene_common_kind_928,
    &g_ene_common_kind_929,
    &g_ene_common_kind_930,
    &g_ene_common_kind_931,
    &g_ene_common_kind_932,
    &g_ene_common_kind_933,
    &g_ene_common_kind_934,
    &g_ene_common_kind_935,
    &g_ene_common_kind_936,
    &g_ene_common_kind_937,
    &g_ene_common_kind_938,
    &g_ene_common_kind_939,
    &g_ene_common_kind_940,
    &g_ene_common_kind_941,
    &g_ene_common_kind_942,
    &g_ene_common_kind_943,
    &g_ene_common_kind_944,
    &g_ene_common_kind_945,
    &g_ene_common_kind_946,
    NULL,
    &g_ene_common_kind_948,
    NULL,
    NULL,
    &g_ene_common_kind_951,
    &g_ene_common_kind_952,
    &g_ene_common_kind_953,
    &g_ene_common_kind_954,
    &g_ene_common_kind_955,
    &g_ene_common_kind_956,
    &g_ene_common_kind_957,
    &g_ene_common_kind_958,
    &g_ene_common_kind_959,
    &g_ene_common_kind_960,
    &g_ene_common_kind_961,
    &g_ene_common_kind_962,
    &g_ene_common_kind_963,
    &g_ene_common_kind_964,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_969,
    &g_ene_common_kind_970,
    &g_ene_common_kind_971,
    NULL,
    &g_ene_common_kind_973,
    &g_ene_common_kind_974,
    &g_ene_common_kind_975,
    NULL,
    NULL,
    &g_ene_common_kind_978,
    &g_ene_common_kind_979,
    &g_ene_common_kind_980,
    &g_ene_common_kind_981,
    &g_ene_common_kind_982,
    &g_ene_common_kind_983,
    &g_ene_common_kind_984,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &g_ene_common_kind_994,
    &g_ene_common_kind_995,
    &g_ene_common_kind_996,
    &g_ene_common_kind_997,
    &g_ene_common_kind_998,
    &g_ene_common_kind_999,
    &g_ene_common_kind_1000,
    &g_ene_common_kind_1001,
    NULL,
    NULL,
    &g_ene_common_kind_1004,
    &g_ene_common_kind_1005,
    &g_ene_common_kind_1006,
    NULL,
    NULL,
    &g_ene_common_kind_1009,
    &g_ene_common_kind_1010,
    &g_ene_common_kind_1011,
    &g_ene_common_kind_1012,
    &g_ene_common_kind_1013,
    &g_ene_common_kind_1014,
    &g_ene_common_kind_1015,
    &g_ene_common_kind_1016,
    &g_ene_common_kind_1017,
    &g_ene_common_kind_1018,
    &g_ene_common_kind_1019,
    NULL,
    &g_ene_common_kind_1021,
    &g_ene_common_kind_1022,
    &g_ene_common_kind_1023,
    NULL,
    NULL,
    &g_ene_common_kind_1026,
    &g_ene_common_kind_1027,
    &g_ene_common_kind_1028,
    &g_ene_common_kind_1029,
    &g_ene_common_kind_1030,
};
// clang-format on

void ene_common_nop(Task *task, ObjSolid *nodes) {}

void ene_common_explosion_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 180, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_MOVE;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(kouka_bmb1_act);
}

void kouka_bmb1_act(Task *task, ObjSolid *obj)
{
    PRINTF(("kouka_bmb1_act %x %x \n", task->Eflags_08, task->Eeffect_silent));

    if (task->Etimer--) {
        return;
    }

    if (task->Eeffect_silent != 1) {
        if (task->Eflags_08 & ENE_ATTR_SOUND_FLAT) {
            if (task->Eflags_08 & ENE_ATTR_SOUND_106) {
                SdSet(0x106);
            } else {
                SdSet(0x105);
            }
        } else if (task->Eflags_08 & ENE_ATTR_SOUND_106) {
            sd_location_play_solid_yaw_range(0x106, g_cam_main_cam, obj, 1600.0f);
        } else {
            sd_location_play_solid_yaw_range(0x105, g_cam_main_cam, obj, 1600.0f);
        }
    }

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eeffect_alpha = 0xF8;
    ene_util_set_model(task, 4);
    ene_util_face_cam(task);
    ocs_player_tex_anim_set(task, 1, 1.2f, 0);
    tsk_chg(ene_common_explosion_fade);
}

void ene_common_explosion_fade(Task *task, ObjSolid *obj)
{
    task->Eeffect_alpha -= 248.0 / 30;
    ene_util_env_color_dl(task, task->Eeffect_alpha, 0, 0, 0);

    if (task->Eeffect_alpha < 248.0 / 30) {
        tsk_kill_self_and_children();
    }
}

void ene_common_explosion_air_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)ene_move_fade_dl(task, 180, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_MOVE;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(kouka_bmb1_act2);
}

void kouka_bmb1_act2(Task *task, ObjSolid *obj)
{
    PRINTF(("kouka_bmb1_act2 %x %x \n", task->Eflags_08, task->Eeffect_silent));

    if (task->Etimer--) {
        return;
    }

    if (task->Eflags_08 & ENE_ATTR_SOUND_FLAT) {
        if (task->Eflags_08 & ENE_ATTR_SOUND_106) {
            SdSet(0x106);
        } else {
            SdSet(0x105);
        }
    } else if (task->Eflags_08 & ENE_ATTR_SOUND_106) {
        sd_location_play_solid_yaw_range(0x106, g_cam_main_cam, obj, 1600.0f);
    } else {
        sd_location_play_solid_yaw_range(0x105, g_cam_main_cam, obj, 1600.0f);
    }

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eeffect_alpha = 0xF8;
    ene_util_set_model(task, 3);
    ene_util_face_cam(task);
    ocs_player_tex_anim_set(task, 0, 1.2f, 0);
    tsk_chg(ene_common_explosion_air_fade);
}

void ene_common_explosion_air_fade(Task *task, ObjSolid *obj)
{
    task->Eeffect_alpha -= 248.0 / 30;
    ene_move_fade_dl(task, task->Eeffect_alpha, 0, 0, 0);

    if (task->Eeffect_alpha < 248.0 / 30) {
        tsk_kill_self_and_children();
    }
}

void ene_common_big_explosion_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 180, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_MOVE;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_big_explosion_start);
}

void ene_common_big_explosion_start(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    if (task->Eflags_08 & ENE_ATTR_SOUND_FLAT) {
        if (task->Eflags_08 & ENE_ATTR_SOUND_10B) {
            SdSet2(0x10B);
        } else {
            SdSet2(0x107);
        }
    } else if (task->Eflags_08 & ENE_ATTR_SOUND_10B) {
        sd_location_play_solid_yaw_range(0x10B, g_cam_main_cam, obj, 1600.0f);
    } else {
        sd_location_play_solid_yaw_range(0x107, g_cam_main_cam, obj, 1600.0f);
    }

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eeffect_alpha = 0xFC;
    ene_util_set_model(task, 4);
    ene_util_face_cam(task);
    ocs_player_tex_anim_set(task, 1, 1.2f, 0);
    tsk_chg(ene_common_big_explosion_fade);
}

void ene_common_big_explosion_fade(Task *task, ObjSolid *obj)
{
    task->Eeffect_alpha -= 252.0 / 30;
    ene_util_env_color_dl(task, task->Eeffect_alpha, 0, 0, 0);

    if (task->Eeffect_alpha < 252.0 / 30) {
        tsk_kill_self_and_children();
    }
}

void ene_common_big_explosion_air_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 180, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_MOVE;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_big_explosion_air_start);
}

void ene_common_big_explosion_air_start(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    if (task->Eflags_08 & ENE_ATTR_SOUND_FLAT) {
        SdSet2(0x107);
    } else {
        sd_location_play_solid_yaw_range(0x107, g_cam_main_cam, obj, 1600.0f);
    }

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eeffect_alpha = 0xFC;
    ene_util_set_model(task, 3);
    ene_util_face_cam(task);
    ocs_player_tex_anim_set(task, 0, 1.2f, 0);
    tsk_chg(ene_common_big_explosion_air_fade);
}

void ene_common_big_explosion_air_fade(Task *task, ObjSolid *obj)
{
    task->Eeffect_alpha -= 252.0 / 30;
    ene_util_env_color_dl(task, task->Eeffect_alpha, 0, 0, 0);

    if (task->Eeffect_alpha < 252.0 / 30) {
        tsk_kill_self_and_children();
    }
}

void ene_common_ring_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 180, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_MOVE;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_ring_start);
}

void ene_common_ring_start(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    obj->rx = obj->ry = obj->rz = 0;

    if (!(task->Eeffect_ring_flags & 1)) {
        obj->ty -= 5.0f;
    }
    if (task->Eeffect_ring_flags & 2) {
        obj->rx = 0x200;
    }

    task->Eeffect_alpha = 0xFA;
    task->Eeffect_growth = 0.95f;
    ene_util_set_model(task, 8);
    tsk_chg(ene_common_ring_grow);
}

void ene_common_ring_grow(Task *task, ObjSolid *obj)
{
    obj->ry += 0x80;
    task->Eeffect_alpha -= 10;
    ene_util_env_color_dl(task, task->Eeffect_alpha, 0, 0, 0);

    if (task->Eeffect_growth < 1.11) {
        task->Eeffect_growth += 0.0068;
        ene_util_scale_by(task, task->Eeffect_growth);
    }

    if (task->Eeffect_alpha == 0) {
        tsk_kill_self_and_children();
    }
}

void ene_common_sparkle_init(Task *task, ObjSolid *obj)
{
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 180, 255, 255, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_sparkle_start);
}

void ene_common_sparkle_start(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eeffect_alpha = 0xFC;

    if (task->Evy == 0.0f) {
        task->Evy = 0.4f;
    }

    ene_util_set_model(task, 5);
    ene_util_face_cam(task);
    ene_util_scale_by(task, 0.9f);
    ocs_player_tex_anim_set(task, 1, 1.0f, 1);
    tsk_chg(ene_common_sparkle_rise);
}

void ene_common_sparkle_rise(Task *task, ObjSolid *obj)
{
    ene_util_scale_add(task, -0.0012f);
    task->Eeffect_alpha -= 12;
    ene_util_env_color_dl(task, task->Eeffect_alpha, 255, task->Eeffect_alpha, 0);

    if (task->Eeffect_alpha == 0) {
        tsk_kill_self_and_children();
    }
}

void ene_common_smoke_init(Task *task, ObjSolid *obj)
{
    if (task->Eflags_08 & ENE_ATTR_SMOKE_BLACK) {
        obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 180, 0, 0, 0)
                                  | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    } else if (task->Eflags_08 & ENE_ATTR_SMOKE_RED) {
        obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 180, 0, 0, 0)
                                  | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    } else {
        obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 180, 250, 250, 250)
                                  | ANIME_GLIST_COPY);
    }

    task->Eflags_04 = ENE_FLAG_MOVE;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_smoke_start);
}

void ene_common_smoke_start(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eeffect_alpha = 0xF0;
    ene_util_set_model(task, 6);
    ene_util_face_cam(task);
    ocs_player_tex_anim_set(task, 2, 1.0f, 1);
    tsk_chg(ene_common_smoke_fade);
}

void ene_common_smoke_fade(Task *task, ObjSolid *obj)
{
    task->Eeffect_alpha -= 16;

    if (task->Eflags_08 & ENE_ATTR_SMOKE_BLACK) {
        ene_util_env_color_dl(task, task->Eeffect_alpha, 0, 0, 0);
    } else if (task->Eflags_08 & ENE_ATTR_SMOKE_RED) {
        ene_util_env_color_dl(task, task->Eeffect_alpha, 250, 0, 0);
    } else {
        ene_util_env_color_dl(task, task->Eeffect_alpha, 250, 250, 250);
    }

    if (task->Eeffect_alpha == 0) {
        tsk_kill_self_and_children();
    }
}

void ene_common_flame_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 180, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_MOVE;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_flame_start);
}

void ene_common_flame_start(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eeffect_alpha = 0xF0;
    task->Eeffect_growth = 1.0f;

    ene_util_set_model(task, 6);
    ene_util_face_cam(task);
    ocs_player_tex_anim_set(task, 2, 1.0f, 1);
    tsk_chg(ene_common_flame_grow);
}

void ene_common_flame_grow(Task *task, ObjSolid *obj)
{
    if (task->Eeffect_growth > 0.0f) {
        task->Eeffect_growth += 0.0004;
    }

    ene_util_scale_by(task, task->Eeffect_growth);
    task->Eeffect_alpha -= 8;
    ene_util_env_color_dl(task, task->Eeffect_alpha, 0, 0, 0);

    if (task->Eeffect_alpha == 0) {
        tsk_kill_self_and_children();
    }
}

void ene_common_debris_init(Task *task, ObjSolid *nodes)
{
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_debris_start);
}

void ene_common_debris_start(Task *task, ObjSolid *obj)
{
    float size;

    PRINTF(("kaiten \n"));

    if (task->Etimer--) {
        return;
    }

    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 255, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_GRAVITY;
    task->Egravity = 10;
    task->Etype2 = 126;

    ene_util_set_model_scaled(task, 0);
    task->Edebris_alpha = 0xF0;
    size = ene_util_rand(30);
    obj->sx = (task->Edebris_size + 1) * (size / 100.0 + 0.2);
    size = ene_util_rand(30);
    obj->sy = (task->Edebris_size + 1) * (size / 100.0 + 0.2);
    size = ene_util_rand(30);
    obj->sz = (task->Edebris_size + 1) * (size / 100.0 + 0.2);

    task->Evx *= task->Edebris_size + 1;
    task->Evy *= task->Edebris_size + 1;
    task->Evz *= task->Edebris_size + 1;
    task->Egravity *= task->Edebris_size + 1;
    task->Etimer = 120;
    task->Edebris_rx = ene_util_rand(40) & ANGLE_MASK;
    task->Edebris_ry = ene_util_rand(40) & ANGLE_MASK;
    task->Edebris_rz = ene_util_rand(40) & ANGLE_MASK;
    task->Ebounce_vy = task->Evy;
    tsk_chg(ene_common_debris_move);
}

void ene_common_debris_move(Task *task, ObjSolid *obj)
{
    obj->rx = (task->Edebris_rx + obj->rx) & ANGLE_MASK;
    obj->ry = (task->Edebris_ry + obj->ry) & ANGLE_MASK;
    obj->rz = (task->Edebris_rz + obj->rz) & ANGLE_MASK;

    if (task->Ebounce_vy < 1.0) {
        task->Edebris_alpha -= 30;
        ene_util_env_color_dl(task, task->Edebris_alpha, 0, 0, 0);
    }

    if (task->Edebris_alpha == 0) {
        tsk_kill_self_and_children();
        return;
    }

    if (task->Evy <= 0.0f && vram_is_inside(obj->tx, obj->ty, obj->tz)) {
        task->Evy = task->Ebounce_vy / 1.5;
        task->Ebounce_vy = task->Evy;

        if (task->Evy < 0.5) {
            tsk_kill_self_and_children();
            return;
        }
    }

    if (task->Etimer-- == 0) {
        tsk_kill_self_and_children();
    }
}

void ene_common_ice_piece_init(Task *task, ObjSolid *nodes)
{
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_ice_piece_start);
}

void ene_common_ice_piece_start(Task *task, ObjSolid *obj)
{
    float size;

    if (task->Etimer--) {
        return;
    }

    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 255, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_GRAVITY;
    task->Egravity = 10;
    task->Etype2 = 126;

    ene_util_set_model_scaled(task, 1);
    task->Edebris_alpha = 0xF0;
    size = ene_util_rand(30);
    obj->sx = (task->Edebris_size + 1) * (size / 100.0 + 0.5);
    size = ene_util_rand(30);
    obj->sy = (task->Edebris_size + 1) * (size / 100.0 + 0.5);
    size = ene_util_rand(30);
    obj->sz = (task->Edebris_size + 1) * (size / 100.0 + 0.5);

    task->Evx *= task->Edebris_size + 1;
    task->Evy *= task->Edebris_size + 1;
    task->Evz *= task->Edebris_size + 1;
    task->Egravity *= task->Edebris_size + 1;
    task->Etimer = 120;
    task->Edebris_rx = ene_util_rand(40) & ANGLE_MASK;
    task->Edebris_ry = ene_util_rand(40) & ANGLE_MASK;
    task->Edebris_rz = ene_util_rand(40) & ANGLE_MASK;
    task->Ebounce_vy = task->Evy;
    tsk_chg(ene_common_debris_move);
}

void ene_common_ice_block_init(Task *task, ObjSolid *obj)
{
    Task *owner = task->Eice_block_target;

    if (owner == NULL) {
        tsk_kill_self_and_children();

#ifndef JAPAN_0
        return;
#endif
    }

    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 120, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_HITTABLE
                    | ENE_FLAG_RIDEABLE;
    task->Ecol_entry = 0;
    ene_util_set_hit_cylinder(task, (int)(obj->sx * 100.0f), (int)(obj->sx * 100.0f), 0);
    obj->sx *= owner->Ecol_width / 5.0;
    obj->sy *= owner->Ecol_height / 10.0;
    obj->sz *= owner->Ecol_depth / 5.0;
    obj->ty += owner->Ecol_offset_y;

    task->Etimer = 250;
    task->Etype2 = 126;
    ene_util_set_model(task, 2);
    (*sd_location_play_solid_yaw_range)(0x2A7, g_cam_main_cam, obj, 800.0f);

    if (owner->Eflags_08 & ENE_ATTR_FREEZE_ALWAYS) {
        tsk_chg(ene_common_ice_block_wait);
    } else {
        task->Eflags_04 =
            ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_HITTABLE;
        task->Etimer = 15;
        tsk_chg(ene_common_ice_block_burst);
    }
}

void ene_common_ice_block_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etimer = 40;
    tsk_chg(ene_common_ice_block_thaw);
}

void ene_common_ice_block_thaw(Task *task, ObjSolid *obj)
{
    ObjSolid *owner_model;
    Task *big_piece;
    Task *owner = task->Eice_block_target;
    Task *piece;
    unsigned int i;
    unsigned short angle;

    if (owner != NULL) {
        if (task->Etimer & 1) {
            owner_model = (ObjSolid *)owner->obj_head;
            owner_model->tx += 1 - (task->Etimer & 2);
            obj->tx += 1 - (task->Etimer & 2);
        }

        if (task->Etimer--) {
            return;
        }

        for (i = 0; i < 7; i++) {
            piece = (*ene_util_create_child)(task, ene_common_ice_piece_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                angle = i * 0xAA;
                piece->Evx = (*trig_sin)(angle) * 1.0;
                piece->Evy = 2.5f;
                piece->Evz = (*trig_cos)(angle) * 1.0;
                piece->Etimer = 0;
            }
        }

        big_piece = ene_util_create_child(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (big_piece != NULL) {
            ene_util_scale_by(big_piece, 3.0f);
        }

        (*sd_location_play_solid_yaw_range)(0x26E, g_cam_main_cam, obj, 400.0f);
        (*sd_location_play_solid_yaw_range)(0x299, g_cam_main_cam, obj, 400.0f);
        owner->hit_by = NULL;
        owner->hit = NULL;
        owner->Eflags_0c &= ~(ENE_STATE_FROZEN | ENE_STATE_GOT_HIT | ENE_STATE_TOUCHED);
    }

    tsk_kill_self_and_children();
}

void ene_common_ice_block_burst(Task *task, ObjSolid *obj)
{
    ObjSolid *owner_model;
    float range;
    Task *owner = task->Eice_block_target;
    Task *piece;
    int i;
    unsigned short angle;

    if (owner == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    if (task->Etimer & 1) {
        owner_model = (ObjSolid *)owner->obj_head;
        owner_model->tx += 1 - (task->Etimer & 2);
        obj->tx += 1 - (task->Etimer & 2);
    }

    if (task->Etimer--) {
        return;
    }

    for (i = 0; i < 7; i++) {
        piece = (*ene_util_create_child)(task, ene_common_ice_piece_init, ENE_CATEGORY_EFFECT);
        if (piece != NULL) {
            angle = i * 0xAA;
            piece->Evx = (*trig_sin)(angle) * 1.0;
            piece->Evy = 2.5f;
            piece->Evz = (*trig_cos)(angle) * 1.0;
            piece->Etimer = 0;
        }
    }

    piece = ene_util_create_child(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (piece != NULL) {
        ene_util_scale_by(piece, 3.0f);
    }

    range = 400.0f;
    (*sd_location_play_solid_yaw_range)(0x26E, g_cam_main_cam, obj, range);
    (*sd_location_play_solid_yaw_range)(0x299, g_cam_main_cam, obj, range);

    owner->Eflags_0c &= ~(ENE_STATE_FROZEN | ENE_STATE_GOT_HIT | ENE_STATE_TOUCHED);
    owner->hit_by = NULL;
    owner->hit = NULL;
    owner->Eflags_0c |= ENE_STATE_ICE_BURST;
    tsk_kill_self_and_children();
}

void ene_common_cut_top_init(Task *task, ObjSolid *obj)
{
    task->Etimer = 25;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Egravity = 20;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    task->Ebounce_vy = task->Evy = 3.0f;

    obj->ry = (*ene_move_atan2)(g_pl_1_sld->tx - obj->tx, g_pl_1_sld->tz - obj->tz);
    task->Evx = (*trig_sin)(obj->ry) * -1.0f;
    task->Evz = (*trig_cos)(obj->ry) * -1.0f;
    ene_util_set_model(task, task->Ecut_top_model);
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_cut_top_fly);
}

void ene_common_cut_top_fly(Task *task, ObjSolid *obj)
{
    Task *piece;

    obj->ry = (obj->ry + 0x60) & ANGLE_MASK;

    if (task->Evy <= 0.0f && (task->Eflags_0c & ENE_STATE_ON_FLOOR)) {
        task->Evy = task->Ebounce_vy / 1.5;
        task->Ebounce_vy = task->Evy;

        if (task->Evy < 0.2) {
            ene_util_create_child(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
            tsk_kill_self_and_children();
            return;
        }
    }

    if (--task->Etimer == 0) {
        ene_util_create_child(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
        tsk_kill_self_and_children();

#ifndef JAPAN_0
        return;
#endif
    }

    if ((task->Etimer & 0xA) == 0xA) {
        piece = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (piece != NULL) {
            (*ene_util_scale_by)(piece, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
        }
    }
}

void ene_common_cut_bottom_init(Task *task, ObjSolid *obj)
{
    task->Etimer = 25;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    task->Egravity = 20;
    task->Ebounce_vy = task->Evy = 1.0f;

    obj->ry = (*ene_move_atan2)(g_pl_1_sld->tx - obj->tx, g_pl_1_sld->tz - obj->tz);
    task->Evx = (*trig_sin)(obj->ry) * -1.0f;
    task->Evz = (*trig_cos)(obj->ry) * -1.0f;
    ene_util_set_model(task, task->Ecut_bottom_model);
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_cut_bottom_fly);
}

void ene_common_cut_bottom_fly(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry - 0x60) & ANGLE_MASK;

    if (task->Evy <= 0.0f && (task->Eflags_0c & ENE_STATE_ON_FLOOR)) {
        task->Evy = task->Ebounce_vy / 1.5;
        task->Ebounce_vy = task->Evy;

        if (task->Evy < 0.2) {
            ene_util_create_child(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
            tsk_kill_self_and_children();
            return;
        }
    }

    if (--task->Etimer == 0) {
        ene_util_create_child(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
        tsk_kill_self_and_children();
    }
}

void ene_common_burn_init(Task *task, ObjSolid *obj)
{
    Task *shadow;
    ObjSolid *shadow_model;

    task->Eflags_04 |=
        ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    obj->ry = (*ene_move_atan2)(g_pl_1_sld->tx - obj->tx, g_pl_1_sld->tz - obj->tz);

    task->Egravity = 10;
    task->Evy = task->Ebounce_vy = 2.0f;
    task->Evx = (*trig_sin)(obj->ry) * -1.0f;
    task->Evz = (*trig_cos)(obj->ry) * -1.0f;
    (*sd_location_play_solid_yaw_range)(0x107, g_cam_main_cam, obj, 400.0f);

    shadow = (*ene_util_create_child)(task, ene_common_burn_flame_init, ENE_CATEGORY_EFFECT);
    if (shadow != NULL) {
        shadow_model = (ObjSolid *)shadow->obj_head;
        shadow_model->sx = shadow_model->sy = shadow_model->sz = obj->sx;
        task->Ebounce_effect = shadow;
    }

    task->Ebounce_start_scale = obj->sx;
    task->Etimer = 96;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_burn_fly);
}

void ene_common_burn_fly(Task *task, ObjSolid *obj)
{
    Task *piece;
    ObjSolid *child_model;

    obj->ry += 0x40;

    if (task->Evy <= 0.0f && vram_is_inside(obj->tx, obj->ty, obj->tz)) {
        task->Evy = task->Ebounce_vy / 1.5;
        task->Ebounce_vy = task->Evy;

        if (task->Evy < 0.5) {
            task->Evy = 0.0f;
        }
    }

    if (--task->Etimer == 0) {
        task->Eflags_0c = ENE_STATE_DEAD;

        if (task->Ebounce_effect != NULL) {
            task->Ebounce_effect->Eeffect_end = 1.0f;
        }
    }

    if (task->Etimer % 3 == 0) {
        piece = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (piece != NULL) {
            child_model = (ObjSolid *)piece->obj_head;
            child_model->sx = child_model->sy = child_model->sz = obj->sx;
            piece->Evy = 1.0f;
            piece->Eflags_08 |= ENE_ATTR_SMOKE_BLACK;
        }
    }

    obj->sx *= 0.95;
    obj->sy *= 0.95;
    obj->sz *= 0.95;

#ifndef JAPAN_0
    task->Eshadow_size *= 0.9999999;
#endif

    if (task->Ebounce_effect != NULL) {
        child_model = (ObjSolid *)task->Ebounce_effect->obj_head;
        child_model->sx = child_model->sy = child_model->sz =
            task->Ecol_height * (obj->sx * 1.5) * 0.1;
        child_model->tx = obj->tx;
        child_model->ty = obj->ty;
        child_model->tz = obj->tz;
    }
}

void ene_common_still_smoke_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 180, 255, 255, 255)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    ene_util_set_model(task, 6);
    ene_util_face_cam(task);
    ocs_player_tex_anim_set(task, 2, 0.5f, 1);
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_still_smoke_idle);
}

void ene_common_still_smoke_idle(Task *task, ObjSolid *obj) {}

void ene_common_item_sparkle_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 140, 255, 255, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;

    ene_util_set_model(task, 5);
    ene_util_face_cam(task);
    ene_util_scale_by(task, 0.8f);

    ocs_player_tex_anim_set(task, 1, 0.5f, 1);
    task->Eitem_sparkle_step = 1;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_item_sparkle_blink);
}

void ene_common_item_sparkle_blink(Task *task, ObjSolid *obj)
{
    if (task->Eitem_sparkle_red == 0xFF) {
        task->Eitem_sparkle_step = 0xFA;
    }
    if (task->Eitem_sparkle_red == 0) {
        task->Eitem_sparkle_step = 5;
    }

    task->Eitem_sparkle_red += task->Eitem_sparkle_step;
    ene_util_env_color_dl(task, 140, task->Eitem_sparkle_red, 255, 80);

    if (task->Eitem_sparkle_end != 0) {
        tsk_kill_self_and_children();
    }
}

void ene_common_burn_flame_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)ene_util_env_color_dl(task, 180, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    ene_util_set_model(task, 6);
    ene_util_face_cam(task);
    ocs_player_tex_anim_set(task, 2, 0.5f, 1);
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_common_burn_flame_wait);
}

void ene_common_burn_flame_wait(Task *task, ObjSolid *obj)
{
    if (task->Eeffect_end != 0.0f) {
        tsk_kill_self_and_children();
    }
}

void ene_common_show_for_time(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;

    if (--task->Etimer == 0) {
        tsk_kill_self_and_children();
    }
}

void ene_common_explosions_idle(Task *task, ObjSolid *nodes) {}

void ene_common_parent_idle(Task *task, ObjSolid *nodes) {}

void ene_common_shot_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer != 0) {
        task->Etimer--;
    } else {
        task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
        tsk_chg(ene_common_shot_start);
    }
}

void ene_common_shot_start(Task *task, ObjSolid *obj)
{
    if (task->Eshot_silent != 1) {
        (*sd_location_play_solid_yaw_range)(0x259, g_cam_main_cam, obj, 400.0f);
    }

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    ene_util_set_model_scaled(task, 7);
    obj->sx = obj->sy = obj->sz = 0.1f;
    ene_util_face_cam(task);
    ene_util_set_atk_sphere(task, 20, 0, 0);
    task->hit_kind = HIT_KIND_SHOT;
    task->Etimer = 60;
    tsk_chg(ene_common_shot_move);
}

void ene_common_shot_move(Task *task, ObjSolid *obj)
{
    Task *child;

    if (task->Etimer-- == 0 || vram_is_inside(obj->tx, obj->ty, obj->tz)
        || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        child = ene_util_create_child(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            ene_util_scale_by(child, (float)ene_util_rand(10) / 10.0 + 0.5);
        }

        tsk_kill_self_and_children();
    }
}

void ene_common_parts_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;

    if (task->Eparts_flip & 1) {
        obj->rx = ANGLE_BILLBOARD;
    }
    if (task->Eparts_flip & 2) {
        obj->ry = ANGLE_BILLBOARD;
    }
    if (task->Eparts_flip & 4) {
        obj->rz = ANGLE_BILLBOARD;
    }

    ene_util_set_parts_model(task, task->Eparts_idx);
    obj->cull = 0;
    ene_util_scale_by(task, 10.0f);
    tsk_chg(ene_common_parts_show);
}

void ene_common_parts_show(Task *task, ObjSolid *obj)
{
    obj->cull = 0;
}

void ene_common_respawn_idle(Task *task, ObjSolid *obj) {}

void ene_common_idle(Task *task, ObjSolid *obj) {}

void ene_common_idle_init(Task *task, ObjSolid *obj)
{
    tsk_chg(ene_common_idle);
}

void ene_common_tree_idle(Task *task, ObjSolid *obj) {}

void ene_common_tree_init(Task *task, ObjSolid *obj)
{
    obj->sx = obj->sy = obj->sz = 10.0f;
    obj->AModel = (unsigned int)g_ene_common_tree_models[task->Etree_idx];
    obj->SegWave[0].wave_no = g_ene_common_tree_waves[task->Etree_idx];
    obj->SegWave[1].wave_no = WAVE_TREE;
    obj->SegWave[2].wave_no = WAVE_ITEM_EFFECT;
    wave_uty_set_solid_segments(obj);

    if (task->Etree_tex_edge == 0) {
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
    } else {
        obj->init_glist = (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD);
    }

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
    tsk_chg(ene_common_tree_idle);
}

void ene_common_bouncing_dango_get(Task *task, ObjSolid *obj)
{
    (*SdSet)(0x26C);
    (*pl_change_add_health)(2);
    (*ene_util_sparkle_create)(task, 0);
    task->Eflags_0c |= ENE_STATE_DEAD;
}

void ene_common_bouncing_dango_move(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        (*tsk_chg)(ene_common_bouncing_dango_get);
    }

    if (task->Eflags_0c & ENE_STATE_AT_WALL) {
        task->Evx = -task->Evx;
        task->Evz = -task->Evz;
    }

    if (task->Evy <= 0.0f && (task->Eflags_0c & ENE_STATE_ON_FLOOR)) {
        task->Evy = task->Eitem_vy * -0.9;
        if (task->Evy < 0.5) {
            task->Evx = task->Evy = task->Evz = 0.0f;
        }
    }

    task->Eitem_vy = task->Evy;

    if (task->Etimer-- < 120) {
        if (task->Etimer % 2 <= 0) {
            task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
        } else {
            task->Eflags_04 |= ENE_FLAG_VISIBLE;
        }

        if (task->Etimer == 0) {
            task->Eflags_0c |= ENE_STATE_DEAD;
        }
    }
}

void ene_common_bouncing_dango_init(Task *task, ObjSolid *obj)
{
    PRINTF(("はねだんごをセットします。\n"));
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH
                    | ENE_FLAG_RIDE_COLLIDE;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 1;
    task->hit_kind = HIT_KIND_PICKUP;
    task->Egravity = 25;
    task->Etimer = 270;

    (*ene_util_set_model_scaled)(task, 3);
    (*ene_util_shadow_create)(task, 5, 0);
    (*ene_util_face_cam)(task);
    (*ene_util_set_atk_sphere)(task, 500, 50, 0);
    (*ene_util_set_col_size)(task, 5, 3, 3, 0);

    if (task->Evx == 0.0f && task->Evy == 0.0f && task->Evz == 0.0f) {
        task->Evy = 4.0f;
        (*ene_move_at_angle)(task, task->Eheading, 0.5f);
    }

    obj->sx = obj->sy = obj->sz = 0.1f;
    (*tsk_chg)(ene_common_bouncing_dango_move);
}

void ene_common_koban_init(Task *task, ObjSolid *obj)
{
    PRINTF(("小判をセットします。\n"));
    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH
                    | ENE_FLAG_RIDE_COLLIDE;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->hit_kind = HIT_KIND_PICKUP;
    task->Egravity = 25;
    task->Etimer = 270;

    (*ene_util_set_model_scaled)(task, 4);
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 1);
    (*ene_util_shadow_create)(task, 5, 0);
    (*ene_util_face_cam)(task);
    (*ene_util_set_col_size)(task, 5, 3, 3, 0);
    (*ene_util_set_atk_sphere)(task, 1500, 150, 0);

    if (task->Evx == 0.0f && task->Evy == 0.0f && task->Evz == 0.0f) {
        task->Evy = 4.0f;
        (*ene_move_at_angle)(task, task->Eheading, 0.5f);
    }

    obj->sx = obj->sy = obj->sz = 0.05f;
    (*tsk_chg)(ene_common_koban_move);
}

void ene_common_koban_move(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        (*tsk_chg)(ene_common_koban_get);
    }

    if (task->Eflags_0c & ENE_STATE_AT_WALL) {
        task->Evx = -task->Evx;
        task->Evz = -task->Evz;
    }

    if (task->Evy <= 0.0f && (task->Eflags_0c & ENE_STATE_ON_FLOOR)) {
        task->Evy = task->Eitem_vy * -0.9;
        if (task->Evy < 0.5) {
            task->Evx = task->Evy = task->Evz = 0.0f;
        }
    }

    task->Eitem_vy = task->Evy;

    if (task->Etimer-- < 120) {
        if (task->Etimer % 2 <= 0) {
            task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
        } else {
            task->Eflags_04 |= ENE_FLAG_VISIBLE;
        }

        if (task->Etimer == 0) {
            task->Eflags_0c |= ENE_STATE_DEAD;
        }
    }
}

void ene_common_koban_get(Task *task, ObjSolid *obj)
{
    (*SdSet)(0x26B);
    (*pl_change_add_ryo)(5);
    (*ene_util_sparkle_create)(task, 0);
    task->Eflags_0c |= ENE_STATE_DEAD;
}

void ene_common_large_koban_init(Task *task, ObjSolid *obj)
{
    PRINTF(("ちょっと大きめの小判をセットします。\n"));
    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->hit_kind = HIT_KIND_PICKUP;

    (*ene_util_set_model_scaled)(task, 4);
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 1);
    (*ene_util_shadow_create)(task, 5, 0);
    (*ene_util_set_atk_sphere)(task, 1000, 100, 0);
    (*ene_util_face_cam)(task);

    if (task->Eitem_size == 0) {
        obj->sx = obj->sy = obj->sz = 0.1f;
    }
    if (task->Eitem_size == 1) {
        obj->sx = obj->sy = obj->sz = 0.05f;
    }

    (*tsk_chg)(ene_common_large_koban_wait);
}

void ene_common_large_koban_wait(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        (*tsk_chg)(ene_common_koban_get);
    }
}

void ene_common_ride_koban_init(Task *task, ObjSolid *obj)
{
    PRINTF(("乗り当たりを見る小判をセットします。\n"));
    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH
                    | ENE_FLAG_RIDE_COLLIDE;
    task->Ecol_mask = ENE_COL_GROUND;
    task->hit_kind = HIT_KIND_PICKUP;
    task->Egravity = 20;
    task->Etimer = 270;
    task->Evy = 4.0f;

    obj->sx = obj->sy = obj->sz = 0.05f;
    (*ene_util_set_model_scaled)(task, 4);
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 1);

    (*ene_util_shadow_create)(task, 5, 0);
    (*ene_util_face_cam)(task);
    (*ene_util_set_atk_sphere)(task, 500, 50, 0);
    (*ene_util_set_col_size)(task, 10, 5, 5, 0);
    (*ene_move_at_angle)(task, task->Eheading, 0.5f);

    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    (*tsk_chg)(ene_common_ride_koban_move);
}

void ene_common_ride_koban_move(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        (*tsk_chg)(ene_common_koban_get);
    }
    if (task->Evy != 0.0f) {
        (*ene_move_bounce_off_walls)(task, 20.0f, 20.0f, 0.0f, 0);
    }

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        task->Evy = task->Eitem_vy * -0.9;
        task->Evx = task->Evx / 1.05;
        task->Evz = task->Evz / 1.05;
    }

    task->Eitem_vy = task->Evy;

    if (task->Etimer-- < 120) {
        if (task->Etimer % 2 <= 0) {
            task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
        } else {
            task->Eflags_04 |= ENE_FLAG_VISIBLE;
        }

        if (task->Etimer == 0) {
            task->Eflags_0c |= ENE_STATE_DEAD;
        }
    }
}

void ene_common_dango_init(Task *task, ObjSolid *obj)
{
    PRINTF((" dango start %x\n", task->Eflags_04));
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->hit_kind = HIT_KIND_PICKUP;
    task->Etype2 = 1;

    (*ene_util_set_model_scaled)(task, 3);
    (*ene_util_set_atk_sphere)(task, 500, 50, 0);
    (*ene_util_shadow_create)(task, 8, 0);
    (*ene_util_face_cam)(task);
    (*tsk_chg)(ene_common_dango_wait);
}

void ene_common_dango_wait(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        (*SdSet)(0x26C);
        (*pl_change_add_health)(2);
        (*tsk_chg)(ene_common_dango_end);
    }
}

void ene_common_dango_end(Task *task, ObjSolid *obj)
{
    (*ene_util_sparkle_create)(task, 0);
    (*tsk_kill_self_and_children)();
}
