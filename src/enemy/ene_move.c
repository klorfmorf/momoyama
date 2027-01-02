/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "enemy/ene_move.h"
#include "math_types.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_util.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"

// clang-format off

// <<<<< data >>>>>
Gfx g_ene_move_decal_dl[19] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_DECAL, G_RM_AA_ZB_XLU_DECAL2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsDPSetEnvColor(0x00, 0x00, 0x00, 0xC8),
    gsSPEndDisplayList(),
};

Gfx g_ene_move_unused_dl[12] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsDPSetEnvColor(0x00, 0x00, 0x00, 0xC8),
    gsSPEndDisplayList(),
};

Gfx g_ene_move_xlu_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_INTER, G_RM_NOOP2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsSPEndDisplayList(),
};

Gfx g_ene_move_unused_dl_2[3] = {
    gsSPNoOp(),
    gsSPNoOp(),
    gsSPNoOp(),
};

Gfx g_ene_move_fog_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING),
    gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_PASS2),
    gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx g_ene_move_unused_dl_3[11] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsSPEndDisplayList(),
};

#ifdef JAPAN_0
Gfx g_ene_move_env_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_FOG | G_SHADING_SMOOTH),
    gsDPSetCombineLERP(ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
    gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsSPEndDisplayList(),
};
#else
Gfx g_ene_move_env_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH),
    gsDPSetCombineLERP(ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsSPEndDisplayList(),
};
#endif

