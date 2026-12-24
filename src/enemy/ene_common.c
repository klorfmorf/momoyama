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
#include "data/files/enums.h"
#include "data/gfx/waves.h"

// clang-format off

// <<<<< data >>>>>
static unsigned short tree_files[34] = {
    FILE_TREE_DOUCHU_0, FILE_TREE_DOUCHU_6, FILE_TREE_DOUCHU_7, FILE_TREE_DOUCHU_12, FILE_TREE_DOUCHU_16,
    FILE_TREE_DOUCHU_17, FILE_TREE_DOUCHU_18, FILE_TREE_DOUCHU_19, FILE_TREE_DOUCHU_20, FILE_TREE_DOUCHU_14,
    FILE_TREE_DOUCHU_15, FILE_TREE_DOUCHU_21, FILE_TREE_DOUCHU_22, FILE_TREE_DOUCHU_23, FILE_TREE_DOUCHU_28,
    FILE_TREE_DOUCHU_25, FILE_TREE_DOUCHU_37, FILE_TREE_DOUCHU_32, FILE_TREE_DOUCHU_33, FILE_TREE_DOUCHU_31,
    FILE_TREE_DOUCHU_10, FILE_TREE_DOUCHU_11, FILE_TREE_MACHI_1, FILE_TREE_MACHI_2, FILE_TREE_MACHI_3,
    FILE_TREE_MACHI_4, FILE_TREE_MACHI_5, FILE_TREE_MACHI_10, FILE_TREE_MACHI_15, FILE_TREE_MACHI_19,
    FILE_TREE_MACHI_21, FILE_TREE_MACHI_27, FILE_TREE_MACHI_28, FILE_TREE_MACHI_30,
};

static void *tree_models[34] = {
    g_tree_douchu_0_anim, g_tree_douchu_6_anim, g_tree_douchu_7_anim, g_tree_douchu_12_anim, g_tree_douchu_16_anim,
    g_tree_douchu_17_anim, g_tree_douchu_18_anim, g_tree_douchu_19_anim, g_tree_douchu_20_anim, g_tree_douchu_14_anim,
    g_tree_douchu_15_anim, g_tree_douchu_21_anim, g_tree_douchu_22_anim, g_tree_douchu_23_anim, g_tree_douchu_28_anim,
    g_tree_douchu_25_anim, g_tree_douchu_37_anim, g_tree_douchu_32_anim, g_tree_douchu_33_anim, g_tree_douchu_31_anim,
    g_tree_douchu_10_anim, g_tree_douchu_11_anim, g_tree_machi_1_anim, g_tree_machi_2_anim, g_tree_machi_3_anim,
    g_tree_machi_4_anim, g_tree_machi_5_anim, g_tree_machi_10_anim, g_tree_machi_15_anim, g_tree_machi_19_anim,
    g_tree_machi_21_anim, g_tree_machi_27_anim, g_tree_machi_28_anim, g_tree_machi_30_anim,
};

static unsigned short files_1[] = { FILE_ITEM_EFFECT, 0 };

static unsigned short files_2[] = { FILE_HUSUMA_TEX, 0 };

static unsigned short files_3[] = { FILE_KABUTOGANI_UNI_TEX, 0 };

static unsigned short files_4[] = { FILE_TATAMI_UNI_TEX, 0 };

static unsigned short files_5[] = { FILE_BOX_TEX, 0 };

static unsigned short files_6[] = { FILE_NIOU_TEX, 0 };

static unsigned short files_7[] = { FILE_GUARD_TEX, 0 };

static unsigned short files_8[] = { FILE_OTUKITAI_UNI_TEX, 0 };

static unsigned short files_9[] = { FILE_TOGE_UNI_TEX, 0 };

static unsigned short files_10[] = { FILE_SUSI_TEX, 0 };

static unsigned short files_11[] = { FILE_TOBIRA5_UNI_TEX, 0 };

static unsigned short files_12[] = { FILE_ASIBA5_UNI_TEX, 0 };

static unsigned short files_13[] = { FILE_WATER_ST2_TEX, 0 };

static unsigned short files_14[] = { FILE_MAGMA5_TEX, 0 };

static unsigned short files_15[] = { FILE_ST3_TEX, 0 };

static unsigned short files_16[] = { FILE_WATER_TEX, 0 };

static unsigned short files_17[] = { FILE_WATER_MACHI_TEX, 0 };

static unsigned short files_18[] = { FILE_WATERFALL_TEX, 0 };

static unsigned short files_19[] = { FILE_WATER_ST1_TEX, 0 };

static unsigned short files_20[] = { FILE_WATER_ST1_2_TEX, 0 };

static unsigned short files_21[] = { FILE_358, 0 };

static unsigned short files_22[] = { FILE_WATER_ST3_TEX, 0 };

static unsigned short files_23[] = { FILE_TAIMATU_UNI_TEX, 0 };

static unsigned short files_24[] = { FILE_UFO_TEX, 0 };

static unsigned short files_25[] = { FILE_362, 0 };

static unsigned short files_26[] = { FILE_SAKURA_UNI_TEX, 0 };

static unsigned short files_27[] = { FILE_TONOSAMA_UNI_TEX, 0 };

static unsigned short files_28[] = { FILE_DANSHIN_RANKO_TEX, 0 };

static unsigned short files_29[] = { FILE_SNOW_UNI_TEX, 0 };

static unsigned short files_30[] = { FILE_DOOR_DOTYU_UNI_TEX, 0 };

static unsigned short files_31[] = { FILE_WATER_RING_UNI_TEX, 0 };

static unsigned short files_32[] = { FILE_BARON_TEX, 0 };

static unsigned short files_33[] = { FILE_CHARA_UNI_TEX, 0 };

static unsigned short files_34[] = { FILE_OYAKATA_UNI_TEX, 0 };

static unsigned short files_35[] = { FILE_WATER_ST2_2_TEX, 0 };

static unsigned short files_36[] = { FILE_LIFT_UNI_TEX, 0 };

static unsigned short files_37[] = { FILE_BUTAI_LIGHT_TEX, 0 };

static unsigned short files_38[] = { FILE_ROTATING_ROOM_UNI_TEX, 0 };

static unsigned short files_39[] = { FILE_WATER_ST4_TEX, 0 };

static unsigned short files_40[] = { FILE_377, 0 };

static unsigned short files_41[] = { FILE_SOUP_TEX, 0 };

static unsigned short files_42[] = { FILE_WATER_EF_TEX, 0 };

static unsigned short files_43[] = { FILE_KUNAI_TEX, 0 };

static unsigned short files_44[] = { FILE_CAMERA_TEX, 0 };

static unsigned short files_45[] = { FILE_SHOP_CHARA_TEX, 0 };

static unsigned short files_46[] = { FILE_WAVE_TEX, 0 };

static unsigned short files_47[] = { FILE_METAL_TEX, 0 };

static unsigned short files_121[] = { FILE_TEGATA, 0 };

static unsigned short files_126[] = { FILE_BAKUHATU, 0 };

static unsigned short files_133[] = { FILE_DANGO2, 0 };

static unsigned short files_134[] = { FILE_KOREZOU, 0 };

static unsigned short files_135[] = { FILE_YAJIRUSHI, 0 };

static unsigned short files_139[] = { FILE_SIGNBOARD, 0 };

static unsigned short files_145[] = { FILE_OOIRI, 0 };

static unsigned short files_202[] = { FILE_DAIBUTU_HAND, FILE_NIOU_TEX };

static unsigned short files_203[] = { FILE_YUUREI, FILE_TONOSAMA_UNI_TEX };

static unsigned short files_204[] = { FILE_DARUMA, 0 };

static unsigned short files_250[] = { FILE_SYANSYAN, 0 };

static unsigned short files_251[] = { FILE_OTUKITAI, FILE_OTUKITAI_UNI_TEX };

static unsigned short files_253[] = { FILE_OTUKITAI_PRESENT, FILE_OTUKITAI_UNI_TEX };

static unsigned short files_255[] = { FILE_HANATABA_OTUKITAI, FILE_OTUKITAI_UNI_TEX };

static unsigned short files_256[] = { FILE_OTUKITAI_JUMP, FILE_OTUKITAI_UNI_TEX };

static unsigned short files_258[] = { FILE_SYAKU, 0 };

static unsigned short files_259[] = { FILE_KAKASI, 0 };

static unsigned short files_260[] = { FILE_DANSER_LEGS, 0 };

static unsigned short files_261[] = { FILE_BURIKIN, 0 };

static unsigned short files_262[] = { FILE_HIKESHI, 0 };

static unsigned short files_263[] = { FILE_KADOMATU, 0 };

static unsigned short files_268[] = { FILE_WAGASHI, 0 };

static unsigned short files_269[] = { FILE_D_KTE_B_BOMB, 0 };

static unsigned short files_270[] = { FILE_D_KTE_C_SHADOW, 0 };

static unsigned short files_300[] = { FILE_KUBIDEKO, 0 };

static unsigned short files_301[] = { FILE_SISIGASIRA, 0 };

static unsigned short files_302[] = { FILE_TATUNOOTOSIGO, 0 };

static unsigned short files_303[] = { FILE_D_UNI, 0 };

static unsigned short files_304[] = { FILE_SIKAODORI, 0 };

static unsigned short files_305[] = { FILE_HANAFUDA, 0 };

static unsigned short files_306[] = { FILE_DARUMA_SAN, 0 };

static unsigned short files_307[] = { FILE_OBA, 0 };

static unsigned short files_308[] = { FILE_SANSYOKU_DANGO, 0 };

static unsigned short files_309[] = { FILE_HADOU_NINJA_UNI_TEX, 0 };

static unsigned short files_310[] = { FILE_SYOUYU_UO, 0 };

static unsigned short files_311[] = { FILE_JTORO, FILE_SUSI_TEX };

static unsigned short files_312[] = { FILE_JGYOKU, FILE_SUSI_TEX };

static unsigned short files_313[] = { FILE_JEBI, FILE_SUSI_TEX };

static unsigned short files_314[] = { FILE_SENSHA, 0 };

static unsigned short files_316[] = { FILE_KANI, 0 };

static unsigned short files_317[] = { FILE_YOROI, 0 };

static unsigned short files_318[] = { FILE_MUSICAL, 0 };

static unsigned short files_319[] = { FILE_HANNYA, 0 };

static unsigned short files_320[] = { FILE_KABUKIMONO, 0 };

static unsigned short files_321[] = { FILE_TENJOU_NINJA, 0 };

static unsigned short files_322[] = { FILE_OYAKATA, FILE_OYAKATA_UNI_TEX };

static unsigned short files_323[] = { FILE_BAMBOO_MASK, 0 };

static unsigned short files_324[] = { FILE_TAKOSANBA, 0 };

static unsigned short files_325[] = { FILE_SUMOTAKO, 0 };

static unsigned short files_327[] = { FILE_TURU_BOMBER, 0 };

static unsigned short files_328[] = { FILE_TAKE_HEBI, 0 };

static unsigned short files_400[] = { FILE_TATAMI, FILE_TATAMI_UNI_TEX };

static unsigned short files_401[] = { FILE_ROLLING_ROCK, 0 };

static unsigned short files_402[] = { FILE_TUBO, 0 };

static unsigned short files_403[] = { FILE_KAGI, 0 };

static unsigned short files_404[] = { FILE_ZYOUMAE, 0 };

static unsigned short files_405[] = { FILE_TAIMATU, FILE_TAIMATU_UNI_TEX };

static unsigned short files_406[] = { FILE_MANJI_BLOCK, 0 };

static unsigned short files_407[] = { FILE_HANGING_CEILING, FILE_TOGE_UNI_TEX };

static unsigned short files_408[] = { FILE_TOGE, FILE_TOGE_UNI_TEX };

static unsigned short files_409[] = { FILE_BOMB, 0 };

static unsigned short files_411[] = { FILE_WAVE5, FILE_ASIBA5_UNI_TEX };

static unsigned short files_413[] = { FILE_BLADE, FILE_METAL_TEX };

static unsigned short files_414[] = { FILE_SENSU, FILE_ASIBA5_UNI_TEX };

static unsigned short files_416[] = { FILE_ZABUTON, FILE_ASIBA5_UNI_TEX };

static unsigned short files_417[] = { FILE_DRUM, FILE_ASIBA5_UNI_TEX };

static unsigned short files_418[] = { FILE_MIRROR, FILE_ASIBA5_UNI_TEX };

static unsigned short files_419[] = { FILE_BELCON5, FILE_ASIBA5_UNI_TEX };

static unsigned short files_420[] = { FILE_CYOUTIN, FILE_ST3_TEX };

static unsigned short files_422[] = { FILE_KITUNE_OMEN, FILE_ST3_TEX };

static unsigned short files_425[] = { FILE_FALL_BOMB, FILE_ST3_TEX };

static unsigned short files_426[] = { FILE_SKIPPING, 0 };

static unsigned short files_427[] = { FILE_TOGE_CHAIN, FILE_LIFT_UNI_TEX };

static unsigned short files_428[] = { FILE_OYAKATA_BOMB, 0 };

static unsigned short files_429[] = { FILE_OYAKATA_MANJUU, 0 };

static unsigned short files_430[] = { FILE_OYAKATA_DOOR, 0 };

static unsigned short files_431[] = { FILE_MONOSHIRI, 0 };

static unsigned short files_432[] = { FILE_RYU, 0 };

static unsigned short files_433[] = { FILE_MIZUYA_SHADOW, 0 };

static unsigned short files_434[] = { FILE_SHUGYO3_ASIBA, 0 };

static unsigned short files_441[] = { FILE_UFO_GAME, FILE_UFO_TEX };

static unsigned short files_442[] = { FILE_UFO_POWER, FILE_UFO_TEX };

static unsigned short files_443[] = { FILE_UFO_PANEL, FILE_UFO_TEX };

static unsigned short files_444[] = { FILE_EGOE_ANGRY, 0 };

static unsigned short files_446[] = { FILE_BIRRIYARD_BALL, 0 };

static unsigned short files_448[] = { FILE_BENKEI, FILE_CHARA_UNI_TEX };

static unsigned short files_449[] = { FILE_UFO_SEED, FILE_UFO_TEX };

static unsigned short files_451[] = { FILE_KORO, 0 };

static unsigned short files_500[] = { FILE_WOOD_ASIBA, 0 };

static unsigned short files_503[] = { FILE_KABUTOGANI, FILE_KABUTOGANI_UNI_TEX };

static unsigned short files_504[] = { FILE_LOG_ASIBA, 0 };

static unsigned short files_505[] = { FILE_ST3_ASIBA, FILE_ST3_TEX };

static unsigned short files_507[] = { FILE_ASIBA5, FILE_ASIBA5_UNI_TEX };

static unsigned short files_508[] = { FILE_LIFT, FILE_LIFT_UNI_TEX };

static unsigned short files_509[] = { FILE_SYOUGI, FILE_TAIMATU_UNI_TEX };

static unsigned short files_550[] = { FILE_SWITCH, 0 };

static unsigned short files_570[] = { FILE_HUSUMA, FILE_HUSUMA_TEX };

static unsigned short files_572[] = { FILE_NORMAL_TOBIRA, FILE_KABUTOGANI_UNI_TEX };

static unsigned short files_575[] = { FILE_TOBIRA5, FILE_TOBIRA5_UNI_TEX };

static unsigned short files_576[] = { FILE_EDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX };

static unsigned short files_578[] = { FILE_DOOR_DOTYU, FILE_DOOR_DOTYU_UNI_TEX };

static unsigned short files_579[] = { FILE_CARRY_BOX, FILE_BOX_TEX };

static unsigned short files_581[] = { FILE_IRON_BOX, FILE_BOX_TEX };

static unsigned short files_583[] = { FILE_510, 0 };

static unsigned short files_589[] = { FILE_OOEDO_TOBIRA, FILE_DOOR_DOTYU_UNI_TEX };

static unsigned short files_590[] = { FILE_KYUSHU_BRIDGE, 0 };

static unsigned short files_591[] = { FILE_VRAM_STONE, 0 };

static unsigned short files_592[] = { FILE_VRAM_TELEPO, 0 };

static unsigned short files_598[] = { FILE_TENNAI_TOBIRA, 0 };

static unsigned short files_600[] = { FILE_WATER_300, FILE_WATER_TEX };

static unsigned short files_601[] = { FILE_WATER_300_2, FILE_WATER_TEX };

static unsigned short files_602[] = { FILE_WATER_304, FILE_WATER_TEX };

static unsigned short files_603[] = { FILE_WATER_304_2, FILE_WATER_TEX };

static unsigned short files_604[] = { FILE_WATER_307, FILE_WATER_TEX };

static unsigned short files_605[] = { FILE_WATER_309, FILE_WATER_TEX };

static unsigned short files_606[] = { FILE_WATER_312, FILE_WATER_TEX };

static unsigned short files_607[] = { FILE_WATER_314, FILE_WATER_TEX };

static unsigned short files_608[] = { FILE_WATER_315, FILE_WATER_TEX };

static unsigned short files_609[] = { FILE_WATER_323, FILE_WATER_TEX };

static unsigned short files_610[] = { FILE_WATER_UNUSED, FILE_WATER_TEX };

static unsigned short files_611[] = { FILE_WATER_329, FILE_WATER_TEX };

static unsigned short files_612[] = { FILE_WATER_330, FILE_WATER_TEX };

static unsigned short files_613[] = { FILE_WATER_333, FILE_WATER_TEX };

static unsigned short files_615[] = { FILE_WATER_335, FILE_WATER_TEX };

static unsigned short files_616[] = { FILE_WATER_338, FILE_WATER_TEX };

static unsigned short files_617[] = { FILE_WATER_338_2, FILE_WATER_TEX };

static unsigned short files_618[] = { FILE_WATER_338_3, FILE_WATER_TEX };

static unsigned short files_619[] = { FILE_WATER_339, FILE_WATER_TEX };

static unsigned short files_620[] = { FILE_WATER_350, FILE_WATER_MACHI_TEX };

static unsigned short files_621[] = { FILE_WATER_353, FILE_WATER_MACHI_TEX };

static unsigned short files_622[] = { FILE_WATER_354, FILE_WATER_MACHI_TEX };

static unsigned short files_623[] = { FILE_WATER_356, FILE_WATER_MACHI_TEX };

static unsigned short files_624[] = { FILE_WATER_360, FILE_WATER_MACHI_TEX };

static unsigned short files_625[] = { FILE_WATER_322, FILE_WATER_MACHI_TEX };

static unsigned short files_626[] = { FILE_WATER_363, FILE_WATER_MACHI_TEX };

static unsigned short files_627[] = { FILE_WATER_365, FILE_WATER_MACHI_TEX };

static unsigned short files_628[] = { FILE_WATER_366, FILE_WATER_MACHI_TEX };

static unsigned short files_629[] = { FILE_WATER_369, FILE_WATER_MACHI_TEX };

static unsigned short files_630[] = { FILE_WATER_370, FILE_WATER_MACHI_TEX };

static unsigned short files_631[] = { FILE_WATER_371, FILE_WATER_MACHI_TEX };

static unsigned short files_632[] = { FILE_WATERFALL_340, FILE_WATERFALL_TEX };

static unsigned short files_633[] = { FILE_WATER_340, FILE_WATER_TEX };

static unsigned short files_635[] = { FILE_WATER_9, FILE_WATER_ST1_TEX };

static unsigned short files_636[] = { FILE_WATER_9_2, FILE_WATER_ST1_2_TEX };

static unsigned short files_637[] = { FILE_WATER_338_4, FILE_WATER_TEX };

static unsigned short files_639[] = { FILE_WATER_97, FILE_WATER_ST3_TEX };

static unsigned short files_640[] = { FILE_WATER_98, FILE_WATER_ST3_TEX };

static unsigned short files_641[] = { FILE_WATER_105, FILE_WATER_ST3_TEX };

static unsigned short files_642[] = { FILE_WATER_112, FILE_WATER_ST3_TEX };

static unsigned short files_643[] = { FILE_WATER_111, FILE_WATER_ST3_TEX };

static unsigned short files_644[] = { FILE_WATER_111_2, FILE_WATER_ST3_TEX };

static unsigned short files_645[] = { FILE_WATER_378, FILE_WATER_MACHI_TEX };

static unsigned short files_646[] = { FILE_WATER_381, FILE_WATER_MACHI_TEX };

static unsigned short files_649[] = { FILE_WATER_RING, FILE_WATER_RING_UNI_TEX };

static unsigned short files_650[] = { FILE_SAKURA, FILE_SAKURA_UNI_TEX };

