// made by gen.mjs from the game. Do not edit
#pragma once
// cards. C_0 is no card
enum{C_0=0,C_grapple,C_ice,C_portal,C_bike,C_car,C_truck,C_heli,C_rifle,C_sniper,C_scatter,C_flame,C_launcher,C_saw,C_far,C_semi,C_trick,C_rail,C_rico,C_slug,C_flak,C_auto,C_breach,C_recoil,C_dragon,C_strike,C_emp,C_mines,C_grav,C_meteor,C_nova,C_pow,C_hp,C_crit,C_cd,C_scope,C_burn,C_turret,C_trail,C_ram,C_pulse,C_mag,C_pit,C_runner,C_brute,C_flyer,C_hunter,C_cable,C_gyank,C_iboom,C_pboost,C_tough,C_sharp,C_learner,C_gears,C_nitro,C_patch,C_steal,C_guard,C_stunt,C_kami,C_moon,C_siege,C_tesla,C_quake,C_jugger,C_berserk,C_phoenix,C_walkers,C_over,C_arc,C_fork,C_melt,C_siphon,C_lockdn,C_aircool,C_whiteh,C_ball,C_piled,C_spind,C_superb,C_thick,C_scrap,C_disc,C_guided,C_bite,C_juggle,C_orbit,C_halt,C_tnt,C_hover,C_sidew,C_ghosts,C_layer,C_hang,C_press,C_mech,C_sprung,C_magma,C_highgr,C_brace,C_kanga,C_spin,C_tracer,C_driveby,C_adren,C_hard,C_blastr,C_fball,C_blue,C_after,C_backb,C_napalm,C_pyre,C_direct,C_airst,C_rjump,C_prox,C_bouncer,C_barrage,C_showoff,C_jink,C_rocketb,C_escape,C_buzz,C_drift,C_gunner,C_wedge,C_shockb,C_topg,C_fort,C_plow,C_react,C_depot,C_train,C_bay,C_gship,C_gust,C_flares,C_diveb,C_sticky,C_hair,C_field,C_weight,C_batter,C_fence,C_domino,C_swarm,C_laser,C_wolf,C_javelin,C_sleeper,C_battery,C_skyh,C_acrobat,C_ignite,C_broad,C_airraid,C_siegem,C_driveb,C_thunder,C_keg,C_draw,C_pinball,C_storm,C_above,C_wrecker,C_ghostr,C_army,C_N};
enum{CT_mv=0,CT_veh,CT_gun,CT_wa,CT_va,CT_sp,CT_kit,CT_aug,CT_co,CT_N};
enum{V_bike=0,V_car,V_truck,V_heli,V_ball,V_hover,V_mech,V_N};
enum{W_rifle=0,W_sniper,W_scatter,W_flame,W_launcher,W_arc,W_disc,W_sticky,W_swarm,W_N};
enum{U_runner=0,U_brute,U_flyer,U_hunter,U_boss,U_beast,U_gunner,U_drone,U_titan,U_N};
enum{KD_none=0,KD_bullet,KD_shell,KD_ap,KD_gun,KD_boom,KD_ram,KD_N};
enum{SF_asphalt=0,SF_dirt,SF_trail,SF_grass,SF_N};
// what the page shows and plays
enum{E_none=0,E_arclock,E_arcok,E_arcout,E_arcup,E_bang,E_board,E_boom,E_bowl,E_burn,E_burst,E_cast,E_charge,E_clang,E_coreLost,E_crack,E_crash,E_dash,E_dbounce,E_dcatch,E_dcut,E_dealt,E_deny,E_dgrind,E_dlost,E_dropped,E_dskim,E_dthrow,E_dturn,E_enter,E_fizz,E_flame,E_flares,E_fling,E_flip,E_frost,E_grab,E_hbomb,E_hit,E_hkick,E_hook,E_hop,E_hopp,E_horn,E_hpress,E_kill,E_land,E_level,E_mine,E_mleap,E_msg,E_ouch,E_phoenix,E_plop,E_pop,E_portal,E_puff,E_pulse,E_punch,E_raid,E_ram,E_roar,E_scored,E_sgnew,E_sgpop,E_shot,E_slam,E_smash,E_spiked,E_stomp,E_stuck,E_swgo,E_swhit,E_swing,E_swlock,E_swmiss,E_swout,E_thud,E_thump,E_took,E_trick,E_tshot,E_unhook,E_warp,E_wire,E_xp,E_zap,E_N};
typedef struct{u8 t,q,r,m,mt,nb,st,kd,no[4],nn,n[3];u16 need[3][48];const char*id;}CardT;
extern const CardT CD[C_N];
#ifdef GEN
const CardT CD[C_N]={{0},
 {CT_mv,0,0,1,0,0,0,100,{0},0,{0},{{0}},"grapple"},
 {CT_mv,0,0,1,0,0,0,101,{0},0,{0},{{0}},"ice"},
 {CT_mv,0,0,1,0,0,0,102,{0},0,{0},{{0}},"portal"},
 {CT_veh,0,0,1,0,0,0,103,{0},0,{0},{{0}},"bike"},
 {CT_veh,0,0,1,0,0,0,104,{0},0,{0},{{0}},"car"},
 {CT_veh,0,0,1,0,0,0,105,{0},0,{0},{{0}},"truck"},
 {CT_veh,0,0,1,0,0,0,106,{0},0,{0},{{0}},"heli"},
 {CT_gun,0,0,1,0,0,0,1,{0},0,{0},{{0}},"rifle"},
 {CT_gun,0,0,1,0,0,0,1,{0},0,{0},{{0}},"sniper"},
 {CT_gun,0,0,1,0,0,0,1,{0},0,{0},{{0}},"scatter"},
 {CT_gun,0,0,1,0,0,0,1,{0},0,{0},{{0}},"flame"},
 {CT_gun,0,0,1,0,0,0,1,{0},0,{0},{{0}},"launcher"},
 {CT_wa,W_sniper,0,1,0,0,0,82,{0},0,{0},{{0}},"saw"},
 {CT_wa,W_sniper,0,1,0,0,0,82,{0},0,{0},{{0}},"far"},
 {CT_wa,W_sniper,0,1,0,0,0,89,{0},0,{0},{{0}},"semi"},
 {CT_wa,W_sniper,0,1,0,0,0,82,{7},0,{0},{{0}},"trick"},
 {CT_wa,W_sniper,0,1,1,0,0,67,{0},0,{0},{{0}},"rail"},
 {CT_wa,W_sniper,0,1,1,0,0,67,{0},0,{0},{{0}},"rico"},
 {CT_wa,W_scatter,0,1,0,0,0,82,{0},0,{0},{{0}},"slug"},
 {CT_wa,W_scatter,0,1,1,0,0,79,{0},0,{0},{{0}},"flak"},
 {CT_wa,W_scatter,0,1,0,0,0,89,{0},0,{0},{{0}},"auto"},
 {CT_wa,W_scatter,0,1,0,0,0,80,{0},0,{0},{{0}},"breach"},
 {CT_wa,W_scatter,0,1,0,1,0,82,{0},0,{0},{{0}},"recoil"},
 {CT_wa,W_scatter,0,1,1,0,0,79,{0},0,{0},{{0}},"dragon"},
 {CT_sp,0,0,1,0,0,0,124,{0},0,{0},{{0}},"strike"},
 {CT_sp,0,0,1,0,0,0,125,{0},0,{0},{{0}},"emp"},
 {CT_sp,0,0,1,0,0,0,126,{0},0,{0},{{0}},"mines"},
 {CT_sp,0,0,1,0,0,0,127,{0},0,{0},{{0}},"grav"},
 {CT_sp,0,0,1,0,0,0,128,{0},0,{0},{{0}},"meteor"},
 {CT_sp,0,0,1,0,0,0,129,{0},0,{0},{{0}},"nova"},
 {CT_kit,0,0,5,0,0,1,1,{0},0,{0},{{0}},"pow"},
 {CT_kit,0,0,5,0,0,1,2,{0},0,{0},{{0}},"hp"},
 {CT_kit,0,0,4,0,0,1,1,{0},0,{0},{{0}},"crit"},
 {CT_kit,0,0,4,0,0,1,3,{0},0,{0},{{0}},"cd"},
 {CT_kit,C_sniper,0,3,0,0,0,1,{0},0,{0},{{0}},"scope"},
 {CT_kit,0,0,3,0,0,0,1,{0},0,{0},{{0}},"burn"},
 {CT_kit,0,0,2,0,0,0,1,{0},0,{0},{{0}},"turret"},
 {CT_kit,0,0,3,0,0,0,1,{7},0,{0},{{0}},"trail"},
 {CT_kit,0,0,3,0,0,0,1,{0},0,{0},{{0}},"ram"},
 {CT_kit,0,0,3,0,0,0,1,{0},0,{0},{{0}},"pulse"},
 {CT_kit,C_portal,0,3,0,0,0,3,{0},0,{0},{{0}},"mag"},
 {CT_kit,0,0,99,0,0,0,141,{0},0,{0},{{0}},"pit"},
 {CT_kit,0,0,5,0,0,0,4,{0},0,{0},{{0}},"runner"},
 {CT_kit,0,0,5,0,0,0,4,{0},0,{0},{{0}},"brute"},
 {CT_kit,0,0,5,0,0,0,4,{0},0,{0},{{0}},"flyer"},
 {CT_kit,0,0,5,0,0,0,4,{0},0,{0},{{0}},"hunter"},
 {CT_kit,C_grapple,0,3,0,0,0,3,{0},0,{0},{{0}},"cable"},
 {CT_kit,C_grapple,0,2,0,0,0,1,{0},0,{0},{{0}},"gyank"},
 {CT_kit,C_ice,0,2,0,0,0,1,{0},0,{0},{{0}},"iboom"},
 {CT_kit,C_portal,0,2,0,0,0,1,{0},0,{0},{{0}},"pboost"},
 {CT_aug,0,0,9,0,0,0,2,{0},0,{0},{{0}},"tough"},
 {CT_aug,0,0,9,0,0,0,1,{0},0,{0},{{0}},"sharp"},
 {CT_aug,0,0,9,0,0,0,3,{0},0,{0},{{0}},"learner"},
 {CT_aug,0,0,3,0,0,0,3,{0},0,{0},{{0}},"gears"},
 {CT_aug,0,0,3,0,0,0,3,{7},0,{0},{{0}},"nitro"},
 {CT_aug,0,0,5,0,0,0,2,{0},0,{0},{{0}},"patch"},
 {CT_aug,0,1,4,0,0,0,2,{0},0,{0},{{0}},"steal"},
 {CT_aug,0,1,2,0,0,0,2,{0},0,{0},{{0}},"guard"},
 {CT_aug,0,1,2,0,0,0,3,{7,77,96},0,{0},{{0}},"stunt"},
 {CT_aug,0,1,2,0,0,0,1,{0},0,{0},{{0}},"kami"},
 {CT_aug,0,1,1,0,0,0,3,{7},0,{0},{{0}},"moon"},
 {CT_aug,0,1,4,0,0,0,1,{0},0,{0},{{0}},"siege"},
 {CT_aug,0,2,3,0,0,0,1,{0},0,{0},{{0}},"tesla"},
 {CT_aug,0,2,2,0,0,0,1,{7},0,{0},{{0}},"quake"},
 {CT_aug,0,2,3,0,0,0,2,{0},0,{0},{{0}},"jugger"},
 {CT_aug,0,2,3,0,0,0,1,{0},0,{0},{{0}},"berserk"},
 {CT_aug,0,2,1,0,0,0,2,{0},0,{0},{{0}},"phoenix"},
 {CT_aug,0,2,9,0,0,0,4,{0},0,{0},{{0}},"walkers"},
 {CT_aug,0,2,2,0,0,0,3,{0},0,{0},{{0}},"over"},
 {CT_gun,0,0,1,0,0,0,1,{0},0,{0},{{0}},"arc"},
 {CT_wa,W_arc,0,1,1,0,0,67,{0},0,{0},{{0}},"fork"},
 {CT_wa,W_arc,0,1,1,0,0,79,{0},0,{0},{{0}},"melt"},
 {CT_wa,W_arc,0,1,0,0,0,67,{0},0,{0},{{0}},"siphon"},
 {CT_wa,W_arc,0,1,0,0,0,80,{0},0,{0},{{0}},"lockdn"},
 {CT_wa,W_arc,0,1,0,0,0,66,{0},0,{0},{{0}},"aircool"},
 {CT_wa,W_arc,0,1,0,0,0,79,{0},0,{0},{{0}},"whiteh"},
 {CT_veh,0,0,1,0,0,0,176,{0},0,{0},{{0}},"ball"},
 {CT_va,V_ball,0,1,0,0,0,80,{0},0,{0},{{0}},"piled"},
 {CT_va,V_ball,0,1,0,0,0,89,{0},0,{0},{{0}},"spind"},
 {CT_va,V_ball,0,1,1,0,0,79,{0},0,{0},{{0}},"superb"},
 {CT_va,V_ball,0,1,0,0,0,66,{0},0,{0},{{0}},"thick"},
 {CT_va,V_ball,0,1,1,0,0,80,{0},0,{0},{{0}},"scrap"},
 {CT_gun,0,0,1,0,0,0,1,{0},0,{0},{{0}},"disc"},
 {CT_wa,W_disc,0,1,0,0,0,80,{0},0,{0},{{0}},"guided"},
 {CT_wa,W_disc,0,1,0,0,0,80,{0},0,{0},{{0}},"bite"},
 {CT_wa,W_disc,0,1,0,0,0,80,{0},0,{0},{{0}},"juggle"},
 {CT_wa,W_disc,0,1,0,0,0,80,{0},0,{0},{{0}},"orbit"},
 {CT_wa,W_disc,0,1,1,0,0,80,{0},0,{0},{{0}},"halt"},
 {CT_wa,W_disc,0,1,1,0,0,79,{0},0,{0},{{0}},"tnt"},
 {CT_veh,0,0,1,0,0,0,189,{0},0,{0},{{0}},"hover"},
 {CT_va,V_hover,0,1,0,0,0,82,{0},0,{0},{{0}},"sidew"},
 {CT_va,V_hover,0,1,0,0,0,66,{0},0,{0},{{0}},"ghosts"},
 {CT_va,V_hover,0,1,1,0,0,79,{0},0,{0},{{0}},"layer"},
 {CT_va,V_hover,0,1,0,0,0,82,{0},0,{0},{{0}},"hang"},
 {CT_va,V_hover,0,1,1,0,0,79,{0},0,{0},{{0}},"press"},
 {CT_veh,0,0,1,0,0,0,195,{0},0,{0},{{0}},"mech"},
 {CT_va,V_mech,0,1,0,0,0,89,{0},0,{0},{{0}},"sprung"},
 {CT_va,V_mech,0,1,1,0,0,79,{0},0,{0},{{0}},"magma"},
 {CT_va,V_mech,0,1,0,0,0,82,{0},0,{0},{{0}},"highgr"},
 {CT_va,V_mech,0,1,0,0,0,66,{0},0,{0},{{0}},"brace"},
 {CT_va,V_mech,0,1,0,0,0,89,{0},0,{0},{{0}},"kanga"},
 {CT_wa,W_rifle,0,1,0,0,0,89,{0},0,{0},{{0}},"spin"},
 {CT_wa,W_rifle,0,1,0,0,0,82,{0},0,{0},{{0}},"tracer"},
 {CT_wa,W_rifle,0,1,0,0,0,82,{0},0,{0},{{0}},"driveby"},
 {CT_wa,W_rifle,0,1,0,0,0,71,{0},0,{0},{{0}},"adren"},
 {CT_wa,W_rifle,0,1,1,0,0,67,{0},0,{0},{{0}},"hard"},
 {CT_wa,W_rifle,0,1,1,0,0,79,{0},0,{0},{{0}},"blastr"},
 {CT_wa,W_flame,0,1,0,0,0,79,{0},0,{0},{{0}},"fball"},
 {CT_wa,W_flame,0,1,0,0,0,66,{0},0,{0},{{0}},"blue"},
 {CT_wa,W_flame,0,1,0,1,0,79,{0},0,{0},{{0}},"after"},
 {CT_wa,W_flame,0,1,0,0,0,82,{0},0,{0},{{0}},"backb"},
 {CT_wa,W_flame,0,1,1,0,0,79,{0},0,{0},{{0}},"napalm"},
 {CT_wa,W_flame,0,1,1,0,0,79,{0},0,{0},{{0}},"pyre"},
 {CT_wa,W_launcher,0,1,0,0,0,82,{0},0,{0},{{0}},"direct"},
 {CT_wa,W_launcher,0,1,0,0,0,89,{7},0,{0},{{0}},"airst"},
 {CT_wa,W_launcher,0,1,0,0,0,79,{0},0,{0},{{0}},"rjump"},
 {CT_wa,W_launcher,0,1,0,0,0,79,{0},0,{0},{{0}},"prox"},
 {CT_wa,W_launcher,0,1,1,0,0,79,{0},0,{0},{{0}},"bouncer"},
 {CT_wa,W_launcher,0,1,1,0,0,79,{0},0,{0},{{0}},"barrage"},
 {CT_va,V_bike,0,1,0,0,0,82,{0},0,{0},{{0}},"showoff"},
 {CT_va,V_bike,0,1,0,0,0,66,{0},0,{0},{{0}},"jink"},
 {CT_va,V_bike,0,1,0,0,0,79,{0},0,{0},{{0}},"rocketb"},
 {CT_va,V_bike,0,1,0,0,0,66,{0},0,{0},{{0}},"escape"},
 {CT_va,V_bike,0,1,1,0,0,80,{0},0,{0},{{0}},"buzz"},
 {CT_va,V_car,0,1,0,0,0,82,{0},0,{0},{{0}},"drift"},
 {CT_va,V_car,0,1,1,0,0,82,{0},0,{0},{{0}},"gunner"},
 {CT_va,V_car,0,1,0,0,0,80,{0},0,{0},{{0}},"wedge"},
 {CT_va,V_car,0,1,1,0,0,67,{0},0,{0},{{0}},"shockb"},
 {CT_va,V_car,0,1,0,0,0,89,{0},0,{0},{{0}},"topg"},
 {CT_va,V_truck,0,1,0,0,0,66,{0},0,{0},{{0}},"fort"},
 {CT_va,V_truck,0,1,1,0,0,79,{0},0,{0},{{0}},"plow"},
 {CT_va,V_truck,0,1,1,0,0,66,{0},0,{0},{{0}},"react"},
 {CT_va,V_truck,0,1,0,0,0,71,{0},0,{0},{{0}},"depot"},
 {CT_va,V_truck,0,1,0,0,0,89,{0},0,{0},{{0}},"train"},
 {CT_va,V_heli,0,1,1,0,0,79,{0},0,{0},{{0}},"bay"},
 {CT_va,V_heli,0,1,0,0,0,82,{0},0,{0},{{0}},"gship"},
 {CT_va,V_heli,0,1,1,0,0,80,{0},0,{0},{{0}},"gust"},
 {CT_va,V_heli,0,1,0,0,0,66,{0},0,{0},{{0}},"flares"},
 {CT_va,V_heli,0,1,0,0,0,82,{0},0,{0},{{0}},"diveb"},
 {CT_gun,0,0,1,0,0,0,1,{0},0,{0},{{0}},"sticky"},
 {CT_wa,W_sticky,0,1,0,0,0,89,{0},0,{0},{{0}},"hair"},
 {CT_wa,W_sticky,0,1,0,0,0,80,{0},0,{0},{{0}},"field"},
 {CT_wa,W_sticky,0,1,0,0,0,80,{0},0,{0},{{0}},"weight"},
 {CT_wa,W_sticky,0,1,0,0,0,82,{0},0,{0},{{0}},"batter"},
 {CT_wa,W_sticky,0,1,1,0,0,67,{0},0,{0},{{0}},"fence"},
 {CT_wa,W_sticky,0,1,1,0,0,79,{0},0,{0},{{0}},"domino"},
 {CT_gun,0,0,1,0,0,0,1,{0},0,{0},{{0}},"swarm"},
 {CT_wa,W_swarm,0,1,1,0,0,82,{0},0,{0},{{0}},"laser"},
 {CT_wa,W_swarm,0,1,1,0,0,79,{0},0,{0},{{0}},"wolf"},
 {CT_wa,W_swarm,0,1,0,0,0,82,{0},0,{0},{{0}},"javelin"},
 {CT_wa,W_swarm,0,1,0,0,0,80,{0},0,{0},{{0}},"sleeper"},
 {CT_wa,W_swarm,0,1,0,0,0,89,{0},0,{0},{{0}},"battery"},
 {CT_wa,W_swarm,0,1,0,0,0,89,{7},0,{0},{{0}},"skyh"},
 {CT_co,0,0,1,0,0,0,66,{0},2,{7,5},{{120,122,94,78,80,97,101},{16,115,23,116,153}},"acrobat"},
 {CT_co,0,0,1,0,0,0,79,{0},2,{8,7},{{125,129,134,128,124,79,91,98},{112,108,24,110,113,109,76}},"ignite"},
 {CT_co,0,0,1,0,0,0,82,{0},2,{2,12},{{126,136},{15,21,102,106,103,71,149,86,141,119,107,148}},"broad"},
 {CT_co,0,0,1,0,0,0,79,{0},2,{3,10},{{135,139,136},{114,119,118,117,20,108,149,89,141,146}},"airraid"},
 {CT_co,0,0,1,0,0,0,82,{0},2,{6,10},{{130,136,133,95,100,99},{14,17,19,114,103,152,76,150,142,145}},"siegem"},
 {CT_co,0,0,1,0,0,0,82,{0},2,{7,10},{{121,123,124,129,92,91,79},{13,22,111,21,104,85,87,86,143,144}},"driveb"},
 {CT_co,0,0,1,0,0,0,80,{0},2,{12,9},{{132,137,127,131,128,95,93,80,78,98,101,97},{146,145,20,107,119,118,89,72,151}},"thunder"},
 {CT_co,0,0,1,0,0,0,79,{0},2,{5,11},{{112,113,24,108,76},{20,107,119,118,117,89,151,149,150,146,142}},"keg"},
 {CT_co,0,0,1,0,0,0,82,{0},2,{7,12},{{14,17,19,114,15,150,84},{13,21,111,110,109,23,22,85,87,73,144,141}},"draw"},
 {CT_co,0,0,1,0,0,0,67,{0},2,{3,8},{{18,106,80},{118,15,20,107,102,86,89,71}},"pinball"},
 {CT_co,0,0,1,0,0,0,67,{0},2,{5,8},{{71,106,18,74,73},{149,148,84,86,103,102,15,88}},"storm"},
 {CT_co,0,0,1,0,0,0,89,{0},2,{7,6},{{94,16,153,97,101,120,122},{115,116,20,117,114,150}},"above"},
 {CT_co,0,0,1,0,0,0,71,{0},2,{9,10},{{82,80,127,131,78,81,132,134,100},{144,143,85,87,13,22,21,88,72,23}},"wrecker"},
 {CT_co,0,0,1,0,0,0,82,{0},2,{8,10},{{92,123,121,138,94,139,99,97},{142,143,151,84,148,75,14,16,104,105}},"ghostr"},
 {CT_co,0,0,1,0,0,0,71,{0},3,{13,19,22},{{126,135,124,131,137,128,93,82,80,95,98,101,100},{142,146,145,106,107,112,113,119,118,20,17,18,24,148,149,71,72,88,89},{102,103,15,13,21,114,108,109,19,115,111,150,152,153,73,75,85,86,87,141,144,143}},"army"}};