float g_ene_move_atan_table[513] = {
    ATAN_ANGLE(0.0), ATAN_ANGLE(0.001953), ATAN_ANGLE(0.003906), ATAN_ANGLE(0.005859), ATAN_ANGLE(0.007812), ATAN_ANGLE(0.009765),
    ATAN_ANGLE(0.011718), ATAN_ANGLE(0.013671), ATAN_ANGLE(0.015624), ATAN_ANGLE(0.017576), ATAN_ANGLE(0.019529), ATAN_ANGLE(0.021481),
    ATAN_ANGLE(0.023433), ATAN_ANGLE(0.025385), ATAN_ANGLE(0.027337), ATAN_ANGLE(0.029288), ATAN_ANGLE(0.03124), ATAN_ANGLE(0.033191),
    ATAN_ANGLE(0.035142), ATAN_ANGLE(0.037092), ATAN_ANGLE(0.039043), ATAN_ANGLE(0.040993), ATAN_ANGLE(0.042942), ATAN_ANGLE(0.044892),
    ATAN_ANGLE(0.046841), ATAN_ANGLE(0.048789), ATAN_ANGLE(0.050738), ATAN_ANGLE(0.052686), ATAN_ANGLE(0.054633), ATAN_ANGLE(0.05658),
    ATAN_ANGLE(0.058527), ATAN_ANGLE(0.060473), ATAN_ANGLE(0.062419), ATAN_ANGLE(0.064364), ATAN_ANGLE(0.066309), ATAN_ANGLE(0.068253),
    ATAN_ANGLE(0.070197), ATAN_ANGLE(0.07214), ATAN_ANGLE(0.074083), ATAN_ANGLE(0.076025), ATAN_ANGLE(0.077967), ATAN_ANGLE(0.079908),
    ATAN_ANGLE(0.081848), ATAN_ANGLE(0.083788), ATAN_ANGLE(0.085727), ATAN_ANGLE(0.087665), ATAN_ANGLE(0.089603), ATAN_ANGLE(0.09154),
    ATAN_ANGLE(0.093477), ATAN_ANGLE(0.095413), ATAN_ANGLE(0.097348), ATAN_ANGLE(0.099282), ATAN_ANGLE(0.101215), ATAN_ANGLE(0.103148),
    ATAN_ANGLE(0.10508), ATAN_ANGLE(0.107012), ATAN_ANGLE(0.108942), ATAN_ANGLE(0.110872), ATAN_ANGLE(0.1128), ATAN_ANGLE(0.114728),
    ATAN_ANGLE(0.116655), ATAN_ANGLE(0.118582), ATAN_ANGLE(0.120507), ATAN_ANGLE(0.122431), ATAN_ANGLE(0.124355), ATAN_ANGLE(0.126278),
    ATAN_ANGLE(0.128199), ATAN_ANGLE(0.13012), ATAN_ANGLE(0.13204), ATAN_ANGLE(0.133959), ATAN_ANGLE(0.135876), ATAN_ANGLE(0.137793),
    ATAN_ANGLE(0.139709), ATAN_ANGLE(0.141624), ATAN_ANGLE(0.143537), ATAN_ANGLE(0.14545), ATAN_ANGLE(0.147361), ATAN_ANGLE(0.149272),
    ATAN_ANGLE(0.151181), ATAN_ANGLE(0.15309), ATAN_ANGLE(0.154997), ATAN_ANGLE(0.156903), ATAN_ANGLE(0.158808), ATAN_ANGLE(0.160711),
    ATAN_ANGLE(0.162614), ATAN_ANGLE(0.164515), ATAN_ANGLE(0.166415), ATAN_ANGLE(0.168314), ATAN_ANGLE(0.170212), ATAN_ANGLE(0.172108),
    ATAN_ANGLE(0.174004), ATAN_ANGLE(0.175898), ATAN_ANGLE(0.17779), ATAN_ANGLE(0.179682), ATAN_ANGLE(0.181572), ATAN_ANGLE(0.18346),
    ATAN_ANGLE(0.185348), ATAN_ANGLE(0.187234), ATAN_ANGLE(0.189119), ATAN_ANGLE(0.191002), ATAN_ANGLE(0.192884), ATAN_ANGLE(0.194765),
    ATAN_ANGLE(0.196644), ATAN_ANGLE(0.198522), ATAN_ANGLE(0.200399), ATAN_ANGLE(0.202274), ATAN_ANGLE(0.204147), ATAN_ANGLE(0.206019),
    ATAN_ANGLE(0.20789), ATAN_ANGLE(0.209759), ATAN_ANGLE(0.211627), ATAN_ANGLE(0.213493), ATAN_ANGLE(0.215358), ATAN_ANGLE(0.217221),
    ATAN_ANGLE(0.219083), ATAN_ANGLE(0.220943), ATAN_ANGLE(0.222801), ATAN_ANGLE(0.224658), ATAN_ANGLE(0.226514), ATAN_ANGLE(0.228367),
    ATAN_ANGLE(0.23022), ATAN_ANGLE(0.23207), ATAN_ANGLE(0.233919), ATAN_ANGLE(0.235767), ATAN_ANGLE(0.237612), ATAN_ANGLE(0.239456),
    ATAN_ANGLE(0.241299), ATAN_ANGLE(0.24314), ATAN_ANGLE(0.244979), ATAN_ANGLE(0.246816), ATAN_ANGLE(0.248652), ATAN_ANGLE(0.250486),
    ATAN_ANGLE(0.252318), ATAN_ANGLE(0.254149), ATAN_ANGLE(0.255977), ATAN_ANGLE(0.257804), ATAN_ANGLE(0.25963), ATAN_ANGLE(0.261453),
    ATAN_ANGLE(0.263275), ATAN_ANGLE(0.265095), ATAN_ANGLE(0.266913), ATAN_ANGLE(0.268729), ATAN_ANGLE(0.270544), ATAN_ANGLE(0.272357),
    ATAN_ANGLE(0.274167), ATAN_ANGLE(0.275976), ATAN_ANGLE(0.277784), ATAN_ANGLE(0.279589), ATAN_ANGLE(0.281392), ATAN_ANGLE(0.283194),
    ATAN_ANGLE(0.284994), ATAN_ANGLE(0.286791), ATAN_ANGLE(0.288587), ATAN_ANGLE(0.290381), ATAN_ANGLE(0.292173), ATAN_ANGLE(0.293964),
    ATAN_ANGLE(0.295752), ATAN_ANGLE(0.297538), ATAN_ANGLE(0.299322), ATAN_ANGLE(0.301105), ATAN_ANGLE(0.302885), ATAN_ANGLE(0.304663),
    ATAN_ANGLE(0.30644), ATAN_ANGLE(0.308214), ATAN_ANGLE(0.309986), ATAN_ANGLE(0.311757), ATAN_ANGLE(0.313525), ATAN_ANGLE(0.315291),
    ATAN_ANGLE(0.317056), ATAN_ANGLE(0.318818), ATAN_ANGLE(0.320578), ATAN_ANGLE(0.322336), ATAN_ANGLE(0.324092), ATAN_ANGLE(0.325846),
    ATAN_ANGLE(0.327598), ATAN_ANGLE(0.329348), ATAN_ANGLE(0.331096), ATAN_ANGLE(0.332842), ATAN_ANGLE(0.334585), ATAN_ANGLE(0.336327),
    ATAN_ANGLE(0.338066), ATAN_ANGLE(0.339803), ATAN_ANGLE(0.341538), ATAN_ANGLE(0.343271), ATAN_ANGLE(0.345002), ATAN_ANGLE(0.346731),
    ATAN_ANGLE(0.348457), ATAN_ANGLE(0.350182), ATAN_ANGLE(0.351904), ATAN_ANGLE(0.353624), ATAN_ANGLE(0.355342), ATAN_ANGLE(0.357057),
    ATAN_ANGLE(0.358771), ATAN_ANGLE(0.360482), ATAN_ANGLE(0.362191), ATAN_ANGLE(0.363898), ATAN_ANGLE(0.365602), ATAN_ANGLE(0.367305),
    ATAN_ANGLE(0.369005), ATAN_ANGLE(0.370703), ATAN_ANGLE(0.372398), ATAN_ANGLE(0.374092), ATAN_ANGLE(0.375783), ATAN_ANGLE(0.377472),
    ATAN_ANGLE(0.379159), ATAN_ANGLE(0.380843), ATAN_ANGLE(0.382525), ATAN_ANGLE(0.384205), ATAN_ANGLE(0.385883), ATAN_ANGLE(0.387558),
    ATAN_ANGLE(0.389231), ATAN_ANGLE(0.390902), ATAN_ANGLE(0.39257), ATAN_ANGLE(0.394236), ATAN_ANGLE(0.3959), ATAN_ANGLE(0.397562),
    ATAN_ANGLE(0.399221), ATAN_ANGLE(0.400878), ATAN_ANGLE(0.402532), ATAN_ANGLE(0.404184), ATAN_ANGLE(0.405834), ATAN_ANGLE(0.407482),
    ATAN_ANGLE(0.409127), ATAN_ANGLE(0.41077), ATAN_ANGLE(0.41241), ATAN_ANGLE(0.414049), ATAN_ANGLE(0.415684), ATAN_ANGLE(0.417318),
    ATAN_ANGLE(0.418949), ATAN_ANGLE(0.420578), ATAN_ANGLE(0.422204), ATAN_ANGLE(0.423828), ATAN_ANGLE(0.42545), ATAN_ANGLE(0.427069),
    ATAN_ANGLE(0.428686), ATAN_ANGLE(0.4303), ATAN_ANGLE(0.431912), ATAN_ANGLE(0.433522), ATAN_ANGLE(0.435129), ATAN_ANGLE(0.436734),
    ATAN_ANGLE(0.438337), ATAN_ANGLE(0.439937), ATAN_ANGLE(0.441534), ATAN_ANGLE(0.44313), ATAN_ANGLE(0.444722), ATAN_ANGLE(0.446313),
    ATAN_ANGLE(0.447901), ATAN_ANGLE(0.449486), ATAN_ANGLE(0.45107), ATAN_ANGLE(0.45265), ATAN_ANGLE(0.454229), ATAN_ANGLE(0.455805),
    ATAN_ANGLE(0.457378), ATAN_ANGLE(0.458949), ATAN_ANGLE(0.460518), ATAN_ANGLE(0.462084), ATAN_ANGLE(0.463648), ATAN_ANGLE(0.465209),
    ATAN_ANGLE(0.466768), ATAN_ANGLE(0.468324), ATAN_ANGLE(0.469878), ATAN_ANGLE(0.47143), ATAN_ANGLE(0.472979), ATAN_ANGLE(0.474525),
    ATAN_ANGLE(0.476069), ATAN_ANGLE(0.477611), ATAN_ANGLE(0.47915), ATAN_ANGLE(0.480687), ATAN_ANGLE(0.482221), ATAN_ANGLE(0.483753),
    ATAN_ANGLE(0.485283), ATAN_ANGLE(0.486809), ATAN_ANGLE(0.488334), ATAN_ANGLE(0.489856), ATAN_ANGLE(0.491375), ATAN_ANGLE(0.492893),
    ATAN_ANGLE(0.494407), ATAN_ANGLE(0.495919), ATAN_ANGLE(0.497429), ATAN_ANGLE(0.498936), ATAN_ANGLE(0.500441), ATAN_ANGLE(0.501943),
    ATAN_ANGLE(0.503443), ATAN_ANGLE(0.50494), ATAN_ANGLE(0.506435), ATAN_ANGLE(0.507927), ATAN_ANGLE(0.509417), ATAN_ANGLE(0.510905),
    ATAN_ANGLE(0.512389), ATAN_ANGLE(0.513872), ATAN_ANGLE(0.515352), ATAN_ANGLE(0.516829), ATAN_ANGLE(0.518304), ATAN_ANGLE(0.519777),
    ATAN_ANGLE(0.521247), ATAN_ANGLE(0.522715), ATAN_ANGLE(0.52418), ATAN_ANGLE(0.525642), ATAN_ANGLE(0.527102), ATAN_ANGLE(0.52856),
    ATAN_ANGLE(0.530015), ATAN_ANGLE(0.531468), ATAN_ANGLE(0.532918), ATAN_ANGLE(0.534366), ATAN_ANGLE(0.535811), ATAN_ANGLE(0.537254),
    ATAN_ANGLE(0.538694), ATAN_ANGLE(0.540132), ATAN_ANGLE(0.541568), ATAN_ANGLE(0.543001), ATAN_ANGLE(0.544431), ATAN_ANGLE(0.545859),
    ATAN_ANGLE(0.547284), ATAN_ANGLE(0.548707), ATAN_ANGLE(0.550128), ATAN_ANGLE(0.551546), ATAN_ANGLE(0.552962), ATAN_ANGLE(0.554375),
    ATAN_ANGLE(0.555785), ATAN_ANGLE(0.557194), ATAN_ANGLE(0.558599), ATAN_ANGLE(0.560003), ATAN_ANGLE(0.561403), ATAN_ANGLE(0.562802),
    ATAN_ANGLE(0.564198), ATAN_ANGLE(0.565591), ATAN_ANGLE(0.566982), ATAN_ANGLE(0.56837), ATAN_ANGLE(0.569756), ATAN_ANGLE(0.57114),
    ATAN_ANGLE(0.572521), ATAN_ANGLE(0.5739), ATAN_ANGLE(0.575276), ATAN_ANGLE(0.57665), ATAN_ANGLE(0.578021), ATAN_ANGLE(0.57939),
    ATAN_ANGLE(0.580756), ATAN_ANGLE(0.58212), ATAN_ANGLE(0.583482), ATAN_ANGLE(0.584841), ATAN_ANGLE(0.586198), ATAN_ANGLE(0.587552),
    ATAN_ANGLE(0.588904), ATAN_ANGLE(0.590253), ATAN_ANGLE(0.5916), ATAN_ANGLE(0.592944), ATAN_ANGLE(0.594286), ATAN_ANGLE(0.595626),
    ATAN_ANGLE(0.596963), ATAN_ANGLE(0.598298), ATAN_ANGLE(0.59963), ATAN_ANGLE(0.60096), ATAN_ANGLE(0.602287), ATAN_ANGLE(0.603612),
    ATAN_ANGLE(0.604935), ATAN_ANGLE(0.606255), ATAN_ANGLE(0.607573), ATAN_ANGLE(0.608888), ATAN_ANGLE(0.610201), ATAN_ANGLE(0.611512),
    ATAN_ANGLE(0.61282), ATAN_ANGLE(0.614126), ATAN_ANGLE(0.615429), ATAN_ANGLE(0.61673), ATAN_ANGLE(0.618029), ATAN_ANGLE(0.619325),
    ATAN_ANGLE(0.620619), ATAN_ANGLE(0.62191), ATAN_ANGLE(0.623199), ATAN_ANGLE(0.624486), ATAN_ANGLE(0.62577), ATAN_ANGLE(0.627052),
    ATAN_ANGLE(0.628332), ATAN_ANGLE(0.629609), ATAN_ANGLE(0.630883), ATAN_ANGLE(0.632156), ATAN_ANGLE(0.633426), ATAN_ANGLE(0.634694),
    ATAN_ANGLE(0.635959), ATAN_ANGLE(0.637222), ATAN_ANGLE(0.638482), ATAN_ANGLE(0.639741), ATAN_ANGLE(0.640996), ATAN_ANGLE(0.64225),
    ATAN_ANGLE(0.643501), ATAN_ANGLE(0.64475), ATAN_ANGLE(0.645996), ATAN_ANGLE(0.647241), ATAN_ANGLE(0.648482), ATAN_ANGLE(0.649722),
    ATAN_ANGLE(0.650959), ATAN_ANGLE(0.652194), ATAN_ANGLE(0.653426), ATAN_ANGLE(0.654657), ATAN_ANGLE(0.655884), ATAN_ANGLE(0.65711),
    ATAN_ANGLE(0.658333), ATAN_ANGLE(0.659554), ATAN_ANGLE(0.660773), ATAN_ANGLE(0.661989), ATAN_ANGLE(0.663203), ATAN_ANGLE(0.664415),
    ATAN_ANGLE(0.665624), ATAN_ANGLE(0.666831), ATAN_ANGLE(0.668036), ATAN_ANGLE(0.669239), ATAN_ANGLE(0.670439), ATAN_ANGLE(0.671637),
    ATAN_ANGLE(0.672833), ATAN_ANGLE(0.674026), ATAN_ANGLE(0.675217), ATAN_ANGLE(0.676406), ATAN_ANGLE(0.677593), ATAN_ANGLE(0.678777),
    ATAN_ANGLE(0.679959), ATAN_ANGLE(0.681139), ATAN_ANGLE(0.682317), ATAN_ANGLE(0.683492), ATAN_ANGLE(0.684665), ATAN_ANGLE(0.685836),
    ATAN_ANGLE(0.687004), ATAN_ANGLE(0.688171), ATAN_ANGLE(0.689335), ATAN_ANGLE(0.690497), ATAN_ANGLE(0.691657), ATAN_ANGLE(0.692814),
    ATAN_ANGLE(0.693969), ATAN_ANGLE(0.695122), ATAN_ANGLE(0.696273), ATAN_ANGLE(0.697422), ATAN_ANGLE(0.698568), ATAN_ANGLE(0.699712),
    ATAN_ANGLE(0.700854), ATAN_ANGLE(0.701994), ATAN_ANGLE(0.703132), ATAN_ANGLE(0.704267), ATAN_ANGLE(0.7054), ATAN_ANGLE(0.706532),
    ATAN_ANGLE(0.70766), ATAN_ANGLE(0.708787), ATAN_ANGLE(0.709912), ATAN_ANGLE(0.711034), ATAN_ANGLE(0.712154), ATAN_ANGLE(0.713272),
    ATAN_ANGLE(0.714388), ATAN_ANGLE(0.715502), ATAN_ANGLE(0.716613), ATAN_ANGLE(0.717723), ATAN_ANGLE(0.71883), ATAN_ANGLE(0.719935),
    ATAN_ANGLE(0.721038), ATAN_ANGLE(0.722139), ATAN_ANGLE(0.723238), ATAN_ANGLE(0.724334), ATAN_ANGLE(0.725429), ATAN_ANGLE(0.726521),
    ATAN_ANGLE(0.727611), ATAN_ANGLE(0.728699), ATAN_ANGLE(0.729785), ATAN_ANGLE(0.730869), ATAN_ANGLE(0.731951), ATAN_ANGLE(0.733031),
    ATAN_ANGLE(0.734108), ATAN_ANGLE(0.735184), ATAN_ANGLE(0.736257), ATAN_ANGLE(0.737329), ATAN_ANGLE(0.738398), ATAN_ANGLE(0.739465),
    ATAN_ANGLE(0.74053), ATAN_ANGLE(0.741593), ATAN_ANGLE(0.742654), ATAN_ANGLE(0.743713), ATAN_ANGLE(0.74477), ATAN_ANGLE(0.745825),
    ATAN_ANGLE(0.746878), ATAN_ANGLE(0.747928), ATAN_ANGLE(0.748977), ATAN_ANGLE(0.750024), ATAN_ANGLE(0.751068), ATAN_ANGLE(0.752111),
    ATAN_ANGLE(0.753151), ATAN_ANGLE(0.75419), ATAN_ANGLE(0.755226), ATAN_ANGLE(0.756261), ATAN_ANGLE(0.757293), ATAN_ANGLE(0.758324),
    ATAN_ANGLE(0.759352), ATAN_ANGLE(0.760378), ATAN_ANGLE(0.761403), ATAN_ANGLE(0.762425), ATAN_ANGLE(0.763446), ATAN_ANGLE(0.764464),
    ATAN_ANGLE(0.76548), ATAN_ANGLE(0.766495), ATAN_ANGLE(0.767507), ATAN_ANGLE(0.768518), ATAN_ANGLE(0.769526), ATAN_ANGLE(0.770533),
    ATAN_ANGLE(0.771538), ATAN_ANGLE(0.77254), ATAN_ANGLE(0.773541), ATAN_ANGLE(0.77454), ATAN_ANGLE(0.775537), ATAN_ANGLE(0.776531),
    ATAN_ANGLE(0.777524), ATAN_ANGLE(0.778515), ATAN_ANGLE(0.779504), ATAN_ANGLE(0.780491), ATAN_ANGLE(0.781477), ATAN_ANGLE(0.78246),
    ATAN_ANGLE(0.783441), ATAN_ANGLE(0.784421), ATAN_ANGLE(0.785398),
};