static unsigned short files_652[] = { FILE_SNOW, FILE_SNOW_UNI_TEX };

static unsigned short files_654[] = { FILE_WATER_341, 0 };

static unsigned short files_655[] = { FILE_USHIWAKA, FILE_CHARA_UNI_TEX };

static unsigned short files_658[] = { FILE_WATER_95, FILE_WATER_ST3_TEX };

static unsigned short files_659[] = { FILE_WATER_95_2, FILE_WATER_ST3_TEX };

static unsigned short files_660[] = { FILE_WATER_100, FILE_WATER_ST3_TEX };

static unsigned short files_661[] = { FILE_WATER_110, FILE_WATER_ST3_TEX };

static unsigned short files_662[] = { FILE_WATER_110_2, FILE_WATER_ST3_TEX };

static unsigned short files_663[] = { FILE_WATER_51, FILE_WATER_ST2_TEX };

static unsigned short files_664[] = { FILE_WATER_52, FILE_WATER_ST2_TEX };

static unsigned short files_665[] = { FILE_WATER_54, FILE_WATER_ST2_TEX };

static unsigned short files_666[] = { FILE_WATER_57, FILE_WATER_ST2_2_TEX };

static unsigned short files_667[] = { FILE_WATER_59, FILE_WATER_ST2_2_TEX };

static unsigned short files_668[] = { FILE_WATER_62, FILE_WATER_ST2_2_TEX };

static unsigned short files_669[] = { FILE_WATER_58, FILE_WATER_ST2_2_TEX };

static unsigned short files_670[] = { FILE_WATER_48, FILE_WATER_ST2_TEX };

static unsigned short files_671[] = { FILE_WATER_63, FILE_WATER_ST2_2_TEX };

static unsigned short files_673[] = { FILE_WATER_182, FILE_WATER_TEX };

static unsigned short files_674[] = { FILE_WATER_170, FILE_WATER_TEX };

static unsigned short files_675[] = { FILE_WATER_179, FILE_WATER_TEX };

static unsigned short files_676[] = { FILE_WATER_12, FILE_WATER_ST1_TEX };

static unsigned short files_677[] = { FILE_WATER_145, FILE_WATER_ST4_TEX };

static unsigned short files_678[] = { FILE_WATER_131, FILE_WATER_ST4_TEX };

static unsigned short files_679[] = { FILE_WATER_134, FILE_WATER_ST4_TEX };

static unsigned short files_680[] = { FILE_WATER_148, FILE_WATER_ST4_TEX };

static unsigned short files_681[] = { FILE_WATER_145_2, FILE_WATER_ST4_TEX };

static unsigned short files_682[] = { FILE_SOUP_152, FILE_SOUP_TEX };

static unsigned short files_683[] = { FILE_WATER_153, FILE_WATER_ST4_TEX };

static unsigned short files_684[] = { FILE_SOUP_145, FILE_SOUP_TEX };

static unsigned short files_685[] = { FILE_SOUP_136, FILE_SOUP_TEX };

static unsigned short files_686[] = { FILE_SOUP_135, FILE_SOUP_TEX };

static unsigned short files_687[] = { FILE_WATER_UNUSED_2, FILE_WATER_ST2_2_TEX };

static unsigned short files_688[] = { FILE_WATER_67, FILE_WATER_ST2_2_TEX };

static unsigned short files_689[] = { FILE_WATER_70, FILE_WATER_ST2_2_TEX };

static unsigned short files_690[] = { FILE_WATER_137, FILE_WATER_ST4_TEX };

static unsigned short files_691[] = { FILE_WATER_313, FILE_WATER_TEX };

static unsigned short files_692[] = { FILE_WATER_334, FILE_WATER_TEX };

static unsigned short files_693[] = { FILE_WATER_73, FILE_WATER_ST2_2_TEX };

static unsigned short files_701[] = { FILE_DOG, 0 };

static unsigned short files_702[] = { FILE_TOWNSFOLK_OLD_MAN, 0 };

static unsigned short files_703[] = { FILE_TOWNSFOLK_BOY, 0 };

static unsigned short files_704[] = { FILE_TOWNSFOLK_PURPLE_WOMAN, 0 };

static unsigned short files_705[] = { FILE_TOWNSFOLK_GIRL, 0 };

static unsigned short files_706[] = { FILE_TOWNSFOLK_BROWN_MAN, 0 };

static unsigned short files_708[] = { FILE_SURI, 0 };

static unsigned short files_709[] = { FILE_TOWNSFOLK_HIKER, 0 };

static unsigned short files_710[] = { FILE_TOWNSFOLK_MIDDLE_AGED_MAN, 0 };

static unsigned short files_711[] = { FILE_TOWNSFOLK_BLUE_MAN, 0 };

static unsigned short files_712[] = { FILE_TOWNSFOLK_RED_WOMAN, 0 };

static unsigned short files_713[] = { FILE_TOWNSFOLK_RUNNING_MAN, 0 };

static unsigned short files_714[] = { FILE_TOWNSFOLK_FARMER, 0 };

static unsigned short files_715[] = { FILE_TOWNSFOLK_RONIN, 0 };

static unsigned short files_716[] = { FILE_TOWNSFOLK_GUARD, FILE_GUARD_TEX };

static unsigned short files_717[] = { FILE_TOWNSFOLK_LANTERN_GUARD, FILE_GUARD_TEX };

static unsigned short files_718[] = { FILE_TOWNSFOLK_YOUNG_WOMAN, 0 };

static unsigned short files_721[] = { FILE_TONOSAMA, FILE_TONOSAMA_UNI_TEX };

static unsigned short files_722[] = { FILE_YUKIHIME, 0 };

static unsigned short files_726[] = { FILE_YAE_DEMO, 0 };

static unsigned short files_730[] = { FILE_EBISUMARU_DEMO, FILE_CAMERA_TEX };

static unsigned short files_731[] = { FILE_GOEMON_DEMO, FILE_METAL_TEX };

static unsigned short files_751[] = { FILE_DANGO_PLATE, 0 };

static unsigned short files_752[] = { FILE_DANGO_GLOW, 0 };

static unsigned short files_753[] = { FILE_SHOP_YOROZUYA_TABLE, 0 };

static unsigned short files_754[] = { FILE_SHOP_PART_OYAJI, 0 };

static unsigned short files_755[] = { FILE_SHOP_RESTAURANT_TABLE, 0 };

static unsigned short files_756[] = { FILE_INN_SLEEP, 0 };

static unsigned short files_757[] = { FILE_SHOP_URANAI_DANCER, FILE_SHOP_CHARA_TEX };

static unsigned short files_758[] = { FILE_SHOP_RESTAURANT, FILE_SHOP_CHARA_TEX };

static unsigned short files_759[] = { FILE_SHOP_TOURISM_WOMAN, FILE_SHOP_CHARA_TEX };

static unsigned short files_760[] = { FILE_SHOP_DRUNK, FILE_SHOP_CHARA_TEX };

static unsigned short files_761[] = { FILE_SHOP_SLEEPING_WOMAN, FILE_SHOP_CHARA_TEX };

static unsigned short files_762[] = { FILE_SHOP_KNEELING_WOMAN, FILE_SHOP_CHARA_TEX };

static unsigned short files_763[] = { FILE_SHOP_FAN_WOMAN, FILE_SHOP_CHARA_TEX };

static unsigned short files_764[] = { FILE_SHOP_YOROZUYA, FILE_SHOP_CHARA_TEX };

static unsigned short files_765[] = { FILE_SHOP_OLD_WOMAN, FILE_SHOP_CHARA_TEX };

static unsigned short files_766[] = { FILE_TENSOUKI_RECEPTIONIST, FILE_SHOP_CHARA_TEX };

static unsigned short files_767[] = { FILE_SHOP_BLUE_KIMONO_MAN, FILE_SHOP_CHARA_TEX };

static unsigned short files_768[] = { FILE_SHOP_PRIEST, FILE_SHOP_CHARA_TEX };

static unsigned short files_769[] = { FILE_SHOP_HOSTESS, FILE_SHOP_CHARA_TEX };

static unsigned short files_770[] = { FILE_YADOYA_OYAJI, FILE_SHOP_CHARA_TEX };

static unsigned short files_771[] = { FILE_SHOP_IDLE, FILE_SHOP_CHARA_TEX };

static unsigned short files_772[] = { FILE_SHOP_GUARD, FILE_SHOP_CHARA_TEX };

static unsigned short files_773[] = { FILE_SHOP_MOKUBEI, FILE_SHOP_CHARA_TEX };

static unsigned short files_774[] = { FILE_SHOP_URANAI, FILE_SHOP_CHARA_TEX };

static unsigned short files_775[] = { FILE_SHOP_GYM_TRAINER, FILE_SHOP_CHARA_TEX };

static unsigned short files_778[] = { FILE_TENSOUKI, 0 };

static unsigned short files_780[] = { FILE_SHOP_PART_6, 0 };

static unsigned short files_781[] = { FILE_TENSOUKI_BLOCK, 0 };

static unsigned short files_782[] = { FILE_SHOP_SIGNBOARD, 0 };

static unsigned short files_783[] = { FILE_DANSHIN, FILE_DANSHIN_RANKO_TEX };

static unsigned short files_784[] = { FILE_RANKO, FILE_DANSHIN_RANKO_TEX };

static unsigned short files_785[] = { FILE_EDO_TOBIRA_WALL, 0 };

static unsigned short files_786[] = { FILE_SHOW_ATARI, 0 };

static unsigned short files_788[] = { FILE_SHOP_BASKET, FILE_METAL_TEX };

static unsigned short files_789[] = { FILE_KIHACHI, FILE_CHARA_UNI_TEX };

static unsigned short files_791[] = { FILE_DEBRIS, 0 };

static unsigned short files_792[] = { FILE_BARON, FILE_BARON_TEX };

static unsigned short files_794[] = { FILE_SC_FACE_PLAYER, 0 };

static unsigned short files_795[] = { FILE_OMITCHAN, 0 };

static unsigned short files_799[] = { FILE_ST3_DOOR, FILE_ST3_TEX };

static unsigned short files_800[] = { FILE_KOI, FILE_ST3_TEX };

static unsigned short files_801[] = { FILE_ST2_DOOR, 0 };

static unsigned short files_802[] = { FILE_LADDER, FILE_DOOR_DOTYU_UNI_TEX };

static unsigned short files_803[] = { FILE_NIOU, FILE_NIOU_TEX };

static unsigned short files_807[] = { FILE_SIGNBOARD_TWO_LEGS, 0 };

static unsigned short files_808[] = { FILE_STONE_PILLAR, 0 };

static unsigned short files_810[] = { FILE_GLASS5, 0 };

static unsigned short files_811[] = { FILE_TOFU, 0 };

static unsigned short files_812[] = { FILE_SASUKE_DEMO, FILE_KUNAI_TEX };

static unsigned short files_815[] = { FILE_ST4_DOOR, 0 };

static unsigned short files_816[] = { FILE_ENTRANCE_SIGN, 0 };

static unsigned short files_817[] = { FILE_PROPELLER, 0 };

static unsigned short files_818[] = { FILE_BELCON4, 0 };

static unsigned short files_819[] = { FILE_APPEAR_ASIBA, 0 };

static unsigned short files_820[] = { FILE_ST4_SUSI, 0 };

static unsigned short files_822[] = { FILE_DOGU, 0 };

static unsigned short files_824[] = { FILE_FISH, 0 };

static unsigned short files_826[] = { FILE_SOYAKATA, FILE_OYAKATA_UNI_TEX };

static unsigned short files_827[] = { FILE_LADDER_MID, FILE_DOOR_DOTYU_UNI_TEX };

static unsigned short files_828[] = { FILE_LADDER_LONG, FILE_DOOR_DOTYU_UNI_TEX };

static unsigned short files_831[] = { FILE_KYUSHU_SIGNBOARD, 0 };

static unsigned short files_838[] = { FILE_SHOP_WITCH, FILE_SHOP_CHARA_TEX };

static unsigned short files_839[] = { FILE_SHOP_EBOSHI_PRIEST, FILE_SHOP_CHARA_TEX };

static unsigned short files_842[] = { FILE_PILLAR5, 0 };

static unsigned short files_848[] = { FILE_MIRACLE_ITEM, 0 };

static unsigned short files_849[] = { FILE_COLON, 0 };

static unsigned short files_850[] = { FILE_SHALON, 0 };

static unsigned short files_851[] = { FILE_POLON, 0 };

static unsigned short files_853[] = { FILE_KORYUUTA, FILE_CHARA_UNI_TEX };

static unsigned short files_854[] = { FILE_ROTATING_ROOM, FILE_ROTATING_ROOM_UNI_TEX };

static unsigned short files_857[] = { FILE_KAIDAN, 0 };

static unsigned short files_858[] = { FILE_BUTAI_LIGHT_1, FILE_BUTAI_LIGHT_TEX };

static unsigned short files_859[] = { FILE_BUTAI_LIGHT_2, FILE_BUTAI_LIGHT_TEX };

static unsigned short files_864[] = { FILE_TITLE_TOWN, FILE_WATER_MACHI_TEX };

static unsigned short files_865[] = { FILE_IMPACT_DEMO, 0 };

static unsigned short files_869[] = { FILE_UDON, FILE_TAIMATU_UNI_TEX };

static unsigned short files_870[] = { FILE_TURNER, FILE_TAIMATU_UNI_TEX };

static unsigned short files_871[] = { FILE_BUTAI, 0 };

static unsigned short files_872[] = { FILE_TITLE_KASHIWAGI, 0 };

static unsigned short files_873[] = { FILE_TITLE_FIELD, 0 };

static unsigned short files_874[] = { FILE_DANSHIN_RANKO, FILE_DANSHIN_RANKO_TEX };

static unsigned short files_878[] = { FILE_TITLE_BACK_TEX, 0 };

static unsigned short files_879[] = { FILE_TITLE_HOUSE, 0 };

static unsigned short files_880[] = { FILE_MINIMAP_300, 0 };

static unsigned short files_881[] = { FILE_MINIMAP_304, 0 };

static unsigned short files_882[] = { FILE_MINIMAP_305, 0 };

static unsigned short files_883[] = { FILE_MINIMAP_306, 0 };

static unsigned short files_884[] = { FILE_MINIMAP_307, 0 };

static unsigned short files_885[] = { FILE_MINIMAP_310, 0 };

static unsigned short files_886[] = { FILE_MINIMAP_311, 0 };

static unsigned short files_887[] = { FILE_MINIMAP_312, 0 };

static unsigned short files_888[] = { FILE_MINIMAP_313, 0 };

static unsigned short files_889[] = { FILE_MINIMAP_314, 0 };

static unsigned short files_890[] = { FILE_MINIMAP_315, 0 };

static unsigned short files_891[] = { FILE_MINIMAP_316, 0 };

static unsigned short files_892[] = { FILE_MINIMAP_317, 0 };

static unsigned short files_893[] = { FILE_MINIMAP_318, 0 };

static unsigned short files_894[] = { FILE_MINIMAP_319, 0 };

static unsigned short files_895[] = { FILE_MINIMAP_320, 0 };

static unsigned short files_896[] = { FILE_MINIMAP_321, 0 };

static unsigned short files_897[] = { FILE_MINIMAP_322, 0 };

static unsigned short files_898[] = { FILE_MINIMAP_323, 0 };

static unsigned short files_899[] = { FILE_MINIMAP_324, 0 };

static unsigned short files_900[] = { FILE_MINIMAP_325, 0 };

static unsigned short files_901[] = { FILE_MINIMAP_326, 0 };

static unsigned short files_902[] = { FILE_MINIMAP_327, 0 };

static unsigned short files_903[] = { FILE_MINIMAP_328, 0 };

static unsigned short files_904[] = { FILE_MINIMAP_329, 0 };

static unsigned short files_905[] = { FILE_MINIMAP_330, 0 };

static unsigned short files_906[] = { FILE_MINIMAP_331, 0 };

static unsigned short files_907[] = { FILE_MINIMAP_332, 0 };

static unsigned short files_908[] = { FILE_MINIMAP_333, 0 };

static unsigned short files_909[] = { FILE_MINIMAP_334, 0 };

static unsigned short files_910[] = { FILE_MINIMAP_335, 0 };

static unsigned short files_911[] = { FILE_MINIMAP_336, 0 };

static unsigned short files_912[] = { FILE_MINIMAP_337, 0 };

static unsigned short files_913[] = { FILE_MINIMAP_338, 0 };

static unsigned short files_914[] = { FILE_MINIMAP_339, 0 };

static unsigned short files_915[] = { FILE_MINIMAP_340, 0 };

static unsigned short files_916[] = { FILE_MINIMAP_350, 0 };

static unsigned short files_917[] = { FILE_MINIMAP_351, 0 };

static unsigned short files_918[] = { FILE_MINIMAP_352, 0 };

static unsigned short files_919[] = { FILE_MINIMAP_353, 0 };

static unsigned short files_920[] = { FILE_MINIMAP_354, 0 };

static unsigned short files_921[] = { FILE_MINIMAP_355, 0 };

static unsigned short files_922[] = { FILE_MINIMAP_356, 0 };

static unsigned short files_923[] = { FILE_MINIMAP_357, 0 };

static unsigned short files_924[] = { FILE_MINIMAP_358, 0 };

static unsigned short files_925[] = { FILE_MINIMAP_359, 0 };

static unsigned short files_926[] = { FILE_MINIMAP_360, 0 };

static unsigned short files_927[] = { FILE_MINIMAP_361, 0 };

static unsigned short files_928[] = { FILE_MINIMAP_362, 0 };

static unsigned short files_929[] = { FILE_MINIMAP_363, 0 };

static unsigned short files_930[] = { FILE_MINIMAP_364, 0 };

static unsigned short files_931[] = { FILE_MINIMAP_365, 0 };

static unsigned short files_932[] = { FILE_MINIMAP_366, 0 };

static unsigned short files_933[] = { FILE_MINIMAP_367, 0 };

static unsigned short files_934[] = { FILE_MINIMAP_368, 0 };

static unsigned short files_935[] = { FILE_MINIMAP_369, 0 };

static unsigned short files_936[] = { FILE_MINIMAP_370, 0 };

static unsigned short files_937[] = { FILE_MINIMAP_371, 0 };

static unsigned short files_938[] = { FILE_MINIMAP_373, 0 };

static unsigned short files_939[] = { FILE_MINIMAP_374, 0 };

static unsigned short files_940[] = { FILE_MINIMAP_375, 0 };

static unsigned short files_941[] = { FILE_MINIMAP_376, 0 };

static unsigned short files_942[] = { FILE_MINIMAP_377, 0 };

static unsigned short files_943[] = { FILE_MINIMAP_378, 0 };

static unsigned short files_944[] = { FILE_MINIMAP_379, 0 };

static unsigned short files_945[] = { FILE_MINIMAP_380, 0 };

static unsigned short files_946[] = { FILE_MINIMAP_381, 0 };

static unsigned short files_948[] = { FILE_YUSOU_ASIBA, 0 };

static unsigned short files_951[] = { FILE_WATER_EF_51, FILE_WATER_EF_TEX };

static unsigned short files_952[] = { FILE_WATER_EF_52, FILE_WATER_EF_TEX };

static unsigned short files_953[] = { FILE_WATER_EF_54, FILE_WATER_EF_TEX };

static unsigned short files_954[] = { FILE_WATER_EF_57, FILE_WATER_EF_TEX };

static unsigned short files_955[] = { FILE_WATER_EF_59, FILE_WATER_EF_TEX };

static unsigned short files_956[] = { FILE_WATER_EF_62, FILE_WATER_EF_TEX };

static unsigned short files_957[] = { FILE_WATER_EF_UNUSED, FILE_WATER_EF_TEX };

static unsigned short files_958[] = { FILE_WATER_EF_67, FILE_WATER_EF_TEX };

static unsigned short files_959[] = { FILE_WATER_EF_70, FILE_WATER_EF_TEX };

static unsigned short files_960[] = { FILE_WATER_EF_48, FILE_WATER_EF_TEX };

static unsigned short files_961[] = { FILE_WATER_EF_58, FILE_WATER_EF_TEX };

static unsigned short files_962[] = { FILE_WATER_EF_63, FILE_WATER_EF_TEX };

static unsigned short files_963[] = { FILE_SASUKE_BATTERY, 0 };

static unsigned short files_964[] = { FILE_USO_ASIBA, 0 };

static unsigned short files_969[] = { FILE_SUIMON, 0 };

static unsigned short files_970[] = { FILE_YARI, 0 };

