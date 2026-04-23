/*
 * Fusion_Kernel.hpp
 * fusion kernels declarations, used in Sunway
 *
 =======================================================*/

#ifndef __FUSION_KERNEL_HPP__
#define __FUSION_KERNEL_HPP__
#include "../utils/utils.hpp"
#include "../utils/calcTime.hpp"
#include <fstream>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include "../Jit_Driver.hpp"
static unordered_map<size_t, FusionKernelPtr> Static_Fusion_Kernel_Map;
static bool Static_Fusion_Kernel_Map_inited = false;

// // Stencil算子测试样例（12个，2D与3D）
// extern void kernel_sw_11024309927636250902(void **&list, int o);
// extern void kernel_sw_11234694910369436633(void **&list, int o);
// extern void kernel_sw_13165228146000490350(void **&list, int o);
// extern void kernel_sw_13787752801772713226(void **&list, int o);
// extern void kernel_sw_14960680749554967015(void **&list, int o);
// extern void kernel_sw_17106622070092509164(void **&list, int o);
// extern void kernel_sw_2084384934046831942(void **&list, int o);
// extern void kernel_sw_4089695605558063454(void **&list, int o);
// extern void kernel_sw_4906694738975844078(void **&list, int o);
// extern void kernel_sw_5144395608452129770(void **&list, int o);
// extern void kernel_sw_5957403211722286006(void **&list, int o);
// extern void kernel_sw_6445537973773182461(void **&list, int o);

// extern void kernel_sw_10712292327300281438(void **&list, int o);
// extern void kernel_sw_12208922653790633934(void **&list, int o);
// extern void kernel_sw_12212767355619869273(void **&list, int o);
// extern void kernel_sw_12223826140193127571(void **&list, int o);
// extern void kernel_sw_12891696915082980196(void **&list, int o);
// extern void kernel_sw_1351654315795080451(void **&list, int o);
// extern void kernel_sw_1801689973333984248(void **&list, int o);
// extern void kernel_sw_18038328267084101681(void **&list, int o);
// extern void kernel_sw_4564638645995396212(void **&list, int o);
// extern void kernel_sw_6495952187057350598(void **&list, int o);
// extern void kernel_sw_7308789819381199256(void **&list, int o);
// extern void kernel_sw_7708840888693961838(void **&list, int o);

// // // 融合算子张量计算库测试样例 (自定义生成算式)
// extern void kernel_sw_10484618917739937341(void **&list, int o);
// extern void kernel_sw_10684813919188201429(void **&list, int o);
// extern void kernel_sw_10814910237974097448(void **&list, int o);
// extern void kernel_sw_11898547265621422695(void **&list, int o);
// extern void kernel_sw_12312923941396381076(void **&list, int o);
// extern void kernel_sw_13295163278675989947(void **&list, int o);
// extern void kernel_sw_16384934489947923048(void **&list, int o);
// extern void kernel_sw_436083742221223941(void **&list, int o);
// extern void kernel_sw_4743308024924413732(void **&list, int o);
// extern void kernel_sw_7842616053379957576(void **&list, int o);
// extern void kernel_sw_7942752616442578157(void **&list, int o);
// extern void kernel_sw_8777880335271097754(void **&list, int o);

// // 融合算子张量计算库测试样例 (GOMO表达式)
// extern void kernel_sw_5533158023277854198(void **&list, int o);
// extern void kernel_sw_7990205645076022716(void **&list, int o);