EneProbe g_ene_move_probes[] = {
    { ENE_COL_WALL_FRONT, 0.0f, 0.0f, 0.0f },
    { ENE_COL_WALL_LEFT, 0.0f, 0.0f, 0.0f },
    { ENE_COL_WALL_RIGHT, 0.0f, 0.0f, 0.0f },
    { ENE_COL_WALL_BACK, 0.0f, 0.0f, 0.0f },
    { ENE_COL_GROUND, 0.0f, 0.0f, 0.0f },
    { ENE_COL_EDGE_FRONT, 0.0f, 0.0f, 0.0f },
    { ENE_COL_EDGE_LEFT, 0.0f, 0.0f, 0.0f },
    { ENE_COL_EDGE_RIGHT, 0.0f, 0.0f, 0.0f },
    { ENE_COL_EDGE_BACK, 0.0f, 0.0f, 0.0f },
    { ENE_COL_CEILING, 0.0f, 0.0f, 0.0f },
    { ENE_COL_MOVE_DIR, 0.0f, 0.0f, 0.0f },
    { 0, 0.0f, 0.0f, 0.0f },
};

Gfx g_ene_move_dither_dl[12] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_ZB_PCL_SURF, G_RM_AA_ZB_PCL_SURF2),
    gsDPSetAlphaCompare(G_AC_DITHER),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsDPSetEnvColor(0x00, 0x00, 0x00, 0x40),
    gsSPEndDisplayList(),
};

Gfx g_ene_move_fade_dl[11] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(AA_EN | Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_INTER | FORCE_BL | GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA), AA_EN | Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_INTER | FORCE_BL | GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA)),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsSPEndDisplayList(),
};

Gfx g_ene_move_tint_dl[11] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_PASS, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineLERP(ENVIRONMENT, TEXEL0, ENV_ALPHA, TEXEL0, 0, 0, 0, TEXEL0, COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPEndDisplayList(),
};

Gfx g_ene_move_tint_prim_dl[11] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_PASS, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineLERP(ENVIRONMENT, PRIMITIVE, ENV_ALPHA, PRIMITIVE, 0, 0, 0, PRIMITIVE, COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPEndDisplayList(),
};

Gfx g_ene_move_fade_lit_dl[12] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(AA_EN | Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_INTER | FORCE_BL | GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA), AA_EN | Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_INTER | FORCE_BL | GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA)),
    gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsSPEndDisplayList(),
};

Gfx g_ene_move_two_color_dl[11] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineLERP(ENVIRONMENT, PRIMITIVE, TEXEL0, PRIMITIVE, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, PRIMITIVE, TEXEL0, PRIMITIVE, ENVIRONMENT, 0, TEXEL0, 0),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPEndDisplayList(),
};

Gfx g_ene_move_two_color_xlu_dl[11] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetCombineLERP(ENVIRONMENT, PRIMITIVE, TEXEL0, PRIMITIVE, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, PRIMITIVE, TEXEL0, PRIMITIVE, ENVIRONMENT, 0, TEXEL0, 0),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPEndDisplayList(),
};
// clang-format on

unsigned short ene_move_atan2(float x, float z)
{
    float abs_z;
    float abs_x;
    int ratio;
    float angle;

    abs_z = ABSF(z);
    abs_x = ABSF(x);
    if (abs_x < abs_z) {
        if (z == 0.0f) {
            return 0;
        }

        ratio = abs_x * 512.0 / abs_z;
        if ((unsigned int)ratio > 0x200) {
            ratio = 0x200;
        }

        angle = g_ene_move_atan_table[ratio];
    } else if (abs_z < abs_x) {
        if (x == 0.0f) {
            return 0;
        }

        ratio = abs_z * 512.0 / abs_x;
        if ((unsigned int)ratio > 0x200) {
            ratio = 0x200;
        }

        angle = 256.0f - g_ene_move_atan_table[ratio];
    } else if (abs_z == abs_x) {
        angle = 128.0f;
    }

    if (z < 0.0f && x >= 0.0f) {
        angle = 512.0f - angle;
    } else if (z < 0.0f && x < 0.0f) {
        angle = 512.0f + angle;
    } else if (z >= 0.0f && x < 0.0f) {
        angle = 1024.0f - angle;
    }

    return angle;
}

void ene_move_set_timer(Task *task, int timer)
{
    task->Etimer = timer;
    task->Ebuf00FL = 0.0f;
    task->Ebuf01FL = 0.0f;
    task->Ebuf02FL = 0.0f;
}

void ene_move_stop(Task *task)
{
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;
}

void ene_move_range_init(Task *task, EneRange *ranges, unsigned char home_anim)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Ehome_x = model->tx;
    task->Ehome_z = model->tz;
    task->Eranges = ranges;
    task->Ehome_anim = home_anim;
}