#endif
static const u8 CW[C_N]={[4]=V_bike,[5]=V_car,[6]=V_truck,[7]=V_heli,[8]=W_rifle,[9]=W_sniper,[10]=W_scatter,[11]=W_flame,[12]=W_launcher,[70]=W_arc,[77]=V_ball,[83]=W_disc,[90]=V_hover,[96]=V_mech,[140]=W_sticky,[147]=W_swarm},WC[W_N]={8,9,10,11,12,70,83,140,147},VC[V_N]={4,5,6,7,77,90,96};
static const u8 CE[C_N]={[8]=C_cd,[11]=C_trail,[12]=C_pow};
typedef struct{float tree,treeLoss,treeHurt,ramD,rmD,shove,dot,skid,qt,rest,r,mass,hub,com,track,force,power,hp,lean,grip,steer,ramK,hz,heli,plow,slot,look,top,acc,side,back,coast,carve,brake,kick,turn,lift,run,full,wait,air,push,drop,crash[2],unitD[2],snd[2],axles[3],half[3],drive[3],seat[3],cam[2],leap[2],st[2],sr[2];float surf[4],drag[4],mount[3][3];u8 na,nm;}VehT;
static const VehT VD[]={
 {.tree=99.f,.treeLoss=0.6f,.treeHurt=1.f,.ramD=1.6f,.rmD=1.2f,.shove=1.f,.dot=7.5f,.skid=0.07f,.qt=4.f,.rest=0.42f,.r=0.34f,.mass=240.f,.hub=0.02f,.com=-0.22f,.track=0.f,.force=2800.f,.power=62000.f,.hp=285.f,.lean=1.f,.grip=1.4f,.steer=26.f,.ramK=1.f,.hz=1.2f,.heli=0,.plow=0,.slot=0,.look=0,.top=0,.acc=0,.side=0,.back=0,.coast=0,.carve=0,.brake=0,.kick=0,.turn=0,.lift=0,.run=0,.full=0,.wait=0,.air=0,.push=0,.drop=0,.crash={5.5f,1.3f},.unitD={5.f,0.8f},.snd={78.f,3.1f},.axles={-0.72f,0.72f},.half={0.22f,0.38f,0.85f},.drive={0.f,1.f},.seat={0.f,0.75f,0.15f},.cam={4.8f,1.9f},.leap={0.f},.st={0.f},.sr={0.f},.surf={1.f,0.95f,0.95f,0.92f},.drag={0.f,0.004f,0.004f,0.015f},.mount={{0.f,0.54f,0.75f}},.na=2,.nm=1}, // bike
 {.tree=11.f,.treeLoss=0.38f,.treeHurt=1.f,.ramD=3.4f,.rmD=4.2f,.shove=1.f,.dot=10.f,.skid=0.14f,.qt=4.f,.rest=0.36f,.r=0.36f,.mass=1200.f,.hub=-0.05f,.com=-0.32f,.track=0.86f,.force=11500.f,.power=330000.f,.hp=400.f,.lean=0,.grip=1.f,.steer=38.f,.ramK=1.f,.hz=1.f,.heli=0,.plow=0,.slot=0,.look=0,.top=0,.acc=0,.side=0,.back=0,.coast=0,.carve=0,.brake=0,.kick=0,.turn=0,.lift=0,.run=0,.full=0,.wait=0,.air=0,.push=0,.drop=0,.crash={5.5f,1.25f},.unitD={5.f,1.1f},.snd={52.f,3.6f},.axles={-1.35f,1.3f},.half={0.95f,0.34f,2.1f},.drive={0.25f,0.75f},.seat={-0.4f,0.4f,0.f},.cam={6.6f,2.3f},.leap={0.f},.st={0.f},.sr={0.f},.surf={1.f,0.92f,0.9f,0.86f},.drag={0.f,0.008f,0.012f,0.025f},.mount={{0.f,0.77f,0.5f},{0.f,0.4f,-1.3f}},.na=2,.nm=2}, // car
 {.tree=5.f,.treeLoss=0.1f,.treeHurt=0.f,.ramD=11.f,.rmD=5.f,.shove=0.5f,.dot=13.f,.skid=0.24f,.qt=4.f,.rest=0.55f,.r=0.62f,.mass=5200.f,.hub=-0.3f,.com=-0.85f,.track=1.2f,.force=29000.f,.power=560000.f,.hp=540.f,.lean=0,.grip=0.78f,.steer=38.f,.ramK=1.f,.hz=0.85f,.heli=0,.plow=0,.slot=0,.look=0,.top=0,.acc=0,.side=0,.back=0,.coast=0,.carve=0,.brake=0,.kick=0,.turn=0,.lift=0,.run=0,.full=0,.wait=0,.air=0,.push=0,.drop=0,.crash={5.f,2.f},.unitD={4.f,0.7f},.snd={34.f,2.2f},.axles={-2.1f,0.6f,2.1f},.half={1.35f,0.75f,3.1f},.drive={0.34f,0.33f,0.33f},.seat={-0.6f,1.f,-1.6f},.cam={10.5f,4.f},.leap={0.f},.st={0.f},.sr={0.f},.surf={0.95f,0.93f,0.9f,0.88f},.drag={0.f,0.003f,0.005f,0.01f},.mount={{0.f,1.44f,-1.5f},{0.f,0.82f,0.7f},{0.f,0.82f,2.3f}},.na=3,.nm=3}, // truck
 {.tree=20.f,.treeLoss=0.6f,.treeHurt=1.f,.ramD=3.f,.rmD=2.f,.shove=1.f,.dot=11.f,.skid=0.14f,.qt=4.f,.rest=0.4f,.r=0.3f,.mass=1800.f,.hub=0,.com=-0.3f,.track=0,.force=0,.power=0,.hp=292.f,.lean=0,.grip=0,.steer=0,.ramK=0,.hz=0,.heli=1.f,.plow=0,.slot=0,.look=0,.top=0,.acc=0,.side=0,.back=0,.coast=0,.carve=0,.brake=0,.kick=0,.turn=0,.lift=0,.run=0,.full=0,.wait=0,.air=0,.push=0,.drop=0,.crash={4.5f,2.7f},.unitD={5.f,1.1f},.snd={52.f,3.6f},.axles={},.half={0.95f,0.8f,1.9f},.drive={0.f},.seat={-0.4f,0.2f,-0.8f},.cam={11.f,3.6f},.leap={0.f},.st={0.f},.sr={0.f},.surf={1.f,1.f,1.f,1.f},.drag={0,0,0,0},.mount={{-1.25f,-0.75f,0.f},{1.25f,-0.75f,0.f}},.na=0,.nm=2}, // heli
 {.tree=13.f,.treeLoss=0.1f,.treeHurt=0.f,.ramD=3.4f,.rmD=3.6f,.shove=0.6f,.dot=11.f,.skid=0.3f,.qt=4.f,.rest=0.4f,.r=0.3f,.mass=3000.f,.hub=-0.65f,.com=0.f,.track=0,.force=0,.power=0,.hp=350.f,.lean=0,.grip=1.f,.steer=0,.ramK=0,.hz=0,.heli=0,.plow=0.25f,.slot=0.f,.look=1.f,.top=0,.acc=0,.side=0,.back=0,.coast=0,.carve=0,.brake=0,.kick=0,.turn=0,.lift=0,.run=0,.full=0,.wait=0,.air=0,.push=0,.drop=0,.crash={99.f,0.f},.unitD={1.2f,0.12f},.snd={38.f,2.4f},.axles={},.half={1.1f,1.1f,1.1f},.drive={0.f},.seat={0.f,1.3f,0.1f},.cam={7.f,3.f},.leap={0.f},.st={0.f},.sr={0.f},.surf={1.f,1.f,1.f,1.f},.drag={0,0,0,0},.mount={{0.f,1.62f,0.55f}},.na=0,.nm=1}, // ball
 {.tree=14.f,.treeLoss=0.5f,.treeHurt=1.f,.ramD=2.4f,.rmD=3.f,.shove=1.f,.dot=9.f,.skid=0.14f,.qt=4.f,.rest=0.95f,.r=0.3f,.mass=900.f,.hub=0.f,.com=-0.25f,.track=0.f,.force=0,.power=0,.hp=320.f,.lean=0,.grip=1.5f,.steer=0,.ramK=1.f,.hz=0,.heli=0,.plow=0,.slot=1.f,.look=1.f,.top=30.f,.acc=18.f,.side=0.92f,.back=0.75f,.coast=0.3f,.carve=3.4f,.brake=27.f,.kick=7.f,.turn=5.f,.lift=1.f,.run=0,.full=0,.wait=0,.air=0,.push=0,.drop=0,.crash={5.5f,1.5f},.unitD={5.f,1.1f},.snd={66.f,1.5f},.axles={},.half={1.f,0.32f,1.75f},.drive={0.f},.seat={0.f,0.5f,0.f},.cam={7.4f,2.7f},.leap={0.f},.st={0.f},.sr={0.f},.surf={1.f,1.f,1.f,1.f},.drag={0,0,0,0},.mount={{0.f,0.62f,0.75f},{0.f,0.5f,-0.9f}},.na=0,.nm=2}, // hover
 {.tree=2.f,.treeLoss=0.08f,.treeHurt=0.f,.ramD=4.5f,.rmD=4.f,.shove=0.7f,.dot=11.f,.skid=0.14f,.qt=4.f,.rest=0.4f,.r=0.3f,.mass=2900.f,.hub=-0.9f,.com=-0.5f,.track=0,.force=0,.power=0,.hp=300.f,.lean=0,.grip=0,.steer=0,.ramK=0,.hz=0,.heli=0,.plow=0,.slot=0.f,.look=1.f,.top=18.f,.acc=0,.side=0,.back=0.8f,.coast=0,.carve=0,.brake=0,.kick=0,.turn=0,.lift=0,.run=1.3f,.full=0.8f,.wait=0.3f,.air=11.f,.push=12.f,.drop=34.f,.crash={10.f,1.5f},.unitD={2.f,0.3f},.snd={40.f,1.6f},.axles={},.half={0.9f,1.1f,0.9f},.drive={0.f},.seat={0.f,1.f,0.f},.cam={10.5f,6.f},.leap={13.f,29.f},.st={30.f,90.f},.sr={5.f,4.f},.surf={1.f,1.f,1.f,1.f},.drag={0,0,0,0},.mount={{0.f,2.02f,0.1f}},.na=0,.nm=1}, // mech
};
typedef struct{float dmg,rate,range,sp,bot,sv,pel,rad,est,lock,keep,hold,step,heat,vent,spd,bn,hot,hotT,re,fatW,pull,min,clip,max,arm,st,tubes,cone,turn,life,see,fuse,vs[2],mul[4];}WpT;
static const WpT WD[]={
 {.dmg=11.5f,.rate=5.6f,.range=170.f,.sp=0.012f,.bot=48.f,.sv=0,.pel=0,.rad=0,.est=0,.lock=0,.keep=0,.hold=0,.step=0,.heat=0,.vent=0,.spd=0,.bn=0,.hot=0,.hotT=0,.re=0,.fatW=0,.pull=0,.min=0,.clip=0,.max=0,.arm=0,.st=0,.tubes=0,.cone=0,.turn=0,.life=0,.see=0,.fuse=0,.vs={1.4f,1.f},.mul={0.f}}, // rifle
 {.dmg=94.f,.rate=0.74f,.range=230.f,.sp=0.001f,.bot=95.f,.sv=0,.pel=0,.rad=0,.est=0,.lock=0,.keep=0,.hold=0,.step=0,.heat=0,.vent=0,.spd=0,.bn=0,.hot=0,.hotT=0,.re=0,.fatW=0,.pull=0,.min=0,.clip=0,.max=0,.arm=0,.st=0,.tubes=0,.cone=0,.turn=0,.life=0,.see=0,.fuse=0,.vs={1.6f,1.2f},.mul={0.f}}, // sniper
 {.dmg=12.4f,.rate=1.3f,.range=60.f,.sp=0.17f,.bot=26.f,.sv=0.055f,.pel=12.f,.rad=0,.est=0,.lock=0,.keep=0,.hold=0,.step=0,.heat=0,.vent=0,.spd=0,.bn=0,.hot=0,.hotT=0,.re=0,.fatW=0,.pull=0,.min=0,.clip=0,.max=0,.arm=0,.st=0,.tubes=0,.cone=0,.turn=0,.life=0,.see=0,.fuse=0,.vs={0.8f,0.65f},.mul={0.f}}, // scatter
 {.dmg=10.f,.rate=10.f,.range=22.f,.sp=0,.bot=20.f,.sv=0,.pel=0,.rad=0,.est=0,.lock=0,.keep=0,.hold=0,.step=0,.heat=0,.vent=0,.spd=0,.bn=0,.hot=0,.hotT=0,.re=0,.fatW=0,.pull=0,.min=0,.clip=0,.max=0,.arm=0,.st=0,.tubes=0,.cone=0,.turn=0,.life=0,.see=0,.fuse=0,.vs={1.5f,0.8f},.mul={0.f}}, // flame
 {.dmg=73.f,.rate=0.85f,.range=120.f,.sp=0,.bot=50.f,.sv=0,.pel=0,.rad=5.5f,.est=0,.lock=0,.keep=0,.hold=0,.step=0,.heat=0,.vent=0,.spd=0,.bn=0,.hot=0,.hotT=0,.re=0,.fatW=0,.pull=0,.min=0,.clip=0,.max=0,.arm=0,.st=0,.tubes=0,.cone=0,.turn=0,.life=0,.see=0,.fuse=0,.vs={1.9f,0.35f},.mul={0.f}}, // launcher
 {.dmg=5.8f,.rate=10.f,.range=36.f,.sp=0,.bot=32.f,.sv=0,.pel=0,.rad=0,.est=2.f,.lock=0.07f,.keep=0.17f,.hold=1.3f,.step=1.25f,.heat=4.6f,.vent=2.4f,.spd=0,.bn=0,.hot=0,.hotT=0,.re=0,.fatW=0,.pull=0,.min=0,.clip=0,.max=0,.arm=0,.st=0,.tubes=0,.cone=0,.turn=0,.life=0,.see=0,.fuse=0,.vs={0.7f,0.6f},.mul={1.f,1.9f,3.f,4.2f}}, // arc
 {.dmg=47.f,.rate=2.f,.range=80.f,.sp=0.f,.bot=42.f,.sv=0,.pel=0,.rad=0,.est=0.65f,.lock=0,.keep=0.85f,.hold=0,.step=0,.heat=0,.vent=0,.spd=66.f,.bn=3.f,.hot=1.25f,.hotT=0.35f,.re=0.45f,.fatW=1.1f,.pull=8.f,.min=20.f,.clip=0,.max=0,.arm=0,.st=0,.tubes=0,.cone=0,.turn=0,.life=0,.see=0,.fuse=0,.vs={1.4f,0.5f},.mul={0.f}}, // disc
 {.dmg=86.f,.rate=3.2f,.range=60.f,.sp=36.f,.bot=34.f,.sv=0,.pel=0,.rad=6.5f,.est=0.35f,.lock=0,.keep=0,.hold=0,.step=0,.heat=0,.vent=0,.spd=0,.bn=0,.hot=0,.hotT=0,.re=0.85f,.fatW=0,.pull=0,.min=0,.clip=6.f,.max=6.f,.arm=0.6f,.st=0.9f,.tubes=0,.cone=0,.turn=0,.life=0,.see=0,.fuse=0,.vs={1.65f,0.25f},.mul={0.f}}, // sticky
 {.dmg=30.f,.rate=0.42f,.range=130.f,.sp=0,.bot=70.f,.sv=0,.pel=0,.rad=0,.est=3.2f,.lock=0.17f,.keep=0,.hold=0,.step=0,.heat=0,.vent=0,.spd=62.f,.bn=0,.hot=0,.hotT=0,.re=0,.fatW=0,.pull=0,.min=0,.clip=0,.max=0,.arm=0.35f,.st=0,.tubes=6.f,.cone=0.12f,.turn=24.f,.life=3.8f,.see=60.f,.fuse=1.1f,.vs={1.1f,0.5f},.mul={0.f}}, // swarm
};
typedef struct{float hp,war,foe,spd,r,h,dmg,every,reach,aggro,hitsAir,siege,xp,mass,gun,armor,air;u8 kind;}UnitT;
static const UnitT UD[]={
 {.hp=94.f,.war=2.28f,.foe=1.7f,.spd=7.2f,.r=0.6f,.h=1.9f,.dmg=6.6f,.every=0.8f,.reach=8.f,.aggro=15.f,.hitsAir=1.f,.siege=40.f,.xp=22.f,.mass=0.3f,.gun=0,.armor=0,.air=0,.kind=KD_bullet}, // runner
 {.hp=620.f,.war=1.42f,.foe=1.3f,.spd=4.6f,.r=1.3f,.h=3.4f,.dmg=45.f,.every=1.4f,.reach=1.4f,.aggro=11.f,.hitsAir=0,.siege=240.f,.xp=75.f,.mass=2.2f,.gun=0.5f,.armor=0.3f,.air=0,.kind=KD_shell}, // brute
 {.hp=136.f,.war=1.88f,.foe=1.3f,.spd=10.f,.r=0.9f,.h=1.f,.dmg=14.5f,.every=0.9f,.reach=13.f,.aggro=20.f,.hitsAir=1.f,.siege=50.f,.xp=35.f,.mass=0.1f,.gun=0,.armor=0,.air=1.f,.kind=KD_shell}, // flyer
 {.hp=300.f,.war=1.74f,.foe=1.2f,.spd=13.f,.r=0.95f,.h=1.4f,.dmg=26.f,.every=0.8f,.reach=1.2f,.aggro=30.f,.hitsAir=0,.siege=170.f,.xp=45.f,.mass=0.5f,.gun=0,.armor=0,.air=0,.kind=KD_shell}, // hunter
 {.hp=2600.f,.war=0,.foe=0,.spd=4.2f,.r=3.2f,.h=15.f,.dmg=170.f,.every=1.6f,.reach=3.f,.aggro=16.f,.hitsAir=0,.siege=2000.f,.xp=500.f,.mass=60.f,.gun=0,.armor=0.4f,.air=0,.kind=KD_shell}, // boss
 {.hp=2200.f,.war=0,.foe=0,.spd=0.f,.r=2.6f,.h=5.5f,.dmg=7.f,.every=0.75f,.reach=13.f,.aggro=18.f,.hitsAir=1.f,.siege=1.f,.xp=260.f,.mass=60.f,.gun=0,.armor=0.6f,.air=0,.kind=KD_bullet}, // beast
 {.hp=520.f,.war=0,.foe=0,.spd=0.f,.r=1.2f,.h=2.f,.dmg=7.f,.every=0.45f,.reach=34.f,.aggro=34.f,.hitsAir=1.f,.siege=1.f,.xp=160.f,.mass=60.f,.gun=0,.armor=0.7f,.air=0,.kind=KD_bullet}, // gunner
 {.hp=900.f,.war=0,.foe=0,.spd=0.f,.r=2.f,.h=3.f,.dmg=0.f,.every=9.f,.reach=0.f,.aggro=0.f,.hitsAir=0,.siege=1.f,.xp=300.f,.mass=60.f,.gun=0,.armor=0,.air=1.f,.kind=KD_bullet}, // drone
 {.hp=15000.f,.war=0,.foe=0,.spd=0.f,.r=5.f,.h=17.f,.dmg=18.f,.every=0.9f,.reach=16.f,.aggro=24.f,.hitsAir=1.f,.siege=1.f,.xp=1500.f,.mass=90.f,.gun=0,.armor=0.55f,.air=0,.kind=KD_shell}, // titan
};
#define TN_gravity 13.f
#define TN_carGrip 1.9f
#define TN_slideGrip 0.92f
#define TN_peakSlipDeg 8.f
#define TN_handbrakeGrip 0.4f
#define TN_turnHelp 1.f
#define TN_counterSteer 0.5f
#define TN_carPower 1.f
#define TN_carTop 42.f
#define TN_bikeTop 34.f
#define TN_bikeLean 1.f
#define TN_truckTop 24.f
#define TN_suspHz 1.75f
#define TN_suspDamp 0.62f
#define TN_airControl 1.f
#define TN_boostForce 1.6f
#define TN_heliSpeed 23.f
#define TN_heliGrip 3.2f
#define TN_heliClimb 13.f
#define TN_heliTilt 20.f
#define TN_camDist 1.f
#define TN_camFov 1.f
#define TN_enemyHp 1.f
#define TN_enemyCount 1.f
#define TN_killPay 1.f