// GOMO融合算子
extern void kernel_sw_10018654585745270947(void **&list, int o);
extern void kernel_sw_10227889028461526473(void **&list, int o);
extern void kernel_sw_10447168533120541692(void **&list, int o);
extern void kernel_sw_10497226412570990612(void **&list, int o);
extern void kernel_sw_10653094078730851825(void **&list, int o);
extern void kernel_sw_10878038741274582305(void **&list, int o);
extern void kernel_sw_10908567227736662191(void **&list, int o);
extern void kernel_sw_11078693922887474255(void **&list, int o);
extern void kernel_sw_11180554648481108675(void **&list, int o);
extern void kernel_sw_11243618430834388333(void **&list, int o);
extern void kernel_sw_11313705801899030046(void **&list, int o);
extern void kernel_sw_11364641885718042762(void **&list, int o);
extern void kernel_sw_11544715019137345953(void **&list, int o);
extern void kernel_sw_11711072112829525569(void **&list, int o);
extern void kernel_sw_11734272273339620725(void **&list, int o);
extern void kernel_sw_11735378529907380392(void **&list, int o);
extern void kernel_sw_11785900214035726808(void **&list, int o);
extern void kernel_sw_11974978034716845838(void **&list, int o);
extern void kernel_sw_12498671133038244182(void **&list, int o);
extern void kernel_sw_12580761429086804727(void **&list, int o);
extern void kernel_sw_12880096600322512940(void **&list, int o);
extern void kernel_sw_13005850972175828160(void **&list, int o);
extern void kernel_sw_13029536952378754949(void **&list, int o);
extern void kernel_sw_13054536613402403077(void **&list, int o);
extern void kernel_sw_13095133616550115949(void **&list, int o);
extern void kernel_sw_13527600874346049264(void **&list, int o);
extern void kernel_sw_13670386984375334520(void **&list, int o);
extern void kernel_sw_13678541340789269977(void **&list, int o);
extern void kernel_sw_13767876723361870048(void **&list, int o);
extern void kernel_sw_1406632355128019739(void **&list, int o);
extern void kernel_sw_14171480367845884996(void **&list, int o);
extern void kernel_sw_14177333148799137211(void **&list, int o);
extern void kernel_sw_14516561621248944045(void **&list, int o);
extern void kernel_sw_14523175272559072737(void **&list, int o);
extern void kernel_sw_14742595204480865565(void **&list, int o);
extern void kernel_sw_14772865060589351907(void **&list, int o);
extern void kernel_sw_14841353772382616086(void **&list, int o);
extern void kernel_sw_14913372915240065947(void **&list, int o);
extern void kernel_sw_14930920824767543618(void **&list, int o);
extern void kernel_sw_149332173039792024(void **&list, int o);
extern void kernel_sw_14960680749554967015(void **&list, int o);
extern void kernel_sw_1513189204643337441(void **&list, int o);
extern void kernel_sw_15379746689016184240(void **&list, int o);
extern void kernel_sw_15773839014920920170(void **&list, int o);
extern void kernel_sw_15777227199745514466(void **&list, int o);
extern void kernel_sw_16004796625768757002(void **&list, int o);
extern void kernel_sw_16025009267156524296(void **&list, int o);
extern void kernel_sw_16474014825694923176(void **&list, int o);
extern void kernel_sw_16514618981259130990(void **&list, int o);
extern void kernel_sw_167483268786796797(void **&list, int o);
extern void kernel_sw_1711344829487799974(void **&list, int o);
extern void kernel_sw_17156898055338419057(void **&list, int o);
extern void kernel_sw_17257447492840229055(void **&list, int o);
extern void kernel_sw_17356059520636453398(void **&list, int o);
extern void kernel_sw_17506849007025892946(void **&list, int o);
extern void kernel_sw_17572185407420011884(void **&list, int o);
extern void kernel_sw_17600160524251074110(void **&list, int o);
extern void kernel_sw_17675233011309389831(void **&list, int o);
extern void kernel_sw_17876976960434219323(void **&list, int o);
extern void kernel_sw_17988520462433045664(void **&list, int o);
extern void kernel_sw_18056069231970590520(void **&list, int o);
extern void kernel_sw_18070178787332596206(void **&list, int o);
extern void kernel_sw_18092185543702176767(void **&list, int o);
extern void kernel_sw_18110621675970109649(void **&list, int o);
extern void kernel_sw_18194556031340472576(void **&list, int o);
extern void kernel_sw_2077031470031862986(void **&list, int o);
extern void kernel_sw_2403034596777470961(void **&list, int o);
extern void kernel_sw_2668086296973077183(void **&list, int o);
extern void kernel_sw_2704996265738245537(void **&list, int o);
extern void kernel_sw_2769894380674479461(void **&list, int o);
extern void kernel_sw_2895507310617246303(void **&list, int o);
extern void kernel_sw_2904305052371605897(void **&list, int o);
extern void kernel_sw_2998007382017772732(void **&list, int o);
extern void kernel_sw_3056794744720896216(void **&list, int o);
extern void kernel_sw_3118027215046091878(void **&list, int o);
extern void kernel_sw_3203235421309124674(void **&list, int o);
extern void kernel_sw_3362328253860953284(void **&list, int o);
extern void kernel_sw_3801595614667731380(void **&list, int o);
extern void kernel_sw_3904638810941265799(void **&list, int o);
extern void kernel_sw_4023198913931606276(void **&list, int o);
extern void kernel_sw_4064066695173842015(void **&list, int o);
extern void kernel_sw_4089695605558063454(void **&list, int o);
extern void kernel_sw_4181240233776583252(void **&list, int o);
extern void kernel_sw_4582267827303034181(void **&list, int o);
extern void kernel_sw_4654656141485052332(void **&list, int o);
extern void kernel_sw_5189765816641970822(void **&list, int o);
extern void kernel_sw_5251974738527917755(void **&list, int o);
extern void kernel_sw_5285627496081891117(void **&list, int o);
extern void kernel_sw_5305202362360132607(void **&list, int o);
extern void kernel_sw_533893640144992498(void **&list, int o);
extern void kernel_sw_5341804159594033185(void **&list, int o);
extern void kernel_sw_5354701768032446803(void **&list, int o);
extern void kernel_sw_5425075240490291438(void **&list, int o);
extern void kernel_sw_5579468312897313468(void **&list, int o);
extern void kernel_sw_5613771957553797452(void **&list, int o);
extern void kernel_sw_561946464185660303(void **&list, int o);
extern void kernel_sw_5742318362719794899(void **&list, int o);
extern void kernel_sw_6065031066545417016(void **&list, int o);
extern void kernel_sw_6151473719594853315(void **&list, int o);
extern void kernel_sw_6269904581008346741(void **&list, int o);
extern void kernel_sw_6495952187057350598(void **&list, int o);
extern void kernel_sw_6678857161791714567(void **&list, int o);
extern void kernel_sw_669428828628634244(void **&list, int o);
extern void kernel_sw_677570178439262390(void **&list, int o);
extern void kernel_sw_7004053664364030334(void **&list, int o);
extern void kernel_sw_7308789819381199256(void **&list, int o);
extern void kernel_sw_7338183325372557907(void **&list, int o);
extern void kernel_sw_7666798020544911213(void **&list, int o);
extern void kernel_sw_7756675061965279120(void **&list, int o);
extern void kernel_sw_7809988743068049318(void **&list, int o);
extern void kernel_sw_8054816732667103883(void **&list, int o);
extern void kernel_sw_8383241828137858514(void **&list, int o);
extern void kernel_sw_8607595517187487955(void **&list, int o);
extern void kernel_sw_8976449558737060572(void **&list, int o);
extern void kernel_sw_928901692857333394(void **&list, int o);
extern void kernel_sw_940921560178879518(void **&list, int o);
extern void kernel_sw_9476223794341086031(void **&list, int o);
extern void kernel_sw_9828195426201177678(void **&list, int o);
extern void kernel_sw_9870073709680686895(void **&list, int o);
extern void kernel_sw_9872960228072659106(void **&list, int o);