int ene_move_range_check(Task *task, int mode, int force)
{
    float dist_sq;
    float home_sq;
    unsigned char old;
    EneRange *ranges;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *player = task->Eplayer;
    float range;

    ranges = task->Eranges;

    if (player->tx == model->tx && player->tz == model->tz) {
        model->tx += 1.0f;
    }

    old = task->Erange_idx;

    if (mode == 0) {
        dist_sq = SQ(task->Eplayer->tx - model->tx) + SQ(task->Eplayer->tz - model->tz);
    } else if (mode == 1) {
        dist_sq = SQ(task->Eplayer->tx - model->tx) + SQ(task->Eplayer->ty - model->ty)
                + SQ(task->Eplayer->tz - model->tz);
    }

    home_sq = SQ(task->Ehome_x - model->tx) + SQ(task->Ehome_z - model->tz);

    if ((task->Eflags_08 & ENE_ATTR_LEDGE_CHECK) && (*ene_util_check_ahead)(task, 10) == 1) {
        if (ranges[ENE_RANGE_COUNT - 1].distance == 0.0f) {
            tsk_chg(ranges[ENE_RANGE_COUNT - 1].step);
            return 3;
        }

        if (ranges[ENE_RANGE_COUNT - 1].distance == 2.0f) {
            tsk_chg(ene_move_return_turn);
            return 3;
        }
    }

    range = ranges[2].distance;
    if (range * range < home_sq) {
        if (ranges[ENE_RANGE_COUNT - 1].distance == 0.0f) {
            tsk_chg(ranges[ENE_RANGE_COUNT - 1].step);
            return 3;
        }

        if (ranges[ENE_RANGE_COUNT - 1].distance == 2.0f) {
            tsk_chg(ene_move_return_turn);
            return 3;
        }

        PRINTF(("Return Task Code Error.\n"));
        return 4;
    }

    range = ranges[0].distance;
    if (dist_sq < range * range) {
        task->Erange_idx = 0;
        if (force == 0 && task->Erange_idx == old) {
            return 0;
        }

        tsk_chg(ranges[0].step);
        return 0;
    }

    range = ranges[1].distance;
    if (dist_sq < range * range) {
        task->Erange_idx = 1;
        if (force == 0 && task->Erange_idx == old) {
            return 1;
        }

        tsk_chg(ranges[1].step);
        return 1;
    }

    task->Erange_idx = 2;
    if (force == 0 && task->Erange_idx == old) {
        return 2;
    }

    tsk_chg(ranges[2].step);
    return 2;
}

void ene_move_at_angle(Task *task, unsigned short angle, float speed)
{
    task->Eheading = angle;
    task->Evx = trig_sin(angle) * speed;
    task->Evz = trig_cos(angle) * speed;
}

void ene_move_face_vel(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (task->Eflags_0c & ENE_STATE_IN_AIR) {
        if (task->Evx != 0.0f || task->Evz != 0.0f) {
            task->Eheading = ene_move_atan2(task->Evx, task->Evz);
            model->ry = task->Eheading & ANGLE_MASK;
        } else {
            PRINTF(("速度が０です。\n"));
        }
    }
}

void ene_move_face_pl(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *player = task->Eplayer;

    task->Eheading =
        (ene_move_atan2(model->tx - player->tx, model->tz - player->tz) - 0x200) & ANGLE_MASK;
    model->ry = task->Eheading & ANGLE_MASK;
}

void ene_move_face_point(Task *task, float x, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Eheading = (ene_move_atan2(model->tx - x, model->tz - z) - 0x200) & ANGLE_MASK;
    model->ry = task->Eheading & ANGLE_MASK;
}

void ene_move_reset(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE
                    | ENE_FLAG_BREAK_GROUND | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Eheading = 0;
    task->Ebuf00FL = 0.0f;
    task->Ebuf01FL = 0.0f;
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;

    model->rz = 0;
    model->ry = 0;
    model->rx = 0;
}

void ene_move_clear_work(Task *task)
{
    task->Eheading = 0;
    task->Ebuf00FL = 0.0f;
    task->Ebuf01FL = 0.0f;
}

int ene_move_check_fall_out(Task *task)
{
    Task *piece;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float size;

    if (task->Eflags_04 & ENE_FLAG_END_UNLESS_FALLING) {
        if (task->Evy > -3.0) {
            piece = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                size = (*ene_util_rand)(5);
                (*ene_util_scale_by)(piece, size / 10.0 + 2.0);
            }

            task->Eflags_0c |= ENE_STATE_DEAD;
        }
    }

    if (!(task->Eflags_04 & ENE_FLAG_FALL_OUT)) {
        return 0;
    }

    if (model->ty < -1000.0f) {
        PRINTF(("敵[%d]は高度-1000を突破しました。\n", task->Etype2));
        task->Eflags_0c = ENE_STATE_DEAD;
        return 1;
    }

    return 0;
}

int ene_move_is_pl_within(Task *task, float distance)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dist_sq;

    dist_sq = SQ(task->Eplayer->tx - model->tx) + SQ(task->Eplayer->ty - model->ty)
            + SQ(task->Eplayer->tz - model->tz);
    PRINTF(("相対距離は[%f]です。\n", dist_sq));

    if (dist_sq < SQ(distance)) {
        return 1;
    }

    return 0;
}

int ene_move_is_pl_within_xz(Task *task, float distance)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dist_sq;

    dist_sq = SQ(task->Eplayer->tx - model->tx) + SQ(task->Eplayer->tz - model->tz);
    PRINTF(("相対距離は[%f]です。\n", dist_sq));

    if (dist_sq < SQ(distance)) {
        return 1;
    }

    return 0;
}

void ene_move_apply_vel(Task *task)
{
    ObjSolid *model;

    if (task->Eflags_04 & ENE_FLAG_MOVE) {
        model = (ObjSolid *)task->obj_head;
        model->tx += task->Evx * 2;
        model->ty += task->Evy * 2;
        model->tz += task->Evz * 2;
    }
}

void ene_move_bounce_in_box(Task *task, float size_x, float size_y, float size_z, float x, float y,
                            float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (model->tx > x + size_x / 2 || model->tx < x - size_x / 2) {
        task->Evx = -task->Evx;
    }
    if (model->ty > y + size_y / 2 || model->ty < y - size_y / 2) {
        task->Evy = -task->Evy;
    }
    if (model->tz > z + size_z / 2 || model->tz < z - size_z / 2) {
        task->Evz = -task->Evz;
    }
}

void ene_move_turn_by(Task *task, unsigned short dx, unsigned short dy, unsigned short dz)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->rx += dx;
    model->ry += dy;
    model->rz += dz;
}

int ene_move_to_point(Task *task, float x, float y, float z, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dist;

    dist = sqrtf(SQ(x - model->tx) + SQ(y - model->ty) + SQ(z - model->tz));
    if (dist * speed == 0.0f) {
        task->Evx = 0.0f;
        task->Evy = 0.0f;
        task->Evz = 0.0f;
        return 0;
    }

    task->Evx = (x - model->tx) / dist * speed;
    task->Evy = (y - model->ty) / dist * speed;

    task->Evz = (z - model->tz) / dist * speed;
    if ((x - (task->Evx * 2 + model->tx)) * (x - model->tx) < 0.0f
        || (y - (task->Evy * 2 + model->ty)) * (y - model->ty) < 0.0f
        || (z - (task->Evz * 2 + model->tz)) * (z - model->tz) < 0.0f) {
        model->tx = x;
        model->ty = y;
        model->tz = z;
        task->Evx = 0.0f;
        task->Evy = 0.0f;
        task->Evz = 0.0f;

        return 0;
    }

    return 1;
}

int ene_move_to_point_xz(Task *task, float x, float z, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dist;

    dist = sqrtf(SQ(x - model->tx) + SQ(z - model->tz));
    if (dist == 0.0f) {
        task->Evx = 0.0f;
        task->Evz = 0.0f;
        return 0;
    }

    task->Evx = (x - model->tx) / dist * speed;
    task->Evz = (z - model->tz) / dist * speed;
    if ((x - (task->Evx + model->tx)) * (x - model->tx) < 0.0f
        || (z - (task->Evz + model->tz)) * (z - model->tz) < 0.0f) {
        model->tx = x;
        model->tz = z;
        task->Evz = 0.0f;
        task->Evx = 0.0f;

        return 0;
    }

    return 1;
}

void ene_move_hover(Task *task, float amplitude, float speed)
{
    task->Evy = trig_cos(((unsigned int)task * 16 + g_sys->game_loops_count * (unsigned short)speed)
                         & ANGLE_MASK)
              * amplitude;
}

void ene_move_sway(Task *task, float amplitude, float step)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (task->Eplayer->tx == model->tx && task->Eplayer->tz == model->tz) {
        return;
    }

    task->Eheading = ene_move_atan2(model->tx - task->Eplayer->tx, model->tz - task->Eplayer->tz);
    task->Evx = amplitude * trig_sin((task->Eheading + 0x100) & ANGLE_MASK)
              * trig_sin((int)task->Emove_angle & ANGLE_MASK);
    task->Evz = amplitude * trig_cos((task->Eheading + 0x100) & ANGLE_MASK)
              * trig_sin((int)task->Emove_angle & ANGLE_MASK);
    task->Emove_angle += step;
}