static unsigned short files_971[] = { FILE_HINA, FILE_ST3_TEX };

static unsigned short files_973[] = { FILE_MINIMAP_301, 0 };

static unsigned short files_974[] = { FILE_MINIMAP_302, 0 };

static unsigned short files_975[] = { FILE_MINIMAP_303, 0 };

static unsigned short files_978[] = { FILE_MEAT_HAMMER, 0 };

static unsigned short files_979[] = { FILE_EBISU_CAMERA, FILE_CAMERA_TEX };

static unsigned short files_980[] = { FILE_ICE_KUNAI, FILE_KUNAI_TEX };

static unsigned short files_981[] = { FILE_YAE_BAZOOKA, 0 };

static unsigned short files_982[] = { FILE_SISIODOSI, 0 };

static unsigned short files_983[] = { FILE_ST5_BOMB_DOOR, FILE_ASIBA5_UNI_TEX };

static unsigned short files_984[] = { FILE_MMIMIC, FILE_CHARA_UNI_TEX };

static unsigned short files_994[] = { FILE_BRIDGE_ASIBA, 0 };

static unsigned short files_995[] = { FILE_ST4_ASIBA, 0 };

static unsigned short files_996[] = { FILE_WAVE_174, FILE_WAVE_TEX };

static unsigned short files_997[] = { FILE_WAVE_175, FILE_WAVE_TEX };

static unsigned short files_998[] = { FILE_WAVE_177, FILE_WAVE_TEX };

static unsigned short files_999[] = { FILE_WAVE_181, FILE_WAVE_TEX };

static unsigned short files_1000[] = { FILE_MAGMA_173, FILE_MAGMA5_TEX };

static unsigned short files_1001[] = { FILE_KORYUUTA_FLUTE, 0 };

static unsigned short files_1004[] = { FILE_ST4_SHADE, 0 };

static unsigned short files_1005[] = { FILE_MINIMAP_308, 0 };

static unsigned short files_1006[] = { FILE_MINIMAP_309, 0 };

static unsigned short files_1009[] = { FILE_SC_FACE_SHALON, 0 };

static unsigned short files_1010[] = { FILE_SC_FACE_BARON, 0 };

static unsigned short files_1011[] = { FILE_SC_FACE_COLON, 0 };

static unsigned short files_1012[] = { FILE_SC_FACE_DANSHIN, 0 };

static unsigned short files_1013[] = { FILE_SC_FACE_POLON, 0 };

static unsigned short files_1014[] = { FILE_SC_FACE_IMPACT, 0 };

static unsigned short files_1015[] = { FILE_SC_FACE_KOREZOU, 0 };

static unsigned short files_1016[] = { FILE_SC_FACE_KORYUTA, 0 };

static unsigned short files_1017[] = { FILE_SC_FACE_MONOSHIRI, 0 };

static unsigned short files_1018[] = { FILE_SC_FACE_OMITSU, 0 };

static unsigned short files_1019[] = { FILE_SC_FACE_RANKO, 0 };

static unsigned short files_1021[] = { FILE_SHOP_GLASS, 0 };

static unsigned short files_1022[] = { FILE_WAVE_181_2, FILE_WAVE_TEX };

static unsigned short files_1023[] = { FILE_WAVE_181_3, FILE_WAVE_TEX };

static unsigned short files_1026[] = { FILE_WATER_EF_73, FILE_WATER_EF_TEX };

static unsigned short files_1027[] = { FILE_METAL_KISERU, FILE_METAL_TEX };

static unsigned short files_1028[] = { FILE_METAL_KOZUCHI, FILE_METAL_TEX };

static unsigned short files_1029[] = { FILE_METAL_KUNAI, FILE_METAL_TEX };

static unsigned short files_1030[] = { FILE_METAL_KATANA, FILE_METAL_TEX };

static void *models_1[] = {
    g_item_effect_dl_40, g_item_effect_dl_138, g_item_effect_dl_248, g_item_effect_dl_358, g_item_effect_dl_468,
    g_item_effect_dl_560, g_item_effect_smoke_dl, g_item_effect_dl_720, g_item_effect_ripple_dl, g_item_effect_dl_8E0,
    NULL,
};

static void *models_2[] = { NULL };

static void *models_3[] = { NULL };

static void *models_4[] = { NULL };

static void *models_5[] = { NULL };

static void *models_6[] = { NULL };

static void *models_7[] = { NULL };

static void *models_8[] = { NULL };

static void *models_9[] = { NULL };

static void *models_10[] = { NULL };

static void *models_11[] = { NULL };

static void *models_12[] = { NULL };

static void *models_13[] = { NULL };

static void *models_14[] = { NULL };

static void *models_15[] = { NULL };

static void *models_16[] = { NULL };

static void *models_17[] = { NULL };

static void *models_18[] = { NULL };

static void *models_19[] = { NULL };

static void *models_20[] = { NULL };

static void *models_21[] = { NULL };

static void *models_22[] = { NULL };

static void *models_23[] = { NULL };

static void *models_24[] = { NULL };

static void *models_25[] = { NULL };

static void *models_26[] = { NULL };

static void *models_27[] = { NULL };

static void *models_28[] = { NULL };

static void *models_29[] = { NULL };

static void *models_30[] = { NULL };

static void *models_31[] = { NULL };

static void *models_32[] = { NULL };

static void *models_33[] = { NULL };

static void *models_34[] = { NULL };

static void *models_35[] = { NULL };

static void *models_36[] = { NULL };

static void *models_37[] = { NULL };

static void *models_38[] = { NULL };

static void *models_39[] = { NULL };

static void *models_40[] = { NULL };

static void *models_41[] = { NULL };

static void *models_42[] = { NULL };

static void *models_43[] = { NULL };

static void *models_44[] = { NULL };

static void *models_45[] = { NULL };

static void *models_46[] = { NULL };

static void *models_47[] = { NULL };

static void *models_121[] = { g_tegata_dl_1D8, NULL };

static void *models_126[] = {
    g_bakuhatu_dl_100, g_bakuhatu_dl_2C0, g_bakuhatu_dl_500, g_bakuhatu_dl_610, g_bakuhatu_dl_6F0, g_bakuhatu_dl_7D0,
    g_bakuhatu_dl_8B0, g_bakuhatu_dl_990, g_bakuhatu_dl_B60, g_bakuhatu_dl_DA0, NULL,
};

static void *models_133[] = { g_dango2_dl_40, NULL };

static void *models_134[] = { g_korezou_dl_40, NULL };

static void *models_135[] = { g_yajirushi_dl_40, NULL };

static void *models_139[] = { g_signboard_dl_250, g_signboard_dl_550, NULL };

static void *models_145[] = { g_ooiri_dl_B8, NULL };

static void *models_202[] = { g_daibutu_hand_dl_FD8, NULL };

static void *models_203[] = {
    g_yuurei_anim_1260, g_yuurei_anim_1994, g_yuurei_anim_2084, g_yuurei_anim_3218, g_yuurei_anim_3264,
    g_yuurei_anim_32A4, g_yuurei_dl_8EE0, g_yuurei_dl_90E0, NULL,
};

static void *models_204[] = {
    g_daruma_anim_8E0, g_daruma_hit_5778, g_daruma_anim_10A0, g_daruma_hit_5F0C, g_daruma_anim_161C,
    g_daruma_hit_6434, g_daruma_anim_1EC4, g_daruma_hit_6BAC, g_daruma_anim_26C4, g_daruma_hit_7408,
    g_daruma_anim_3050, g_daruma_hit_8104, g_daruma_anim_37C8, g_daruma_hit_886C, g_daruma_anim_3E04,
    g_daruma_hit_8E98, g_daruma_anim_45B8, g_daruma_hit_9788, g_daruma_anim_4DD4, g_daruma_hit_A318,
    g_daruma_dl_FD60, g_daruma_dl_FE30, NULL,
};

static void *models_250[] = { g_syansyan_anim_3E4, g_syansyan_anim_51C, NULL };

static void *models_251[] = {
    g_otukitai_anim_420, g_otukitai_anim_4F4, g_otukitai_anim_770, g_otukitai_dl_23F8, g_otukitai_dl_2E48,
    g_otukitai_dl_3818, NULL,
};

static void *models_253[] = {
    g_otukitai_present_anim_57C, g_otukitai_present_anim_7B8, g_otukitai_present_anim_8F4, g_otukitai_present_anim_BA8, g_otukitai_present_dl_3C28,
    g_otukitai_present_dl_48B8, g_otukitai_present_dl_5228, NULL,
};

static void *models_255[] = {
    g_hanataba_otukitai_anim_528, g_hanataba_otukitai_anim_9E4, g_hanataba_otukitai_anim_AD8, g_hanataba_otukitai_anim_DD0, g_hanataba_otukitai_dl_33E0,
    g_hanataba_otukitai_dl_3EF8, g_hanataba_otukitai_dl_4848, NULL,
};

static void *models_256[] = {
    g_otukitai_jump_anim_438, g_otukitai_jump_anim_708, g_otukitai_jump_anim_7E4, g_otukitai_jump_anim_A44, g_otukitai_jump_dl_26B8,
    g_otukitai_jump_dl_30A8, g_otukitai_jump_dl_3A18, NULL,
};

static void *models_258[] = {
    g_syaku_anim_708, g_syaku_anim_E00, g_syaku_hit_1004, g_syaku_hit_12E4, NULL,
};

static void *models_259[] = {
    g_kakasi_anim_210, g_kakasi_anim_438, g_kakasi_dl_1B88, g_kakasi_dl_2620, NULL,
};

static void *models_260[] = {
    g_danser_legs_anim_3E4, g_danser_legs_anim_988, g_danser_legs_dl_1BD0, g_danser_legs_dl_2730, NULL,
};

static void *models_261[] = { g_burikin_anim_10C, NULL };

static void *models_262[] = {
    g_hikeshi_anim_1044, g_hikeshi_dl_4EE0, g_hikeshi_dl_5CE0, g_hikeshi_dl_66F8, NULL,
};

static void *models_263[] = { g_kadomatu_anim_BC, g_kadomatu_dl_1A08, g_kadomatu_dl_2110, NULL };

static void *models_268[] = {
    g_wagashi_anim_9C8, g_wagashi_hit_2A40, g_wagashi_anim_1454, g_wagashi_hit_2ED4, g_wagashi_anim_1F60,
    g_wagashi_hit_3440, g_wagashi_anim_2724, g_wagashi_hit_347C, g_wagashi_dl_7A58, g_wagashi_dl_8FA8, NULL,
};

static void *models_269[] = { g_d_kte_b_bomb_dl_200, NULL };

static void *models_270[] = { g_d_kte_c_shadow_dl_AA0, NULL };

static void *models_300[] = { g_kubideko_anim_17C, g_kubideko_anim_46C, NULL };

static void *models_301[] = { g_sisigasira_anim_130, g_sisigasira_dl_1BD8, g_sisigasira_dl_2588, NULL };

static void *models_302[] = { g_tatunootosigo_anim_294, g_tatunootosigo_anim_6C0, g_tatunootosigo_anim_7DC, NULL };

static void *models_303[] = { g_d_uni_anim_9F8, NULL };

static void *models_304[] = {
    g_sikaodori_anim_448, g_sikaodori_anim_790, g_sikaodori_anim_894, g_sikaodori_dl_2338, g_sikaodori_dl_3000, NULL,
};

static void *models_305[] = { g_hanafuda_anim_30C, NULL };

static void *models_306[] = { g_daruma_san_anim_88, g_daruma_san_dl_1468, g_daruma_san_dl_1B98, NULL };

static void *models_307[] = { g_oba_anim_10F4, NULL };

static void *models_308[] = { g_sansyoku_dango_anim_40C, g_sansyoku_dango_hit_44C, NULL };

static void *models_309[] = { NULL };

static void *models_310[] = { g_syouyu_uo_anim_90, g_syouyu_uo_anim_188, NULL };

static void *models_311[] = {
    g_jtoro_anim_118, g_jtoro_anim_324, g_jtoro_anim_438, g_jtoro_dl_14B0, g_jtoro_dl_1D68, NULL,
};

static void *models_312[] = {
    g_jgyoku_anim_130, g_jgyoku_anim_3B8, g_jgyoku_anim_4E4, g_jgyoku_dl_1830, g_jgyoku_dl_24B0, NULL,
};

static void *models_313[] = {
    g_jebi_anim_150, g_jebi_anim_350, g_jebi_anim_494, g_jebi_dl_1788, g_jebi_dl_20C0, NULL,
};

static void *models_314[] = {
    g_sensha_anim_214, g_sensha_dl_2048, g_sensha_dl_2208, g_sensha_dl_2BD0, g_sensha_dl_36D0, NULL,
};

static void *models_316[] = {
    g_kani_anim_9AC, g_kani_hit_25D8, g_kani_anim_1B8C, g_kani_hit_2A38, g_kani_anim_2404,
    g_kani_hit_2A88, g_kani_dl_5C68, g_kani_dl_6FE8, NULL,
};

static void *models_317[] = {
    g_yoroi_anim_688, g_yoroi_hit_2560, g_yoroi_anim_162C, g_yoroi_hit_3244, g_yoroi_anim_20D8,
    g_yoroi_hit_396C, g_yoroi_dl_7F58, g_yoroi_dl_9098, NULL,
};

static void *models_318[] = {
    g_musical_anim_3C8, g_musical_dl_2BB0, g_musical_dl_34B0, g_musical_dl_44D0, g_musical_dl_4A08, NULL,
};

static void *models_319[] = {
    g_hannya_anim_5EC, g_hannya_anim_A94, g_hannya_anim_E3C, g_hannya_anim_1320, g_hannya_dl_39D0,
    g_hannya_dl_42B8, g_hannya_dl_5398, g_hannya_dl_5BA8, NULL,
};

static void *models_320[] = {
    g_kabukimono_anim_338, g_kabukimono_anim_754, g_kabukimono_dl_1BC8, g_kabukimono_dl_26A0, NULL,
};

static void *models_321[] = {
    g_tenjou_ninja_anim_5B4, g_tenjou_ninja_anim_9B0, g_tenjou_ninja_dl_2020, g_tenjou_ninja_dl_2B10, g_tenjou_ninja_dl_30A8,
    g_tenjou_ninja_dl_3480, g_tenjou_ninja_dl_3AF0, NULL,
};

static void *models_322[] = { g_oyakata_anim_1C4, g_oyakata_anim_4FC, g_oyakata_anim_6B0, NULL };

static void *models_323[] = { g_bamboo_mask_anim_114, NULL };

static void *models_324[] = {
    g_takosanba_anim_1FC, g_takosanba_anim_68C, g_takosanba_anim_9C0, g_takosanba_dl_2130, g_takosanba_dl_2730, NULL,
};

static void *models_325[] = { g_sumotako_anim_1A8, g_sumotako_dl_1BD8, g_sumotako_dl_2368, NULL };

static void *models_327[] = {
    g_turu_bomber_anim_550, g_turu_bomber_anim_A48, g_turu_bomber_anim_C08, g_turu_bomber_anim_10A4, g_turu_bomber_anim_10FC,
    g_turu_bomber_dl_27C0, g_turu_bomber_dl_30C0, NULL,
};

static void *models_328[] = { g_take_hebi_anim_264, g_take_hebi_hit_374, NULL };

static void *models_400[] = { g_tatami_dl_198, g_tatami_dl_408, g_tatami_dl_678, NULL };

static void *models_401[] = { g_rolling_rock_anim_44, NULL };

static void *models_402[] = { g_tubo_dl_178, NULL };

static void *models_403[] = { g_kagi_dl_2D8, g_kagi_dl_708, g_kagi_dl_D40, NULL };

static void *models_404[] = {
    g_zyoumae_dl_6B0, g_zyoumae_dl_A40, g_zyoumae_dl_12B0, g_zyoumae_dl_1D48, NULL,
};

static void *models_405[] = { g_taimatu_dl, NULL };

static void *models_406[] = { g_manji_block_dl_198, NULL };

static void *models_407[] = { g_hanging_ceiling_anim_64, g_hanging_ceiling_hit_14C, NULL };

static void *models_408[] = { g_toge_anim_1AC, g_toge_hit_278, NULL };

static void *models_409[] = { g_bomb_anim_34, NULL };

static void *models_411[] = { g_wave5_anim_1C, g_wave5_hit_48, NULL };

static void *models_413[] = { g_blade_anim_1C, g_blade_hit_1D8, NULL };

static void *models_414[] = { g_sensu_dl_138, NULL };

static void *models_416[] = { g_zabuton_dl_B8, NULL };

static void *models_417[] = { g_drum_dl_250, NULL };

static void *models_418[] = { g_mirror_dl_F0, NULL };

static void *models_419[] = { g_belcon5_dl_98, g_belcon5_dl_158, g_belcon5_dl_218, NULL };

static void *models_420[] = {
    g_cyoutin_anim_58, g_cyoutin_hit_1B4, g_cyoutin_anim_EC, g_cyoutin_anim_168, g_cyoutin_hit_398, NULL,
};

static void *models_422[] = { g_kitune_omen_dl_218, NULL };

static void *models_425[] = { g_fall_bomb_dl_198, NULL };

static void *models_426[] = { g_skipping_anim_64, g_skipping_hit_F0, NULL };

static void *models_427[] = { g_toge_chain_anim_29C, g_toge_chain_hit_480, NULL };

static void *models_428[] = { g_oyakata_bomb_dl_40, NULL };

static void *models_429[] = { g_oyakata_manjuu_dl_40, NULL };

static void *models_430[] = { g_oyakata_door_dl_380, NULL };

static void *models_431[] = { g_monoshiri_anim_AC, g_monoshiri_dl_1A88, NULL };

static void *models_432[] = {
    g_ryu_anim_4CC, g_ryu_anim_B0C, g_ryu_anim_D68, g_ryu_dl_D6A8, g_ryu_dl_DBB8,
    g_ryu_dl_E158, g_ryu_dl_E6D8, g_ryu_dl_EA28, g_ryu_dl_EB98, g_ryu_anim_E64, NULL,
};

static void *models_433[] = { g_mizuya_shadow_anim_DC, NULL };

static void *models_434[] = { g_shugyo3_asiba_dl_140, g_shugyo3_asiba_dl_530, NULL };

static void *models_441[] = {
    g_ufo_game_dl_1460, g_ufo_game_anim_B8, g_ufo_game_anim_18C, g_ufo_game_dl_15E0, g_ufo_game_dl_17E0,
    g_ufo_game_dl_18C0, g_ufo_game_dl_1AB0, NULL,
};

static void *models_442[] = { g_ufo_power_dl_2E0, g_ufo_power_dl_760, NULL };

static void *models_443[] = { g_ufo_panel_dl_200, g_ufo_panel_dl_510, g_ufo_panel_dl_AA0, NULL };

static void *models_444[] = {
    g_egoe_angry_dl_770, g_egoe_angry_dl_1190, g_egoe_angry_dl_1590, g_egoe_angry_dl_16A0, NULL,
};

static void *models_446[] = { g_birriyard_ball_anim_4C, g_birriyard_ball_anim_AC, g_birriyard_ball_anim_100, NULL };

static void *models_448[] = {
    g_benkei_anim_2FC, g_benkei_anim_7CC, g_benkei_anim_B70, g_benkei_anim_1474, g_benkei_anim_1B5C,
    g_benkei_anim_1F58, g_benkei_anim_23B4, NULL,
};

static void *models_449[] = { g_ufo_seed_dl_4430, g_ufo_seed_anim_23C, g_ufo_seed_anim_45C, NULL };

static void *models_451[] = { g_koro_anim_4C, NULL };

static void *models_500[] = { g_wood_asiba_dl_180, NULL };

static void *models_503[] = { g_kabutogani_dl, NULL };

static void *models_504[] = { g_log_asiba_dl_180, g_log_asiba_dl_460, NULL };

static void *models_505[] = { g_st3_asiba_dl_4C0, g_st3_asiba_dl_770, g_st3_asiba_anim_34, g_st3_asiba_hit_C0, NULL };

static void *models_507[] = {
    g_asiba5_dl_1B0, g_asiba5_dl_470, g_asiba5_dl_700, g_asiba5_dl_A00, g_asiba5_dl_C78, g_asiba5_dl_F10,
    NULL,
};

static void *models_508[] = {
    g_lift_dl_C70, g_lift_dl_1CA0, g_lift_dl_2108, g_lift_dl_30D0, NULL,
};

static void *models_509[] = { g_syougi_dl_1C0, g_syougi_dl_4A0, g_syougi_dl_7B0, NULL };