void init_Static_Fusion_Kernel_Map()
{

  Static_Fusion_Kernel_Map_inited = true;

  // // Stencil算子测试样例（12个，2D与3D）
  // Static_Fusion_Kernel_Map[11024309927636250902] = kernel_sw_11024309927636250902;
  // Static_Fusion_Kernel_Map[11234694910369436633] = kernel_sw_11234694910369436633;
  // Static_Fusion_Kernel_Map[13165228146000490350] = kernel_sw_13165228146000490350;
  // Static_Fusion_Kernel_Map[13787752801772713226] = kernel_sw_13787752801772713226;
  // Static_Fusion_Kernel_Map[14960680749554967015] = kernel_sw_14960680749554967015;
  // Static_Fusion_Kernel_Map[17106622070092509164] = kernel_sw_17106622070092509164;
  // Static_Fusion_Kernel_Map[2084384934046831942] = kernel_sw_2084384934046831942;
  // Static_Fusion_Kernel_Map[4089695605558063454] = kernel_sw_4089695605558063454;
  // Static_Fusion_Kernel_Map[4906694738975844078] = kernel_sw_4906694738975844078;
  // Static_Fusion_Kernel_Map[5144395608452129770] = kernel_sw_5144395608452129770;
  // Static_Fusion_Kernel_Map[5957403211722286006] = kernel_sw_5957403211722286006;
  // Static_Fusion_Kernel_Map[6445537973773182461] = kernel_sw_6445537973773182461;

  // Static_Fusion_Kernel_Map[10712292327300281438] = kernel_sw_10712292327300281438;
  // Static_Fusion_Kernel_Map[12208922653790633934] = kernel_sw_12208922653790633934;
  // Static_Fusion_Kernel_Map[12212767355619869273] = kernel_sw_12212767355619869273;
  // Static_Fusion_Kernel_Map[12223826140193127571] = kernel_sw_12223826140193127571;
  // Static_Fusion_Kernel_Map[12891696915082980196] = kernel_sw_12891696915082980196;
  // Static_Fusion_Kernel_Map[1351654315795080451] = kernel_sw_1351654315795080451;
  // Static_Fusion_Kernel_Map[1801689973333984248] = kernel_sw_1801689973333984248;
  // Static_Fusion_Kernel_Map[18038328267084101681] = kernel_sw_18038328267084101681;
  // Static_Fusion_Kernel_Map[4564638645995396212] = kernel_sw_4564638645995396212;
  // Static_Fusion_Kernel_Map[6495952187057350598] = kernel_sw_6495952187057350598;
  // Static_Fusion_Kernel_Map[7308789819381199256] = kernel_sw_7308789819381199256;
  // Static_Fusion_Kernel_Map[7708840888693961838] = kernel_sw_7708840888693961838;

  // // // 融合算子张量计算库测试样例 (自定义生成算式)
  // Static_Fusion_Kernel_Map[10484618917739937341] = kernel_sw_10484618917739937341;
  // Static_Fusion_Kernel_Map[10684813919188201429] = kernel_sw_10684813919188201429;
  // Static_Fusion_Kernel_Map[10814910237974097448] = kernel_sw_10814910237974097448;
  // Static_Fusion_Kernel_Map[11898547265621422695] = kernel_sw_11898547265621422695;
  // Static_Fusion_Kernel_Map[12312923941396381076] = kernel_sw_12312923941396381076;
  // Static_Fusion_Kernel_Map[13295163278675989947] = kernel_sw_13295163278675989947;
  // Static_Fusion_Kernel_Map[16384934489947923048] = kernel_sw_16384934489947923048;
  // Static_Fusion_Kernel_Map[436083742221223941] = kernel_sw_436083742221223941;
  // Static_Fusion_Kernel_Map[4743308024924413732] = kernel_sw_4743308024924413732;
  // Static_Fusion_Kernel_Map[7842616053379957576] = kernel_sw_7842616053379957576;
  // Static_Fusion_Kernel_Map[7942752616442578157] = kernel_sw_7942752616442578157;
  // Static_Fusion_Kernel_Map[8777880335271097754] = kernel_sw_8777880335271097754;

  // // 融合算子张量计算库测试样例 (GOMO表达式)
  // Static_Fusion_Kernel_Map[5533158023277854198] = kernel_sw_5533158023277854198;
  // Static_Fusion_Kernel_Map[7990205645076022716] = kernel_sw_7990205645076022716;

  // GOMO融合算子
  Static_Fusion_Kernel_Map[10018654585745270947] = kernel_sw_10018654585745270947;
  Static_Fusion_Kernel_Map[10227889028461526473] = kernel_sw_10227889028461526473;
  Static_Fusion_Kernel_Map[10447168533120541692] = kernel_sw_10447168533120541692;
  Static_Fusion_Kernel_Map[10497226412570990612] = kernel_sw_10497226412570990612;
  Static_Fusion_Kernel_Map[10653094078730851825] = kernel_sw_10653094078730851825;
  Static_Fusion_Kernel_Map[10878038741274582305] = kernel_sw_10878038741274582305;
  Static_Fusion_Kernel_Map[10908567227736662191] = kernel_sw_10908567227736662191;
  Static_Fusion_Kernel_Map[11078693922887474255] = kernel_sw_11078693922887474255;
  Static_Fusion_Kernel_Map[11180554648481108675] = kernel_sw_11180554648481108675;
  Static_Fusion_Kernel_Map[11243618430834388333] = kernel_sw_11243618430834388333;
  Static_Fusion_Kernel_Map[11313705801899030046] = kernel_sw_11313705801899030046;
  Static_Fusion_Kernel_Map[11364641885718042762] = kernel_sw_11364641885718042762;
  Static_Fusion_Kernel_Map[11544715019137345953] = kernel_sw_11544715019137345953;
  Static_Fusion_Kernel_Map[11711072112829525569] = kernel_sw_11711072112829525569;
  Static_Fusion_Kernel_Map[11734272273339620725] = kernel_sw_11734272273339620725;
  Static_Fusion_Kernel_Map[11735378529907380392] = kernel_sw_11735378529907380392;
  Static_Fusion_Kernel_Map[11785900214035726808] = kernel_sw_11785900214035726808;
  Static_Fusion_Kernel_Map[11974978034716845838] = kernel_sw_11974978034716845838;
  Static_Fusion_Kernel_Map[12498671133038244182] = kernel_sw_12498671133038244182;
  Static_Fusion_Kernel_Map[12580761429086804727] = kernel_sw_12580761429086804727;
  Static_Fusion_Kernel_Map[12880096600322512940] = kernel_sw_12880096600322512940;
  Static_Fusion_Kernel_Map[13005850972175828160] = kernel_sw_13005850972175828160;
  Static_Fusion_Kernel_Map[13029536952378754949] = kernel_sw_13029536952378754949;
  Static_Fusion_Kernel_Map[13054536613402403077] = kernel_sw_13054536613402403077;
  Static_Fusion_Kernel_Map[13095133616550115949] = kernel_sw_13095133616550115949;
  Static_Fusion_Kernel_Map[13527600874346049264] = kernel_sw_13527600874346049264;
  Static_Fusion_Kernel_Map[13670386984375334520] = kernel_sw_13670386984375334520;
  Static_Fusion_Kernel_Map[13678541340789269977] = kernel_sw_13678541340789269977;
  Static_Fusion_Kernel_Map[13767876723361870048] = kernel_sw_13767876723361870048;
  Static_Fusion_Kernel_Map[1406632355128019739] = kernel_sw_1406632355128019739;
  Static_Fusion_Kernel_Map[14171480367845884996] = kernel_sw_14171480367845884996;
  Static_Fusion_Kernel_Map[14177333148799137211] = kernel_sw_14177333148799137211;
  Static_Fusion_Kernel_Map[14516561621248944045] = kernel_sw_14516561621248944045;
  Static_Fusion_Kernel_Map[14523175272559072737] = kernel_sw_14523175272559072737;
  Static_Fusion_Kernel_Map[14742595204480865565] = kernel_sw_14742595204480865565;
  Static_Fusion_Kernel_Map[14772865060589351907] = kernel_sw_14772865060589351907;
  Static_Fusion_Kernel_Map[14841353772382616086] = kernel_sw_14841353772382616086;
  Static_Fusion_Kernel_Map[14913372915240065947] = kernel_sw_14913372915240065947;
  Static_Fusion_Kernel_Map[14930920824767543618] = kernel_sw_14930920824767543618;
  Static_Fusion_Kernel_Map[149332173039792024] = kernel_sw_149332173039792024;
  Static_Fusion_Kernel_Map[14960680749554967015] = kernel_sw_14960680749554967015;
  Static_Fusion_Kernel_Map[1513189204643337441] = kernel_sw_1513189204643337441;
  Static_Fusion_Kernel_Map[15379746689016184240] = kernel_sw_15379746689016184240;
  Static_Fusion_Kernel_Map[15773839014920920170] = kernel_sw_15773839014920920170;
  Static_Fusion_Kernel_Map[15777227199745514466] = kernel_sw_15777227199745514466;
  Static_Fusion_Kernel_Map[16004796625768757002] = kernel_sw_16004796625768757002;
  Static_Fusion_Kernel_Map[16025009267156524296] = kernel_sw_16025009267156524296;
  Static_Fusion_Kernel_Map[16474014825694923176] = kernel_sw_16474014825694923176;
  Static_Fusion_Kernel_Map[16514618981259130990] = kernel_sw_16514618981259130990;
  Static_Fusion_Kernel_Map[167483268786796797] = kernel_sw_167483268786796797;
  Static_Fusion_Kernel_Map[1711344829487799974] = kernel_sw_1711344829487799974;
  Static_Fusion_Kernel_Map[17156898055338419057] = kernel_sw_17156898055338419057;
  Static_Fusion_Kernel_Map[17257447492840229055] = kernel_sw_17257447492840229055;
  Static_Fusion_Kernel_Map[17356059520636453398] = kernel_sw_17356059520636453398;
  Static_Fusion_Kernel_Map[17506849007025892946] = kernel_sw_17506849007025892946;
  Static_Fusion_Kernel_Map[17572185407420011884] = kernel_sw_17572185407420011884;
  Static_Fusion_Kernel_Map[17600160524251074110] = kernel_sw_17600160524251074110;
  Static_Fusion_Kernel_Map[17675233011309389831] = kernel_sw_17675233011309389831;
  Static_Fusion_Kernel_Map[17876976960434219323] = kernel_sw_17876976960434219323;
  Static_Fusion_Kernel_Map[17988520462433045664] = kernel_sw_17988520462433045664;
  Static_Fusion_Kernel_Map[18056069231970590520] = kernel_sw_18056069231970590520;
  Static_Fusion_Kernel_Map[18070178787332596206] = kernel_sw_18070178787332596206;
  Static_Fusion_Kernel_Map[18092185543702176767] = kernel_sw_18092185543702176767;
  Static_Fusion_Kernel_Map[18110621675970109649] = kernel_sw_18110621675970109649;
  Static_Fusion_Kernel_Map[18194556031340472576] = kernel_sw_18194556031340472576;
  Static_Fusion_Kernel_Map[2077031470031862986] = kernel_sw_2077031470031862986;
  Static_Fusion_Kernel_Map[2403034596777470961] = kernel_sw_2403034596777470961;
  Static_Fusion_Kernel_Map[2668086296973077183] = kernel_sw_2668086296973077183;
  Static_Fusion_Kernel_Map[2704996265738245537] = kernel_sw_2704996265738245537;
  Static_Fusion_Kernel_Map[2769894380674479461] = kernel_sw_2769894380674479461;
  Static_Fusion_Kernel_Map[2895507310617246303] = kernel_sw_2895507310617246303;
  Static_Fusion_Kernel_Map[2904305052371605897] = kernel_sw_2904305052371605897;
  Static_Fusion_Kernel_Map[2998007382017772732] = kernel_sw_2998007382017772732;
  Static_Fusion_Kernel_Map[3056794744720896216] = kernel_sw_3056794744720896216;
  Static_Fusion_Kernel_Map[3118027215046091878] = kernel_sw_3118027215046091878;
  Static_Fusion_Kernel_Map[3203235421309124674] = kernel_sw_3203235421309124674;
  Static_Fusion_Kernel_Map[3362328253860953284] = kernel_sw_3362328253860953284;
  Static_Fusion_Kernel_Map[3801595614667731380] = kernel_sw_3801595614667731380;
  Static_Fusion_Kernel_Map[3904638810941265799] = kernel_sw_3904638810941265799;
  Static_Fusion_Kernel_Map[4023198913931606276] = kernel_sw_4023198913931606276;
  Static_Fusion_Kernel_Map[4064066695173842015] = kernel_sw_4064066695173842015;
  Static_Fusion_Kernel_Map[4089695605558063454] = kernel_sw_4089695605558063454;
  Static_Fusion_Kernel_Map[4181240233776583252] = kernel_sw_4181240233776583252;
  Static_Fusion_Kernel_Map[4582267827303034181] = kernel_sw_4582267827303034181;
  Static_Fusion_Kernel_Map[4654656141485052332] = kernel_sw_4654656141485052332;
  Static_Fusion_Kernel_Map[5189765816641970822] = kernel_sw_5189765816641970822;
  Static_Fusion_Kernel_Map[5251974738527917755] = kernel_sw_5251974738527917755;
  Static_Fusion_Kernel_Map[5285627496081891117] = kernel_sw_5285627496081891117;
  Static_Fusion_Kernel_Map[5305202362360132607] = kernel_sw_5305202362360132607;
  Static_Fusion_Kernel_Map[533893640144992498] = kernel_sw_533893640144992498;
  Static_Fusion_Kernel_Map[5341804159594033185] = kernel_sw_5341804159594033185;
  Static_Fusion_Kernel_Map[5354701768032446803] = kernel_sw_5354701768032446803;
  Static_Fusion_Kernel_Map[5425075240490291438] = kernel_sw_5425075240490291438;
  Static_Fusion_Kernel_Map[5579468312897313468] = kernel_sw_5579468312897313468;
  Static_Fusion_Kernel_Map[5613771957553797452] = kernel_sw_5613771957553797452;
  Static_Fusion_Kernel_Map[561946464185660303] = kernel_sw_561946464185660303;
  Static_Fusion_Kernel_Map[5742318362719794899] = kernel_sw_5742318362719794899;
  Static_Fusion_Kernel_Map[6065031066545417016] = kernel_sw_6065031066545417016;
  Static_Fusion_Kernel_Map[6151473719594853315] = kernel_sw_6151473719594853315;
  Static_Fusion_Kernel_Map[6269904581008346741] = kernel_sw_6269904581008346741;
  Static_Fusion_Kernel_Map[6495952187057350598] = kernel_sw_6495952187057350598;
  Static_Fusion_Kernel_Map[6678857161791714567] = kernel_sw_6678857161791714567;
  Static_Fusion_Kernel_Map[669428828628634244] = kernel_sw_669428828628634244;
  Static_Fusion_Kernel_Map[677570178439262390] = kernel_sw_677570178439262390;
  Static_Fusion_Kernel_Map[7004053664364030334] = kernel_sw_7004053664364030334;
  Static_Fusion_Kernel_Map[7308789819381199256] = kernel_sw_7308789819381199256;
  Static_Fusion_Kernel_Map[7338183325372557907] = kernel_sw_7338183325372557907;
  Static_Fusion_Kernel_Map[7666798020544911213] = kernel_sw_7666798020544911213;
  Static_Fusion_Kernel_Map[7756675061965279120] = kernel_sw_7756675061965279120;
  Static_Fusion_Kernel_Map[7809988743068049318] = kernel_sw_7809988743068049318;
  Static_Fusion_Kernel_Map[8054816732667103883] = kernel_sw_8054816732667103883;
  Static_Fusion_Kernel_Map[8383241828137858514] = kernel_sw_8383241828137858514;
  Static_Fusion_Kernel_Map[8607595517187487955] = kernel_sw_8607595517187487955;
  Static_Fusion_Kernel_Map[8976449558737060572] = kernel_sw_8976449558737060572;
  Static_Fusion_Kernel_Map[928901692857333394] = kernel_sw_928901692857333394;
  Static_Fusion_Kernel_Map[940921560178879518] = kernel_sw_940921560178879518;
  Static_Fusion_Kernel_Map[9476223794341086031] = kernel_sw_9476223794341086031;
  Static_Fusion_Kernel_Map[9828195426201177678] = kernel_sw_9828195426201177678;
  Static_Fusion_Kernel_Map[9870073709680686895] = kernel_sw_9870073709680686895;
  Static_Fusion_Kernel_Map[9872960228072659106] = kernel_sw_9872960228072659106;
}

FusionKernelPtr Find_Static_Fusion_Kernel(size_t s)
{
  if (!Static_Fusion_Kernel_Map_inited)
    init_Static_Fusion_Kernel_Map();

  unordered_map<size_t, FusionKernelPtr>::const_iterator got = Static_Fusion_Kernel_Map.find(s);

  if (got == Static_Fusion_Kernel_Map.end())
  {
    //  cout<<s<<"no"<<endl;
    return NULL;
  }
  else
  {
    return got->second;
  }
}

#endif