void ene_move_bob(Task *task, float amplitude, float step)
{
    Task *bob = task;

    bob->Evy = trig_cos(bob->Ebob_angle & ANGLE_MASK) * amplitude;
    bob->Ebob_angle += step;
}

void ene_move_circle(Task *task, float amplitude, float step, int forward)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *player = task->Eplayer;
    float dz = model->tz - player->tz;
    float dx = model->tx - player->tx;

    if (sqrtf(dz * dz + dx * dx) < 2.0) {
        return;
    }

    task->Evx = __sinf((int)task->Emove_angle & ANGLE_MASK) * amplitude;
    task->Evz = __cosf((int)task->Emove_angle & ANGLE_MASK) * amplitude;

    if (!forward) {
        task->Emove_angle -= step;
    } else {
        task->Emove_angle += step;
    }
}

int ene_move_chase_point(Task *task, float x, float y, float z, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dist;

    if (x == model->tx && y == model->ty && z == model->tz) {
        return 2;
    }
    if (ABS(x - model->tx) < 5.0f && ABS(x - model->ty) < 5.0f && ABS(x - model->tz) < 5.0f) {
        return 0;
    }

    dist = sqrtf(SQ(task->Eplayer->tx - model->tx) + SQ(task->Eplayer->ty - model->ty)
                 + SQ(task->Eplayer->tz - model->tz));
    task->Evx = (x - model->tx) / dist * speed;
    task->Evy = (y - model->ty) / dist * speed;
    task->Evz = (z - model->tz) / dist * speed;

    return 1;
}

int ene_move_chase_pl_xz(Task *task, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *player = task->Eplayer;
    float dx;
    float dz;
    float dist;

    if (player->tx == model->tx && player->tz == model->tz) {
        return 0;
    }
    if (ABS(player->tx - model->tx) < 5.0f && ABS(player->tz - model->tz) < 5.0f) {
        return 0;
    }

    dz = player->tz - model->tz;
    dx = player->tx - model->tx;
    dist = sqrtf(dz * dz + dx * dx);
    task->Evx = dx / dist * speed;
    task->Evz = (player->tz - model->tz) / dist * speed;

    return 1;
}

int ene_move_chase_pl(Task *task, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dist;

    if (task->Eplayer->tx == model->tx && task->Eplayer->ty == model->ty
        && task->Eplayer->tz == model->tz) {
        return 0;
    }

    if (ABS(task->Eplayer->tx - model->tx) < 5.0f && ABS(task->Eplayer->ty - model->ty) < 5.0f
        && ABS(task->Eplayer->tz - model->tz) < 5.0f) {
        return 0;
    }

    dist = sqrtf(SQ(task->Eplayer->tx - model->tx) + SQ(task->Eplayer->ty - model->ty)
                 + SQ(task->Eplayer->tz - model->tz));
    task->Evx = (task->Eplayer->tx - model->tx) / dist * speed;
    task->Evy = (task->Eplayer->ty - model->ty) / dist * speed;
    task->Evz = (task->Eplayer->tz - model->tz) / dist * speed;

    return 1;
}

void ene_move_apply_gravity(Task *task)
{
    if (task->Eflags_04 & ENE_FLAG_GRAVITY) {
        task->Evy -= (float)task->Egravity / 50.0;

        if (task->Eflags_08 & ENE_ATTR_FALL_FAST) {
            if (task->Evy < -6.0) {
                task->Evy = -6.0f;
            }
        } else if (task->Evy < -3.0) {
            task->Evy = -3.0f;
        }
    }
}

void ene_move_stage_collide(Task *task)
{
    unsigned short hit;

    if (task->Eflags_04 & ENE_FLAG_STAGE_COLLIDE) {
        if (task->Eflags_0c & ENE_STATE_IN_AIR) {
            task->Eflags_0c |= ENE_STATE_WAS_IN_AIR;
        } else {
            task->Eflags_0c &= ~ENE_STATE_WAS_IN_AIR;
        }

        task->Eflags_0c |= ENE_STATE_IN_AIR;
        task->Eflags_0c &= ~ENE_STATE_ON_FLOOR;
        task->Eflags_0c &= ~ENE_STATE_AT_WALL;
        g_ene_mgr.col_mask = task->Ecol_mask;
        hit = ene_move_probe_stage(task);
        task->Ecol_hits = g_ene_mgr.col_hits;

        if (hit) {
            if (hit & 0x21F) {
                task->Eflags_0c &= ~ENE_STATE_IN_AIR;
                task->Eflags_0c |= ENE_STATE_ON_FLOOR;
                task->Evy = 0.0f;
            }

            if (hit & 0x1E0) {
                task->Eflags_0c |= ENE_STATE_AT_WALL;
            }

            if (hit & 0x400) {
                task->Evx = 0.0f;
                task->Evy = 0.0f;
                task->Eflags_0c &= ~ENE_STATE_IN_AIR;
                task->Eflags_0c |= ENE_STATE_ON_FLOOR;
                task->Eflags_0c |= ENE_STATE_AT_WALL;
                task->Evz = 0.0f;
            }
        }
    }
}

int ene_move_bounce(Task *task, float vel_y)
{
    if (task->Ecol_hits & (ENE_COL_GROUND | ENE_COL_EDGES | ENE_COL_MOVE_DIR)) {
        task->Evy = vel_y;
        return 1;
    }

    return 0;
}

void ene_move_ground_set(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    unsigned int flags = task->Eflags_04;
    int i;

    task->Eflags_04 |= ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    g_ene_mgr.col_mask = ENE_COL_GROUND;
    task->Evy = -3.0f;

    for (i = 0; i < 20; i++) {
        ene_move_probe_stage(task);

        if (g_ene_mgr.col_hits & ENE_COL_GROUND) {
            PRINTF(("着地に成功しました。\n"));
            ene_move_stop(task);
            task->Eflags_04 = flags;
            return;
        }

        model->ty += -3.0;
    }

    PRINTF(("ENEMY_GROUND_SETのエラー : 最終着地に失敗しました。\n"));
    task->Evy = 0.0f;
    task->Eflags_04 = flags;
}