static void *models_550[] = { g_switch_anim_4C, g_switch_anim_AC, g_switch_anim_10C, NULL };

static void *models_570[] = {
    g_husuma_dl_D70, g_husuma_dl_1030, g_husuma_anim_54, g_husuma_anim_B4, NULL,
};

static void *models_572[] = {
    g_normal_tobira_dl_C28, g_normal_tobira_dl_E98, g_normal_tobira_anim_54, g_normal_tobira_dl_1108, g_normal_tobira_dl_1378,
    g_normal_tobira_anim_B8, NULL,
};

static void *models_575[] = {
    g_tobira5_dl_2200, g_tobira5_anim_38, g_tobira5_dl_24E0, g_tobira5_dl_27C0, g_tobira5_anim_A4,
    g_tobira5_dl_2AA0, g_tobira5_dl_2D80, g_tobira5_anim_108, g_tobira5_dl_3060, g_tobira5_dl_3340,
    g_tobira5_anim_178, g_tobira5_dl_3508, g_tobira5_dl_3658, g_tobira5_anim_214, g_tobira5_anim_274, NULL,
};

static void *models_576[] = {
    g_edo_tobira_anim_58, g_edo_tobira_dl_618, g_edo_tobira_dl_758, g_edo_tobira_anim_8C, g_edo_tobira_anim_BC, NULL,
};

static void *models_578[] = {
    g_door_dotyu_anim_74, g_door_dotyu_anim_E8, g_door_dotyu_anim_168, g_door_dotyu_anim_1E8, g_door_dotyu_anim_268,
    g_door_dotyu_anim_2C0, g_door_dotyu_anim_338, g_door_dotyu_anim_3A0, g_door_dotyu_anim_424, NULL,
};

static void *models_579[] = { g_carry_box_dl_180, NULL };

static void *models_581[] = { g_iron_box_dl_180, NULL };

static void *models_583[] = { g_file_510_anim, NULL };

static void *models_589[] = {
    g_ooedo_tobira_anim_38, g_ooedo_tobira_anim_88, g_ooedo_tobira_anim_D8, g_ooedo_tobira_dl_E48, g_ooedo_tobira_anim_128,
    g_ooedo_tobira_anim_198, g_ooedo_tobira_anim_200, g_ooedo_tobira_anim_260, g_ooedo_tobira_anim_2A8, NULL,
};

static void *models_590[] = { g_kyushu_bridge_anim_1F4, g_kyushu_bridge_dl_48C8, g_kyushu_bridge_dl_6310, NULL };

static void *models_591[] = {
    g_vram_stone_dl_198, g_vram_stone_dl_5F0, g_vram_stone_dl_8C8, g_vram_stone_dl_BD8, g_vram_stone_dl_1690, NULL,
};

static void *models_592[] = { g_vram_telepo_dl_488, g_vram_telepo_dl_EA0, NULL };

static void *models_598[] = { g_tennai_tobira_anim_38, g_tennai_tobira_anim_88, NULL };

static void *models_600[] = { g_water_300_dl_40, NULL };

static void *models_601[] = { g_water_300_2_dl_120, NULL };

static void *models_602[] = { g_water_304_dl_40, NULL };

static void *models_603[] = { g_water_304_2_dl_40, NULL };

static void *models_604[] = { g_water_307_dl_30, NULL };

static void *models_605[] = { g_water_309_dl_40, NULL };

static void *models_606[] = { g_water_312_dl_40, NULL };

static void *models_607[] = { g_water_314_dl_40, NULL };

static void *models_608[] = { g_water_315_dl_40, NULL };

static void *models_609[] = { g_water_323_dl_40, NULL };

static void *models_610[] = { g_water_unused_dl_40, NULL };

static void *models_611[] = { g_water_329_dl_40, NULL };

static void *models_612[] = { g_water_330_dl_40, NULL };

static void *models_613[] = { g_water_333_dl_40, NULL };

static void *models_615[] = { g_water_335_dl_40, NULL };

static void *models_616[] = { g_water_338_dl_C0, NULL };

static void *models_617[] = { g_water_338_2_dl_60, NULL };

static void *models_618[] = { g_water_338_3_dl_40, NULL };

static void *models_619[] = { g_water_339_dl_40, NULL };

static void *models_620[] = { g_water_350_dl_60, NULL };

static void *models_621[] = { g_water_353_dl_40, NULL };

static void *models_622[] = { g_water_354_dl_40, NULL };

static void *models_623[] = { g_water_356_dl_40, NULL };

static void *models_624[] = { g_water_360_dl_40, NULL };

static void *models_625[] = { g_water_322_dl_40, NULL };

static void *models_626[] = { g_water_363_dl_40, NULL };

static void *models_627[] = { g_water_365_dl_40, NULL };

static void *models_628[] = { g_water_366_dl_40, NULL };

static void *models_629[] = { g_water_369_dl_40, NULL };

static void *models_630[] = { g_water_370_dl_140, NULL };

static void *models_631[] = { g_water_371_dl_80, NULL };

static void *models_632[] = { g_waterfall_340_dl_A0, NULL };

static void *models_633[] = { g_water_340_dl_40, NULL };

static void *models_635[] = { g_water_9_dl_40, NULL };

static void *models_636[] = { g_water_9_2_dl_40, NULL };

static void *models_637[] = { g_water_338_4_dl_40, NULL };

static void *models_639[] = { g_water_97_dl_40, NULL };

static void *models_640[] = { g_water_98_dl_40, NULL };

static void *models_641[] = { g_water_105_dl_60, NULL };

static void *models_642[] = { g_water_112_dl_40, NULL };

static void *models_643[] = { g_water_111_dl_40, NULL };

static void *models_644[] = { g_water_111_2_dl_A0, NULL };

static void *models_645[] = { g_water_378_dl_A0, NULL };

static void *models_646[] = { g_water_381_dl_40, NULL };

static void *models_649[] = { g_water_ring_dl_40, NULL };

static void *models_650[] = { g_sakura_anim_164, NULL };

static void *models_652[] = { g_snow_anim_118, g_snow_dl_6B0, NULL };

static void *models_654[] = { g_water_341_dl_40, NULL };

static void *models_655[] = { g_ushiwaka_anim_36C, g_ushiwaka_anim_914, g_ushiwaka_anim_BF4, NULL };

static void *models_658[] = { g_water_95_dl_40, NULL };

static void *models_659[] = { g_water_95_2_dl_80, NULL };

static void *models_660[] = { g_water_100_dl_40, NULL };

static void *models_661[] = { g_water_110_dl_40, NULL };

static void *models_662[] = { g_water_110_2_dl_80, NULL };

static void *models_663[] = { g_water_51_dl_40, NULL };

static void *models_664[] = { g_water_52_dl_40, NULL };

static void *models_665[] = { g_water_54_dl_40, NULL };

static void *models_666[] = { g_water_57_dl_40, NULL };

static void *models_667[] = { g_water_59_dl_40, NULL };

static void *models_668[] = { g_water_62_dl_40, NULL };

static void *models_669[] = { g_water_58_dl_40, NULL };

static void *models_670[] = { g_water_48_dl_3E0, NULL };

static void *models_671[] = { g_water_63_dl_40, NULL };

static void *models_673[] = { g_water_182_dl_70, NULL };

static void *models_674[] = { g_water_170_dl_40, NULL };

static void *models_675[] = { g_water_179_dl_40, NULL };

static void *models_676[] = { g_water_12_dl_40, NULL };

static void *models_677[] = { g_water_145_dl_40, NULL };

static void *models_678[] = { g_water_131_dl_40, NULL };

static void *models_679[] = { g_water_134_dl_40, NULL };

static void *models_680[] = { g_water_148_dl_40, NULL };

static void *models_681[] = { g_water_145_2_dl_40, NULL };

static void *models_682[] = { g_soup_152_dl_80, NULL };

static void *models_683[] = { g_water_153_dl_40, NULL };

static void *models_684[] = { g_soup_145_dl_80, NULL };

static void *models_685[] = { g_soup_136_dl_40, NULL };

static void *models_686[] = { g_soup_135_dl_40, NULL };

static void *models_687[] = { g_water_unused_2_dl_40, NULL };

static void *models_688[] = { g_water_67_dl_40, NULL };

static void *models_689[] = { g_water_70_dl_40, NULL };

static void *models_690[] = { g_water_137_dl_40, NULL };

static void *models_691[] = { g_water_313_dl_290, NULL };

static void *models_692[] = { g_water_334_dl_1C0, NULL };

static void *models_693[] = { g_water_73_dl_80, NULL };

static void *models_701[] = { g_dog_anim_754, g_dog_anim_E28, g_dog_anim_15BC, NULL };

static void *models_702[] = { g_townsfolk_old_man_anim_534, g_townsfolk_old_man_anim_960, g_townsfolk_old_man_anim_F80, NULL };

static void *models_703[] = { g_townsfolk_boy_anim_5B4, g_townsfolk_boy_anim_A68, NULL };

static void *models_704[] = { g_townsfolk_purple_woman_anim_3DC, g_townsfolk_purple_woman_anim_780, NULL };

static void *models_705[] = { g_townsfolk_girl_anim_380, g_townsfolk_girl_anim_680, NULL };

static void *models_706[] = { g_townsfolk_brown_man_anim_554, g_townsfolk_brown_man_anim_9B4, NULL };

static void *models_708[] = { g_suri_anim_574, g_suri_anim_AF4, g_suri_dl_1DD0, NULL };

static void *models_709[] = { g_townsfolk_hiker_anim_4E0, g_townsfolk_hiker_anim_8DC, NULL };

static void *models_710[] = { g_townsfolk_middle_aged_man_anim_3F4, g_townsfolk_middle_aged_man_anim_680, NULL };

static void *models_711[] = { g_townsfolk_blue_man_anim_5B0, g_townsfolk_blue_man_anim_B08, NULL };

static void *models_712[] = { g_townsfolk_red_woman_anim_3EC, g_townsfolk_red_woman_anim_7C4, NULL };

static void *models_713[] = { g_townsfolk_running_man_anim_5B4, g_townsfolk_running_man_anim_A54, NULL };

static void *models_714[] = { g_townsfolk_farmer_anim_514, g_townsfolk_farmer_anim_964, NULL };

static void *models_715[] = {
    g_townsfolk_ronin_anim_4A4, g_townsfolk_ronin_anim_7F4, g_townsfolk_ronin_anim_BEC, g_townsfolk_ronin_anim_1144, NULL,
};

static void *models_716[] = { g_townsfolk_guard_anim_61C, g_townsfolk_guard_anim_B90, g_townsfolk_guard_anim_11F0, NULL };

static void *models_717[] = { g_townsfolk_lantern_guard_anim_608, NULL };

static void *models_718[] = { g_townsfolk_young_woman_anim_3F8, g_townsfolk_young_woman_anim_814, NULL };

static void *models_721[] = { g_tonosama_anim_220, g_tonosama_anim_56C, g_tonosama_anim_7AC, NULL };

static void *models_722[] = { g_yukihime_anim_270, NULL };

static void *models_726[] = {
    g_yae_demo_anim_CFC, g_yae_demo_anim_1090, g_yae_demo_anim_1708, g_yae_demo_anim_2258, g_yae_demo_anim_2768,
    g_yae_demo_anim_2B80, g_yae_demo_anim_31DC, g_yae_demo_anim_3B8C, g_yae_demo_anim_4038, g_yae_demo_anim_5470,
    g_yae_demo_anim_5980, g_yae_demo_anim_6310, g_yae_demo_anim_7238, g_yae_demo_anim_7434, g_yae_demo_dl_D6D0, NULL,
};

static void *models_730[] = {
    g_ebisumaru_demo_anim_4B4, g_ebisumaru_demo_anim_834, g_ebisumaru_demo_anim_B84, g_ebisumaru_demo_anim_1200, g_ebisumaru_demo_anim_1660,
    g_ebisumaru_demo_anim_1D88, g_ebisumaru_demo_anim_2C30, g_ebisumaru_demo_anim_2FF8, g_ebisumaru_demo_anim_32FC, g_ebisumaru_demo_anim_37C8,
    g_ebisumaru_demo_anim_3DA0, g_ebisumaru_demo_anim_463C, g_ebisumaru_demo_anim_4D28, g_ebisumaru_demo_anim_4EAC, g_ebisumaru_demo_dl_B578, NULL,
};

static void *models_731[] = {
    g_goemon_demo_anim_58C,  g_goemon_demo_anim_BDC,  g_goemon_demo_anim_1338, g_goemon_demo_anim_17A8,
    g_goemon_demo_anim_272C, g_goemon_demo_anim_2894, g_goemon_demo_anim_2EE8, g_goemon_demo_anim_32E0,
    g_goemon_demo_anim_3918, g_goemon_demo_anim_4178, g_goemon_demo_anim_4E48, NULL,
};

static void *models_751[] = {
    g_dango_plate_anim_AC, g_dango_plate_dl_3240, g_dango_plate_dl_3880, g_dango_plate_dl_3EC0, g_dango_plate_dl_46B0,
    g_dango_plate_dl_4C70, g_dango_plate_dl_5A00, g_dango_plate_dl_65F0, g_dango_plate_anim_19C, g_dango_plate_anim_1FC,
    g_dango_plate_anim_28C, g_dango_plate_dl_7A60, g_dango_plate_dl_8540, g_dango_plate_dl_8B70, g_dango_plate_dl_8ED0,
    g_dango_plate_dl_90B0, g_dango_plate_dl_93B0, NULL,
};

static void *models_752[] = { g_dango_glow_dl_40, NULL };

static void *models_753[] = { g_shop_yorozuya_table_dl_180, NULL };

static void *models_754[] = { g_shop_part_oyaji_dl_180, NULL };

static void *models_755[] = { g_shop_restaurant_table_dl_180, NULL };

static void *models_756[] = {
    g_inn_sleep_anim_E4, g_inn_sleep_anim_330, g_inn_sleep_anim_49C, g_inn_sleep_anim_5A8, g_inn_sleep_anim_6A4,
    g_inn_sleep_anim_8B8, g_inn_sleep_anim_A2C, g_inn_sleep_anim_B38, g_inn_sleep_anim_CBC, g_inn_sleep_anim_EC0,
    g_inn_sleep_anim_109C, g_inn_sleep_anim_11C8, NULL,
};

static void *models_757[] = { g_shop_uranai_dancer_anim_1260, g_shop_uranai_dancer_anim_24D4, NULL };

static void *models_758[] = { g_shop_restaurant_anim_78, NULL };

static void *models_759[] = { g_shop_tourism_woman_anim_1B8, NULL };

static void *models_760[] = { g_shop_drunk_anim, NULL };

static void *models_761[] = { g_shop_sleeping_woman_anim_10C, NULL };

static void *models_762[] = { g_shop_kneeling_woman_anim_178, NULL };

static void *models_763[] = { g_shop_fan_woman_anim_21C, NULL };

static void *models_764[] = { g_shop_yorozuya_anim_B4, NULL };

static void *models_765[] = { g_shop_old_woman_anim_1CC, NULL };

static void *models_766[] = { g_tensouki_receptionist_anim_100, NULL };

static void *models_767[] = { g_shop_blue_kimono_man_anim_228, NULL };

static void *models_768[] = { g_shop_priest_anim_14C, NULL };

static void *models_769[] = { g_shop_hostess_anim_11C, NULL };

static void *models_770[] = { g_yadoya_oyaji_anim_CC, NULL };

static void *models_771[] = { g_shop_idle_anim_98, NULL };

static void *models_772[] = { g_shop_guard_anim_168, NULL };

static void *models_773[] = { g_shop_mokubei_anim_E4, NULL };

static void *models_774[] = { g_shop_uranai_anim_384, NULL };

static void *models_775[] = { g_shop_gym_trainer_anim_12C, NULL };

static void *models_778[] = { g_tensouki_anim_290, NULL };

static void *models_780[] = { g_shop_part_6_dl_180, NULL };

static void *models_781[] = { g_tensouki_block_dl_180, NULL };

static void *models_782[] = { g_shop_signboard_dl_180, NULL };

static void *models_783[] = { g_danshin_anim_51C, g_danshin_anim_D20, g_danshin_anim_1584, NULL };

static void *models_784[] = {
    g_ranko_anim_264, g_ranko_anim_4F4, g_ranko_anim_748, g_ranko_anim_A00, g_ranko_anim_D6C,
    g_ranko_anim_1064, NULL,
};

static void *models_785[] = { g_edo_tobira_wall_dl_180, NULL };

static void *models_786[] = { g_show_atari_dl_180, NULL };

static void *models_788[] = {
    g_shop_basket_dl_5B0, g_shop_basket_dl_1350, g_shop_basket_dl_2480, g_shop_basket_dl_2FC0, g_shop_basket_dl_3C00,
    g_shop_basket_dl_4B30, g_shop_basket_dl_56D0, g_shop_basket_dl_5FE0, g_shop_basket_dl_6740, NULL,
};

static void *models_789[] = {
    g_kihachi_anim_3D4, g_kihachi_anim_790, g_kihachi_anim_CB4, g_kihachi_anim_1134, NULL,
};

static void *models_791[] = {
    g_debris_dl_2B50, g_debris_anim_1D0, g_debris_anim_3B0, g_debris_anim_574, g_debris_anim_74C, NULL,
};

static void *models_792[] = {
    g_baron_anim_2A4, g_baron_anim_6A8, g_baron_anim_FB0, g_baron_anim_187C, g_baron_anim_1A88, NULL,
};

static void *models_794[] = { NULL };

static void *models_795[] = {
    g_omitchan_anim_3E4, g_omitchan_anim_9EC, g_omitchan_anim_D4C, g_omitchan_anim_1244, g_omitchan_anim_19C0,
    g_omitchan_anim_1E3C, NULL,
};

static void *models_799[] = {
    g_st3_door_anim_AC, g_st3_door_anim_120, g_st3_door_anim_188, g_st3_door_anim_1D8, g_st3_door_anim_228, NULL,
};

static void *models_800[] = { g_koi_dl_3C0, NULL };

static void *models_801[] = {
    g_st2_door_anim_38, g_st2_door_anim_88, g_st2_door_dl_3, g_st2_door_dl_4, g_st2_door_dl_5, g_st2_door_dl_6, NULL,
};

static void *models_802[] = { g_ladder_dl_198, NULL };

static void *models_803[] = {
    g_niou_anim_194, g_niou_anim_1F8, g_niou_anim_264, g_niou_anim_2C4, g_niou_anim_324,
    g_niou_anim_388, g_niou_anim_568, g_niou_anim_600, g_niou_anim_684, g_niou_anim_704,
    g_niou_anim_784, g_niou_anim_810, g_niou_anim_9B0, g_niou_anim_A08, g_niou_anim_A68,
    g_niou_anim_AC8, g_niou_anim_B28, g_niou_anim_B88, g_niou_dl_7C00, NULL,
};

static void *models_807[] = { g_signboard_two_legs_dl_428, NULL };

static void *models_808[] = { g_stone_pillar_dl_1B8, NULL };

static void *models_810[] = {
    g_glass5_dl_100, g_glass5_dl_2E0, g_glass5_dl_590, g_glass5_dl_6C0, g_glass5_dl_810, g_glass5_dl_A30,
    NULL,
};

static void *models_811[] = {
    g_tofu_dl_12A8, g_tofu_dl_1760, g_tofu_dl_1BF8, g_tofu_dl_22B8, g_tofu_dl_2618,
    g_tofu_anim_28C, NULL,
};

static void *models_812[] = {
    g_sasuke_demo_anim_758, g_sasuke_demo_anim_EF8, g_sasuke_demo_anim_1784, g_sasuke_demo_anim_1D18, g_sasuke_demo_anim_2040,
    g_sasuke_demo_anim_2558, g_sasuke_demo_anim_2CD8, g_sasuke_demo_anim_36F0, g_sasuke_demo_anim_3AF4, g_sasuke_demo_anim_4018,
    g_sasuke_demo_anim_43B4, g_sasuke_demo_anim_5520, g_sasuke_demo_anim_5C80, g_sasuke_demo_anim_638C, g_sasuke_demo_anim_6A10,
    g_sasuke_demo_anim_6BD4, g_sasuke_demo_dl_CA18, g_sasuke_demo_anim_6F5C, NULL,
};

static void *models_815[] = { g_st4_door_anim_54, NULL };

static void *models_816[] = { g_entrance_sign_dl_80, g_entrance_sign_dl_1E0, NULL };

static void *models_817[] = { g_propeller_dl_1D8, g_propeller_dl_3E8, NULL };