unsigned short ene_move_probe_stage(Task *task)
{
    float dir_x;
    float dir_y;
    float dir_z;
    ColHit ray;
    EneProbe *probe = g_ene_move_probes;
    ObjSolid *model;

    g_ene_mgr.col_hits = 0;
    ray.hit_x = 0;
    ray.ans_y = 0;
    ray.hit_z = 0;
    ray.normal.x = 0;
    ray.normal.y = 0;
    ray.normal.z = 0;

    g_ene_mgr.push[0] = 0;
    g_ene_mgr.push[1] = 0;
    g_ene_mgr.push[2] = 0;
    g_ene_mgr.velocity[0] = task->Evx;
    g_ene_mgr.velocity[1] = task->Evy;
    g_ene_mgr.velocity[2] = task->Evz;

    if (g_vram_nodes == NULL) {
        return 0;
    }

    model = (ObjSolid *)task->obj_head;
    if (model != NULL) {
        while (probe->side != 0) {
            if (g_ene_mgr.col_mask & probe->side) {
                switch (probe->side) {
                    case ENE_COL_GROUND:
                        if (task->Eflags_04 & ENE_FLAG_STAGE_PUSH) {
                            model->tx += g_ene_mgr.push[0];
                            model->ty += g_ene_mgr.push[1];
                            model->tz += g_ene_mgr.push[2];
                        }

                        if (task->Evy >= 0) {
                            probe++;
                            continue;
                        }

                        probe->x = 0;
                        probe->y = task->Ecol_offset_y;
                        probe->z = 0;
                        dir_x = 0;
                        dir_y = -1.0f;
                        dir_z = 0;
                        break;

                    case ENE_COL_EDGE_FRONT:
                        if (task->Evy >= 0) {
                            probe++;
                            continue;
                        }

                        probe->x = 0;
                        probe->y = task->Ecol_offset_y;
                        probe->z = task->Ecol_depth;
                        dir_x = 0;
                        dir_y = -1.0f;
                        dir_z = 0;
                        break;

                    case ENE_COL_EDGE_LEFT:
                        if (task->Evy >= 0) {
                            probe++;
                            continue;
                        }

                        probe->x = task->Ecol_width;
                        probe->y = task->Ecol_offset_y;
                        probe->z = 0;
                        dir_x = 0;
                        dir_y = -1.0f;
                        dir_z = 0;
                        break;

                    case ENE_COL_EDGE_RIGHT:
                        if (task->Evy >= 0) {
                            probe++;
                            continue;
                        }

                        probe->x = -(float)task->Ecol_width;
                        probe->y = task->Ecol_offset_y;
                        probe->z = 0;
                        dir_x = 0;
                        dir_y = -1.0f;
                        dir_z = 0;
                        break;

                    case ENE_COL_EDGE_BACK:
                        if (task->Evy >= 0) {
                            probe++;
                            continue;
                        }

                        probe->x = 0;
                        probe->y = task->Ecol_offset_y;
                        probe->z = -(float)task->Ecol_depth;
                        dir_x = 0;
                        dir_y = -1.0f;
                        dir_z = 0;
                        break;

                    case ENE_COL_WALL_FRONT:
                        probe->x = 0;
                        probe->y = (float)task->Ecol_height / 2 + task->Ecol_offset_y;
                        probe->z = task->Ecol_depth;
                        dir_x = 0;
                        dir_y = 0;
                        dir_z = 1.0f;
                        break;

                    case ENE_COL_WALL_LEFT:
                        probe->x = task->Ecol_width;
                        probe->y = (float)task->Ecol_height / 2 + task->Ecol_offset_y;
                        probe->z = 0;
                        dir_x = 1.0f;
                        dir_y = 0;
                        dir_z = 0;
                        break;

                    case ENE_COL_WALL_RIGHT:
                        probe->x = -(float)task->Ecol_width;
                        probe->y = (float)task->Ecol_height / 2 + task->Ecol_offset_y;
                        probe->z = 0;
                        dir_x = -1.0f;
                        dir_y = 0;
                        dir_z = 0;
                        break;

                    case ENE_COL_WALL_BACK:
                        probe->x = 0;
                        probe->y = (float)task->Ecol_height / 2 + task->Ecol_offset_y;
                        probe->z = -(float)task->Ecol_depth;
                        dir_x = 0;
                        dir_y = 0;
                        dir_z = -1.0f;
                        break;

                    case ENE_COL_CEILING:
                        if (task->Evy <= 0) {
                            probe++;
                            continue;
                        }

                        probe->x = 0;
                        probe->y = (float)task->Ecol_height + task->Ecol_offset_y;
                        probe->z = 0;
                        dir_x = 0;
                        dir_y = 1.0f;
                        dir_z = 0;
                        break;

                    case ENE_COL_MOVE_DIR:
                        probe->x = 0;
                        probe->y = task->Ecol_offset_y;
                        probe->z = 0;
                        dir_x = trig_sin(task->Evx) * 2;
                        dir_y = -1.0f;
                        dir_z = trig_cos(task->Evy) * 2;
                        break;
                }

                if (task->Eflags_08 & ENE_ATTR_PROBE_PITCH) {
                    solid_atari_rotate(model->rx, model->ry, 0, &probe->x, &probe->y, &probe->z);
                    solid_atari_rotate(model->rx, model->ry, 0, &dir_x, &dir_y, &dir_z);
                } else {
                    solid_atari_rotate(0, model->ry, 0, &probe->x, &probe->y, &probe->z);
                    solid_atari_rotate(0, model->ry, 0, &dir_x, &dir_y, &dir_z);
                }

                if (task->Eflags_04 & ENE_FLAG_RIDE_COLLIDE) {
                    ray = vram_cast(model->tx + probe->x, model->ty + probe->y,
                                    model->tz + probe->z, dir_x, dir_y, dir_z);
                    if (ray.result == COL_HIT) {
                        if ((task->Eflags_08 & ENE_ATTR_SHADOW_ON_FLOOR)
                            && (probe->side & ENE_COL_GROUND)) {
                            g_ene_mgr.ground_hit = 1;
                            g_ene_mgr.ground_normal[0] = ray.normal.x;
                            g_ene_mgr.ground_normal[1] = ray.normal.y;
                            g_ene_mgr.ground_normal[2] = ray.normal.z;
                        }

                        if (probe->side & 0x1E0) {
                            ray = vram_cast(model->tx + probe->x, model->ty + probe->y,
                                            model->tz + probe->z, -ray.normal.x, -ray.normal.y,
                                            -ray.normal.z);
                        }

                        if (ray.result == COL_HIT) {
                            if (ABS(ray.hit_x) < task->Ecol_width
                                && ABS(ray.hit_x) > ABS(g_ene_mgr.push[0])) {
                                g_ene_mgr.push[0] = ray.hit_x;
                            }

                            if (ABS(ray.ans_y) < task->Ecol_height
                                && ABS(ray.ans_y) > ABS(g_ene_mgr.push[1])) {
                                g_ene_mgr.push[1] = ray.ans_y;
                            }

                            if (ABS(ray.hit_z) < task->Ecol_depth
                                && ABS(ray.hit_z) > ABS(g_ene_mgr.push[2])) {
                                g_ene_mgr.push[2] = ray.hit_z;
                            }

                            g_ene_mgr.col_hits |= probe->side;
                        }
                    }
                } else {
                    ray = vram_cast_stage(model->tx + probe->x, model->ty + probe->y,
                                          model->tz + probe->z, dir_x, dir_y, dir_z);
                    if (ray.result == COL_HIT) {
                        if ((task->Eflags_08 & ENE_ATTR_SHADOW_ON_FLOOR)
                            && (probe->side & ENE_COL_GROUND)) {
                            g_ene_mgr.ground_hit = 1;
                            g_ene_mgr.ground_normal[0] = ray.normal.x;
                            g_ene_mgr.ground_normal[1] = ray.normal.y;
                            g_ene_mgr.ground_normal[2] = ray.normal.z;
                        }

                        if (probe->side & 0x1E0) {
                            ray = vram_cast_stage(model->tx + probe->x, model->ty + probe->y,
                                                  model->tz + probe->z, -ray.normal.x,
                                                  -ray.normal.y, -ray.normal.z);
                        }

                        if (ray.result == COL_HIT) {
                            if (ABS(ray.hit_x) < task->Ecol_width
                                && ABS(ray.hit_x) > ABS(g_ene_mgr.push[0])) {
                                g_ene_mgr.push[0] = ray.hit_x;
                            }

                            if (ABS(ray.ans_y) < task->Ecol_height
                                && ABS(ray.ans_y) > ABS(g_ene_mgr.push[1])) {
                                g_ene_mgr.push[1] = ray.ans_y;
                            }

                            if (ABS(ray.hit_z) < task->Ecol_depth
                                && ABS(ray.hit_z) > ABS(g_ene_mgr.push[2])) {
                                g_ene_mgr.push[2] = ray.hit_z;
                            }

                            g_ene_mgr.col_hits |= probe->side;
                        }
                    }
                }
            }

            probe++;
        }

        if (task->Eflags_04 & ENE_FLAG_STAGE_PUSH) {
            model->tx += g_ene_mgr.push[0];
            model->ty += g_ene_mgr.push[1];
            model->tz += g_ene_mgr.push[2];
            return g_ene_mgr.col_hits;
        }
    }

    return 0;
}

void ene_move_wobble(Task *task, float scale, float depth_x, float depth_y, float depth_z,
                     float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task *wobble = task;

    model->sx = scale - trig_cos(wobble->Ewobble_angle & ANGLE_MASK) * (depth_x * scale);
    model->sy = scale - trig_sin(wobble->Ewobble_angle & ANGLE_MASK) * (depth_y * scale);
    model->sz = scale - trig_cos(wobble->Ewobble_angle & ANGLE_MASK) * (depth_z * scale);
    wobble->Ewobble_angle += (unsigned char)speed;
}

void ene_move_set_ambient(unsigned char r, unsigned char g, unsigned char b)
{
    anime_set_default_ambient(r, g, b);
}

void ene_move_explosions_create(Task *task, signed char offset_x, signed char offset_y,
                                signed char offset_z, unsigned char spread_x,
                                unsigned char spread_y, unsigned char spread_z,
                                unsigned char interval, int timer, unsigned char mode)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task *spray;

    switch (mode) {
        case 0:
            spray = tsk_create_model_last_from(
                g_ene_mgr.main_task, ene_move_explosions_main, 0,
                (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD),
                model->tx + offset_x, model->ty + offset_y, model->tz + offset_z, model->rx,
                model->ry, model->rz, 0.1f, 0.1f, 0.1f, 0, 0);
            if (spray != NULL) {
                spray->Estart_flags = spray->Eflags_04;
                tsk_chg_before_for(spray, ene_util_before);
                tsk_chg_after_for(spray, ene_util_after);

                spray->Eexplosions_given_spread_x = spread_x;
                spray->Eexplosions_given_spread_y = spread_y;
                spray->Eexplosions_given_spread_z = spread_z;
                spray->Eexplosions_given_interval = interval;
                spray->Eexplosions_offset_x = offset_x;
                spray->Eexplosions_offset_y = offset_y;
                spray->Eexplosions_offset_z = offset_z;
                spray->Etimer = timer;
            }
            break;

        case 1:
            spray = tsk_create_model_last_from(
                g_ene_mgr.main_task, ene_common_explosions_idle, 0,
                (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD),
                model->tx + offset_x, model->ty + offset_y, model->tz + offset_z, model->rx,
                model->ry, model->rz, 0.1f, 0.1f, 0.1f, 0, 0);
            if (spray != NULL) {
                spray->Estart_flags = task->Eflags_04;
                tsk_chg_before_for(spray, ene_util_before);
                tsk_chg_after_for(spray, ene_util_after);

                spray->Eexplosions_given_spread_x = spread_x;
                spray->Eexplosions_given_spread_y = spread_y;
                spray->Eexplosions_given_spread_z = spread_z;
                spray->Eexplosions_given_interval = interval;
                spray->Eexplosions_offset_x = offset_x;
                spray->Eexplosions_offset_y = offset_y;
                spray->Eexplosions_offset_z = offset_z;
                spray->Etimer = timer;
            }
            break;
    }
}