static void *models_818[] = {
    g_belcon4_dl_D88, g_belcon4_anim_74, g_belcon4_dl_EE8, g_belcon4_anim_F4, NULL,
};

static void *models_819[] = { g_appear_asiba_dl_2B8, g_appear_asiba_dl_6B8, g_appear_asiba_dl_BF8, NULL };

static void *models_820[] = {
    g_st4_susi_dl_218, g_st4_susi_dl_588, g_st4_susi_dl_8F8, g_st4_susi_dl_CE8, g_st4_susi_dl_10A8, g_st4_susi_dl_1398,
    NULL,
};

static void *models_822[] = { g_dogu_dl_9A8, NULL };

static void *models_824[] = { g_fish_anim_390, g_fish_anim_730, g_fish_anim_AD0, NULL };

static void *models_826[] = { g_soyakata_anim_21C, NULL };

static void *models_827[] = { g_ladder_mid_dl_198, NULL };

static void *models_828[] = { g_ladder_long_dl_198, NULL };

static void *models_831[] = { g_kyushu_signboard_dl_80, NULL };

static void *models_838[] = { g_shop_witch_anim_150, g_shop_witch_anim_2B4, g_shop_witch_anim_40C, NULL };

static void *models_839[] = { g_shop_eboshi_priest_anim_A8, NULL };

static void *models_842[] = { g_pillar5_dl_830, NULL };

static void *models_848[] = {
    g_miracle_item_dl_3F0, g_miracle_item_dl_DC0, g_miracle_item_dl_1420, g_miracle_item_dl_1B60, g_miracle_item_dl_2150, NULL,
};

static void *models_849[] = {
    g_colon_anim_2A4, g_colon_anim_524, g_colon_anim_83C, g_colon_anim_AC0, g_colon_anim_1350,
    g_colon_anim_1C1C, NULL,
};

static void *models_850[] = { g_shalon_anim_34C, g_shalon_anim_7A8, g_shalon_anim_128C, NULL };

static void *models_851[] = { g_polon_anim_2A4, g_polon_anim_9A0, g_polon_anim_1234, NULL };

static void *models_853[] = {
    g_koryuuta_anim_4CC, g_koryuuta_anim_C98, g_koryuuta_anim_FC0, g_koryuuta_anim_12C4, g_koryuuta_anim_179C,
    g_koryuuta_anim_1A50, g_koryuuta_anim_2128, NULL,
};

static void *models_854[] = { g_rotating_room_dl_12B8, NULL };

static void *models_857[] = { g_kaidan_dl_58, NULL };

static void *models_858[] = { g_butai_light_1_dl_80, NULL };

static void *models_859[] = { g_butai_light_2_dl_80, NULL };

static void *models_864[] = {
    g_title_town_anim_BB8, g_title_town_dl_A1B0, g_title_town_dl_B5D8, g_title_town_dl_D188, g_title_town_dl_E310,
    g_title_town_dl_E808, NULL,
};

static void *models_865[] = {
    g_impact_demo_anim_10A4, g_impact_demo_anim_123C, g_impact_demo_anim_1288, NULL,
};

static void *models_869[] = { g_udon_dl_348, NULL };

static void *models_870[] = { g_turner_dl_258, NULL };

static void *models_871[] = { g_butai_dl_D0, g_butai_dl_240, g_butai_dl_9D8, g_butai_dl_D68, NULL };

static void *models_872[] = { g_title_kashiwagi_anim_E64, NULL };

static void *models_873[] = { g_title_field_dl_50B0, NULL };

static void *models_874[] = {
    g_danshin_ranko_anim_54C, g_danshin_ranko_anim_894, g_danshin_ranko_anim_E9C, g_danshin_ranko_anim_1524, g_danshin_ranko_anim_2024,
    g_danshin_ranko_anim_2CE4, g_danshin_ranko_anim_34EC, g_danshin_ranko_anim_392C, g_danshin_ranko_anim_4E80, g_danshin_ranko_anim_5BA0,
    g_danshin_ranko_anim_6888, g_danshin_ranko_anim_71F4, NULL,
};

static void *models_878[] = { NULL };

static void *models_879[] = { g_title_house_dl_520, g_title_house_dl_E78, g_title_house_dl_1D48, NULL };

static void *models_880[] = { NULL };

static void *models_881[] = { NULL };

static void *models_882[] = { NULL };

static void *models_883[] = { NULL };

static void *models_884[] = { NULL };

static void *models_885[] = { NULL };

static void *models_886[] = { NULL };

static void *models_887[] = { NULL };

static void *models_888[] = { NULL };

static void *models_889[] = { NULL };

static void *models_890[] = { NULL };

static void *models_891[] = { NULL };

static void *models_892[] = { NULL };

static void *models_893[] = { NULL };

static void *models_894[] = { NULL };

static void *models_895[] = { NULL };

static void *models_896[] = { NULL };

static void *models_897[] = { NULL };

static void *models_898[] = { NULL };

static void *models_899[] = { NULL };

static void *models_900[] = { NULL };

static void *models_901[] = { NULL };

static void *models_902[] = { NULL };

static void *models_903[] = { NULL };

static void *models_904[] = { NULL };

static void *models_905[] = { NULL };

static void *models_906[] = { NULL };

static void *models_907[] = { NULL };

static void *models_908[] = { NULL };

static void *models_909[] = { NULL };

static void *models_910[] = { NULL };

static void *models_911[] = { NULL };

static void *models_912[] = { NULL };

static void *models_913[] = { NULL };

static void *models_914[] = { NULL };

static void *models_915[] = { NULL };

static void *models_916[] = { NULL };

static void *models_917[] = { NULL };

static void *models_918[] = { NULL };

static void *models_919[] = { NULL };

static void *models_920[] = { NULL };

static void *models_921[] = { NULL };

static void *models_922[] = { NULL };

static void *models_923[] = { NULL };

static void *models_924[] = { NULL };

static void *models_925[] = { NULL };

static void *models_926[] = { NULL };

static void *models_927[] = { NULL };

static void *models_928[] = { NULL };

static void *models_929[] = { NULL };

static void *models_930[] = { NULL };

static void *models_931[] = { NULL };

static void *models_932[] = { NULL };

static void *models_933[] = { NULL };

static void *models_934[] = { NULL };

static void *models_935[] = { NULL };

static void *models_936[] = { NULL };

static void *models_937[] = { NULL };

static void *models_938[] = { NULL };

static void *models_939[] = { NULL };

static void *models_940[] = { NULL };

static void *models_941[] = { NULL };

static void *models_942[] = { NULL };

static void *models_943[] = { NULL };

static void *models_944[] = { NULL };

static void *models_945[] = { NULL };

static void *models_946[] = { NULL };

static void *models_948[] = { g_yusou_asiba_dl_578, g_yusou_asiba_dl_7D8, NULL };

static void *models_951[] = { g_water_ef_51_dl_40, NULL };

static void *models_952[] = { g_water_ef_52_dl_40, NULL };

static void *models_953[] = { g_water_ef_54_dl_40, NULL };

static void *models_954[] = { g_water_ef_57_dl_40, NULL };

static void *models_955[] = { g_water_ef_59_dl_40, NULL };

static void *models_956[] = { g_water_ef_62_dl_40, NULL };

static void *models_957[] = { g_water_ef_unused_dl_40, NULL };

static void *models_958[] = { g_water_ef_67_dl_40, NULL };

static void *models_959[] = { g_water_ef_70_dl_40, NULL };

static void *models_960[] = { g_water_ef_48_dl_40, NULL };

static void *models_961[] = { g_water_ef_58_dl_40, NULL };

static void *models_962[] = { g_water_ef_63_dl_40, NULL };

static void *models_963[] = { g_sasuke_battery_dl_1D00, g_sasuke_battery_dl_2C18, g_sasuke_battery_dl_32C8, NULL };

static void *models_964[] = { g_uso_asiba_dl_CD8, NULL };

static void *models_969[] = { g_suimon_anim_1C, NULL };

static void *models_970[] = {
    g_yari_anim_50, g_yari_hit_140, g_yari_anim_B4, g_yari_hit_180, g_yari_dl_26C8,
    g_yari_dl_27D8, NULL,
};

static void *models_971[] = {
    g_hina_dl_198, g_hina_dl_4A8, g_hina_dl_798, g_hina_dl_A88, g_hina_dl_D78, g_hina_dl_10A8,
    NULL,
};

static void *models_973[] = { NULL };

static void *models_974[] = { NULL };

static void *models_975[] = { NULL };

static void *models_978[] = { g_meat_hammer_dl_4F0, NULL };

static void *models_979[] = { g_ebisu_camera_dl_5C0, NULL };

static void *models_980[] = { g_ice_kunai_dl_1B8, NULL };

static void *models_981[] = { g_yae_bazooka_dl_358, NULL };

static void *models_982[] = { g_sisiodosi_anim_1C, NULL };

static void *models_983[] = { g_st5_bomb_door_dl_3F0, NULL };

static void *models_984[] = {
    g_mmimic_anim_300, g_mmimic_anim_9E4, g_mmimic_anim_ECC, g_mmimic_anim_115C, NULL,
};

static void *models_994[] = { g_bridge_asiba_dl_180, NULL };

static void *models_995[] = { g_st4_asiba_dl_3B8, NULL };

static void *models_996[] = { g_wave_174_dl_40, NULL };

static void *models_997[] = { g_wave_175_dl_80, NULL };

static void *models_998[] = { g_wave_177_dl_40, NULL };

static void *models_999[] = { g_wave_181_dl_200, NULL };

static void *models_1000[] = { g_magma_173_dl_40, NULL };

static void *models_1001[] = { g_koryuuta_flute_dl_1D8, NULL };

static void *models_1004[] = {
    g_st4_shade_dl_300, g_st4_shade_dl_560, g_st4_shade_dl_6E0, g_st4_shade_dl_10F0, g_st4_shade_dl_13B0, g_st4_shade_dl_1490,
    g_st4_shade_dl_16F0, NULL,
};

static void *models_1005[] = { NULL };

static void *models_1006[] = { NULL };

static void *models_1009[] = { NULL };

static void *models_1010[] = { NULL };

static void *models_1011[] = { NULL };

static void *models_1012[] = { NULL };

static void *models_1013[] = { NULL };

static void *models_1014[] = { NULL };

static void *models_1015[] = { NULL };

static void *models_1016[] = { NULL };

static void *models_1017[] = { NULL };

static void *models_1018[] = { NULL };

static void *models_1019[] = { NULL };

static void *models_1021[] = {
    g_shop_glass_dl_120, g_shop_glass_dl_1E0, g_shop_glass_dl_2C0, g_shop_glass_dl_3C0, g_shop_glass_dl_670, g_shop_glass_dl_860,
    g_shop_glass_dl_980, g_shop_glass_dl_AE0, NULL,
};

static void *models_1022[] = { g_wave_181_2_dl_40, NULL };

static void *models_1023[] = { g_wave_181_3_dl_40, NULL };

static void *models_1026[] = { g_water_ef_73_dl_80, NULL };

static void *models_1027[] = { g_metal_kiseru_dl_630, g_metal_kiseru_dl_E80, NULL };

static void *models_1028[] = { g_metal_kozuchi_dl_360, g_metal_kozuchi_dl_830, NULL };

static void *models_1029[] = { g_metal_kunai_dl_3C0, g_metal_kunai_dl_900, NULL };

static void *models_1030[] = { g_metal_katana_dl_390, g_metal_katana_dl_8B0, NULL };

static EneTexAnimFrame tex_frames_1_1[] = {
    { g_item_effect_tex_koban_1, 5 },
    { g_item_effect_tex_koban_2, 5 },
    { g_item_effect_tex_koban_3, 5 },
    { g_item_effect_tex_koban_4, 5 },
    { g_item_effect_tex_koban_5, 5 },
    { g_item_effect_tex_koban_6, 5 },
    { 0 },
};

static EneTexAnimFrame tex_frames_1_2[] = {
    { g_item_effect_tex_smoke_1, 5 },
    { g_item_effect_tex_smoke_2, 5 },
    { g_item_effect_tex_smoke_3, 5 },
    { g_item_effect_tex_smoke_4, 5 },
    { 0 },
};