int ene_move_turn_to_angle(Task *task, unsigned short angle, int step)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (ABS(model->ry - angle) <= step) {
        model->ry = angle;
        return 1;
    }

    if (((angle - model->ry) & ANGLE_MASK) >= 0x200) {
        model->ry = (model->ry - step) & ANGLE_MASK;
    } else {
        model->ry = (model->ry + step) & ANGLE_MASK;
    }

    return 0;
}

int ene_move_bounce_off_walls(Task *task, float ahead, float height, float lift, int mode)
{
    unsigned short angle;
    float dx;
    ObjSolid *model;
    float dz;
    float x;
    float y;
    float z;

    model = (ObjSolid *)task->obj_head;
    angle = ene_move_atan2(task->Evx, task->Evz);
    dx = trig_sin(angle) * ahead;
    dz = trig_cos(angle) * ahead;
    x = model->tx + dx;
    y = model->ty + height * 0.5 + lift;

    z = model->tz + dz;
    if (vram_is_inside(x, y, z) == COL_HIT) {
        task->Evx = -task->Evx;
        task->Evz = -task->Evz;
    }

    if (mode == 1) {
        if (task->Evy <= 0.0f) {
            if (vram_is_inside(task->Evx * 2 + model->tx, task->Evy * 2 + model->ty,
                               task->Evz * 2 + model->tz)) {
                g_ene_mgr.col_mask |= ENE_COL_GROUND;
                task->Eflags_04 |= ENE_FLAG_STAGE_PUSH;
                ene_move_probe_stage(task);

                task->Evy *= -0.9;
                if (task->Evy < 0.5) {
                    task->Eflags_04 &= ~(ENE_FLAG_MOVE | ENE_FLAG_GRAVITY);
                    task->Evy = 0.0f;
                    return 3;
                }

                return 2;
            }
        }

        return 1;
    }

    return 0;
}

Gfx *ene_move_obj_decal_dl(ObjSolid *obj, int alpha, int r, int g, int b)
{
    Gwords *start = (Gwords *)obj->work;
    Gwords *dl = start;

    obj->header.pri = 3;
    gSPDisplayList(dl++, g_ene_move_decal_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    osWritebackDCache(start, (unsigned int)start - (unsigned int)dl);

    return (Gfx *)start;
}

Gfx *ene_move_decal_dl(Task *task, int alpha, int r, int g, int b)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Gwords *start = (Gwords *)head->work;
    Gwords *dl = start;
    int size;

    head->header.pri = 3;
    gSPDisplayList(dl++, g_ene_move_decal_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    size = (unsigned int)start - (unsigned int)dl;
    osWritebackDCache(start, size);

    return (Gfx *)start;
}

Gfx *ene_move_dither_dl(Task *task, int alpha, int r, int g, int b)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Gwords *start = (Gwords *)head->work;
    Gwords *dl = start;
    int size;

    head->header.pri = 7;
    gSPDisplayList(dl++, g_ene_move_dither_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    size = (unsigned int)start - (unsigned int)dl;
    osWritebackDCache(start, size);

    return (Gfx *)start;
}

Task *ene_move_bullet_create(Task *task, TaskFunc func, unsigned char category, float x, float y,
                             float z, unsigned short angle)
{
    unsigned int rot_x;
    unsigned int rot_y;
    Task *parent;
    float pos_x;
    float pos_y;
    float pos_z;
    float offset_x;
    float offset_y;
    float offset_z;
    Task *header;
    Task *child;
    TaskFunc step;
    unsigned short yaw;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    rot_x = model->rx;
    rot_y = model->ry;
    offset_y = y;
    offset_x = x;
    offset_z = z;
    solid_atari_rotate(rot_x, rot_y, 0, &offset_x, &offset_y, &offset_z);
    pos_x = model->tx + offset_x;
    pos_y = model->ty + offset_y;
    pos_z = model->tz + offset_z;
    parent = task;

    step = func;
    header = ene_util_create_child(parent, step, category);
    child = header;
    if (child != NULL) {
        model = (ObjSolid *)child->obj_head;
        model->tx = pos_x;
        model->ty = pos_y;
        model->tz = pos_z;
        yaw = angle;
        child->Eheading = yaw;

        return child;
    }

    PRINTF(("Bullet work overflow!\n"));
    return NULL;
}

Gfx *ene_move_fade_dl(Task *task, int alpha, int r, int g, int b)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Gwords *start = (Gwords *)head->work;
    Gwords *dl = start;
    int size;

    head->header.pri = 7;
    gSPDisplayList(dl++, g_ene_move_fade_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    size = (unsigned int)start - (unsigned int)dl;
    osWritebackDCache(start, size);

    return (Gfx *)start;
}

Gfx *ene_move_tint_dl(Task *task, int alpha, int r, int g, int b)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Gwords *start = (Gwords *)head->work;
    Gwords *dl = start;
    int size;

    head->header.pri = 1;
    gSPDisplayList(dl++, g_ene_move_tint_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    size = (unsigned int)start - (unsigned int)dl;
    osWritebackDCache(start, size);

    return (Gfx *)start;
}

Gfx *ene_move_tint_prim_dl(Task *task, int alpha, int r, int g, int b)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Gwords *start = (Gwords *)head->work;
    Gwords *dl = start;
    int size;

    head->header.pri = 1;
    gSPDisplayList(dl++, g_ene_move_tint_prim_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    size = (unsigned int)start - (unsigned int)dl;
    osWritebackDCache(start, size);

    return (Gfx *)start;
}

Gfx *ene_move_fade_lit_dl(Task *task, int alpha, int r, int g, int b)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Gwords *start = (Gwords *)head->work;
    Gwords *dl = start;
    int size;

    head->header.pri = 7;
    gSPDisplayList(dl++, g_ene_move_fade_lit_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    size = (unsigned int)start - (unsigned int)dl;
    osWritebackDCache(start, size);

    return (Gfx *)start;
}

Gfx *ene_move_two_color_dl(Task *task, int r, int g, int b, int prim_r, int prim_g, int prim_b,
                           int alpha)
{
    Task *object = task;
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Gwords *start;
    Gwords *dl;

    head->header.pri = 1;
    start = dl = (Gwords *)&object->Emessage;

    if (alpha < 255) {
        head->header.pri = 7;
        gSPDisplayList(dl++, g_ene_move_two_color_xlu_dl);
    } else {
        gSPDisplayList(dl++, g_ene_move_two_color_dl);
    }

    gDPSetEnvColor(dl++, r, g, b, alpha);
    gDPSetPrimColor(dl++, 0, 0, prim_r, prim_g, prim_b, 0);
    gSPEndDisplayList(dl++);
    osWritebackDCache(start, (unsigned int)start - (unsigned int)dl);

    return (Gfx *)start;
}

void ene_move_explosions_main(Task *task, ObjSolid *obj)
{
    Task *piece;
    ObjSolid *model;

    if (task->Etimer-- == 0) {
        tsk_kill_self_and_children();
        return;
    }

    if (task->Eexplosions_countdown-- < 0xFB) {
        return;
    }

    task->Eexplosions_countdown = task->Eexplosions_interval + ene_util_rand(10);
    piece = NULL;

    switch (ene_util_rand(10)) {
        case 0:
        case 1:
        case 2:
            piece = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                (*ene_util_scale_by)(piece, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
                (*ene_move_set_vel)(piece, (float)(*ene_util_rand)(2) / 10.0 + 0.5,
                                    (*ene_util_rand)(0x3FF), (*ene_util_rand)(0x3FF));
            }
            break;

        case 3:
        case 4:
        case 5:
        case 6:
            piece = (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                (*ene_util_scale_by)(piece, 0.5f);
            }
            break;

        case 7:
        case 8:
        case 9:
            piece = (*ene_util_debris_create)(task);
            break;
    }

    if (piece != NULL) {
        model = (ObjSolid *)piece->obj_head;
        model->tx +=
            task->Eexplosions_spread_x * (*ene_util_rand)(10) / 10 - task->Eexplosions_spread_x / 2;
        model->ty +=
            task->Eexplosions_spread_y * (*ene_util_rand)(10) / 10 - task->Eexplosions_spread_y / 2;
        model->tz +=
            task->Eexplosions_spread_z * (*ene_util_rand)(10) / 10 - task->Eexplosions_spread_z / 2;
        model->sx += (float)(0.1 + (*ene_util_rand)(10) * 0.01);
        model->sy += (float)(0.1 + (*ene_util_rand)(10) * 0.01);
        model->sz += (float)(0.1 + (*ene_util_rand)(10) * 0.01);
    }
}

void ene_move_return_turn(Task *task, ObjSolid *obj)
{
    task->Evz = 0.0f;
    task->Evx = 0.0f;

    if ((*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 8) == 0) {
        (*ene_util_set_anim)(task, task->Ehome_anim, 1.0f / 3, 1);
        (*tsk_chg)(ene_move_return_walk);
    }
}

void ene_move_return_walk(Task *task, ObjSolid *obj)
{
    if ((*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 1.0f) == 0) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

int ene_move_swarm_to_pl_xz(Task *task, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dist;

    if (task->Eplayer->tx == model->tx && task->Eplayer->tz == model->tz) {
        return 0;
    }
    if (ABS(task->Eplayer->tx - model->tx) < 5.0f && ABS(task->Eplayer->tz - model->tz) < 5.0f) {
        return 0;
    }

    dist = sqrtf(SQ(task->Eplayer->tx - model->tx) + SQ(task->Eplayer->tz - model->tz));

    if (ENE_SWARM_SEED(task) < 0x200) {
        task->Evx =
            (task->Eplayer->tx - model->tx) / dist * speed * ENE_SWARM_FAST(ENE_SWARM_SEED(task));
        task->Evz =
            (task->Eplayer->tz - model->tz) / dist * speed * ENE_SWARM_FAST(ENE_SWARM_SEED(task));
    } else {
        task->Evx =
            (task->Eplayer->tx - model->tx) / dist * speed * ENE_SWARM_SLOW(ENE_SWARM_SEED(task));
        task->Evz =
            (task->Eplayer->tz - model->tz) / dist * speed * ENE_SWARM_SLOW(ENE_SWARM_SEED(task));
    }

    return 1;
}

int ene_move_swarm_to_pl(Task *task, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dist;

    if (task->Eplayer->tx == model->tx && task->Eplayer->ty + 10.0f == model->ty
        && task->Eplayer->tz == model->tz) {
        return 0;
    }

    if (ABS(task->Eplayer->tx - model->tx) < 5.0f
        && ABS(task->Eplayer->ty + 10.0f - model->ty) < 5.0f
        && ABS(task->Eplayer->tz - model->tz) < 5.0f) {
        return 0;
    }

    dist = sqrtf(SQ(task->Eplayer->tx - model->tx) + SQ(task->Eplayer->ty + 10.0f - model->ty)
                 + SQ(task->Eplayer->tz - model->tz));

    if (ENE_SWARM_SEED(task) < 0x200) {
        task->Evx =
            (task->Eplayer->tx - model->tx) / dist * speed * ENE_SWARM_FAST(ENE_SWARM_SEED(task));
        task->Evy = (task->Eplayer->ty + 10.0f - model->ty) / dist * speed
                  * ENE_SWARM_FAST(ENE_SWARM_SEED(task));
        task->Evz =
            (task->Eplayer->tz - model->tz) / dist * speed * ENE_SWARM_FAST(ENE_SWARM_SEED(task));
    } else {
        task->Evx =
            (task->Eplayer->tx - model->tx) / dist * speed * ENE_SWARM_SLOW(ENE_SWARM_SEED(task));
        task->Evy = (task->Eplayer->ty + 10.0f - model->ty) / dist * speed
                  * ENE_SWARM_SLOW(ENE_SWARM_SEED(task));
        task->Evz =
            (task->Eplayer->tz - model->tz) / dist * speed * ENE_SWARM_SLOW(ENE_SWARM_SEED(task));
    }

    return 1;
}

void ene_move_glide_init(Task *task, float x, float y, float z, int frames)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Evx = (x - model->tx) / frames;
    task->Evy = (y - model->ty) / frames;
    task->Evz = (z - model->tz) / frames;
}

int ene_move_glide_check(Task *task, float x, float y, float z, int frames)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if ((x - (task->Evx * 2 + model->tx)) * (x - model->tx) < 0.0f
        || (y - (task->Evy * 2 + model->ty)) * (y - model->ty) < 0.0f
        || (z - (task->Evz * 2 + model->tz)) * (z - model->tz) < 0.0f
        || (x == model->tx && y == model->ty && z == model->tz)) {
        model->tx = x;
        model->ty = y;
        model->tz = z;
        task->Evz = 0.0f;
        task->Evy = 0.0f;
        task->Evx = 0.0f;

        return 0;
    }

    return 1;
}