static EneTexAnimFrame tex_frames_1_3[] = {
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

static EneTexAnimFrame tex_frames_1_4[] = {
    { g_item_effect_tex_ripple_1, 5 },
    { g_item_effect_tex_ripple_2, 5 },
    { g_item_effect_tex_ripple_3, 5 },
    { g_item_effect_tex_ripple_4, 5 },
    { g_item_effect_tex_ripple_5, 5 },
    { 0 },
};

static EneTexAnimFrame tex_frames_1_5[] = {
    { g_item_effect_tex_ripple_1, 5 },
    { g_item_effect_tex_ripple_2, 5 },
    { g_item_effect_tex_ripple_3, 5 },
    { g_item_effect_tex_ripple_4, 5 },
    { g_item_effect_tex_ripple_3, 5 },
    { g_item_effect_tex_ripple_2, 5 },
    { 0 },
};

static EneTexAnimFrame tex_frames_126_1[] = {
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

static EneTexAnimFrame tex_frames_126_2[] = {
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

static EneTexAnimFrame tex_frames_126_3[] = {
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

static EneTexAnimFrame tex_frames_300[] = {
    { g_kubideko_tex_1, 30 },
    { g_kubideko_tex_2, 20 },
    { g_kubideko_tex_1, 40 },
    { 0 },
};

static EneTexAnimFrame tex_frames_301[] = {
    { g_sisigasira_tex_1, 60 },
    { 0 },
};

static EneTexAnimFrame tex_frames_303[] = {
    { g_d_uni_tex_1, 60 },
    { g_d_uni_tex_2, 60 },
    { g_d_uni_tex_1, 60 },
    { 0 },
};

static EneTexAnimFrame tex_frames_304[] = {
    { g_sikaodori_tex_1, 30 },
    { g_sikaodori_tex_2, 30 },
    { 0 },
};

static EneTexAnimFrame tex_frames_822[] = {
    { g_dogu_tex_1, 20 },
    { g_dogu_tex_2, 20 },
    { g_dogu_tex_3, 20 },
    { 0 },
};

static EneTexAnimFrame tex_frames_857[] = {
    { g_kaidan_tex_1, 5 },
    { g_kaidan_tex_2, 5 },
    { 0 },
};

static EneTexAnimFrame *tex_anims_1[] = {
    tex_frames_1_1, tex_frames_1_2, tex_frames_1_3, tex_frames_1_4,
    tex_frames_1_5, NULL,
};

static EneTexAnimFrame *tex_anims_126[] = {
    tex_frames_126_1, tex_frames_126_2, tex_frames_126_3, NULL,
};

static EneTexAnimFrame *tex_anims_300[] = { tex_frames_300, NULL };

static EneTexAnimFrame *tex_anims_301[] = { tex_frames_301, NULL };

static EneTexAnimFrame *tex_anims_303[] = { tex_frames_303, NULL };

static EneTexAnimFrame *tex_anims_304[] = { tex_frames_304, NULL };

static EneTexAnimFrame *tex_anims_822[] = { tex_frames_822, NULL };

static EneTexAnimFrame *tex_anims_857[] = { tex_frames_857, NULL };

static ColEntry cols_126[] = {
    { g_bakuhatu_tree_F78, g_bakuhatu_planes_EB0 },
    { NULL, NULL },
};

static ColEntry cols_139[] = {
    { g_signboard_tree_6D8, g_signboard_planes_5C0 },
    { NULL, NULL },
};

static ColEntry cols_202[] = {
    { g_daibutu_hand_tree_137C, g_daibutu_hand_planes_12A0 },
    { NULL, NULL },
};

static ColEntry cols_402[] = {
    { g_tubo_tree_378, g_tubo_planes_2B0 },
    { NULL, NULL },
};

static ColEntry cols_404[] = {
    { g_zyoumae_tree_2120, g_zyoumae_planes_2030 },
    { NULL, NULL },
};

static ColEntry cols_405[] = {
    { g_taimatu_tree, g_taimatu_planes },
    { NULL, NULL },
};

static ColEntry cols_406[] = {
    { g_manji_block_tree_324, g_manji_block_planes_270 },
    { NULL, NULL },
};

static ColEntry cols_407[] = {
    { g_hanging_ceiling_tree_B04, g_hanging_ceiling_planes_910 },
    { NULL, NULL },
};

static ColEntry cols_409[] = {
    { g_bomb_tree_5DC, g_bomb_planes_460 },
    { NULL, NULL },
};

static ColEntry cols_414[] = {
    { g_sensu_tree_2A0, g_sensu_planes_200 },
    { NULL, NULL },
};

static ColEntry cols_416[] = {
    { g_zabuton_tree_270, g_zabuton_planes_180 },
    { NULL, NULL },
};

static ColEntry cols_417[] = {
    { g_drum_tree_518, g_drum_planes_3B0 },
    { NULL, NULL },
};

static ColEntry cols_418[] = {
    { g_mirror_tree_2E0, g_mirror_planes_1F0 },
    { NULL, NULL },
};

static ColEntry cols_419[] = {
    { g_belcon5_tree_420, g_belcon5_planes_240 },
    { g_belcon5_tree_77C, g_belcon5_planes_600 },
    { g_belcon5_tree_A9C, g_belcon5_planes_920 },
    { NULL, NULL },
};

static ColEntry cols_420[] = {
    { g_cyoutin_tree_1774, g_cyoutin_planes_15D0 },
    { NULL, NULL },
};

static ColEntry cols_432[] = {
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

static ColEntry cols_434[] = {
    { g_shugyo3_asiba_tree_760, g_shugyo3_asiba_planes_670 },
    { g_shugyo3_asiba_tree_9D0, g_shugyo3_asiba_planes_840 },
    { NULL, NULL },
};

static ColEntry cols_441[] = {
    { g_ufo_game_tree_1DB4, g_ufo_game_planes_1B70 },
    { g_ufo_game_tree_20FC, g_ufo_game_planes_2020 },
    { g_ufo_game_tree_22B8, g_ufo_game_planes_21F0 },
    { NULL, NULL },
};

static ColEntry cols_442[] = {
    { g_ufo_power_tree_A2C, g_ufo_power_planes_900 },
    { g_ufo_power_tree_C8C, g_ufo_power_planes_B60 },
    { NULL, NULL },
};

static ColEntry cols_443[] = {
    { g_ufo_panel_tree_E18, g_ufo_panel_planes_C10 },
    { g_ufo_panel_tree_1240, g_ufo_panel_planes_1060 },
    { g_ufo_panel_tree_1768, g_ufo_panel_planes_1470 },
    { NULL, NULL },
};

static ColEntry cols_449[] = {
    { g_ufo_seed_tree_46E8, g_ufo_seed_planes_4620 },
    { NULL, NULL },
};

static ColEntry cols_500[] = {
    { g_wood_asiba_tree_324, g_wood_asiba_planes_270 },
    { g_wood_asiba_tree_474, g_wood_asiba_planes_3C0 },
    { NULL, NULL },
};

static ColEntry cols_503[] = {
    { g_kabutogani_tree, g_kabutogani_planes },
    { NULL, NULL },
};

static ColEntry cols_504[] = {
    { g_log_asiba_tree_6B8, g_log_asiba_planes_550 },
    { g_log_asiba_tree_914, g_log_asiba_planes_810 },
    { NULL, NULL },
};

static ColEntry cols_505[] = {
    { g_st3_asiba_tree_994, g_st3_asiba_planes_890 },
    { NULL, NULL },
};

static ColEntry cols_507[] = {
    { g_asiba5_tree_1154, g_asiba5_planes_1050 },
    { g_asiba5_tree_1334, g_asiba5_planes_1230 },
    { g_asiba5_tree_14F0, g_asiba5_planes_1400 },
    { g_asiba5_tree_16F8, g_asiba5_planes_15E0 },
    { g_asiba5_tree_1900, g_asiba5_planes_1860 },
    { g_asiba5_tree_1AA4, g_asiba5_planes_19A0 },
    { NULL, NULL },
};

static ColEntry cols_508[] = {
    { g_lift_tree_3790, g_lift_planes_34C0 },
    { g_lift_tree_3DB8, g_lift_planes_3C00 },
    { g_lift_tree_40E8, g_lift_planes_3FD0 },
    { g_lift_tree_44A4, g_lift_planes_4210 },
    { NULL, NULL },
};

static ColEntry cols_509[] = {
    { g_syougi_tree_A2C, g_syougi_planes_900 },
    { NULL, NULL },
};

static ColEntry cols_550[] = {
    { g_switch_tree_C44, g_switch_planes_B40 },
    { g_switch_tree_EEC, g_switch_planes_D20 },
    { NULL, NULL },
};

static ColEntry cols_570[] = {
    { g_husuma_tree_1230, g_husuma_planes_1140 },
    { g_husuma_tree_1410, g_husuma_planes_1320 },
    { NULL, NULL },
};

static ColEntry cols_572[] = {
    { g_normal_tobira_tree_1554, g_normal_tobira_planes_1450 },
    { g_normal_tobira_tree_1714, g_normal_tobira_planes_1660 },
    { NULL, NULL },
};

static ColEntry cols_575[] = {
    { g_tobira5_tree_37EC, g_tobira5_planes_3710 },
    { g_tobira5_tree_39BC, g_tobira5_planes_38E0 },
    { g_tobira5_tree_3B8C, g_tobira5_planes_3AB0 },
    { g_tobira5_tree_3D4C, g_tobira5_planes_3C70 },
    { g_tobira5_tree_3F38, g_tobira5_planes_3E20 },
    { g_tobira5_tree_411C, g_tobira5_planes_4040 },
    { NULL, NULL },
};

static ColEntry cols_576[] = {
    { g_edo_tobira_tree_930, g_edo_tobira_planes_840 },
    { NULL, NULL },
};

static ColEntry cols_578[] = {
    { g_door_dotyu_tree_15D0, g_door_dotyu_planes_14E0 },
    { g_door_dotyu_tree_17B0, g_door_dotyu_planes_16C0 },
    { g_door_dotyu_tree_1990, g_door_dotyu_planes_18A0 },
    { g_door_dotyu_tree_1B70, g_door_dotyu_planes_1A80 },
    { g_door_dotyu_tree_1D78, g_door_dotyu_planes_1C60 },
    { g_door_dotyu_tree_1F6C, g_door_dotyu_planes_1E90 },
    { g_door_dotyu_tree_2150, g_door_dotyu_planes_2060 },
    { NULL, NULL },
};

static ColEntry cols_579[] = {
    { g_carry_box_tree_318, g_carry_box_planes_250 },
    { NULL, NULL },
};

static ColEntry cols_581[] = {
    { g_iron_box_tree_304, g_iron_box_planes_250 },
    { NULL, NULL },
};

static ColEntry cols_589[] = {
    { g_ooedo_tobira_tree_FF0, g_ooedo_tobira_planes_F00 },
    { g_ooedo_tobira_tree_11C0, g_ooedo_tobira_planes_10D0 },
    { g_ooedo_tobira_tree_13A0, g_ooedo_tobira_planes_12B0 },
    { g_ooedo_tobira_tree_15A8, g_ooedo_tobira_planes_1490 },
    { g_ooedo_tobira_tree_17D8, g_ooedo_tobira_planes_16C0 },
    { NULL, NULL },
};

static ColEntry cols_591[] = {
    { g_vram_stone_tree_1B94, g_vram_stone_planes_1A90 },
    { g_vram_stone_tree_1F28, g_vram_stone_planes_1C80 },
    { g_vram_stone_tree_2BE4, g_vram_stone_planes_20E0 },
    { NULL, NULL },
};

static ColEntry cols_592[] = {
    { g_vram_telepo_tree_16B4, g_vram_telepo_planes_1150 },
    { g_vram_telepo_tree_2110, g_vram_telepo_planes_1AD0 },
    { g_vram_telepo_tree_2820, g_vram_telepo_planes_26E0 },
    { NULL, NULL },
};

static ColEntry cols_598[] = {
    { g_tennai_tobira_tree_494, g_tennai_tobira_planes_390 },
    { g_tennai_tobira_tree_694, g_tennai_tobira_planes_590 },
    { NULL, NULL },
};

static ColEntry cols_600[] = {
    { g_water_300_tree_164, g_water_300_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_601[] = {
    { g_water_300_2_tree_594, g_water_300_2_planes_170 },
    { NULL, NULL },
};

static ColEntry cols_602[] = {
    { g_water_304_tree_178, g_water_304_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_603[] = {
    { g_water_304_2_tree_178, g_water_304_2_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_604[] = {
    { g_water_307_tree_104, g_water_307_planes_50 },
    { NULL, NULL },
};

static ColEntry cols_605[] = {
    { g_water_309_tree_164, g_water_309_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_606[] = {
    { g_water_312_tree_164, g_water_312_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_607[] = {
    { g_water_314_tree_100, g_water_314_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_608[] = {
    { g_water_315_tree_178, g_water_315_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_609[] = {
    { g_water_323_tree_164, g_water_323_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_610[] = {
    { g_water_unused_tree_150, g_water_unused_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_611[] = {
    { g_water_329_tree_164, g_water_329_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_612[] = {
    { g_water_330_tree_164, g_water_330_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_613[] = {
    { g_water_333_tree_164, g_water_333_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_615[] = {
    { g_water_335_tree_150, g_water_335_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_616[] = {
    { g_water_338_tree_27C, g_water_338_planes_100 },
    { NULL, NULL },
};

static ColEntry cols_617[] = {
    { g_water_338_2_tree_1D4, g_water_338_2_planes_80 },
    { NULL, NULL },
};

static ColEntry cols_618[] = {
    { g_water_338_3_tree_164, g_water_338_3_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_620[] = {
    { g_water_350_tree_224, g_water_350_planes_80 },
    { NULL, NULL },
};

static ColEntry cols_621[] = {
    { g_water_353_tree_164, g_water_353_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_622[] = {
    { g_water_354_tree_178, g_water_354_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_623[] = {
    { g_water_356_tree_18C, g_water_356_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_624[] = {
    { g_water_360_tree_164, g_water_360_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_625[] = {
    { g_water_322_tree_164, g_water_322_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_626[] = {
    { g_water_363_tree_164, g_water_363_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_627[] = {
    { g_water_365_tree_EC, g_water_365_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_628[] = {
    { g_water_366_tree_164, g_water_366_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_629[] = {
    { g_water_369_tree_164, g_water_369_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_630[] = {
    { g_water_370_tree_48C, g_water_370_planes_180 },
    { NULL, NULL },
};

static ColEntry cols_631[] = {
    { g_water_371_tree_244, g_water_371_planes_A0 },
    { NULL, NULL },
};

static ColEntry cols_633[] = {
    { g_water_340_tree_18C, g_water_340_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_635[] = {
    { g_water_9_tree_150, g_water_9_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_636[] = {
    { g_water_9_2_tree_204, g_water_9_2_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_637[] = {
    { g_water_338_4_tree_164, g_water_338_4_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_639[] = {
    { g_water_97_tree_13C, g_water_97_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_640[] = {
    { g_water_98_tree_150, g_water_98_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_641[] = {
    { g_water_105_tree_184, g_water_105_planes_80 },
    { NULL, NULL },
};

static ColEntry cols_642[] = {
    { g_water_112_tree_164, g_water_112_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_643[] = {
    { g_water_111_tree_164, g_water_111_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_644[] = {
    { g_water_111_2_tree_4A0, g_water_111_2_planes_E0 },
    { NULL, NULL },
};

static ColEntry cols_645[] = {
    { g_water_378_tree_3F0, g_water_378_planes_D0 },
    { NULL, NULL },
};

static ColEntry cols_646[] = {
    { g_water_381_tree_178, g_water_381_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_658[] = {
    { g_water_95_tree_1A0, g_water_95_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_659[] = {
    { g_water_95_2_tree_254, g_water_95_2_planes_B0 },
    { NULL, NULL },
};

static ColEntry cols_660[] = {
    { g_water_100_tree_164, g_water_100_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_661[] = {
    { g_water_110_tree_150, g_water_110_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_662[] = {
    { g_water_110_2_tree_27C, g_water_110_2_planes_B0 },
    { NULL, NULL },
};

static ColEntry cols_663[] = {
    { g_water_51_tree_150, g_water_51_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_664[] = {
    { g_water_52_tree_164, g_water_52_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_665[] = {
    { g_water_54_tree_150, g_water_54_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_666[] = {
    { g_water_57_tree_18C, g_water_57_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_667[] = {
    { g_water_59_tree_164, g_water_59_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_668[] = {
    { g_water_62_tree_178, g_water_62_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_669[] = {
    { g_water_58_tree_150, g_water_58_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_670[] = {
    { g_water_48_tree_5D4, g_water_48_planes_4D0 },
    { NULL, NULL },
};

static ColEntry cols_671[] = {
    { g_water_63_tree_1A0, g_water_63_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_673[] = {
    { g_water_182_tree_244, g_water_182_planes_A0 },
    { NULL, NULL },
};

static ColEntry cols_674[] = {
    { g_water_170_tree_1B4, g_water_170_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_675[] = {
    { g_water_179_tree_330, g_water_179_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_676[] = {
    { g_water_12_tree_13C, g_water_12_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_677[] = {
    { g_water_145_tree_150, g_water_145_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_678[] = {
    { g_water_131_tree_150, g_water_131_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_679[] = {
    { g_water_134_tree_150, g_water_134_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_680[] = {
    { g_water_148_tree_164, g_water_148_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_681[] = {
    { g_water_145_2_tree_164, g_water_145_2_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_682[] = {
    { g_soup_152_tree_268, g_soup_152_planes_B0 },
    { NULL, NULL },
};

static ColEntry cols_683[] = {
    { g_water_153_tree_164, g_water_153_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_684[] = {
    { g_soup_145_tree_254, g_soup_145_planes_B0 },
    { NULL, NULL },
};

static ColEntry cols_685[] = {
    { g_soup_136_tree_164, g_soup_136_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_686[] = {
    { g_soup_135_tree_164, g_soup_135_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_687[] = {
    { g_water_unused_2_tree_150, g_water_unused_2_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_688[] = {
    { g_water_67_tree_164, g_water_67_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_689[] = {
    { g_water_70_tree_164, g_water_70_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_690[] = {
    { g_water_137_tree_164, g_water_137_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_692[] = {
    { g_water_334_tree_394, g_water_334_planes_240 },
    { NULL, NULL },
};

static ColEntry cols_693[] = {
    { g_water_73_tree_2BC, g_water_73_planes_140 },
    { NULL, NULL },
};

static ColEntry cols_753[] = {
    { g_shop_yorozuya_table_tree_308, g_shop_yorozuya_table_planes_1F0 },
    { NULL, NULL },
};

static ColEntry cols_754[] = {
    { g_shop_part_oyaji_tree_2E0, g_shop_part_oyaji_planes_1F0 },
    { NULL, NULL },
};

static ColEntry cols_755[] = {
    { g_shop_restaurant_table_tree_2E0, g_shop_restaurant_table_planes_1F0 },
    { NULL, NULL },
};

static ColEntry cols_778[] = {
    { g_tensouki_tree_35B8, g_tensouki_planes_3400 },
    { NULL, NULL },
};

static ColEntry cols_780[] = {
    { g_shop_part_6_tree_2E0, g_shop_part_6_planes_1F0 },
    { NULL, NULL },
};

static ColEntry cols_781[] = {
    { g_tensouki_block_tree_2E0, g_tensouki_block_planes_1F0 },
    { NULL, NULL },
};

static ColEntry cols_782[] = {
    { g_shop_signboard_tree_2F4, g_shop_signboard_planes_1F0 },
    { NULL, NULL },
};

static ColEntry cols_785[] = {
    { g_edo_tobira_wall_tree_2CC, g_edo_tobira_wall_planes_1F0 },
    { NULL, NULL },
};

static ColEntry cols_786[] = {
    { g_show_atari_tree_2B8, g_show_atari_planes_1F0 },
    { NULL, NULL },
};

static ColEntry cols_799[] = {
    { g_st3_door_tree_11FC, g_st3_door_planes_1120 },
    { g_st3_door_tree_13DC, g_st3_door_planes_1300 },
    { g_st3_door_tree_15D0, g_st3_door_planes_14E0 },
    { NULL, NULL },
};

static ColEntry cols_800[] = {
    { g_koi_tree_9A0, g_koi_planes_5E0 },
    { NULL, NULL },
};

static ColEntry cols_801[] = {
    { g_st2_door_1_tree, g_st2_door_1_planes },
    { g_st2_door_2_tree, g_st2_door_2_planes },
    { g_st2_door_3_tree, g_st2_door_3_planes },
    { g_st2_door_4_tree, g_st2_door_4_planes },
    { g_st2_door_5_tree, g_st2_door_5_planes },
    { g_st2_door_6_tree, g_st2_door_6_planes },
    { NULL, NULL },
};

static ColEntry cols_802[] = {
    { g_ladder_tree_3DC, g_ladder_planes_300 },
    { NULL, NULL },
};

static ColEntry cols_803[] = {
    { g_niou_tree_7F3C, g_niou_planes_7CD0 },
    { NULL, NULL },
};

static ColEntry cols_807[] = {
    { g_signboard_two_legs_tree_6FC, g_signboard_two_legs_planes_5D0 },
    { NULL, NULL },
};

static ColEntry cols_808[] = {
    { g_stone_pillar_tree_39C, g_stone_pillar_planes_2C0 },
    { NULL, NULL },
};

static ColEntry cols_811[] = {
    { g_tofu_tree_27C4, g_tofu_planes_2710 },
    { g_tofu_tree_33B8, g_tofu_planes_2850 },
    { g_tofu_tree_3DA4, g_tofu_planes_3BB0 },
    { g_tofu_tree_43A0, g_tofu_planes_3FE0 },
    { g_tofu_tree_4A20, g_tofu_planes_4930 },
    { g_tofu_tree_4BEC, g_tofu_planes_4B10 },
    { NULL, NULL },
};

static ColEntry cols_815[] = {
    { g_st4_door_tree_56C, g_st4_door_planes_490 },
    { NULL, NULL },
};

static ColEntry cols_817[] = {
    { g_propeller_tree_6BC, g_propeller_planes_4F0 },
    { NULL, NULL },
};

static ColEntry cols_818[] = {
    { g_belcon4_tree_1034, g_belcon4_planes_F30 },
    { g_belcon4_tree_1258, g_belcon4_planes_1140 },
    { NULL, NULL },
};

static ColEntry cols_819[] = {
    { g_appear_asiba_tree_1088, g_appear_asiba_planes_CF0 },
    { g_appear_asiba_tree_1B4C, g_appear_asiba_planes_14D0 },
    { g_appear_asiba_tree_257C, g_appear_asiba_planes_1FA0 },
    { NULL, NULL },
};

static ColEntry cols_820[] = {
    { g_st4_susi_tree_1580, g_st4_susi_planes_1490 },
    { g_st4_susi_tree_172C, g_st4_susi_planes_1650 },
    { NULL, NULL },
};

static ColEntry cols_822[] = {
    { g_dogu_tree_1C30, g_dogu_planes_D30 },
    { NULL, NULL },
};

static ColEntry cols_827[] = {
    { g_ladder_mid_tree_3DC, g_ladder_mid_planes_300 },
    { NULL, NULL },
};

static ColEntry cols_828[] = {
    { g_ladder_long_tree_3DC, g_ladder_long_planes_300 },
    { NULL, NULL },
};

static ColEntry cols_842[] = {
    { g_pillar5_tree_CC0, g_pillar5_planes_AE0 },
    { NULL, NULL },
};

static ColEntry cols_854[] = {
    { g_rotating_room_tree_22F8, g_rotating_room_planes_16A0 },
    { NULL, NULL },
};

static ColEntry cols_869[] = {
    { g_udon_tree_8C4, g_udon_planes_590 },
    { NULL, NULL },
};

static ColEntry cols_870[] = {
    { g_turner_tree_5A0, g_turner_planes_370 },
    { NULL, NULL },
};

static ColEntry cols_948[] = {
    { g_yusou_asiba_tree_D54, g_yusou_asiba_planes_840 },
    { g_yusou_asiba_tree_144C, g_yusou_asiba_planes_1320 },
    { NULL, NULL },
};

static ColEntry cols_969[] = {
    { g_suimon_tree_248, g_suimon_planes_130 },
    { NULL, NULL },
};

static ColEntry cols_971[] = {
    { g_hina_tree_1378, g_hina_planes_1260 },
    { g_hina_tree_1580, g_hina_planes_1490 },
    { g_hina_tree_179C, g_hina_planes_1670 },
    { g_hina_tree_19DC, g_hina_planes_18B0 },
    { g_hina_tree_1BE0, g_hina_planes_1AF0 },
    { g_hina_tree_1DC0, g_hina_planes_1CD0 },
    { NULL, NULL },
};

static ColEntry cols_983[] = {
    { g_st5_bomb_door_tree_62C, g_st5_bomb_door_planes_550 },
    { g_st5_bomb_door_tree_7FC, g_st5_bomb_door_planes_720 },
    { NULL, NULL },
};

static ColEntry cols_994[] = {
    { g_bridge_asiba_tree_374, g_bridge_asiba_planes_270 },
    { NULL, NULL },
};

static ColEntry cols_995[] = {
    { g_st4_asiba_tree_61C, g_st4_asiba_planes_540 },
    { NULL, NULL },
};

static ColEntry cols_996[] = {
    { g_wave_174_tree_164, g_wave_174_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_997[] = {
    { g_wave_175_tree_1B8, g_wave_175_planes_A0 },
    { NULL, NULL },
};

static ColEntry cols_998[] = {
    { g_wave_177_tree_1B4, g_wave_177_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_999[] = {
    { g_wave_181_tree_354, g_wave_181_planes_250 },
    { NULL, NULL },
};

static ColEntry cols_1022[] = {
    { g_wave_181_2_tree_164, g_wave_181_2_planes_60 },
    { NULL, NULL },
};

static ColEntry cols_1023[] = {
    { g_wave_181_3_tree_164, g_wave_181_3_planes_60 },
    { NULL, NULL },
};

static EneKind kind_1 = { files_1, models_1, tex_anims_1, NULL };

static EneKind kind_2 = { files_2, models_2, NULL, NULL };

static EneKind kind_3 = { files_3, models_3, NULL, NULL };

static EneKind kind_4 = { files_4, models_4, NULL, NULL };

static EneKind kind_5 = { files_5, models_5, NULL, NULL };

static EneKind kind_6 = { files_6, models_6, NULL, NULL };

static EneKind kind_7 = { files_7, models_7, NULL, NULL };

static EneKind kind_8 = { files_8, models_8, NULL, NULL };

static EneKind kind_9 = { files_9, models_9, NULL, NULL };

static EneKind kind_10 = { files_10, models_10, NULL, NULL };

static EneKind kind_11 = { files_11, models_11, NULL, NULL };

static EneKind kind_12 = { files_12, models_12, NULL, NULL };

static EneKind kind_13 = { files_13, models_13, NULL, NULL };

static EneKind kind_14 = { files_14, models_14, NULL, NULL };

static EneKind kind_15 = { files_15, models_15, NULL, NULL };

static EneKind kind_16 = { files_16, models_16, NULL, NULL };

static EneKind kind_17 = { files_17, models_17, NULL, NULL };

static EneKind kind_18 = { files_18, models_18, NULL, NULL };

static EneKind kind_19 = { files_19, models_19, NULL, NULL };

static EneKind kind_20 = { files_20, models_20, NULL, NULL };

static EneKind kind_21 = { files_21, models_21, NULL, NULL };

static EneKind kind_22 = { files_22, models_22, NULL, NULL };

static EneKind kind_23 = { files_23, models_23, NULL, NULL };

static EneKind kind_24 = { files_24, models_24, NULL, NULL };

static EneKind kind_25 = { files_25, models_25, NULL, NULL };

static EneKind kind_26 = { files_26, models_26, NULL, NULL };

static EneKind kind_27 = { files_27, models_27, NULL, NULL };

static EneKind kind_28 = { files_28, models_28, NULL, NULL };

static EneKind kind_29 = { files_29, models_29, NULL, NULL };

static EneKind kind_30 = { files_30, models_30, NULL, NULL };

static EneKind kind_31 = { files_31, models_31, NULL, NULL };

static EneKind kind_32 = { files_32, models_32, NULL, NULL };

static EneKind kind_33 = { files_33, models_33, NULL, NULL };

static EneKind kind_34 = { files_34, models_34, NULL, NULL };

static EneKind kind_35 = { files_35, models_35, NULL, NULL };

static EneKind kind_36 = { files_36, models_36, NULL, NULL };

static EneKind kind_37 = { files_37, models_37, NULL, NULL };

static EneKind kind_38 = { files_38, models_38, NULL, NULL };

static EneKind kind_39 = { files_39, models_39, NULL, NULL };

static EneKind kind_40 = { files_40, models_40, NULL, NULL };

static EneKind kind_41 = { files_41, models_41, NULL, NULL };

static EneKind kind_42 = { files_42, models_42, NULL, NULL };

static EneKind kind_43 = { files_43, models_43, NULL, NULL };

static EneKind kind_44 = { files_44, models_44, NULL, NULL };

static EneKind kind_45 = { files_45, models_45, NULL, NULL };

static EneKind kind_46 = { files_46, models_46, NULL, NULL };

static EneKind kind_47 = { files_47, models_47, NULL, NULL };

static EneKind kind_121 = { files_121, models_121, NULL, NULL };

static EneKind kind_126 = {
    files_126, models_126, tex_anims_126, cols_126,
};

static EneKind kind_133 = { files_133, models_133, NULL, NULL };

static EneKind kind_134 = { files_134, models_134, NULL, NULL };

static EneKind kind_135 = { files_135, models_135, NULL, NULL };

static EneKind kind_139 = { files_139, models_139, NULL, cols_139 };

static EneKind kind_145 = { files_145, models_145, NULL, NULL };

static EneKind kind_202 = { files_202, models_202, NULL, cols_202 };

static EneKind kind_203 = { files_203, models_203, NULL, NULL };

static EneKind kind_204 = { files_204, models_204, NULL, NULL };

static EneKind kind_250 = { files_250, models_250, NULL, NULL };

static EneKind kind_251 = { files_251, models_251, NULL, NULL };

static EneKind kind_253 = { files_253, models_253, NULL, NULL };

static EneKind kind_255 = { files_255, models_255, NULL, NULL };

static EneKind kind_256 = { files_256, models_256, NULL, NULL };

static EneKind kind_258 = { files_258, models_258, NULL, NULL };

static EneKind kind_259 = { files_259, models_259, NULL, NULL };

static EneKind kind_260 = { files_260, models_260, NULL, NULL };

static EneKind kind_261 = { files_261, models_261, NULL, NULL };

static EneKind kind_262 = { files_262, models_262, NULL, NULL };

static EneKind kind_263 = { files_263, models_263, NULL, NULL };

static EneKind kind_268 = { files_268, models_268, NULL, NULL };

static EneKind kind_269 = { files_269, models_269, NULL, NULL };

static EneKind kind_270 = { files_270, models_270, NULL, NULL };

static EneKind kind_300 = { files_300, models_300, tex_anims_300, NULL };

static EneKind kind_301 = { files_301, models_301, tex_anims_301, NULL };

static EneKind kind_302 = { files_302, models_302, NULL, NULL };

static EneKind kind_303 = { files_303, models_303, tex_anims_303, NULL };

static EneKind kind_304 = { files_304, models_304, tex_anims_304, NULL };

static EneKind kind_305 = { files_305, models_305, NULL, NULL };

static EneKind kind_306 = { files_306, models_306, NULL, NULL };

static EneKind kind_307 = { files_307, models_307, NULL, NULL };

static EneKind kind_308 = { files_308, models_308, NULL, NULL };

static EneKind kind_309 = { files_309, models_309, NULL, NULL };

static EneKind kind_310 = { files_310, models_310, NULL, NULL };

static EneKind kind_311 = { files_311, models_311, NULL, NULL };

static EneKind kind_312 = { files_312, models_312, NULL, NULL };

static EneKind kind_313 = { files_313, models_313, NULL, NULL };

static EneKind kind_314 = { files_314, models_314, NULL, NULL };

static EneKind kind_316 = { files_316, models_316, NULL, NULL };

static EneKind kind_317 = { files_317, models_317, NULL, NULL };

static EneKind kind_318 = { files_318, models_318, NULL, NULL };

static EneKind kind_319 = { files_319, models_319, NULL, NULL };

static EneKind kind_320 = { files_320, models_320, NULL, NULL };

static EneKind kind_321 = { files_321, models_321, NULL, NULL };

static EneKind kind_322 = { files_322, models_322, NULL, NULL };

static EneKind kind_323 = { files_323, models_323, NULL, NULL };

static EneKind kind_324 = { files_324, models_324, NULL, NULL };

static EneKind kind_325 = { files_325, models_325, NULL, NULL };

static EneKind kind_327 = { files_327, models_327, NULL, NULL };

static EneKind kind_328 = { files_328, models_328, NULL, NULL };

static EneKind kind_400 = { files_400, models_400, NULL, NULL };

static EneKind kind_401 = { files_401, models_401, NULL, NULL };

static EneKind kind_402 = { files_402, models_402, NULL, cols_402 };

static EneKind kind_403 = { files_403, models_403, NULL, NULL };

static EneKind kind_404 = { files_404, models_404, NULL, cols_404 };

static EneKind kind_405 = { files_405, models_405, NULL, cols_405 };

static EneKind kind_406 = { files_406, models_406, NULL, cols_406 };

static EneKind kind_407 = { files_407, models_407, NULL, cols_407 };

static EneKind kind_408 = { files_408, models_408, NULL, NULL };

static EneKind kind_409 = { files_409, models_409, NULL, cols_409 };

static EneKind kind_411 = { files_411, models_411, NULL, NULL };

static EneKind kind_413 = { files_413, models_413, NULL, NULL };

static EneKind kind_414 = { files_414, models_414, NULL, cols_414 };

static EneKind kind_416 = { files_416, models_416, NULL, cols_416 };

static EneKind kind_417 = { files_417, models_417, NULL, cols_417 };

static EneKind kind_418 = { files_418, models_418, NULL, cols_418 };

static EneKind kind_419 = { files_419, models_419, NULL, cols_419 };

static EneKind kind_420 = { files_420, models_420, NULL, cols_420 };

static EneKind kind_422 = { files_422, models_422, NULL, NULL };

static EneKind kind_425 = { files_425, models_425, NULL, NULL };

static EneKind kind_426 = { files_426, models_426, NULL, NULL };

static EneKind kind_427 = { files_427, models_427, NULL, NULL };

static EneKind kind_428 = { files_428, models_428, NULL, NULL };

static EneKind kind_429 = { files_429, models_429, NULL, NULL };

static EneKind kind_430 = { files_430, models_430, NULL, NULL };

static EneKind kind_431 = { files_431, models_431, NULL, NULL };

static EneKind kind_432 = { files_432, models_432, NULL, cols_432 };

static EneKind kind_433 = { files_433, models_433, NULL, NULL };

static EneKind kind_434 = { files_434, models_434, NULL, cols_434 };

static EneKind kind_441 = { files_441, models_441, NULL, cols_441 };

static EneKind kind_442 = { files_442, models_442, NULL, cols_442 };

static EneKind kind_443 = { files_443, models_443, NULL, cols_443 };

static EneKind kind_444 = { files_444, models_444, NULL, NULL };

static EneKind kind_446 = { files_446, models_446, NULL, NULL };

static EneKind kind_448 = { files_448, models_448, NULL, NULL };

static EneKind kind_449 = { files_449, models_449, NULL, cols_449 };

static EneKind kind_451 = { files_451, models_451, NULL, NULL };

static EneKind kind_500 = { files_500, models_500, NULL, cols_500 };

static EneKind kind_503 = { files_503, models_503, NULL, cols_503 };

static EneKind kind_504 = { files_504, models_504, NULL, cols_504 };

static EneKind kind_505 = { files_505, models_505, NULL, cols_505 };

static EneKind kind_507 = { files_507, models_507, NULL, cols_507 };

static EneKind kind_508 = { files_508, models_508, NULL, cols_508 };

static EneKind kind_509 = { files_509, models_509, NULL, cols_509 };

static EneKind kind_550 = { files_550, models_550, NULL, cols_550 };

static EneKind kind_570 = { files_570, models_570, NULL, cols_570 };

static EneKind kind_572 = { files_572, models_572, NULL, cols_572 };

static EneKind kind_575 = { files_575, models_575, NULL, cols_575 };

static EneKind kind_576 = { files_576, models_576, NULL, cols_576 };

static EneKind kind_578 = { files_578, models_578, NULL, cols_578 };

static EneKind kind_579 = { files_579, models_579, NULL, cols_579 };

static EneKind kind_581 = { files_581, models_581, NULL, cols_581 };

static EneKind kind_583 = { files_583, models_583, NULL, NULL };

static EneKind kind_589 = { files_589, models_589, NULL, cols_589 };

static EneKind kind_590 = { files_590, models_590, NULL, NULL };

static EneKind kind_591 = { files_591, models_591, NULL, cols_591 };

static EneKind kind_592 = { files_592, models_592, NULL, cols_592 };

static EneKind kind_598 = { files_598, models_598, NULL, cols_598 };

static EneKind kind_600 = { files_600, models_600, NULL, cols_600 };

static EneKind kind_601 = { files_601, models_601, NULL, cols_601 };

static EneKind kind_602 = { files_602, models_602, NULL, cols_602 };

static EneKind kind_603 = { files_603, models_603, NULL, cols_603 };

static EneKind kind_604 = { files_604, models_604, NULL, cols_604 };

static EneKind kind_605 = { files_605, models_605, NULL, cols_605 };

static EneKind kind_606 = { files_606, models_606, NULL, cols_606 };

static EneKind kind_607 = { files_607, models_607, NULL, cols_607 };

static EneKind kind_608 = { files_608, models_608, NULL, cols_608 };

static EneKind kind_609 = { files_609, models_609, NULL, cols_609 };

static EneKind kind_610 = { files_610, models_610, NULL, cols_610 };

static EneKind kind_611 = { files_611, models_611, NULL, cols_611 };

static EneKind kind_612 = { files_612, models_612, NULL, cols_612 };

static EneKind kind_613 = { files_613, models_613, NULL, cols_613 };

static EneKind kind_615 = { files_615, models_615, NULL, cols_615 };

static EneKind kind_616 = { files_616, models_616, NULL, cols_616 };

static EneKind kind_617 = { files_617, models_617, NULL, cols_617 };

static EneKind kind_618 = { files_618, models_618, NULL, cols_618 };

static EneKind kind_619 = { files_619, models_619, NULL, NULL };

static EneKind kind_620 = { files_620, models_620, NULL, cols_620 };

static EneKind kind_621 = { files_621, models_621, NULL, cols_621 };

static EneKind kind_622 = { files_622, models_622, NULL, cols_622 };

static EneKind kind_623 = { files_623, models_623, NULL, cols_623 };

static EneKind kind_624 = { files_624, models_624, NULL, cols_624 };

static EneKind kind_625 = { files_625, models_625, NULL, cols_625 };

static EneKind kind_626 = { files_626, models_626, NULL, cols_626 };

static EneKind kind_627 = { files_627, models_627, NULL, cols_627 };

static EneKind kind_628 = { files_628, models_628, NULL, cols_628 };

static EneKind kind_629 = { files_629, models_629, NULL, cols_629 };

static EneKind kind_630 = { files_630, models_630, NULL, cols_630 };

static EneKind kind_631 = { files_631, models_631, NULL, cols_631 };

static EneKind kind_632 = { files_632, models_632, NULL, NULL };

static EneKind kind_633 = { files_633, models_633, NULL, cols_633 };

static EneKind kind_635 = { files_635, models_635, NULL, cols_635 };

static EneKind kind_636 = { files_636, models_636, NULL, cols_636 };

static EneKind kind_637 = { files_637, models_637, NULL, cols_637 };

static EneKind kind_639 = { files_639, models_639, NULL, cols_639 };

static EneKind kind_640 = { files_640, models_640, NULL, cols_640 };

static EneKind kind_641 = { files_641, models_641, NULL, cols_641 };

static EneKind kind_642 = { files_642, models_642, NULL, cols_642 };

static EneKind kind_643 = { files_643, models_643, NULL, cols_643 };

static EneKind kind_644 = { files_644, models_644, NULL, cols_644 };

static EneKind kind_645 = { files_645, models_645, NULL, cols_645 };

static EneKind kind_646 = { files_646, models_646, NULL, cols_646 };

static EneKind kind_649 = { files_649, models_649, NULL, NULL };

static EneKind kind_650 = { files_650, models_650, NULL, NULL };

static EneKind kind_652 = { files_652, models_652, NULL, NULL };

static EneKind kind_654 = { files_654, models_654, NULL, NULL };

static EneKind kind_655 = { files_655, models_655, NULL, NULL };

static EneKind kind_658 = { files_658, models_658, NULL, cols_658 };

static EneKind kind_659 = { files_659, models_659, NULL, cols_659 };

static EneKind kind_660 = { files_660, models_660, NULL, cols_660 };

static EneKind kind_661 = { files_661, models_661, NULL, cols_661 };

static EneKind kind_662 = { files_662, models_662, NULL, cols_662 };

static EneKind kind_663 = { files_663, models_663, NULL, cols_663 };

static EneKind kind_664 = { files_664, models_664, NULL, cols_664 };

static EneKind kind_665 = { files_665, models_665, NULL, cols_665 };

static EneKind kind_666 = { files_666, models_666, NULL, cols_666 };

static EneKind kind_667 = { files_667, models_667, NULL, cols_667 };

static EneKind kind_668 = { files_668, models_668, NULL, cols_668 };

static EneKind kind_669 = { files_669, models_669, NULL, cols_669 };

static EneKind kind_670 = { files_670, models_670, NULL, cols_670 };

static EneKind kind_671 = { files_671, models_671, NULL, cols_671 };

static EneKind kind_673 = { files_673, models_673, NULL, cols_673 };

static EneKind kind_674 = { files_674, models_674, NULL, cols_674 };

static EneKind kind_675 = { files_675, models_675, NULL, cols_675 };

static EneKind kind_676 = { files_676, models_676, NULL, cols_676 };

static EneKind kind_677 = { files_677, models_677, NULL, cols_677 };

static EneKind kind_678 = { files_678, models_678, NULL, cols_678 };

static EneKind kind_679 = { files_679, models_679, NULL, cols_679 };

static EneKind kind_680 = { files_680, models_680, NULL, cols_680 };

static EneKind kind_681 = { files_681, models_681, NULL, cols_681 };

static EneKind kind_682 = { files_682, models_682, NULL, cols_682 };

static EneKind kind_683 = { files_683, models_683, NULL, cols_683 };

static EneKind kind_684 = { files_684, models_684, NULL, cols_684 };

static EneKind kind_685 = { files_685, models_685, NULL, cols_685 };

static EneKind kind_686 = { files_686, models_686, NULL, cols_686 };

static EneKind kind_687 = { files_687, models_687, NULL, cols_687 };

static EneKind kind_688 = { files_688, models_688, NULL, cols_688 };

static EneKind kind_689 = { files_689, models_689, NULL, cols_689 };

static EneKind kind_690 = { files_690, models_690, NULL, cols_690 };

static EneKind kind_691 = { files_691, models_691, NULL, NULL };

static EneKind kind_692 = { files_692, models_692, NULL, cols_692 };

static EneKind kind_693 = { files_693, models_693, NULL, cols_693 };

static EneKind kind_701 = { files_701, models_701, NULL, NULL };

static EneKind kind_702 = { files_702, models_702, NULL, NULL };

static EneKind kind_703 = { files_703, models_703, NULL, NULL };

static EneKind kind_704 = { files_704, models_704, NULL, NULL };

static EneKind kind_705 = { files_705, models_705, NULL, NULL };

static EneKind kind_706 = { files_706, models_706, NULL, NULL };

static EneKind kind_708 = { files_708, models_708, NULL, NULL };

static EneKind kind_709 = { files_709, models_709, NULL, NULL };

static EneKind kind_710 = { files_710, models_710, NULL, NULL };

static EneKind kind_711 = { files_711, models_711, NULL, NULL };

static EneKind kind_712 = { files_712, models_712, NULL, NULL };

static EneKind kind_713 = { files_713, models_713, NULL, NULL };

static EneKind kind_714 = { files_714, models_714, NULL, NULL };

static EneKind kind_715 = { files_715, models_715, NULL, NULL };

static EneKind kind_716 = { files_716, models_716, NULL, NULL };

static EneKind kind_717 = { files_717, models_717, NULL, NULL };

static EneKind kind_718 = { files_718, models_718, NULL, NULL };

static EneKind kind_721 = { files_721, models_721, NULL, NULL };

static EneKind kind_722 = { files_722, models_722, NULL, NULL };

static EneKind kind_726 = { files_726, models_726, NULL, NULL };

static EneKind kind_730 = { files_730, models_730, NULL, NULL };

static EneKind kind_731 = { files_731, models_731, NULL, NULL };

static EneKind kind_751 = { files_751, models_751, NULL, NULL };

static EneKind kind_752 = { files_752, models_752, NULL, NULL };

static EneKind kind_753 = { files_753, models_753, NULL, cols_753 };

static EneKind kind_754 = { files_754, models_754, NULL, cols_754 };

static EneKind kind_755 = { files_755, models_755, NULL, cols_755 };

static EneKind kind_756 = { files_756, models_756, NULL, NULL };

static EneKind kind_757 = { files_757, models_757, NULL, NULL };

static EneKind kind_758 = { files_758, models_758, NULL, NULL };

static EneKind kind_759 = { files_759, models_759, NULL, NULL };

static EneKind kind_760 = { files_760, models_760, NULL, NULL };

static EneKind kind_761 = { files_761, models_761, NULL, NULL };

static EneKind kind_762 = { files_762, models_762, NULL, NULL };

static EneKind kind_763 = { files_763, models_763, NULL, NULL };

static EneKind kind_764 = { files_764, models_764, NULL, NULL };

static EneKind kind_765 = { files_765, models_765, NULL, NULL };

static EneKind kind_766 = { files_766, models_766, NULL, NULL };

static EneKind kind_767 = { files_767, models_767, NULL, NULL };

static EneKind kind_768 = { files_768, models_768, NULL, NULL };

static EneKind kind_769 = { files_769, models_769, NULL, NULL };

static EneKind kind_770 = { files_770, models_770, NULL, NULL };

static EneKind kind_771 = { files_771, models_771, NULL, NULL };

static EneKind kind_772 = { files_772, models_772, NULL, NULL };

static EneKind kind_773 = { files_773, models_773, NULL, NULL };

static EneKind kind_774 = { files_774, models_774, NULL, NULL };

static EneKind kind_775 = { files_775, models_775, NULL, NULL };

static EneKind kind_778 = { files_778, models_778, NULL, cols_778 };

static EneKind kind_780 = { files_780, models_780, NULL, cols_780 };

static EneKind kind_781 = { files_781, models_781, NULL, cols_781 };

static EneKind kind_782 = { files_782, models_782, NULL, cols_782 };

static EneKind kind_783 = { files_783, models_783, NULL, NULL };

static EneKind kind_784 = { files_784, models_784, NULL, NULL };

static EneKind kind_785 = { files_785, models_785, NULL, cols_785 };

static EneKind kind_786 = { files_786, models_786, NULL, cols_786 };

static EneKind kind_788 = { files_788, models_788, NULL, NULL };

static EneKind kind_789 = { files_789, models_789, NULL, NULL };

static EneKind kind_791 = { files_791, models_791, NULL, NULL };

static EneKind kind_792 = { files_792, models_792, NULL, NULL };

static EneKind kind_794 = { files_794, models_794, NULL, NULL };

static EneKind kind_795 = { files_795, models_795, NULL, NULL };

static EneKind kind_799 = { files_799, models_799, NULL, cols_799 };

static EneKind kind_800 = { files_800, models_800, NULL, cols_800 };

static EneKind kind_801 = { files_801, models_801, NULL, cols_801 };

static EneKind kind_802 = { files_802, models_802, NULL, cols_802 };

static EneKind kind_803 = { files_803, models_803, NULL, cols_803 };

static EneKind kind_807 = { files_807, models_807, NULL, cols_807 };

static EneKind kind_808 = { files_808, models_808, NULL, cols_808 };

static EneKind kind_810 = { files_810, models_810, NULL, NULL };

static EneKind kind_811 = { files_811, models_811, NULL, cols_811 };

static EneKind kind_812 = { files_812, models_812, NULL, NULL };

static EneKind kind_815 = { files_815, models_815, NULL, cols_815 };

static EneKind kind_816 = { files_816, models_816, NULL, NULL };

static EneKind kind_817 = { files_817, models_817, NULL, cols_817 };

static EneKind kind_818 = { files_818, models_818, NULL, cols_818 };

static EneKind kind_819 = { files_819, models_819, NULL, cols_819 };

static EneKind kind_820 = { files_820, models_820, NULL, cols_820 };

static EneKind kind_822 = {
    files_822, models_822, tex_anims_822, cols_822,
};

static EneKind kind_824 = { files_824, models_824, NULL, NULL };

static EneKind kind_826 = { files_826, models_826, NULL, NULL };

static EneKind kind_827 = { files_827, models_827, NULL, cols_827 };

static EneKind kind_828 = { files_828, models_828, NULL, cols_828 };

static EneKind kind_831 = { files_831, models_831, NULL, NULL };

static EneKind kind_838 = { files_838, models_838, NULL, NULL };

static EneKind kind_839 = { files_839, models_839, NULL, NULL };

static EneKind kind_842 = { files_842, models_842, NULL, cols_842 };

static EneKind kind_848 = { files_848, models_848, NULL, NULL };

static EneKind kind_849 = { files_849, models_849, NULL, NULL };

static EneKind kind_850 = { files_850, models_850, NULL, NULL };

static EneKind kind_851 = { files_851, models_851, NULL, NULL };

static EneKind kind_853 = { files_853, models_853, NULL, NULL };

static EneKind kind_854 = { files_854, models_854, NULL, cols_854 };

static EneKind kind_857 = { files_857, models_857, tex_anims_857, NULL };

static EneKind kind_858 = { files_858, models_858, NULL, NULL };

static EneKind kind_859 = { files_859, models_859, NULL, NULL };

static EneKind kind_864 = { files_864, models_864, NULL, NULL };

static EneKind kind_865 = { files_865, models_865, NULL, NULL };

static EneKind kind_869 = { files_869, models_869, NULL, cols_869 };

static EneKind kind_870 = { files_870, models_870, NULL, cols_870 };

static EneKind kind_871 = { files_871, models_871, NULL, NULL };

static EneKind kind_872 = { files_872, models_872, NULL, NULL };

static EneKind kind_873 = { files_873, models_873, NULL, NULL };

static EneKind kind_874 = { files_874, models_874, NULL, NULL };

static EneKind kind_878 = { files_878, models_878, NULL, NULL };

static EneKind kind_879 = { files_879, models_879, NULL, NULL };

static EneKind kind_880 = { files_880, models_880, NULL, NULL };

static EneKind kind_881 = { files_881, models_881, NULL, NULL };

static EneKind kind_882 = { files_882, models_882, NULL, NULL };

static EneKind kind_883 = { files_883, models_883, NULL, NULL };

static EneKind kind_884 = { files_884, models_884, NULL, NULL };

static EneKind kind_885 = { files_885, models_885, NULL, NULL };

static EneKind kind_886 = { files_886, models_886, NULL, NULL };

static EneKind kind_887 = { files_887, models_887, NULL, NULL };

static EneKind kind_888 = { files_888, models_888, NULL, NULL };

static EneKind kind_889 = { files_889, models_889, NULL, NULL };

static EneKind kind_890 = { files_890, models_890, NULL, NULL };

static EneKind kind_891 = { files_891, models_891, NULL, NULL };

static EneKind kind_892 = { files_892, models_892, NULL, NULL };

static EneKind kind_893 = { files_893, models_893, NULL, NULL };

static EneKind kind_894 = { files_894, models_894, NULL, NULL };

static EneKind kind_895 = { files_895, models_895, NULL, NULL };

static EneKind kind_896 = { files_896, models_896, NULL, NULL };

static EneKind kind_897 = { files_897, models_897, NULL, NULL };

static EneKind kind_898 = { files_898, models_898, NULL, NULL };

static EneKind kind_899 = { files_899, models_899, NULL, NULL };

static EneKind kind_900 = { files_900, models_900, NULL, NULL };

static EneKind kind_901 = { files_901, models_901, NULL, NULL };

static EneKind kind_902 = { files_902, models_902, NULL, NULL };

static EneKind kind_903 = { files_903, models_903, NULL, NULL };

static EneKind kind_904 = { files_904, models_904, NULL, NULL };

static EneKind kind_905 = { files_905, models_905, NULL, NULL };

static EneKind kind_906 = { files_906, models_906, NULL, NULL };

static EneKind kind_907 = { files_907, models_907, NULL, NULL };

static EneKind kind_908 = { files_908, models_908, NULL, NULL };

static EneKind kind_909 = { files_909, models_909, NULL, NULL };

static EneKind kind_910 = { files_910, models_910, NULL, NULL };

static EneKind kind_911 = { files_911, models_911, NULL, NULL };

static EneKind kind_912 = { files_912, models_912, NULL, NULL };

static EneKind kind_913 = { files_913, models_913, NULL, NULL };

static EneKind kind_914 = { files_914, models_914, NULL, NULL };

static EneKind kind_915 = { files_915, models_915, NULL, NULL };

static EneKind kind_916 = { files_916, models_916, NULL, NULL };

static EneKind kind_917 = { files_917, models_917, NULL, NULL };

static EneKind kind_918 = { files_918, models_918, NULL, NULL };

static EneKind kind_919 = { files_919, models_919, NULL, NULL };

static EneKind kind_920 = { files_920, models_920, NULL, NULL };

static EneKind kind_921 = { files_921, models_921, NULL, NULL };

static EneKind kind_922 = { files_922, models_922, NULL, NULL };

static EneKind kind_923 = { files_923, models_923, NULL, NULL };

static EneKind kind_924 = { files_924, models_924, NULL, NULL };

static EneKind kind_925 = { files_925, models_925, NULL, NULL };

static EneKind kind_926 = { files_926, models_926, NULL, NULL };

static EneKind kind_927 = { files_927, models_927, NULL, NULL };

static EneKind kind_928 = { files_928, models_928, NULL, NULL };

static EneKind kind_929 = { files_929, models_929, NULL, NULL };

static EneKind kind_930 = { files_930, models_930, NULL, NULL };

static EneKind kind_931 = { files_931, models_931, NULL, NULL };

static EneKind kind_932 = { files_932, models_932, NULL, NULL };

static EneKind kind_933 = { files_933, models_933, NULL, NULL };

static EneKind kind_934 = { files_934, models_934, NULL, NULL };

static EneKind kind_935 = { files_935, models_935, NULL, NULL };

static EneKind kind_936 = { files_936, models_936, NULL, NULL };

static EneKind kind_937 = { files_937, models_937, NULL, NULL };

static EneKind kind_938 = { files_938, models_938, NULL, NULL };

static EneKind kind_939 = { files_939, models_939, NULL, NULL };

static EneKind kind_940 = { files_940, models_940, NULL, NULL };

static EneKind kind_941 = { files_941, models_941, NULL, NULL };

static EneKind kind_942 = { files_942, models_942, NULL, NULL };

static EneKind kind_943 = { files_943, models_943, NULL, NULL };

static EneKind kind_944 = { files_944, models_944, NULL, NULL };

static EneKind kind_945 = { files_945, models_945, NULL, NULL };

static EneKind kind_946 = { files_946, models_946, NULL, NULL };

static EneKind kind_948 = { files_948, models_948, NULL, cols_948 };

static EneKind kind_951 = { files_951, models_951, NULL, NULL };

static EneKind kind_952 = { files_952, models_952, NULL, NULL };

static EneKind kind_953 = { files_953, models_953, NULL, NULL };

static EneKind kind_954 = { files_954, models_954, NULL, NULL };

static EneKind kind_955 = { files_955, models_955, NULL, NULL };

static EneKind kind_956 = { files_956, models_956, NULL, NULL };

static EneKind kind_957 = { files_957, models_957, NULL, NULL };

static EneKind kind_958 = { files_958, models_958, NULL, NULL };

static EneKind kind_959 = { files_959, models_959, NULL, NULL };

static EneKind kind_960 = { files_960, models_960, NULL, NULL };

static EneKind kind_961 = { files_961, models_961, NULL, NULL };

static EneKind kind_962 = { files_962, models_962, NULL, NULL };

static EneKind kind_963 = { files_963, models_963, NULL, NULL };

static EneKind kind_964 = { files_964, models_964, NULL, NULL };

static EneKind kind_969 = { files_969, models_969, NULL, cols_969 };

static EneKind kind_970 = { files_970, models_970, NULL, NULL };

static EneKind kind_971 = { files_971, models_971, NULL, cols_971 };

static EneKind kind_973 = { files_973, models_973, NULL, NULL };

static EneKind kind_974 = { files_974, models_974, NULL, NULL };

static EneKind kind_975 = { files_975, models_975, NULL, NULL };

static EneKind kind_978 = { files_978, models_978, NULL, NULL };

static EneKind kind_979 = { files_979, models_979, NULL, NULL };

static EneKind kind_980 = { files_980, models_980, NULL, NULL };

static EneKind kind_981 = { files_981, models_981, NULL, NULL };

static EneKind kind_982 = { files_982, models_982, NULL, NULL };

static EneKind kind_983 = { files_983, models_983, NULL, cols_983 };

static EneKind kind_984 = { files_984, models_984, NULL, NULL };

static EneKind kind_994 = { files_994, models_994, NULL, cols_994 };

static EneKind kind_995 = { files_995, models_995, NULL, cols_995 };

static EneKind kind_996 = { files_996, models_996, NULL, cols_996 };

static EneKind kind_997 = { files_997, models_997, NULL, cols_997 };

static EneKind kind_998 = { files_998, models_998, NULL, cols_998 };

static EneKind kind_999 = { files_999, models_999, NULL, cols_999 };

static EneKind kind_1000 = { files_1000, models_1000, NULL, NULL };

static EneKind kind_1001 = { files_1001, models_1001, NULL, NULL };

static EneKind kind_1004 = { files_1004, models_1004, NULL, NULL };

static EneKind kind_1005 = { files_1005, models_1005, NULL, NULL };

static EneKind kind_1006 = { files_1006, models_1006, NULL, NULL };

static EneKind kind_1009 = { files_1009, models_1009, NULL, NULL };

static EneKind kind_1010 = { files_1010, models_1010, NULL, NULL };

static EneKind kind_1011 = { files_1011, models_1011, NULL, NULL };

static EneKind kind_1012 = { files_1012, models_1012, NULL, NULL };

static EneKind kind_1013 = { files_1013, models_1013, NULL, NULL };

static EneKind kind_1014 = { files_1014, models_1014, NULL, NULL };

static EneKind kind_1015 = { files_1015, models_1015, NULL, NULL };

static EneKind kind_1016 = { files_1016, models_1016, NULL, NULL };

static EneKind kind_1017 = { files_1017, models_1017, NULL, NULL };

static EneKind kind_1018 = { files_1018, models_1018, NULL, NULL };

static EneKind kind_1019 = { files_1019, models_1019, NULL, NULL };

static EneKind kind_1021 = { files_1021, models_1021, NULL, NULL };

static EneKind kind_1022 = { files_1022, models_1022, NULL, cols_1022 };

static EneKind kind_1023 = { files_1023, models_1023, NULL, cols_1023 };

static EneKind kind_1026 = { files_1026, models_1026, NULL, NULL };

static EneKind kind_1027 = { files_1027, models_1027, NULL, NULL };

static EneKind kind_1028 = { files_1028, models_1028, NULL, NULL };

static EneKind kind_1029 = { files_1029, models_1029, NULL, NULL };

static EneKind kind_1030 = { files_1030, models_1030, NULL, NULL };

EneKind *g_ene_kinds[1030] = {
    &kind_1, &kind_2, &kind_3, &kind_4, &kind_5,
    &kind_6, &kind_7, &kind_8, &kind_9, &kind_10,
    &kind_11, &kind_12, &kind_13, &kind_14,
    &kind_15, &kind_16, &kind_17, &kind_18,
    &kind_19, &kind_20, &kind_21, &kind_22,
    &kind_23, &kind_24, &kind_25, &kind_26,
    &kind_27, &kind_28, &kind_29, &kind_30,
    &kind_31, &kind_32, &kind_33, &kind_34,
    &kind_35, &kind_36, &kind_37, &kind_38,
    &kind_39, &kind_40, &kind_41, &kind_42,
    &kind_43, &kind_44, &kind_45, &kind_46,
    &kind_47, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, &kind_121, NULL, NULL, NULL, NULL, &kind_126, NULL, NULL, NULL, NULL, NULL, NULL,
    &kind_133, &kind_134, &kind_135, NULL, NULL, NULL,
    &kind_139, NULL, NULL, NULL, NULL, NULL, &kind_145, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &kind_202,
    &kind_203, &kind_204, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &kind_250,
    &kind_251, NULL, &kind_253, NULL, &kind_255, &kind_256,
    NULL, &kind_258, &kind_259, &kind_260, &kind_261,
    &kind_262, &kind_263, NULL, NULL, NULL, NULL, &kind_268,
    &kind_269, &kind_270, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    &kind_300, &kind_301, &kind_302, &kind_303,
    &kind_304, &kind_305, &kind_306, &kind_307,
    &kind_308, &kind_309, &kind_310, &kind_311,
    &kind_312, &kind_313, &kind_314, NULL, &kind_316,
    &kind_317, &kind_318, &kind_319, &kind_320,
    &kind_321, &kind_322, &kind_323, &kind_324,
    &kind_325, NULL, &kind_327, &kind_328, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &kind_400, &kind_401,
    &kind_402, &kind_403, &kind_404, &kind_405,
    &kind_406, &kind_407, &kind_408, &kind_409, NULL,
    &kind_411, NULL, &kind_413, &kind_414, NULL, &kind_416,
    &kind_417, &kind_418, &kind_419, &kind_420, NULL,
    &kind_422, NULL, NULL, &kind_425, &kind_426, &kind_427,
    &kind_428, &kind_429, &kind_430, &kind_431,
    &kind_432, &kind_433, &kind_434, NULL, NULL, NULL, NULL, NULL, NULL,
    &kind_441, &kind_442, &kind_443, &kind_444, NULL,
    &kind_446, NULL, &kind_448, &kind_449, NULL, &kind_451,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &kind_500, NULL, NULL,
    &kind_503, &kind_504, &kind_505, NULL, &kind_507,
    &kind_508, &kind_509, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &kind_550, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &kind_570, NULL,
    &kind_572, NULL, NULL, &kind_575, &kind_576, NULL,
    &kind_578, &kind_579, NULL, &kind_581, NULL, &kind_583,
    NULL, NULL, NULL, NULL, NULL, &kind_589, &kind_590, &kind_591,
    &kind_592, NULL, NULL, NULL, NULL, NULL, &kind_598, NULL, &kind_600,
    &kind_601, &kind_602, &kind_603, &kind_604,
    &kind_605, &kind_606, &kind_607, &kind_608,
    &kind_609, &kind_610, &kind_611, &kind_612,
    &kind_613, NULL, &kind_615, &kind_616, &kind_617,
    &kind_618, &kind_619, &kind_620, &kind_621,
    &kind_622, &kind_623, &kind_624, &kind_625,
    &kind_626, &kind_627, &kind_628, &kind_629,
    &kind_630, &kind_631, &kind_632, &kind_633, NULL,
    &kind_635, &kind_636, &kind_637, NULL, &kind_639,
    &kind_640, &kind_641, &kind_642, &kind_643,
    &kind_644, &kind_645, &kind_646, NULL, NULL, &kind_649,
    &kind_650, NULL, &kind_652, NULL, &kind_654, &kind_655,
    NULL, NULL, &kind_658, &kind_659, &kind_660, &kind_661,
    &kind_662, &kind_663, &kind_664, &kind_665,
    &kind_666, &kind_667, &kind_668, &kind_669,
    &kind_670, &kind_671, NULL, &kind_673, &kind_674,
    &kind_675, &kind_676, &kind_677, &kind_678,
    &kind_679, &kind_680, &kind_681, &kind_682,
    &kind_683, &kind_684, &kind_685, &kind_686,
    &kind_687, &kind_688, &kind_689, &kind_690,
    &kind_691, &kind_692, &kind_693, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    &kind_701, &kind_702, &kind_703, &kind_704,
    &kind_705, &kind_706, NULL, &kind_708, &kind_709,
    &kind_710, &kind_711, &kind_712, &kind_713,
    &kind_714, &kind_715, &kind_716, &kind_717,
    &kind_718, NULL, NULL, &kind_721, &kind_722, NULL, NULL, NULL,
    &kind_726, NULL, NULL, NULL, &kind_730, &kind_731, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &kind_751,
    &kind_752, &kind_753, &kind_754, &kind_755,
    &kind_756, &kind_757, &kind_758, &kind_759,
    &kind_760, &kind_761, &kind_762, &kind_763,
    &kind_764, &kind_765, &kind_766, &kind_767,
    &kind_768, &kind_769, &kind_770, &kind_771,
    &kind_772, &kind_773, &kind_774, &kind_775, NULL, NULL,
    &kind_778, NULL, &kind_780, &kind_781, &kind_782,
    &kind_783, &kind_784, &kind_785, &kind_786, NULL,
    &kind_788, &kind_789, NULL, &kind_791, &kind_792, NULL,
    &kind_794, &kind_795, NULL, NULL, NULL, &kind_799,
    &kind_800, &kind_801, &kind_802, &kind_803, NULL, NULL,
    NULL, &kind_807, &kind_808, NULL, &kind_810, &kind_811,
    &kind_812, NULL, NULL, &kind_815, &kind_816, &kind_817,
    &kind_818, &kind_819, &kind_820, NULL, &kind_822, NULL,
    &kind_824, NULL, &kind_826, &kind_827, &kind_828, NULL,
    NULL, &kind_831, NULL, NULL, NULL, NULL, NULL, NULL, &kind_838, &kind_839,
    NULL, NULL, &kind_842, NULL, NULL, NULL, NULL, NULL, &kind_848, &kind_849,
    &kind_850, &kind_851, NULL, &kind_853, &kind_854, NULL,
    NULL, &kind_857, &kind_858, &kind_859, NULL, NULL, NULL, NULL,
    &kind_864, &kind_865, NULL, NULL, NULL, &kind_869,
    &kind_870, &kind_871, &kind_872, &kind_873,
    &kind_874, NULL, NULL, NULL, &kind_878, &kind_879,
    &kind_880, &kind_881, &kind_882, &kind_883,
    &kind_884, &kind_885, &kind_886, &kind_887,
    &kind_888, &kind_889, &kind_890, &kind_891,
    &kind_892, &kind_893, &kind_894, &kind_895,
    &kind_896, &kind_897, &kind_898, &kind_899,
    &kind_900, &kind_901, &kind_902, &kind_903,
    &kind_904, &kind_905, &kind_906, &kind_907,
    &kind_908, &kind_909, &kind_910, &kind_911,
    &kind_912, &kind_913, &kind_914, &kind_915,
    &kind_916, &kind_917, &kind_918, &kind_919,
    &kind_920, &kind_921, &kind_922, &kind_923,
    &kind_924, &kind_925, &kind_926, &kind_927,
    &kind_928, &kind_929, &kind_930, &kind_931,
    &kind_932, &kind_933, &kind_934, &kind_935,
    &kind_936, &kind_937, &kind_938, &kind_939,
    &kind_940, &kind_941, &kind_942, &kind_943,
    &kind_944, &kind_945, &kind_946, NULL, &kind_948, NULL,
    NULL, &kind_951, &kind_952, &kind_953, &kind_954,
    &kind_955, &kind_956, &kind_957, &kind_958,
    &kind_959, &kind_960, &kind_961, &kind_962,
    &kind_963, &kind_964, NULL, NULL, NULL, NULL, &kind_969,
    &kind_970, &kind_971, NULL, &kind_973, &kind_974,
    &kind_975, NULL, NULL, &kind_978, &kind_979, &kind_980,
    &kind_981, &kind_982, &kind_983, &kind_984, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, &kind_994, &kind_995, &kind_996,
    &kind_997, &kind_998, &kind_999, &kind_1000,
    &kind_1001, NULL, NULL, &kind_1004, &kind_1005, &kind_1006,
    NULL, NULL, &kind_1009, &kind_1010, &kind_1011, &kind_1012,
    &kind_1013, &kind_1014, &kind_1015, &kind_1016,
    &kind_1017, &kind_1018, &kind_1019, NULL, &kind_1021,
    &kind_1022, &kind_1023, NULL, NULL, &kind_1026, &kind_1027,
    &kind_1028, &kind_1029, &kind_1030,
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
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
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
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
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
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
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
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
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
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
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
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;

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
    obj->AModel = (unsigned int)tree_models[task->Etree_idx];
    obj->SegWave[0].file_id = tree_files[task->Etree_idx];
    obj->SegWave[1].file_id = FILE_TREE;
    obj->SegWave[2].file_id = FILE_ITEM_EFFECT;
    wave_uty_set_solid_segments(obj);

    if (task->Etree_tex_edge == 0) {
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
    } else {
        obj->init_glist = (Gfx *)((unsigned int)g_lit_tex_edge_dl | ANIME_GLIST_RELOAD);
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
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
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
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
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
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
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
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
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