int ene_move_is_off_screen(Task *task)
{
    float screen_x;
    float screen_y;
    AnimeCamera *camera;
    ObjSolid *model;

    camera = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    model = (ObjSolid *)task->obj_head;
    if (math_project_to_screen(camera, model->tx, model->ty, model->tz, &screen_x, &screen_y)
        >= 0.0f) {
        if (screen_x < 0.0f || 320.0f < screen_x || screen_y < 0.0f || 240.0f < screen_y) {
            return 1;
        }

        return 0;
    }

    return 1;
}

void ene_move_turn_3d(Task *task, unsigned short step, float x, float y, float z, int snap)
{
    unsigned short angle;
    unsigned short pitch;
    unsigned short yaw;
    short turn;
    float dx;
    float dy;
    float dz;
    float ahead;
    float up;
    float side;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (x == model->tx && z == model->tz) {
        return;
    }

    dx = x - model->tx;
    dy = y - model->ty;
    dz = z - model->tz;
    pitch = (model->rx + 0x100) & ANGLE_MASK;
    yaw = (model->ry - 0x100) & ANGLE_MASK;
    ahead = trig_sin(yaw) * dx + trig_cos(yaw) * dz;
    up = trig_cos(pitch) * trig_cos(yaw) * dx - trig_sin(pitch) * dy
       - trig_cos(pitch) * trig_sin(yaw) * dz;
    side = -trig_cos(yaw) * trig_sin(pitch) * dx - trig_cos(pitch) * dy
         + trig_sin(pitch) * trig_sin(yaw) * dz;

    if (snap) {
        angle = ene_move_atan2(up, sqrtf(side * side + ahead * ahead)) & ANGLE_MASK;
        model->rx += angle;
        model->rx &= ANGLE_MASK;
        turn = ene_move_atan2(ahead, side);
        angle = (turn + 0x200) & ANGLE_MASK;
        model->ry += angle;
        model->ry &= ANGLE_MASK;
    } else {
        if (up >= 0.0) {
            model->rx += step;
        } else {
            model->rx -= step;
        }

        model->rx &= ANGLE_MASK;
        angle = ene_move_atan2(ahead, side) & ANGLE_MASK;
        if (angle >= 0x200) {
            model->ry += step;
        } else {
            model->ry -= step;
        }

        model->ry &= ANGLE_MASK;
    }
}

void ene_move_turn_3d_to_pl(Task *task, unsigned short step, int snap)
{
    ene_move_turn_3d(task, step, task->Eplayer->tx, task->Eplayer->ty, task->Eplayer->tz, snap);
}

void ene_move_set_vel(Task *task, float speed, unsigned short pitch, unsigned short yaw)
{
    task->Evx = trig_cos(pitch) * trig_sin(yaw) * speed;
    task->Evy = -trig_sin(pitch) * speed;
    task->Evz = trig_cos(pitch) * trig_cos(yaw) * speed;
}

void ene_move_forward(Task *task, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    ene_move_set_vel(task, speed, model->rx, model->ry);
}

void ene_move_steer_to_pl(Task *task, float speed, unsigned short turn)
{
    ene_move_steer_to_point(task, speed, turn, g_pl_1_sld->tx, g_pl_1_sld->tz);
}

void ene_move_steer_to_point(Task *task, float speed, unsigned short turn, float x, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    ene_util_turn_to_point(task, x, 0.0f, z, turn / 2);
    task->Evx = trig_sin(model->ry) * speed;
    task->Evz = trig_cos(model->ry) * speed;
}

int ene_move_home_in(Task *task, float speed, unsigned short turn, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (ABS(x - model->tx) < 30.0f && ABS(y - model->ty) < 30.0f && ABS(z - model->tz) < 30.0f) {
        task->Evx = 0.0f;
        task->Evy = 0.0f;
        task->Evz = 0.0f;
        return 0;
    }

    ene_move_turn_3d(task, turn, x, y, z, 0);
    ene_move_forward(task, speed);
    return 1;
}

int ene_move_home_in_on_pl(Task *task, float speed, unsigned short turn)
{
    return ene_move_home_in(task, speed, turn, task->Eplayer->tx, task->Eplayer->ty,
                            task->Eplayer->tz);
}

int ene_move_fly_to(Task *task, float speed, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (ABS(x - model->tx) < 30.0f && ABS(y - model->ty) < 30.0f && ABS(z - model->tz) < 30.0f) {
        task->Evx = 0.0f;
        task->Evy = 0.0f;
        task->Evz = 0.0f;
        return 0;
    }

    ene_move_turn_3d(task, 0, x, y, z, 1);
    ene_move_forward(task, speed);
    return 1;
}

int ene_move_fly_to_pl(Task *task, float speed)
{
    return ene_move_fly_to(task, speed, task->Eplayer->tx, task->Eplayer->ty, task->Eplayer->tz);
}
