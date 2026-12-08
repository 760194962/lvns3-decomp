/* trans_in @ 0x41A180 -- in transition n; cases include 8 wipe (0x41B350), 9 shutter (0x41B550), 10 columns (0x41B730), 31 copy+40 ms (0x41C9A0) */
typedef struct st_41a180_10 {
    unsigned int field_-14;
    unsigned int field_-10;
    int field_-c;
    char field_-8;
    char padding_-7[3];
    char field_-4;
} st_41a180_10;

typedef struct st_41a180_12 {
    unsigned int field_-1c;
    unsigned int field_-18;
    unsigned int field_-14;
    unsigned int field_-10;
    int field_-c;
    int field_-8;
    char field_-4;
} st_41a180_12;

typedef struct st_41a180_1 {
    unsigned int field_-20;
    unsigned int field_-1c;
    unsigned int field_-18;
    unsigned int field_-14;
    unsigned int field_-10;
    int field_-c;
    char field_-8;
    char padding_-7[5];
    char field_-2;
} st_41a180_1;

typedef struct st_41a180_8 {
    unsigned int field_-24;
    struct st_41a180_9 *field_-20;
    unsigned int field_-1c;
    unsigned int field_-18;
    unsigned int field_-14;
    unsigned int field_-10;
    unsigned int field_-c;
    unsigned int field_-8;
    char field_-4;
} st_41a180_8;

typedef struct st_41a180_6 {
    unsigned int field_-24;
    unsigned int field_-20;
    unsigned short field_-1c;
    char padding_-1a[2];
    unsigned short field_-18;
    char padding_-16[2];
    unsigned int field_-14;
    int field_-10;
    unsigned short field_-c;
    char padding_-a[2];
    char field_-8;
    char padding_-7[3];
    int field_-4;
} st_41a180_6;

typedef struct st_41a180_3 {
    struct st_41a180_4 *field_-28;
    struct st_41a180_4 *field_-24;
    int field_-20;
    struct st_41a180_2 *field_-1c;
    struct st_41a180_2 *field_-18;
    int field_-14;
    char field_-10;
    char padding_-f[3];
    struct st_41a180_4 *field_-c;
    struct st_41a180_4 *field_-8;
    char field_-4;
} st_41a180_3;

typedef struct st_41a180_5 {
    unsigned int field_-28;
    unsigned int field_-24;
    unsigned int field_-20;
    int field_-1c;
    int field_-18;
    unsigned int field_-14;
    char field_-10;
    char padding_-f[3];
    char field_-c;
    char padding_-b[3];
    struct st_41a180_4 *field_-8;
    struct st_41a180_4 *field_-4;
} st_41a180_5;

typedef struct st_41a180_7 {
    unsigned int field_-28;
    unsigned int field_-24;
    unsigned short field_-20;
    char padding_-1e[2];
    unsigned int field_-1c;
    int field_-18;
    int field_-14;
    unsigned short field_-10;
    char padding_-e[2];
    short field_-c;
    char padding_-a[2];
    char field_-8;
    char padding_-7[5];
    short field_-2;
} st_41a180_7;

typedef struct st_41a180_9 {
    unsigned int field_0;
} st_41a180_9;

typedef struct st_41a180_0 {
    int field_-40;
    int field_-3c;
    int field_-38;
    int field_-34;
    int field_-30;
    int field_-2c;
    int field_-28;
    int field_-24;
    unsigned int field_-20;
    unsigned int field_-1c;
    char field_-18;
    char padding_-17[3];
    unsigned int field_-14;
    unsigned int field_-10;
    short field_-c;
    unsigned short field_-a;
    unsigned short field_-8;
    char field_-6;
    char padding_-5[1];
    unsigned short field_-4;
    unsigned short field_-2;
} st_41a180_0;

typedef struct st_41a180_11 {
    unsigned int field_-48;
    unsigned int field_-44;
    unsigned int field_-40;
    unsigned int field_-3c;
    unsigned int field_-38;
    unsigned int field_-34;
    unsigned int field_-30;
    unsigned int field_-2c;
    unsigned int field_-28;
    unsigned int field_-24;
    char field_-20;
    char padding_-1f[3];
    unsigned int field_-1c;
    unsigned int field_-18;
    char field_-14;
    char padding_-13[3];
    unsigned int field_-10;
    unsigned int field_-c;
    unsigned int field_-8;
    unsigned int field_-4;
} st_41a180_11;

typedef struct st_41a180_2 {
    char padding_0[10256];
    char field_2810;
} st_41a180_2;

typedef struct st_41a180_4 {
    char field_0;
} st_41a180_4;

typedef struct PALETTEENTRY {
    Byte peRed;
    Byte peGreen;
    Byte peBlue;
    Byte peFlags;
} PALETTEENTRY;

extern unsigned short g_429fa0[];
extern char g_429fd8;
extern char g_429fd9;
extern char g_42a04e;
extern char g_42a04f;
extern unsigned short g_43235c;
extern unsigned int g_432384;
extern unsigned short g_4324f2;
extern unsigned short g_4324f4;
extern unsigned int g_4324fc;
extern int g_43487c;
extern char g_43488d;
extern char g_43488e;
extern int g_434890;
extern char g_434891;
extern char g_434d30;
extern unsigned short g_436f84;
extern unsigned short g_43b628;
extern unsigned short g_43b62a;
extern unsigned short g_43b62c;
extern unsigned short g_43b62e;
extern int g_43b630;
extern short g_43b640;
extern short g_43b642;
extern unsigned short g_43b652;
extern unsigned short g_43ba30;
extern int g_43ba40;
extern HPALETTE g_43bdf8;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43be84;
extern short g_43be90;
extern unsigned short g_43c264;
extern unsigned short g_43c624;
extern unsigned int g_43c62c;
extern char g_43c64c;
extern char g_43c64d;
extern char g_43c64e;
extern struct_g_43c650 g_43c650;
extern unsigned short g_43ca08;
extern int g_43ca40;
extern st_41a180_9 *g_4402e0;
extern unsigned int g_4403f0;
extern st_41a180_9 *g_4403f8;
extern unsigned int g_440488;

void trans_in(short a0)
{
    unsigned int v54;  // d
    st_41a180_0 v55;  // ebp
    unsigned int v147;  // cc_dep2
    unsigned int v148;  // eax
    unsigned int v149;  // id
    unsigned int v150;  // id
    unsigned int v151;  // ac
    unsigned int v152;  // ac
    unsigned int v153;  // 4120
    unsigned int *v154;  // edi
    unsigned int *v155;  // esi
    unsigned int v156;  // ecx
    unsigned int v64;  // edx
    unsigned int v157;  // ecx
    unsigned int *v158;  // edi
    unsigned int *v159;  // esi
    unsigned int *v160;  // edi
    unsigned int *v161;  // esi
    unsigned int *v162;  // edi
    unsigned int *v163;  // esi
    unsigned int v165;  // 4097
    unsigned int v166;  // ecx
    unsigned int v65;  // ecx
    unsigned int v167;  // eax
    unsigned int v168;  // eax
    char v169;  // 4104
    st_41a180_1 v170;  // ebp
    st_41a180_1 *v171;  // ebp
    unsigned int *iter;  // edi
    unsigned int v173;  // ecx
    unsigned short v66;  // ax
    unsigned int v174;  // id
    unsigned int v175;  // ac
    unsigned short v176;  // ax
    int v177;  // esi
    unsigned short v178;  // ax
    short v179;  // ax
    unsigned int v180;  // edi
    short v181;  // dx
    unsigned int v182;  // ecx
    unsigned short v67;  // cc_dep1
    unsigned int v183;  // eax
    unsigned int v184;  // edx
    unsigned int v185;  // eax
    unsigned int v186;  // eax
    unsigned int v187;  // 4195
    unsigned int *v188;  // edi
    unsigned int *v189;  // esi
    unsigned int v190;  // ecx
    unsigned int v191;  // ecx
    unsigned int *v192;  // edi
    unsigned int v68;  // eax
    unsigned int *v193;  // esi
    unsigned int *v194;  // edi
    unsigned int *v195;  // esi
    unsigned int *v196;  // edi
    unsigned int *v197;  // esi
    unsigned int v199;  // 4097
    unsigned int v200;  // eax
    char v201;  // 4104
    st_41a180_3 v202;  // ebp
    unsigned int v69;  // ecx
    st_41a180_3 *v203;  // ebp
    unsigned int v204;  // eax
    unsigned int v205;  // 4098
    unsigned int v206;  // cc_dep1
    char *v207;  // eax
    unsigned int v208;  // 4134
    unsigned int v209;  // ecx
    unsigned int v210;  // edx
    char *iter1;  // edi
    char *iter2;  // esi
    unsigned int v70;  // cc_op
    unsigned int v213;  // ebx
    unsigned int v214;  // ebx
    unsigned int v215;  // ecx
    unsigned int v216;  // ecx
    unsigned int v218;  // 4097
    char *v219;  // eax
    char *v220;  // eax
    unsigned int v221;  // 4161
    unsigned int v71;  // cc_dep1
    char *v222;  // edi
    char *v223;  // esi
    unsigned int v224;  // edx
    unsigned int v225;  // ebx
    unsigned int v226;  // ebx
    unsigned int v227;  // ecx
    unsigned int v228;  // ecx
    char *v230;  // esi
    unsigned int v72;  // cc_dep2
    unsigned int v231;  // edx
    unsigned int v232;  // edx
    unsigned int v233;  // 4144
    unsigned int v234;  // 4146
    unsigned int v235;  // ebx
    unsigned int v236;  // ebx
    unsigned int v237;  // ecx
    unsigned int v238;  // ecx
    char *v240;  // esi
    st_41a180_0 *v56;  // ebp
    unsigned int v73;  // eax
    unsigned int v241;  // edx
    unsigned int v242;  // edx
    unsigned int v243;  // 4144
    unsigned int v244;  // 4146
    unsigned int v245;  // ebx
    unsigned int v246;  // ebx
    unsigned int v247;  // ecx
    unsigned int v248;  // ecx
    char *v250;  // esi
    unsigned int v251;  // edx
    unsigned int v252;  // edx
    unsigned int v253;  // 4144
    unsigned int v254;  // 4146
    unsigned int v255;  // ebx
    unsigned int v256;  // ebx
    unsigned int v257;  // ecx
    unsigned int v258;  // ecx
    char *v260;  // esi
    unsigned int v74;  // id
    unsigned int v261;  // 4144
    unsigned int v262;  // 4146
    unsigned int v263;  // 4097
    st_41a180_5 v264;  // ebp
    st_41a180_5 *v265;  // ebp
    unsigned int v267;  // edx
    unsigned int v268;  // eax
    unsigned int v269;  // 4098
    unsigned int v270;  // eax
    char *v271;  // ecx
    char *v272;  // eax
    unsigned int v273;  // 4112
    char *v274;  // edi
    char *v275;  // esi
    unsigned int v276;  // ecx
    unsigned int v277;  // ecx
    unsigned int v75;  // ac
    unsigned int v279;  // 4116
    char *node;  // edi
    char *v281;  // esi
    unsigned int v282;  // edx
    unsigned int v283;  // ecx
    unsigned int v284;  // ecx
    char *v286;  // esi
    unsigned int v287;  // edx
    unsigned int v76;  // 4120
    unsigned int v288;  // edx
    unsigned int v289;  // 4144
    unsigned int v290;  // 4146
    unsigned int v291;  // ecx
    unsigned int v292;  // ecx
    char *v294;  // esi
    unsigned int v295;  // edx
    unsigned int v296;  // edx
    unsigned int v297;  // 4144
    unsigned int *v77;  // edi
    unsigned int v298;  // 4146
    unsigned int v299;  // ecx
    unsigned int v300;  // ecx
    char *v302;  // esi
    unsigned int v303;  // edx
    unsigned int v304;  // edx
    unsigned int v305;  // 4144
    unsigned int v306;  // 4146
    unsigned int v307;  // ecx
    unsigned int *v78;  // esi
    unsigned int v308;  // ecx
    char *v310;  // esi
    unsigned int v311;  // 4144
    unsigned int v312;  // 4146
    st_41a180_6 v313;  // ebp
    st_41a180_6 *v314;  // ebp
    unsigned short v315;  // ax
    unsigned int v316;  // ecx
    unsigned int v79;  // ecx
    unsigned int v317;  // edx
    unsigned int v318;  // eax
    unsigned int v319;  // 4120
    char *v320;  // edi
    char *v321;  // esi
    unsigned int v322;  // ecx
    unsigned int v323;  // ecx
    unsigned short v324;  // 4100
    char v325;  // 4102
    unsigned int v80;  // ecx
    unsigned short v326;  // 4104
    st_41a180_7 v327;  // ebp
    st_41a180_7 *v328;  // ebp
    unsigned short v329;  // ax
    unsigned int v330;  // eax
    unsigned int v331;  // edx
    unsigned int v332;  // ecx
    unsigned int v333;  // ecx
    unsigned int v334;  // 4149
    char *v335;  // edi
    int v57;  // ebx
    unsigned int *v81;  // edi
    char *v336;  // esi
    unsigned int v337;  // ecx
    unsigned int v338;  // ecx
    char *v339;  // edi
    char *v340;  // esi
    char *v341;  // edi
    char *v342;  // esi
    char *v343;  // edi
    char *v344;  // esi
    unsigned int *v82;  // esi
    char v346;  // 4102
    unsigned short v347;  // 4104
    st_41a180_8 v348;  // ebp
    st_41a180_8 *v349;  // ebp
    unsigned int count;  // eax
    unsigned int v351;  // eax
    unsigned int v352;  // eax
    int v353;  // eax
    int v354;  // eax
    int v355;  // edx
    unsigned int *v83;  // edi
    int v356;  // eax
    unsigned int v357;  // ecx
    unsigned int v358;  // eax
    unsigned int v359;  // eax
    unsigned int v360;  // 4312
    unsigned int *v361;  // edi
    int v362;  // ecx
    unsigned int *v363;  // edi
    unsigned int *v364;  // edi
    int v365;  // ebx
    unsigned int *v84;  // esi
    int v366;  // ebx
    unsigned int *v367;  // eax
    unsigned int v368;  // ecx
    unsigned int v369;  // ecx
    char v370;  // 4102
    char v371;  // bl
    int v372;  // ebx
    st_41a180_10 v373;  // ebp
    st_41a180_10 *v374;  // ebp
    unsigned int v375;  // eax
    unsigned int *v85;  // edi
    unsigned int v376;  // cc_op
    unsigned int v377;  // cc_dep1
    unsigned int v378;  // cc_dep2
    unsigned int v379;  // cc_ndep
    unsigned int v380;  // 4124
    unsigned int v381;  // ecx
    unsigned int v382;  // edx
    char *v383;  // edi
    char *v384;  // esi
    unsigned int v385;  // ecx
    unsigned int *v86;  // esi
    unsigned int v386;  // ecx
    unsigned int v388;  // 4097
    st_41a180_11 v389;  // ebp
    st_41a180_11 *v390;  // ebp
    unsigned int count1;  // eax
    unsigned int v392;  // eax
    unsigned int v393;  // eax
    unsigned short v394;  // ax
    unsigned short v395;  // ax
    unsigned int v396;  // eax
    unsigned short v397;  // ax
    unsigned short v398;  // ax
    unsigned int v399;  // ecx
    unsigned int v400;  // eax
    unsigned int v401;  // eax
    unsigned int v402;  // 4125
    unsigned int v403;  // eax
    unsigned int v404;  // 4198
    unsigned int v405;  // edx
    unsigned int v88;  // 4097
    void* v406;  // esi
    void* v407;  // edi
    unsigned int v408;  // edx
    unsigned int v409;  // edx
    unsigned int v410;  // ecx
    unsigned int v411;  // ecx
    unsigned int v412;  // 4131
    unsigned int v413;  // ecx
    unsigned int v414;  // 4119
    st_41a180_11 *v415;  // ebp
    unsigned int v89;  // ecx
    unsigned int v416;  // 4097
    unsigned int v417;  // eax
    unsigned int v418;  // ecx
    unsigned int v419;  // edx
    unsigned int v420;  // eax
    unsigned int v421;  // eax
    unsigned int v422;  // 4211
    void* v423;  // esi
    void* v424;  // edi
    unsigned int v425;  // edx
    unsigned int v90;  // eax
    unsigned int v426;  // edx
    unsigned int v427;  // ecx
    unsigned int v428;  // ecx
    unsigned int v429;  // 4131
    unsigned int v430;  // ecx
    unsigned int v431;  // 4119
    unsigned int v432;  // ecx
    char v433;  // 4102
    char v434;  // bl
    unsigned int v435;  // ecx
    int v58;  // esi
    unsigned int v91;  // eax
    int v436;  // ebx
    st_41a180_12 v437;  // ebp
    st_41a180_12 *v438;  // ebp
    unsigned int *v439;  // edi
    unsigned int v440;  // ecx
    unsigned int v441;  // eax
    unsigned short v442;  // ax
    int v443;  // eax
    int v444;  // eax
    unsigned int v445;  // eax
    char v92;  // 4104
    unsigned int v446;  // eax
    unsigned int v447;  // 4147
    unsigned int *v448;  // edi
    unsigned int *v449;  // esi
    unsigned int v450;  // ecx
    char v451;  // 4102
    unsigned int v452;  // 4099
    unsigned int v453;  // ebp
    unsigned int v454;  // ebx
    int v455;  // edi
    unsigned int v93;  // eax
    unsigned int v456;  // esi
    int v457;  // esi
    int v458;  // edi
    int v459;  // ecx
    int index;  // ecx
    int v461;  // eax
    char v462;  // 4113
    char v463;  // 4119
    unsigned int v464;  // eax
    unsigned int v465;  // ecx
    unsigned int v94;  // ecx
    unsigned int v95;  // cc_op
    unsigned int v96;  // cc_dep1
    unsigned int v97;  // cc_dep2
    unsigned int v98;  // eax
    unsigned int v99;  // id
    int v59;  // edi
    unsigned int v100;  // ac
    unsigned int v101;  // 4120
    unsigned int *v102;  // edi
    unsigned int *v103;  // esi
    unsigned int v104;  // ecx
    unsigned int v105;  // ecx
    unsigned int *v106;  // edi
    unsigned int *v107;  // esi
    unsigned int *v108;  // edi
    unsigned int v60;  // eax
    unsigned int *v109;  // esi
    unsigned int *v110;  // edi
    unsigned int *v111;  // esi
    unsigned int v113;  // 4097
    unsigned int v114;  // ecx
    unsigned int v115;  // eax
    unsigned int v116;  // eax
    char v117;  // 4104
    unsigned int v118;  // eax
    int v61;  // ebx
    unsigned int v119;  // ecx
    unsigned int v120;  // cc_op
    unsigned int v121;  // cc_dep1
    unsigned int v122;  // cc_dep2
    unsigned int v123;  // eax
    unsigned int v124;  // id
    unsigned int v125;  // ac
    unsigned int v126;  // 4120
    int v62;  // esi
    unsigned int *v127;  // edi
    unsigned int *v128;  // esi
    unsigned int v129;  // ecx
    unsigned int v130;  // ecx
    unsigned int *v131;  // edi
    unsigned int *v132;  // esi
    unsigned int *v133;  // edi
    unsigned int *v134;  // esi
    unsigned int *v135;  // edi
    unsigned int *v136;  // esi
    int v63;  // edi
    unsigned int v138;  // 4097
    unsigned int v139;  // ecx
    unsigned int v140;  // eax
    unsigned int v141;  // eax
    char v142;  // 4104
    unsigned int v143;  // eax
    unsigned int v144;  // ecx
    unsigned int v145;  // cc_op
    unsigned int v146;  // cc_dep1
    unsigned int v0;  // [bp-0x504]
    st_41a180_1 *v1;  // [bp-0x4fc]
    char *v2;  // [bp-0x4f8]
    int v3;  // [bp-0x4f4]
    unsigned int v4;  // [bp-0x4f0]
    unsigned int v5;  // [bp-0x4ec]
    unsigned int v6;  // [bp-0x4e8]
    unsigned int v7;  // [bp-0x4e4]
    unsigned int v8;  // [bp-0x4d4]
    unsigned int *v9;  // [bp-0x230]
    int v10;  // [bp-0x22c]
    st_41a180_12 *v11;  // [bp-0x228]
    char *v12;  // [bp-0x224]
    int v13;  // [bp-0x220]
    int v14;  // [bp-0x21c]
    unsigned int v15;  // [bp-0x218]
    unsigned int v16;  // [bp-0x214]
    unsigned int v17;  // [bp-0x210]
    unsigned int v18;  // [bp-0x200]
    void* v19;  // [bp-0x84]
    void* v20;  // [bp-0x80]
    int v21;  // [bp-0x7c]
    int v22;  // [bp-0x78]
    st_41a180_11 *v23;  // [bp-0x74], Other Possible Types: int
    char *v24;  // [bp-0x70]
    st_41a180_0 *v25;  // [bp-0x6c], Other Possible Types: int
    char *v26;  // [bp-0x68], Other Possible Types: unsigned int
    unsigned int v27;  // [bp-0x64], Other Possible Types: int
    int v28;  // [bp-0x60], Other Possible Types: unsigned int
    int v29;  // [bp-0x5c], Other Possible Types: unsigned int
    int v30;  // [bp-0x58], Other Possible Types: unsigned int
    st_41a180_7 *v31;  // [bp-0x54], Other Possible Types: st_41a180_3 *, st_41a180_5 *, unsigned int, int
    st_41a180_6 *v32;  // [bp-0x50], Other Possible Types: st_41a180_8 *, char *, int
    char *count2;  // [bp-0x4c], Other Possible Types: unsigned int, int
    int v34;  // [bp-0x48], Other Possible Types: unsigned int
    char *v35;  // [bp-0x44], Other Possible Types: int, unsigned int
    st_41a180_10 *v36;  // [bp-0x40], Other Possible Types: char *, unsigned int
    char *v37;  // [bp-0x3c], Other Possible Types: unsigned int
    unsigned int v38;  // [bp-0x38], Other Possible Types: int
    unsigned int v39;  // [bp-0x34], Other Possible Types: int
    unsigned int v40;  // [bp-0x30], Other Possible Types: int
    int v41;  // [bp-0x2c], Other Possible Types: unsigned int
    unsigned int v42;  // [bp-0x28]
    int v43;  // [bp-0x24], Other Possible Types: unsigned short, unsigned int
    int v44;  // [bp-0x20], Other Possible Types: unsigned int
    int v45;  // [bp-0x1c], Other Possible Types: unsigned short, unsigned int
    unsigned int v46;  // [bp-0x18]
    int v47;  // [bp-0x14], Other Possible Types: unsigned short, unsigned int
    unsigned int v48;  // [bp-0x10], Other Possible Types: unsigned short
    unsigned int v49;  // [bp-0xc]
    unsigned short v50;  // [bp-0xa]
    unsigned short v51;  // [bp-0x8], Other Possible Types: unsigned int
    unsigned short v52;  // [bp-0x6]
    st_41a180_0 v53;  // [bp-0x4], Other Possible Types: st_41a180_1, st_41a180_10, st_41a180_11, st_41a180_12, st_41a180_3, st_41a180_5, st_41a180_6, st_41a180_7, st_41a180_8

    v54 = 1;
    if ((g_43be70 == 1 || g_43c264 == 1 && g_43bdfc == 1) && g_43be84 != 6)
        *(uint16_t *)&v53.field_-40 = 11;
    if (g_436f84 == 1)
        *(uint16_t *)&v53.field_-40 = 0;
    switch ((uint16_t)v53.field_-40)
    {
    case 0:
        trans_in_fade();
        return;
    case 1:
        v53.field_-40 = v55.field_-40;
        g_43b62e = 1;
        v56 = &v53;
        v34 = v57;
        count2 = v58;
        v45 = g_434d30;
        v32 = v59;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0(v32, count2, v34);
        }
        pal_restore(v32, count2, v34);
        v43 = sub_41cdb0(g_43487c) + 1064;
        v60 = sub_41cdb0(g_43b630);
        v48 = 116;
        v51 = g_42a04e;
        v44 = v60 + 1064;
        v52 = g_42a04f;
        v50 = 0;
        v46 = (-(g_42a04f * 640) + g_42a04e + 19160) * 16;
        v47 = sub_403ff0();
        sub_403a70(&g_43ca40, 640, 480, 0, 0);
        while (1)
        {
            v65 = *(short *)((char *)v56 - 12);
            v66 = (&g_429fd8)[v65];
            *(unsigned short *)((char *)v56 - 10) = v66;
            *(short *)&v64 = (&g_429fd9)[v65];
            *(unsigned short *)((char *)v56 - 8) = v64;
            v67 = v66;
            if (v67 != *(short *)((char *)v56 - 4))
            {
                if ((short)v67 > *(short *)((char *)v56 - 4))
                {
                    if ((short)v67 > *(short *)((char *)v56 - 4))
                    {
                        v68 = *(short *)((char *)v56 - 2);
                        v69 = (v68 + 1) * 16;
                        v70 = 24;
                        v71 = v68 * 16;
                        v72 = v68 * 8;
                        v73 = v68 * 16;
                        *(unsigned int *)((char *)v56 - 64) = v69;
                        *(unsigned int *)((char *)v56 - 60) = v73;
                        v74 = v149;
                        v75 = v151;
                        do
                        {
                            v76 = _ccall(v70, v71, v72, 0);
                            v31 = v76 | 0x202 | v54 & 0x400 | v74 * 0x200000 & 0x200000 | v75 * 0x40000 & 0x40000;
                            v30 = v73;
                            v29 = v69;
                            v28 = v64;
                            v27 = v61;
                            v26 = &v31;
                            v25 = v56;
                            v23 = v63;
                            v77 = *(int *)((char *)v56 - 32) + *(int *)((char *)v56 - 20);
                            v78 = *(int *)((char *)v56 - 28) + *(int *)((char *)v56 - 20);
                            v79 = 16;
                            do
                            {
                                v80 = v79;
                                *v77 = *v78;
                                v81 = v77 + 1;
                                v82 = v78 + 1;
                                *v81 = *v82;
                                v83 = v81 + 1;
                                v84 = v82 + 1;
                                *v83 = *v84;
                                v85 = v83 + 1;
                                v86 = v84 + 1;
                                *v85 = *v86;
                                v77 = (char *)v85 - 652;
                                v78 = (char *)v86 - 652;
                                v79 = v80 - 1;
                            } while (v79);
                            v63 = v23;
                            v88 = v31;
                            v54 = (v88 >> 10 & 1 ? 0xffffffff : 1);
                            v74 = v88 >> 21 & 1;
                            v75 = v88 >> 18 & 1;
                            *(unsigned int *)((char *)v56 - 20) = *(int *)((char *)v56 - 20) + 16;
                            v89 = *(short *)((char *)v56 - 4);
                            v90 = sub_403a90(&g_43ca40, v89 * 16, *(int *)((char *)v56 - 60), (v89 + 1) * 16, *(int *)((char *)v56 - 64));
                            *(unsigned short *)((char *)v56 - 6) = *(short *)((char *)v56 - 6) + 1;
                            if (!(*((char *)v56 - 6) & 7))
                            {
                                v31 = 2;
                                v30 = *(int *)((char *)v56 - 16);
                                if (*(int *)((char *)v56 - 24))
                                {
                                    v62 = 1;
                                    wait_since(v30, v31);
                                    v91 = sub_403ff0();
                                    g_43ca08 = 1;
                                    v92 = *((char *)v56 - 24);
                                    *(char *)&v61 = *((char *)v56 - 24);
                                    *(unsigned int *)((char *)v56 - 16) = v91;
                                    g_434d30 = v92;
                                    sub_4165d0();
                                    blit_back_to_front(0);
                                    g_43b652 = 1;
                                    g_434d30 = v61;
                                    v90 = sub_4165d0();
                                }
                                else
                                {
                                    wait_since(v30, v31);
                                    *(unsigned int *)((char *)v56 - 16) = sub_403ff0();
                                    v90 = blit_back_to_front(&g_43ca40);
                                }
                            }
                            *(unsigned short *)((char *)v56 - 4) = *(short *)((char *)v56 - 4) + 1;
                            v73 = _INSERT(v90, 0, *(short *)((char *)v56 - 4));
                            v70 = 5;
                            v71 = *(short *)((char *)v56 - 10);
                            v72 = (unsigned short)v73;
                        } while (*(short *)((char *)v56 - 10) > (short)v73);
                    }
                }
                else
                {
                    if (*(short *)((char *)v56 - 10) < *(short *)((char *)v56 - 4))
                    {
                        v93 = *(short *)((char *)v56 - 2);
                        v94 = (v93 + 1) * 16;
                        v95 = 24;
                        v96 = v93 * 16;
                        v97 = v93 * 8;
                        v98 = v93 * 16;
                        *(unsigned int *)((char *)v56 - 56) = v94;
                        *(unsigned int *)((char *)v56 - 52) = v98;
                        v99 = v149;
                        v100 = v151;
                        do
                        {
                            v101 = _ccall(v95, v96, v97, 0);
                            v31 = v101 | 0x202 | v54 & 0x400 | v99 * 0x200000 & 0x200000 | v100 * 0x40000 & 0x40000;
                            v30 = v98;
                            v29 = v94;
                            v28 = v64;
                            v27 = v61;
                            v26 = &v31;
                            v25 = v56;
                            v23 = v63;
                            v102 = *(int *)((char *)v56 - 32) + *(int *)((char *)v56 - 20);
                            v103 = *(int *)((char *)v56 - 28) + *(int *)((char *)v56 - 20);
                            v104 = 16;
                            do
                            {
                                v105 = v104;
                                *v102 = *v103;
                                v106 = v102 + 1;
                                v107 = v103 + 1;
                                *v106 = *v107;
                                v108 = v106 + 1;
                                v109 = v107 + 1;
                                *v108 = *v109;
                                v110 = v108 + 1;
                                v111 = v109 + 1;
                                *v110 = *v111;
                                v102 = (char *)v110 - 652;
                                v103 = (char *)v111 - 652;
                                v104 = v105 - 1;
                            } while (v104);
                            v63 = v23;
                            v113 = v31;
                            v54 = (v113 >> 10 & 1 ? 0xffffffff : 1);
                            v99 = v113 >> 21 & 1;
                            v100 = v113 >> 18 & 1;
                            *(unsigned int *)((char *)v56 - 20) = *(int *)((char *)v56 - 20) - 16;
                            v114 = *(short *)((char *)v56 - 4);
                            v115 = sub_403a90(&g_43ca40, v114 * 16, *(int *)((char *)v56 - 52), (v114 + 1) * 16, *(int *)((char *)v56 - 56));
                            *(unsigned short *)((char *)v56 - 6) = *(short *)((char *)v56 - 6) + 1;
                            if (!(*((char *)v56 - 6) & 7))
                            {
                                v31 = 2;
                                v30 = *(int *)((char *)v56 - 16);
                                if (*(int *)((char *)v56 - 24))
                                {
                                    v62 = 1;
                                    wait_since(v30, v31);
                                    v116 = sub_403ff0();
                                    g_43ca08 = 1;
                                    v117 = *((char *)v56 - 24);
                                    *(char *)&v61 = *((char *)v56 - 24);
                                    *(unsigned int *)((char *)v56 - 16) = v116;
                                    g_434d30 = v117;
                                    sub_4165d0();
                                    blit_back_to_front(0);
                                    g_43b652 = 1;
                                    g_434d30 = v61;
                                    v115 = sub_4165d0();
                                }
                                else
                                {
                                    wait_since(v30, v31);
                                    *(unsigned int *)((char *)v56 - 16) = sub_403ff0();
                                    v115 = blit_back_to_front(&g_43ca40);
                                }
                            }
                            *(unsigned short *)((char *)v56 - 4) = *(short *)((char *)v56 - 4) - 1;
                            v98 = _INSERT(v115, 0, *(short *)((char *)v56 - 4));
                            v95 = 5;
                            v96 = *(short *)((char *)v56 - 10);
                            v97 = (unsigned short)v98;
                        } while (*(short *)((char *)v56 - 10) < (unsigned short)v98);
                    }
                }
            }
            else
            {
                if (*(short *)((char *)v56 - 8) > *(short *)((char *)v56 - 2))
                {
                    v118 = *(short *)((char *)v56 - 4);
                    v119 = (v118 + 1) * 16;
                    v120 = 24;
                    v121 = v118 * 16;
                    v122 = v118 * 8;
                    v123 = v118 * 16;
                    *(unsigned int *)((char *)v56 - 48) = v119;
                    *(unsigned int *)((char *)v56 - 44) = v123;
                    v124 = v149;
                    v125 = v151;
                    do
                    {
                        v126 = _ccall(v120, v121, v122, 0);
                        v31 = v126 | 0x202 | v54 & 0x400 | v124 * 0x200000 & 0x200000 | v125 * 0x40000 & 0x40000;
                        v30 = v123;
                        v29 = v119;
                        v28 = v64;
                        v27 = v61;
                        v26 = &v31;
                        v25 = v56;
                        v23 = v63;
                        v127 = *(int *)((char *)v56 - 32) + *(int *)((char *)v56 - 20);
                        v128 = *(int *)((char *)v56 - 28) + *(int *)((char *)v56 - 20);
                        v129 = 16;
                        do
                        {
                            v130 = v129;
                            *v127 = *v128;
                            v131 = v127 + 1;
                            v132 = v128 + 1;
                            *v131 = *v132;
                            v133 = v131 + 1;
                            v134 = v132 + 1;
                            *v133 = *v134;
                            v135 = v133 + 1;
                            v136 = v134 + 1;
                            *v135 = *v136;
                            v127 = (char *)v135 - 652;
                            v128 = (char *)v136 - 652;
                            v129 = v130 - 1;
                        } while (v129);
                        v63 = v23;
                        v138 = v31;
                        v54 = (v138 >> 10 & 1 ? 0xffffffff : 1);
                        v124 = v138 >> 21 & 1;
                        v125 = v138 >> 18 & 1;
                        *(unsigned int *)((char *)v56 - 20) = *(int *)((char *)v56 - 20) - 0x2800;
                        v139 = *(short *)((char *)v56 - 2);
                        v140 = sub_403a90(&g_43ca40, *(int *)((char *)v56 - 44), v139 * 16, *(int *)((char *)v56 - 48), (v139 + 1) * 16);
                        *(unsigned short *)((char *)v56 - 6) = *(short *)((char *)v56 - 6) + 1;
                        if (!(*((char *)v56 - 6) & 7))
                        {
                            v31 = 2;
                            v30 = *(int *)((char *)v56 - 16);
                            if (*(int *)((char *)v56 - 24))
                            {
                                v62 = 1;
                                wait_since(v30, v31);
                                v141 = sub_403ff0();
                                g_43ca08 = 1;
                                v142 = *((char *)v56 - 24);
                                *(char *)&v61 = *((char *)v56 - 24);
                                *(unsigned int *)((char *)v56 - 16) = v141;
                                g_434d30 = v142;
                                sub_4165d0();
                                blit_back_to_front(0);
                                g_43b652 = 1;
                                g_434d30 = v61;
                                v140 = sub_4165d0();
                            }
                            else
                            {
                                wait_since(v30, v31);
                                *(unsigned int *)((char *)v56 - 16) = sub_403ff0();
                                v140 = blit_back_to_front(&g_43ca40);
                            }
                        }
                        *(unsigned short *)((char *)v56 - 2) = *(short *)((char *)v56 - 2) + 1;
                        v123 = _INSERT(v140, 0, *(short *)((char *)v56 - 2));
                        v120 = 5;
                        v121 = *(short *)((char *)v56 - 8);
                        v122 = (unsigned short)v123;
                    } while (*(short *)((char *)v56 - 8) > (short)v123);
                }
                else if (*(short *)((char *)v56 - 8) < *(short *)((char *)v56 - 2))
                {
                    v143 = *(short *)((char *)v56 - 4);
                    v144 = (v143 + 1) * 16;
                    v145 = 24;
                    v146 = v143 * 16;
                    v147 = v143 * 8;
                    v148 = v143 * 16;
                    *(unsigned int *)((char *)v56 - 40) = v144;
                    *(unsigned int *)((char *)v56 - 36) = v148;
                    v150 = v149;
                    v152 = v151;
                    do
                    {
                        v153 = _ccall(v145, v146, v147, 0);
                        v31 = v153 | 0x202 | v54 & 0x400 | v150 * 0x200000 & 0x200000 | v152 * 0x40000 & 0x40000;
                        v30 = v148;
                        v29 = v144;
                        v28 = v64;
                        v27 = v61;
                        v26 = &v31;
                        v25 = v56;
                        v23 = v63;
                        v154 = *(int *)((char *)v56 - 32) + *(int *)((char *)v56 - 20);
                        v155 = *(int *)((char *)v56 - 28) + *(int *)((char *)v56 - 20);
                        v156 = 16;
                        do
                        {
                            v157 = v156;
                            *v154 = *v155;
                            v158 = v154 + 1;
                            v159 = v155 + 1;
                            *v158 = *v159;
                            v160 = v158 + 1;
                            v161 = v159 + 1;
                            *v160 = *v161;
                            v162 = v160 + 1;
                            v163 = v161 + 1;
                            *v162 = *v163;
                            v154 = (char *)v162 - 652;
                            v155 = (char *)v163 - 652;
                            v156 = v157 - 1;
                        } while (v156);
                        v63 = v23;
                        v165 = v31;
                        v54 = (v165 >> 10 & 1 ? 0xffffffff : 1);
                        v150 = v165 >> 21 & 1;
                        v152 = v165 >> 18 & 1;
                        *(unsigned int *)((char *)v56 - 20) = *(int *)((char *)v56 - 20) + 0x2800;
                        v166 = *(short *)((char *)v56 - 2);
                        v167 = sub_403a90(&g_43ca40, *(int *)((char *)v56 - 36), v166 * 16, *(int *)((char *)v56 - 40), (v166 + 1) * 16);
                        *(unsigned short *)((char *)v56 - 6) = *(short *)((char *)v56 - 6) + 1;
                        if (!(*((char *)v56 - 6) & 7))
                        {
                            v31 = 2;
                            v30 = *(int *)((char *)v56 - 16);
                            if (*(int *)((char *)v56 - 24))
                            {
                                v62 = 1;
                                wait_since(v30, v31);
                                v168 = sub_403ff0();
                                g_43ca08 = 1;
                                v169 = *((char *)v56 - 24);
                                *(char *)&v61 = *((char *)v56 - 24);
                                *(unsigned int *)((char *)v56 - 16) = v168;
                                g_434d30 = v169;
                                sub_4165d0();
                                blit_back_to_front(0);
                                g_43b652 = 1;
                                g_434d30 = v61;
                                v167 = sub_4165d0();
                            }
                            else
                            {
                                wait_since(v30, v31);
                                *(unsigned int *)((char *)v56 - 16) = sub_403ff0();
                                v167 = blit_back_to_front(&g_43ca40);
                            }
                        }
                        *(unsigned short *)((char *)v56 - 2) = *(short *)((char *)v56 - 2) - 1;
                        v148 = _INSERT(v167, 0, *(short *)((char *)v56 - 2));
                        v145 = 5;
                        v146 = *(short *)((char *)v56 - 8);
                        v147 = (unsigned short)v148;
                    } while (*(short *)((char *)v56 - 8) < (unsigned short)v148);
                }
            }
            if (!*(short *)((char *)v56 - 12))
                break;
            *(unsigned short *)((char *)v56 - 12) = *(short *)((char *)v56 - 12) - 2;
        }
        blit_back_to_front(0);
        sub_41cdd0(g_43b630);
        sub_41cdd0(g_43487c);
        if (*(int *)((char *)v56 - 24))
        {
            g_43ca08 = 1;
            g_434d30 = *((char *)v56 - 24);
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    case 2:
        v53.field_-20 = v170.field_-20;
        g_43b62e = 1;
        v171 = &v53;
        v49 = g_434d30;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0(v63, v62, v61);
        }
        pal_restore(v63, v62, v61);
        v43 = sub_41cdb0(g_43487c) + 1064;
        iter = &v8;
        v44 = sub_41cdb0(g_43b630) + 1064;
        sub_403860(1);
        for (v173 = 300; v173; iter += 1)
        {
            v173 -= 1;
            *iter = 0;
        }
        v48 = sub_403ff0();
        sub_403a70(&g_43ca40, 640, 480, 0, 0);
        g_43235c = 1;
        v52 = 0;
        do
        {
            sub_403860(2);
            v176 = sub_403860(2);
            v177 = _INSERT(v62, 0, (int)(v176 * 40 + ((int)(v176 * 40) >> 31 & 0xff)) >> 8);
            v178 = sub_403860(2);
            v179 = (int)(v178 * 30 + ((int)(v178 * 30) >> 31 & 0xff)) >> 8;
            v180 = _INSERT(CONCAT(v179 * 40, 0), 0, v179 * 40 + (unsigned short)v177);
            if (*((char *)v171 + v180 - 1232))
            {
                v181 = 0;
                do
                {
                    *(unsigned short *)&v180 = (unsigned short)v180 + 1;
                    if ((short)v180 >= 1200)
                        *(unsigned short *)&v180 = 0;
                    v61 = (short)v180;
                    if (!*((char *)v171 + v61 - 1232))
                    {
                        *(short *)&v177 = (short)v180 % 40;
                        v179 = (short)v180 / 40;
                        break;
                    }
                    v181 += 1;
                } while (v181 < 1200);
            }
            v182 = (short)v180;
            v183 = v179;
            v184 = (short)v177;
            *(unsigned int *)((char *)v171 - 20) = v183;
            *(unsigned int *)((char *)v171 - 16) = v184;
            *((char *)v171 + v182 - 1232) = 1;
            v185 = -(v183 * 640) + v184 + 19160;
            v186 = v185 * 16;
            *(unsigned int *)((char *)v171 - 24) = v186;
            v187 = _ccall(24, v185 * 16, v185 * 8, 0);
            v7 = v187 | 0x202 | v54 & 0x400 | v174 * 0x200000 & 0x200000 | v175 * 0x40000 & 0x40000;
            v6 = v186;
            v5 = v182;
            v4 = v184;
            v3 = v61;
            v2 = &v7;
            v1 = v171;
            v62 = v177;
            v0 = v180;
            v188 = *(int *)((char *)v171 - 32) + *(int *)((char *)v171 - 24);
            v189 = *(int *)((char *)v171 - 28) + *(int *)((char *)v171 - 24);
            v190 = 16;
            do
            {
                v191 = v190;
                *v188 = *v189;
                v192 = v188 + 1;
                v193 = v189 + 1;
                *v192 = *v193;
                v194 = v192 + 1;
                v195 = v193 + 1;
                *v194 = *v195;
                v196 = v194 + 1;
                v197 = v195 + 1;
                *v196 = *v197;
                v188 = (char *)v196 - 652;
                v189 = (char *)v197 - 652;
                v190 = v191 - 1;
            } while (v190);
            v171 = v1;
            v199 = v7;
            v54 = (v199 >> 10 & 1 ? 0xffffffff : 1);
            v174 = v199 >> 21 & 1;
            v175 = v199 >> 18 & 1;
            sub_403a90(&g_43ca40, *(int *)((char *)v171 - 16) * 16, *(int *)((char *)v171 - 20) * 16, (*(int *)((char *)v171 - 16) + 1) * 16, (*(int *)((char *)v171 - 20) + 1) * 16);
            if (!(*((char *)v171 - 2) & 31))
            {
                if (*(int *)((char *)v171 - 8))
                {
                    v62 = 1;
                    wait_since(*(int *)((char *)v171 - 12), 1);
                    v200 = sub_403ff0();
                    g_43ca08 = 1;
                    v201 = *((char *)v171 - 8);
                    *(char *)&v61 = *((char *)v171 - 8);
                    *(unsigned int *)((char *)v171 - 12) = v200;
                    g_434d30 = v201;
                    sub_4165d0();
                    blit_back_to_front(0);
                    g_43b652 = 1;
                    g_434d30 = v61;
                    sub_4165d0();
                }
                else
                {
                    wait_since(*(int *)((char *)v171 - 12), 1);
                    *(unsigned int *)((char *)v171 - 12) = sub_403ff0();
                    blit_back_to_front(&g_43ca40);
                }
            }
            *(unsigned short *)((char *)v171 - 2) = *(short *)((char *)v171 - 2) + 1;
        } while (*(short *)((char *)v171 - 2) < 1200);
        blit_back_to_front(0);
        sub_41cdd0(g_43b630);
        sub_41cdd0(g_43487c);
        if (*(int *)((char *)v171 - 8))
        {
            g_43ca08 = 1;
            g_434d30 = *((char *)v171 - 8);
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    case 3:
        v53.field_-28 = v202.field_-28;
        g_43b62e = 1;
        v203 = &v53;
        v40 = v61;
        v39 = v62;
        v47 = g_434d30;
        v38 = v63;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0(v38, v39, v40);
        }
        pal_restore(v38, v39, v40);
        v44 = sub_41cdb0(g_43487c) + 1064;
        v51 = 0;
        v45 = sub_41cdb0(g_43b630) + 1064;
        do
        {
            v204 = sub_403ff0();
            v205 = *(int *)((char *)v203 - 4);
            v206 = *(int *)((char *)v203 - 4);
            *(unsigned int *)((char *)v203 - 20) = v204;
            if (!v205)
            {
                *(unsigned int *)((char *)v203 - 40) = *(int *)((char *)v203 - 28) + 10256;
                v207 = *(int *)((char *)v203 - 24) + 10256;
                *(char **)((char *)v203 - 36) = v207;
                v208 = _ccall(6, v206, 0, 0);
                v37 = v208 | 0x202 | v54 & 0x400 | v174 * 0x200000 & 0x200000 | v175 * 0x40000 & 0x40000;
                v36 = v207;
                v35 = v209;
                v34 = v210;
                count2 = v61;
                v32 = &v37;
                v31 = v203;
                v30 = v62;
                v29 = v63;
                iter1 = *(int *)((char *)v203 - 40);
                iter2 = *(int *)((char *)v203 - 36);
                v213 = 15;
                do
                {
                    v214 = v213;
                    v215 = 20;
                    do
                    {
                        v216 = v215;
                        *iter1 = *iter2;
                        iter1 += 32;
                        iter2 += 32;
                        v215 = v216 - 1;
                    } while (v215);
                    iter1 += 19840;
                    iter2 += 19840;
                    v213 = v214 - 1;
                } while (v213);
                v218 = v37;
                v54 = (v218 >> 10 & 1 ? 0xffffffff : 1);
                v174 = v218 >> 21 & 1;
                v175 = v218 >> 18 & 1;
            }
            else
            {
                *(int *)((char *)v203 - 32) = *(int *)((char *)v203 - 4);
                *(unsigned int *)((char *)v203 - 12) = *(int *)((char *)v203 - 28) + *(int *)((char *)v203 - 4) + 10256;
                v219 = *(int *)((char *)v203 - 24) + *(int *)((char *)v203 - 4);
                v220 = v219 + 10256;
                *(char **)((char *)v203 - 8) = v220;
                v221 = _ccall(3, v219, 10256, 0);
                v37 = v221 | 0x202 | v54 & 0x400 | v174 * 0x200000 & 0x200000 | v175 * 0x40000 & 0x40000;
                v36 = v220;
                v35 = v209;
                v34 = v210;
                count2 = v61;
                v32 = &v37;
                v31 = v203;
                v30 = v62;
                v29 = v63;
                v222 = *(int *)((char *)v203 - 12);
                v223 = *(int *)((char *)v203 - 8);
                v224 = _INSERT(*(int *)((char *)v203 - 32), 1, 0);
                do
                {
                    if ((char)v224 < 16 && (char)*(char *)((void*)&v224 + 1) < 16)
                    {
                        v225 = 15;
                        do
                        {
                            v226 = v225;
                            v227 = 20;
                            do
                            {
                                v228 = v227;
                                *v222 = *v223;
                                v222 += 32;
                                v223 += 32;
                                v227 = v228 - 1;
                            } while (v227);
                            v222 += 19840;
                            v223 += 19840;
                            v225 = v226 - 1;
                        } while (v225);
                    }
                    v222 = *(int *)((char *)v203 - 12) + 639;
                    *(char **)((char *)v203 - 12) = v222;
                    v230 = *(int *)((char *)v203 - 8);
                    v223 = v230 + 639;
                    *(char **)((char *)v203 - 8) = v223;
                    v231 = _INSERT(v224, 1, *(char *)((void*)&v224 + 1) + 1);
                    v232 = _INSERT(v231, 0, (char)v231 - 1);
                    v233 = _ccall(16, *(char *)((void*)&v224 + 1) + 1, 0, v230 + 639 < v230);
                    v234 = _ccall(4, 19, (char)v231 - 1, 0, v233);
                    v224 = v232;
                } while (!(v234 & 1));
                do
                {
                    if ((char)v232 >= 240 && (char)*(char *)((void*)&v232 + 1) < 16)
                    {
                        v235 = 15;
                        do
                        {
                            v236 = v235;
                            v237 = 20;
                            do
                            {
                                v238 = v237;
                                *v222 = *v223;
                                v222 += 32;
                                v223 += 32;
                                v237 = v238 - 1;
                            } while (v237);
                            v222 += 19840;
                            v223 += 19840;
                            v235 = v236 - 1;
                        } while (v235);
                    }
                    v222 = *(int *)((char *)v203 - 12) - 641;
                    *(char **)((char *)v203 - 12) = v222;
                    v240 = *(int *)((char *)v203 - 8);
                    v223 = v240 - 641;
                    *(char **)((char *)v203 - 8) = v223;
                    v241 = _INSERT(v232, 0, (char)v232 - 1);
                    v242 = _INSERT(v241, 1, *(char *)((void*)&v241 + 1) - 1);
                    v243 = _ccall(19, (char)v232 - 1, 0, v240 - 641 < v240);
                    v244 = _ccall(4, 19, *(char *)((void*)&v241 + 1) - 1, 0, v243);
                    v232 = v242;
                } while (!(v244 & 1));
                do
                {
                    if ((char)v242 >= 240 && (char)*(char *)((void*)&v242 + 1) >= 240)
                    {
                        v245 = 15;
                        do
                        {
                            v246 = v245;
                            v247 = 20;
                            do
                            {
                                v248 = v247;
                                *v222 = *v223;
                                v222 += 32;
                                v223 += 32;
                                v247 = v248 - 1;
                            } while (v247);
                            v222 += 19840;
                            v223 += 19840;
                            v245 = v246 - 1;
                        } while (v245);
                    }
                    v222 = *(int *)((char *)v203 - 12) - 639;
                    *(char **)((char *)v203 - 12) = v222;
                    v250 = *(int *)((char *)v203 - 8);
                    v223 = v250 - 639;
                    *(char **)((char *)v203 - 8) = v223;
                    v251 = _INSERT(v242, 1, *(char *)((void*)&v242 + 1) - 1);
                    v252 = _INSERT(v251, 0, (char)v251 + 1);
                    v253 = _ccall(19, *(char *)((void*)&v242 + 1) - 1, 0, v250 - 639 < v250);
                    v254 = _ccall(4, 16, (char)v251 + 1, 0, v253);
                    v242 = v252;
                } while (!(v254 & 1));
                do
                {
                    if ((char)v252 < 16 && (char)*(char *)((void*)&v252 + 1) >= 240)
                    {
                        v255 = 15;
                        do
                        {
                            v256 = v255;
                            v257 = 20;
                            do
                            {
                                v258 = v257;
                                *v222 = *v223;
                                v222 += 32;
                                v223 += 32;
                                v257 = v258 - 1;
                            } while (v257);
                            v222 += 19840;
                            v223 += 19840;
                            v255 = v256 - 1;
                        } while (v255);
                    }
                    v222 = *(int *)((char *)v203 - 12) + 641;
                    *(char **)((char *)v203 - 12) = v222;
                    v260 = *(int *)((char *)v203 - 8);
                    v223 = v260 + 641;
                    *(char **)((char *)v203 - 8) = v223;
                    v261 = _ccall(16, (char)v252 + 1, 0, v260 + 641 < v260);
                    v262 = _ccall(4, 16, (char)((_INSERT(v252, 0, (char)v252 + 1) & 0xffff) >> 8) + 1, 0, v261);
                } while (!(v262 & 1));
                v263 = v37;
                v54 = (v263 >> 10 & 1 ? 0xffffffff : 1);
                v174 = v263 >> 21 & 1;
                v175 = v263 >> 18 & 1;
            }
            if (*(int *)((char *)v203 - 16))
            {
                g_43ca08 = 1;
                *(char *)&v61 = *((char *)v203 - 16);
                g_434d30 = *((char *)v203 - 16);
                sub_4165d0();
                if (g_43b628 <= 8 || !(*((char *)v203 - 4) & 1))
                    blit_back_to_front(0);
                g_43b652 = 1;
                g_434d30 = v61;
                sub_4165d0();
                if (g_43b628 > 8 && *((char *)v203 - 4) & 1)
                    continue;
            }
            else
            {
                if (g_43b628 > 8 && *((char *)v203 - 4) & 1)
                    continue;
                blit_back_to_front(0);
            }
            wait_since(*(int *)((char *)v203 - 20), 3);
        } while ((*(unsigned int *)((char *)v203 - 4) = *(int *)((char *)v203 - 4) + 1, *(int *)((char *)v203 - 4) <= 32));
        sub_41cdd0(g_43b630);
        sub_41cdd0(g_43487c);
        if (*(int *)((char *)v203 - 16))
        {
            g_43ca08 = 1;
            g_434d30 = *((char *)v203 - 16);
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    case 4:
        v53.field_-28 = v264.field_-28;
        g_43b62e = 1;
        v265 = &v53;
        v40 = v61;
        v39 = v62;
        v47 = g_434d30;
        v38 = v63;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0(v38, v39, v40);
        }
        pal_restore(v38, v39, v40);
        v41 = sub_41cdb0(g_43487c) + 1064;
        v48 = 0;
        v42 = sub_41cdb0(g_43b630) + 1064;
        do
        {
            *(unsigned int *)((char *)v265 - 28) = sub_403ff0();
            *(unsigned int *)((char *)v265 - 32) = 0;
            *(unsigned int *)((char *)v265 - 24) = 0;
            do
            {
                v268 = *(int *)((char *)v265 - 12);
                v269 = *(int *)((char *)v265 - 32);
                *(unsigned int *)((char *)v265 - 20) = v268 - *(int *)((char *)v265 - 32);
                if ((int)(v268 - v269) >= 0)
                {
                    v270 = *(int *)((char *)v265 - 24) + *(int *)((char *)v265 - 20);
                    v271 = *(int *)((char *)v265 - 40) + v270 + 10256;
                    v272 = v270 + *(int *)((char *)v265 - 36) + 10256;
                    *(char **)((char *)v265 - 8) = v271;
                    *(char **)((char *)v265 - 4) = v272;
                    if (!*(int *)((char *)v265 - 20))
                    {
                        v273 = _ccall(6, *(int *)((char *)v265 - 20), 0, 0);
                        v37 = v273 | 0x202 | v54 & 0x400 | v174 * 0x200000 & 0x200000 | v175 * 0x40000 & 0x40000;
                        v36 = v272;
                        v35 = v271;
                        v34 = v267;
                        count2 = v61;
                        v32 = &v37;
                        v31 = v265;
                        v30 = v62;
                        v29 = v63;
                        v274 = *(int *)((char *)v265 - 8);
                        v275 = *(int *)((char *)v265 - 4);
                        v276 = 15;
                        do
                        {
                            v277 = v276;
                            *v274 = *v275;
                            v274 += 0x5000;
                            v275 += 0x5000;
                            v276 = v277 - 1;
                        } while (v276);
                        v54 = (v37 >> 10 & 1 ? 0xffffffff : 1);
                    }
                    else
                    {
                        v279 = _ccall(6, *(int *)((char *)v265 - 20), 0, 0);
                        v37 = v279 | 0x202 | v54 & 0x400 | v174 * 0x200000 & 0x200000 | v175 * 0x40000 & 0x40000;
                        v36 = v272;
                        v35 = v271;
                        v34 = v267;
                        count2 = v61;
                        v32 = &v37;
                        v31 = v265;
                        v30 = v62;
                        v29 = v63;
                        node = *(int *)((char *)v265 - 8);
                        v281 = *(int *)((char *)v265 - 4);
                        v282 = _INSERT(*(int *)((char *)v265 - 20), 1, 0);
                        do
                        {
                            if ((char)v282 < 16 && (char)*(char *)((void*)&v282 + 1) < 16)
                            {
                                v283 = 15;
                                do
                                {
                                    v284 = v283;
                                    *node = *v281;
                                    node += 0x5000;
                                    v281 += 0x5000;
                                    v283 = v284 - 1;
                                } while (v283);
                            }
                            node = *(int *)((char *)v265 - 8) + 639;
                            *(char **)((char *)v265 - 8) = node;
                            v286 = *(int *)((char *)v265 - 4);
                            v281 = v286 + 639;
                            *(char **)((char *)v265 - 4) = v281;
                            v287 = _INSERT(v282, 1, *(char *)((void*)&v282 + 1) + 1);
                            v288 = _INSERT(v287, 0, (char)v287 - 1);
                            v289 = _ccall(16, *(char *)((void*)&v282 + 1) + 1, 0, v286 + 639 < v286);
                            v290 = _ccall(4, 19, (char)v287 - 1, 0, v289);
                            v282 = v288;
                        } while (!(v290 & 1));
                        do
                        {
                            if ((char)v288 >= 240 && (char)*(char *)((void*)&v288 + 1) < 16)
                            {
                                v291 = 15;
                                do
                                {
                                    v292 = v291;
                                    *node = *v281;
                                    node += 0x5000;
                                    v281 += 0x5000;
                                    v291 = v292 - 1;
                                } while (v291);
                            }
                            node = *(int *)((char *)v265 - 8) - 641;
                            *(char **)((char *)v265 - 8) = node;
                            v294 = *(int *)((char *)v265 - 4);
                            v281 = v294 - 641;
                            *(char **)((char *)v265 - 4) = v281;
                            v295 = _INSERT(v288, 0, (char)v288 - 1);
                            v296 = _INSERT(v295, 1, *(char *)((void*)&v295 + 1) - 1);
                            v297 = _ccall(19, (char)v288 - 1, 0, v294 - 641 < v294);
                            v298 = _ccall(4, 19, *(char *)((void*)&v295 + 1) - 1, 0, v297);
                            v288 = v296;
                        } while (!(v298 & 1));
                        do
                        {
                            if ((char)v296 >= 240 && (char)*(char *)((void*)&v296 + 1) >= 240)
                            {
                                v299 = 15;
                                do
                                {
                                    v300 = v299;
                                    *node = *v281;
                                    node += 0x5000;
                                    v281 += 0x5000;
                                    v299 = v300 - 1;
                                } while (v299);
                            }
                            node = *(int *)((char *)v265 - 8) - 639;
                            *(char **)((char *)v265 - 8) = node;
                            v302 = *(int *)((char *)v265 - 4);
                            v281 = v302 - 639;
                            *(char **)((char *)v265 - 4) = v281;
                            v303 = _INSERT(v296, 1, *(char *)((void*)&v296 + 1) - 1);
                            v304 = _INSERT(v303, 0, (char)v303 + 1);
                            v305 = _ccall(19, *(char *)((void*)&v296 + 1) - 1, 0, v302 - 639 < v302);
                            v306 = _ccall(4, 16, (char)v303 + 1, 0, v305);
                            v296 = v304;
                        } while (!(v306 & 1));
                        do
                        {
                            if ((char)v304 < 16 && (char)*(char *)((void*)&v304 + 1) >= 240)
                            {
                                v307 = 15;
                                do
                                {
                                    v308 = v307;
                                    *node = *v281;
                                    node += 0x5000;
                                    v281 += 0x5000;
                                    v307 = v308 - 1;
                                } while (v307);
                            }
                            node = *(int *)((char *)v265 - 8) + 641;
                            *(char **)((char *)v265 - 8) = node;
                            v310 = *(int *)((char *)v265 - 4);
                            v281 = v310 + 641;
                            *(char **)((char *)v265 - 4) = v281;
                            v311 = _ccall(16, (char)v304 + 1, 0, v310 + 641 < v310);
                            v312 = _ccall(4, 16, (char)((_INSERT(v304, 0, (char)v304 + 1) & 0xffff) >> 8) + 1, 0, v311);
                        } while (!(v312 & 1));
                        v54 = (v37 >> 10 & 1 ? 0xffffffff : 1);
                    }
                }
                *(unsigned int *)((char *)v265 - 24) = *(int *)((char *)v265 - 24) + 32;
                *(unsigned int *)((char *)v265 - 32) = *(int *)((char *)v265 - 32) + 1;
            } while (*(int *)((char *)v265 - 24) < 640);
            if (*(int *)((char *)v265 - 16))
            {
                g_43ca08 = 1;
                *(char *)&v61 = *((char *)v265 - 16);
                g_434d30 = *((char *)v265 - 16);
                sub_4165d0();
                if (g_43b628 <= 8 || *((char *)v265 - 12) & 1)
                    blit_back_to_front(0);
                g_43b652 = 1;
                g_434d30 = v61;
                sub_4165d0();
                if (g_43b628 > 8 && !(*((char *)v265 - 12) & 1))
                    continue;
            }
            else
            {
                if (g_43b628 > 8 && !(*((char *)v265 - 12) & 1))
                    continue;
                blit_back_to_front(0);
            }
            wait_since(*(int *)((char *)v265 - 28), 3);
        } while ((*(unsigned int *)((char *)v265 - 12) = *(int *)((char *)v265 - 12) + 1, *(int *)((char *)v265 - 12) < 52));
        sub_41cdd0(g_43b630);
        sub_41cdd0(g_43487c);
        if (*(int *)((char *)v265 - 16))
        {
            g_43ca08 = 1;
            g_434d30 = *((char *)v265 - 16);
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    case 5:
        pal_restore();
        trans_in_dither();
        return;
    case 6:
        pal_restore();
        sub_419d10();
        return;
    case 7:
        v53.field_-24 = v313.field_-24;
        g_43b62e = 1;
        v314 = &v53;
        v41 = v61;
        v40 = v62;
        v49 = g_434d30;
        v39 = v63;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0(v39, v40, v41);
        }
        pal_restore(v39, v40, v41);
        v42 = sub_41cdb0(g_43487c) + 1064;
        v48 = 0;
        v45 = 56;
        v43 = sub_41cdb0(g_43b630) + 1064;
        do
        {
            *(unsigned int *)((char *)v314 - 16) = sub_403ff0();
            sub_403a70(&g_43ca40, 640, 480, 0, 0);
            v315 = *(short *)((char *)v314 - 12);
            *(unsigned short *)((char *)v314 - 28) = 16;
            do
            {
                v318 = v315;
                *(unsigned int *)((char *)v314 - 4) = v318;
                *(unsigned int *)((char *)v314 - 20) = v318;
                if ((int)v318 >= 0 && (int)v318 < 640)
                {
                    v319 = _ccall(6, v318, 640, 0);
                    v38 = v319 | 0x202 | v54 & 0x400 | v174 * 0x200000 & 0x200000 | v175 * 0x40000 & 0x40000;
                    v37 = v318;
                    v36 = v316;
                    v35 = v317;
                    v34 = v61;
                    count2 = &v38;
                    v32 = v314;
                    v31 = v62;
                    v30 = v63;
                    v320 = *(int *)((char *)v314 - 36) + *(int *)((char *)v314 - 20);
                    v321 = *(int *)((char *)v314 - 32) + *(int *)((char *)v314 - 20);
                    v322 = 480;
                    do
                    {
                        v323 = v322;
                        *v320 = *v321;
                        v320 += 640;
                        v321 += 640;
                        v316 = v323 - 1;
                        v322 = v316;
                    } while (v323 != 1);
                    v54 = (v38 >> 10 & 1 ? 0xffffffff : 1);
                    sub_403a90(&g_43ca40, *(int *)((char *)v314 - 4), 0, *(int *)((char *)v314 - 4) + 1, 480);
                }
                v315 = (unsigned short)*(int *)((char *)v314 - 4) - 15;
                v324 = *(short *)((char *)v314 - 28);
                *(unsigned short *)((char *)v314 - 28) = *(short *)((char *)v314 - 28) - 1;
            } while ((v324 - 1) * 0x10000);
            if (*(int *)((char *)v314 - 8))
            {
                v325 = *((char *)v314 - 8);
                *(char *)&v61 = *((char *)v314 - 8);
                v62 = 1;
                g_43ca08 = 1;
                g_434d30 = v325;
                sub_4165d0();
                blit_back_to_front(0);
                g_43b652 = 1;
                g_434d30 = v61;
                sub_4165d0();
            }
            else
            {
                blit_back_to_front(&g_43ca40);
            }
            wait_since(*(int *)((char *)v314 - 16), 2);
            *(unsigned short *)((char *)v314 - 12) = *(short *)((char *)v314 - 12) + 16;
            v326 = *(short *)((char *)v314 - 24);
            *(unsigned short *)((char *)v314 - 24) = *(short *)((char *)v314 - 24) - 1;
        } while ((v326 - 1) * 0x10000);
        sub_41cdd0(g_43487c);
        sub_41cdd0(g_43b630);
        if (*(int *)((char *)v314 - 8))
        {
            g_43ca08 = 1;
            g_434d30 = *((char *)v314 - 8);
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    case 8:
        v53.field_-28 = v327.field_-28;
        g_43b62e = 1;
        v328 = &v53;
        v40 = v61;
        v39 = v62;
        v49 = g_434d30;
        v38 = v63;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0(v38, v39, v40);
        }
        pal_restore(v38, v39, v40);
        v41 = sub_41cdb0(g_43487c) + 1064;
        v47 = 0;
        v43 = 56;
        v42 = sub_41cdb0(g_43b630) + 1064;
        do
        {
            *(unsigned int *)((char *)v328 - 24) = sub_403ff0();
            sub_403a70(&g_43ca40, 640, 480, 0, 0);
            v329 = *(short *)((char *)v328 - 16);
            *(unsigned short *)((char *)v328 - 2) = 0;
            *(unsigned short *)((char *)v328 - 12) = v329;
            do
            {
                if (*(short *)((char *)v328 - 12) >= 0 && *(short *)((char *)v328 - 12) < 640)
                {
                    v330 = *(short *)((char *)v328 - 12);
                    *(unsigned int *)((char *)v328 - 20) = v330;
                    v331 = *(short *)((char *)v328 - 2);
                    v332 = g_429fa0[v331];
                    v333 = v332 + v330;
                    *(unsigned int *)((char *)v328 - 28) = v333;
                    v334 = _ccall(3, v332, v330, 0);
                    v37 = v334 | 0x202 | v54 & 0x400 | v174 * 0x200000 & 0x200000 | v175 * 0x40000 & 0x40000;
                    v36 = v330;
                    v35 = v333;
                    v34 = v331;
                    count2 = v61;
                    v32 = &v37;
                    v31 = v328;
                    v30 = v62;
                    v29 = v63;
                    v335 = *(int *)((char *)v328 - 40) + *(int *)((char *)v328 - 28);
                    v336 = *(int *)((char *)v328 - 36) + *(int *)((char *)v328 - 28);
                    v337 = 120;
                    do
                    {
                        v338 = v337;
                        *v335 = *v336;
                        v339 = v335 + 4;
                        v340 = v336 + 4;
                        *v339 = *v340;
                        v341 = v339 + 4;
                        v342 = v340 + 4;
                        *v341 = *v342;
                        v343 = v341 + 4;
                        v344 = v342 + 4;
                        *v343 = *v344;
                        v335 = v343 + 2548;
                        v336 = v344 + 2548;
                        v337 = v338 - 1;
                    } while (v337);
                    v54 = (v37 >> 10 & 1 ? 0xffffffff : 1);
                    sub_403a90(&g_43ca40, *(int *)((char *)v328 - 20), 0, *(int *)((char *)v328 - 20) + 16, 480);
                }
                *(unsigned short *)((char *)v328 - 12) = *(short *)((char *)v328 - 12) - 16;
                *(unsigned short *)((char *)v328 - 2) = *(short *)((char *)v328 - 2) + 1;
            } while (*(short *)((char *)v328 - 2) < 16);
            if (*(int *)((char *)v328 - 8))
            {
                v346 = *((char *)v328 - 8);
                *(char *)&v61 = *((char *)v328 - 8);
                v62 = 1;
                g_43ca08 = 1;
                g_434d30 = v346;
                sub_4165d0();
                blit_back_to_front(0);
                g_43b652 = 1;
                g_434d30 = v61;
                sub_4165d0();
            }
            else
            {
                blit_back_to_front(&g_43ca40);
            }
            wait_since(*(int *)((char *)v328 - 24), 2);
            *(unsigned short *)((char *)v328 - 16) = *(short *)((char *)v328 - 16) + 16;
            v347 = *(short *)((char *)v328 - 32);
            *(unsigned short *)((char *)v328 - 32) = *(short *)((char *)v328 - 32) - 1;
        } while ((v347 - 1) * 0x10000);
        sub_41cdd0(g_43487c);
        sub_41cdd0(g_43b630);
        if (*(int *)((char *)v328 - 8))
        {
            g_43ca08 = 1;
            g_434d30 = *((char *)v328 - 8);
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    case 9:
        v53.field_-24 = v348.field_-24;
        g_43b62e = 1;
        v349 = &v53;
        v41 = v61;
        v40 = v62;
        v51 = g_434d30;
        v39 = v63;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0(v39, v40, v41);
        }
        pal_restore(v39, v40, v41);
        v43 = sub_41cdb0(g_43487c) + 1064;
        v46 = 1;
        v44 = 0;
        v45 = sub_41cdb0(g_43b630) + 1064;
        v42 = GetTickCount();
        do
        {
            count = GetTickCount();
            v351 = count - *(int *)((char *)v349 - 36);
            if (v351 >= 200)
            {
                *(unsigned int *)((char *)v349 - 20) = 0;
                v351 = 200;
            }
            v352 = v351 * 16 / 200;
            if (*(int *)((char *)v349 - 28) != v352)
            {
                *(unsigned int *)((char *)v349 - 28) = v352;
                v353 = (int)(v352 * 480 + ((int)(v352 * 480) >> 31 & 15)) >> 4;
                *(int *)((char *)v349 - 8) = v353;
                v354 = 480 - v353;
                v355 = v354 >> 31;
                v356 = v354 - v355 >> 1;
                v357 = v354 - v356;
                *(int *)((char *)v349 - 12) = v356;
                *(unsigned int *)((char *)v349 - 16) = v357;
                *(unsigned int *)((char *)v349 - 12) = v356 * 160;
                v358 = v357 * 5;
                v359 = v358 * 32;
                *(unsigned int *)((char *)v349 - 16) = v359;
                v360 = _ccall(24, v358 * 32, v358 * 16, 0);
                v38 = v360 | 0x202 | v54 & 0x400 | v174 * 0x200000 & 0x200000 | v175 * 0x40000 & 0x40000;
                v37 = v359;
                v36 = v357;
                v35 = v355;
                v34 = v61;
                count2 = &v38;
                v32 = v349;
                v31 = v62;
                v30 = v63;
                v361 = *(int *)((char *)v349 - 32);
                v362 = *(int *)((char *)v349 - 12);
                if (*(int *)((char *)v349 - 12))
                {
                    for (v363 = v361; v362; v363 = v364)
                    {
                        v362 -= 1;
                        *v361 = 0xe4e4e4e4;
                        v364 = v361 + 1;
                        v361 = v364;
                    }
                }
                v365 = *(int *)((char *)v349 - 8);
                if (*(int *)((char *)v349 - 8))
                {
                    do
                    {
                        v366 = v365;
                        v367 = ((unsigned int)(480 * (*(int *)((char *)v349 - 8) - v366)) / (unsigned int)*(int *)((char *)v349 - 8)) * 640 + *(int *)((char *)v349 - 24);
                        for (v368 = 160; v368; v367 += 1)
                        {
                            v368 -= 1;
                            *v363 = *v367;
                            v363 += 1;
                        }
                        v365 = v366 - 1;
                    } while (v365);
                }
                if (*(int *)((char *)v349 - 16))
                {
                    for (v369 = *(int *)((char *)v349 - 16); v369; v363 += 1)
                    {
                        v369 -= 1;
                        *v363 = 0xe4e4e4e4;
                    }
                }
                v54 = (v38 >> 10 & 1 ? 0xffffffff : 1);
                if (*(int *)((char *)v349 - 4))
                {
                    v370 = *((char *)v349 - 4);
                    v371 = *((char *)v349 - 4);
                    v62 = 1;
                    g_43ca08 = 1;
                    g_434d30 = v370;
                    sub_4165d0();
                    blit_back_to_front(0);
                    g_43b652 = 1;
                    g_434d30 = v371;
                    sub_4165d0();
                }
                else
                {
                    blit_back_to_front(0);
                }
            }
            v61 = v372;
        } while (*(int *)((char *)v349 - 20));
        sub_41cdd0(g_43487c);
        sub_41cdd0(g_43b630);
        if (*(int *)((char *)v349 - 4))
        {
            g_43ca08 = 1;
            g_434d30 = *((char *)v349 - 4);
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    case 10:
        v53.field_-14 = v373.field_-14;
        g_43b62e = 1;
        v374 = &v53;
        v45 = v61;
        v44 = v62;
        v49 = g_434d30;
        v43 = v63;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0(v43, v44, v45);
        }
        pal_restore(v43, v44, v45);
        v46 = sub_41cdb0(g_43487c) + 1064;
        v51 = 0;
        v47 = sub_41cdb0(g_43b630) + 1064;
        do
        {
            v375 = sub_403ff0();
            *(unsigned int *)((char *)v374 - 12) = v375;
            v380 = _ccall(v376, v377, v378, v379);
            v42 = v380 | 0x202 | v54 & 0x400 | v174 * 0x200000 & 0x200000 | v175 * 0x40000 & 0x40000;
            v41 = v375;
            v40 = v381;
            v39 = v382;
            v38 = v61;
            v37 = &v42;
            v36 = v374;
            v35 = v62;
            v34 = v63;
            v383 = *(int *)((char *)v374 - 20) + *(int *)((char *)v374 - 4);
            v384 = *(int *)((char *)v374 - 16) + *(int *)((char *)v374 - 4);
            v385 = 0x4b00;
            do
            {
                v386 = v385;
                *v383 = *v384;
                v383 += 16;
                v384 += 16;
                v385 = v386 - 1;
            } while (v385);
            v388 = v42;
            v54 = (v388 >> 10 & 1 ? 0xffffffff : 1);
            v174 = v388 >> 21 & 1;
            v175 = v388 >> 18 & 1;
            if (*(int *)((char *)v374 - 8))
            {
                g_43ca08 = 1;
                *(char *)&v61 = *((char *)v374 - 8);
                g_434d30 = *((char *)v374 - 8);
                sub_4165d0();
                if (g_43b628 <= 8 || *((char *)v374 - 4) & 1)
                    blit_back_to_front(0);
                g_43b652 = 1;
                g_434d30 = v61;
                sub_4165d0();
                if (g_43b628 > 8 && !(*((char *)v374 - 4) & 1))
                    continue;
            }
            else
            {
                if (g_43b628 > 8 && !(*((char *)v374 - 4) & 1))
                    continue;
                blit_back_to_front(0);
            }
            wait_since(*(int *)((char *)v374 - 12), 4);
        } while ((*(unsigned int *)((char *)v374 - 4) = *(int *)((char *)v374 - 4) + 1, *(int *)((char *)v374 - 4) < 16));
        sub_41cdd0(g_43487c);
        sub_41cdd0(g_43b630);
        if (*(int *)((char *)v374 - 8))
        {
            g_43ca08 = 1;
            g_434d30 = *((char *)v374 - 8);
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    case 11:
        pal_restore();
        sub_403d00(g_43487c, g_43b630);
        blit_back_to_front(0);
        return;
    case 12:
        pal_restore();
        trans_in_dither();
        return;
    case 13:
        v53.field_-48 = v389.field_-48;
        g_43b62e = 1;
        v390 = &v53;
        v32 = v61;
        v31 = v62;
        v46 = g_434d30;
        v30 = v63;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0(v30, v31, v32);
        }
        pal_restore(v30, v31, v32);
        v38 = sub_41cdb0(g_43487c) + 1064;
        v39 = 1;
        v34 = 0;
        v37 = sub_41cdb0(g_43b630) + 1064;
        count2 = GetTickCount();
        do
        {
            count1 = GetTickCount();
            v392 = count1 - *(int *)((char *)v390 - 72);
            if (v392 >= 700)
            {
                *(unsigned int *)((char *)v390 - 48) = 0;
                v392 = 700;
            }
            v393 = v392 * 384 / 700;
            *(unsigned int *)((char *)v390 - 16) = v393;
            if (*(int *)((char *)v390 - 0x44) != v393)
            {
                *(unsigned int *)((char *)v390 - 0x44) = v393;
                v394 = sub_41caa0(0);
                *(int *)((char *)v390 - 8) = (unsigned int)(*(int *)((char *)v390 - 16) * v394) >> 15;
                if ((unsigned int)*(int *)((char *)v390 - 8) > 320)
                    *(unsigned int *)((char *)v390 - 8) = 320;
                v395 = sub_41cb00(0);
                v396 = (unsigned int)(*(int *)((char *)v390 - 16) * v395) >> 15;
                *(unsigned int *)((char *)v390 - 4) = v396;
                *(unsigned int *)((char *)v390 - 36) = v396;
                if ((unsigned int)*(int *)((char *)v390 - 4) > 240)
                    *(unsigned int *)((char *)v390 - 4) = 240;
                *(unsigned int *)((char *)v390 - 32) = 1;
                do
                {
                    *(short *)&v62 = *(short *)((char *)v390 - 32);
                    v397 = sub_41cb00(v62);
                    *(int *)((char *)v390 - 12) = (unsigned int)(*(int *)((char *)v390 - 16) * v397) >> 15;
                    if ((unsigned int)*(int *)((char *)v390 - 12) > 240)
                        *(unsigned int *)((char *)v390 - 12) = 240;
                    v398 = sub_41caa0(v62);
                    *(int *)((char *)v390 - 24) = (unsigned int)(*(int *)((char *)v390 - 16) * v398) >> 15;
                    if ((unsigned int)*(int *)((char *)v390 - 24) > 320)
                        *(unsigned int *)((char *)v390 - 24) = 320;
                    if (*(int *)((char *)v390 - 12) == *(int *)((char *)v390 - 4))
                        *(int *)((char *)v390 - 8) = *(int *)((char *)v390 - 24);
                    v399 = 0;
                    if ((unsigned int)*(int *)((char *)v390 - 12) < (unsigned int)*(int *)((char *)v390 - 4) && (unsigned int)*(int *)((char *)v390 - 24) > (unsigned int)*(int *)((char *)v390 - 8) && *(int *)((char *)v390 - 8) && *(int *)((char *)v390 - 4) || *(int *)((char *)v390 - 32) == 180 && (unsigned int)*(int *)((char *)v390 - 12) < (unsigned int)*(int *)((char *)v390 - 4) && *(int *)((char *)v390 - 8) && *(int *)((char *)v390 - 4))
                        v399 = 1;
                    if (v399)
                    {
                        *(unsigned int *)((char *)v390 - 28) = -(*(int *)((char *)v390 - 4) * 640) - *(int *)((char *)v390 - 8) + 153920;
                        v400 = *(int *)((char *)v390 - 8) * 2;
                        *(unsigned int *)((char *)v390 - 64) = v400;
                        *(unsigned int *)((char *)v390 - 40) = v400;
                        v401 = *(int *)((char *)v390 - 4);
                        v402 = *(int *)((char *)v390 - 12);
                        v403 = v401 - *(int *)((char *)v390 - 12);
                        *(unsigned int *)((char *)v390 - 60) = v403;
                        *(unsigned int *)((char *)v390 - 44) = v403;
                        v404 = _ccall(6, v401, v402, 0);
                        v29 = v404 | 0x202 | v54 & 0x400 | v174 * 0x200000 & 0x200000 | v175 * 0x40000 & 0x40000;
                        v28 = v403;
                        v27 = v399;
                        v26 = v405;
                        v25 = v61;
                        v24 = &v29;
                        v23 = v390;
                        v22 = v62;
                        v21 = v63;
                        v406 = *(int *)((char *)v390 - 56) + *(int *)((char *)v390 - 28);
                        v407 = *(int *)((char *)v390 - 52) + *(int *)((char *)v390 - 28);
                        v408 = *(int *)((char *)v390 - 44);
                        do
                        {
                            v409 = v408;
                            v20 = v406;
                            v19 = v407;
                            v410 = *(int *)((char *)v390 - 40);
                            v411 = v410 >> 1;
                            v412 = _ccall(2, 27, v410 >> 1, v410, 0);
                            if (v412 & 1)
                            {
                                *(char *)v407 = *(char *)v406;
                                v407 += 1;
                                v406 += 1;
                            }
                            v413 = v411 >> 1;
                            v414 = _ccall(2, 27, v411 >> 1, v411, 0);
                            if (v414 & 1)
                            {
                                *(short *)v407 = *(short *)v406;
                                v407 += 2;
                                v406 += 2;
                            }
                            if (v413)
                            {
                                for (; v413; v406 += 4)
                                {
                                    v413 -= 1;
                                    *(int *)v407 = *(int *)v406;
                                    v407 += 4;
                                }
                            }
                            v407 = v19 + 640;
                            v406 = v20 + 640;
                            v408 = v409 - 1;
                        } while (v408);
                        v415 = v23;
                        v416 = v29;
                        v417 = *(int *)((char *)v415 - 12);
                        v418 = *(int *)((char *)v415 - 64);
                        v419 = *(int *)((char *)v415 - 60);
                        *(unsigned int *)((char *)v415 - 40) = v418;
                        *(unsigned int *)((char *)v415 - 44) = v419;
                        v420 = v417 * 640 - *(int *)((char *)v415 - 8);
                        v421 = v420 + 153920;
                        *(unsigned int *)((char *)v415 - 28) = v421;
                        v422 = _ccall(3, v420, 153920, 0);
                        v29 = v422 | 0x202 | (v416 >> 10 & 1 ? 0xffffffff : 1) & 0x400 | (v416 >> 21 & 1) * 0x200000 & 0x200000 | (v416 >> 18 & 1) * 0x40000 & 0x40000;
                        v28 = v421;
                        v27 = v418;
                        v26 = v419;
                        v24 = &v29;
                        v23 = v415;
                        v423 = *(int *)((char *)v415 - 56) + *(int *)((char *)v415 - 28);
                        v424 = *(int *)((char *)v415 - 52) + *(int *)((char *)v415 - 28);
                        v425 = *(int *)((char *)v415 - 44);
                        do
                        {
                            v426 = v425;
                            v20 = v423;
                            v19 = v424;
                            v427 = *(int *)((char *)v415 - 40);
                            v428 = v427 >> 1;
                            v429 = _ccall(2, 27, v427 >> 1, v427, 0);
                            if (v429 & 1)
                            {
                                *(char *)v424 = *(char *)v423;
                                v424 += 1;
                                v423 += 1;
                            }
                            v430 = v428 >> 1;
                            v431 = _ccall(2, 27, v428 >> 1, v428, 0);
                            if (v431 & 1)
                            {
                                *(short *)v424 = *(short *)v423;
                                v424 += 2;
                                v423 += 2;
                            }
                            if (v430)
                            {
                                for (; v430; v423 += 4)
                                {
                                    v430 -= 1;
                                    *(int *)v424 = *(int *)v423;
                                    v424 += 4;
                                }
                            }
                            v424 = v19 + 640;
                            v423 = v20 + 640;
                            v425 = v426 - 1;
                        } while (v425);
                        v390 = v23;
                        v62 = v22;
                        v63 = v21;
                        v54 = (v29 >> 10 & 1 ? 0xffffffff : 1);
                        v432 = *(int *)((char *)v390 - 12);
                        *(int *)((char *)v390 - 8) = *(int *)((char *)v390 - 24);
                        *(unsigned int *)((char *)v390 - 4) = v432;
                    }
                    *(unsigned int *)((char *)v390 - 32) = *(int *)((char *)v390 - 32) + 1;
                } while (*(int *)((char *)v390 - 32) < 181);
                if (*(int *)((char *)v390 - 20))
                {
                    v433 = *((char *)v390 - 20);
                    v434 = *((char *)v390 - 20);
                    v62 = 1;
                    g_43ca08 = 1;
                    g_434d30 = v433;
                    sub_4165d0();
                    blit_back_to_front(0);
                    g_43b652 = 1;
                    g_434d30 = v434;
                    sub_4165d0();
                }
                else
                {
                    v435 = *(int *)((char *)v390 - 36);
                    sub_403a70(&g_43ca40, 320 - v435, 240 - v435, v435 + 320, v435 + 240);
                    blit_back_to_front(&g_43ca40);
                }
            }
            v61 = v436;
        } while (*(int *)((char *)v390 - 48));
        sub_41cdd0(g_43b630);
        sub_41cdd0(g_43487c);
        if (*(int *)((char *)v390 - 20))
        {
            g_43ca08 = 1;
            g_434d30 = *((char *)v390 - 20);
            sub_4165d0();
        }
        g_43b62e = 0;
        show_back();
        return;
    case 14:
        sub_41bc40(0, 1);
        return;
    case 15:
        sub_41bc40(1, 1);
        return;
    case 16:
        sub_41bc40(2, 1);
        return;
    case 17:
        sub_41bc40(3, 1);
        return;
    case 18:
        v53.field_-1c = v437.field_-1c;
        g_43b62e = 1;
        v438 = &v53;
        v51 = g_434d30;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0(v63, v62, v61);
        }
        pal_restore(v63, v62, v61);
        v44 = sub_41cdb0(g_43487c) + 1064;
        v439 = &v18;
        v440 = 120;
        for (v45 = sub_41cdb0(g_43b630) + 1064; v440; v439 += 1)
        {
            v440 -= 1;
            *v439 = 0;
        }
        v46 = 30;
        do
        {
            v441 = sub_403ff0();
            *(int *)((char *)v438 - 8) = 0;
            *(unsigned int *)((char *)v438 - 12) = v441;
            do
            {
                v442 = sub_403860(2);
                v443 = (int)(v442 * 30 + ((int)(v442 * 30) >> 31 & 0xff)) >> 8;
                while (1)
                {
                    v444 = *(int *)((char *)v438 - 8) + v443;
                    if (!*((char *)v438 + v444 - 508))
                        break;
                    v62 = 30;
                    v443 = (v443 + 1) % 30;
                }
                *((char *)v438 + v444 - 508) = 1;
                if (v444 >= 0 && v444 < 480)
                {
                    v445 = v444 * 5;
                    v446 = v445 * 128;
                    *(unsigned int *)((char *)v438 - 16) = v446;
                    v447 = _ccall(24, v445 * 128, v445 * 64, 0);
                    v17 = v447 | 0x202 | v54 & 0x400 | v174 * 0x200000 & 0x200000 | v175 * 0x40000 & 0x40000;
                    v16 = v446;
                    v15 = 0;
                    v14 = v443;
                    v13 = v61;
                    v12 = &v17;
                    v11 = v438;
                    v10 = v62;
                    v9 = v439;
                    v448 = *(int *)((char *)v438 - 28) + *(int *)((char *)v438 - 16);
                    v449 = *(int *)((char *)v438 - 24) + *(int *)((char *)v438 - 16);
                    for (v450 = 160; v450; v449 += 1)
                    {
                        v450 -= 1;
                        *v448 = *v449;
                        v448 += 1;
                    }
                    v61 = v13;
                    v438 = v11;
                    v62 = v10;
                    v439 = v9;
                    v54 = (v17 >> 10 & 1 ? 0xffffffff : 1);
                }
                *(unsigned int *)((char *)v438 - 8) = *(int *)((char *)v438 - 8) + 30;
            } while (*(int *)((char *)v438 - 8) < 480);
            if (*(int *)((char *)v438 - 4))
            {
                v451 = *((char *)v438 - 4);
                *(char *)&v61 = *((char *)v438 - 4);
                v62 = 1;
                g_43ca08 = 1;
                g_434d30 = v451;
                sub_4165d0();
                blit_back_to_front(0);
                g_43b652 = 1;
                g_434d30 = v61;
                sub_4165d0();
            }
            else
            {
                blit_back_to_front(0);
            }
            wait_since(*(int *)((char *)v438 - 12), 4);
            v452 = *(int *)((char *)v438 - 20);
            *(unsigned int *)((char *)v438 - 20) = *(int *)((char *)v438 - 20) - 1;
        } while (v452 != 1);
        sub_41cdd0(g_43b630);
        sub_41cdd0(g_43487c);
        if (*(int *)((char *)v438 - 4))
        {
            g_43ca08 = 1;
            g_434d30 = *((char *)v438 - 4);
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    case 19:
        trans_in_fade();
        return;
    case 20:
        trans_in_fade();
        return;
    case 21:
        trans_in_fade();
        return;
    case 22:
        sub_41c180(0, 12);
        return;
    case 23:
        sub_41c180(1, 12);
        return;
    case 24:
        sub_41c180(2, 12);
        return;
    case 25:
        sub_41c180(3, 12);
        return;
    case 26:
        sub_41c180(0, 4);
        return;
    case 27:
        sub_41c180(1, 4);
        return;
    case 28:
        sub_41c180(2, 4);
        return;
    case 29:
        sub_41c180(3, 4);
        return;
    case 30:
        v43 = v453;
        sub_40fb80(v43, v63, v62, v61);
        sub_403d00(g_43487c, g_43b630);
        g_43b62e = 1;
        v454 = g_434d30;
        if (v454)
        {
            g_43b652 = 1;
            sub_4165d0();
        }
        v42 = g_432384;
        v46 = (g_43ba30 == 40000 ? g_440488 : g_4403f0)();
        g_4402e0(v46, g_43bdf8, 0);
        RealizePalette(v43);
        g_43c62c = sub_41cdb0(g_43487c);
        v45 = 1;
        g_4324fc = g_43c62c + 1064;
        v46 = GetTickCount();
        do
        {
            v455 = GetTickCount() - v46;
            v47 = sub_403ff0();
            if (v455 > 1200)
            {
                v45 = 0;
                v455 = 1200;
            }
            v456 = 1200 - v455;
            v44 = v456 * 320 / 1200;
            v457 = v456 * 240 / 1200;
            v458 = g_43c624 * v455 / 1200;
            if (g_43b628 <= 8)
            {
                sub_40f360(v458, 0);
            }
            else
            {
                v459 = 0;
                do
                {
                    index = v459 + 4;
                    (&g_43c64c)[index] = v458 * *(v459 + (char *)&g_434890) / g_43c624;
                    (&g_43c64d)[index] = (int)(v458 * (&g_43488d)[index]) / g_43c624;
                    (&g_43c64e)[index] = (int)(v458 * (&g_43488e)[index]) / g_43c624;
                    v459 = index;
                } while (v459 < 912);
                v461 = 912;
                do
                {
                    v462 = (&g_434891)[v461];
                    (&g_43c650.peRed)[v461] = *(v461 + (char *)&g_434890);
                    v461 += 4;
                    v463 = (&g_43488e)[v461];
                    (&g_43c64d)[v461] = v462;
                    (&g_43c64e)[v461] = v463;
                } while (v461 < 944);
                AnimatePalette(g_43bdf8, 0, 236, &g_43c650.peRed);
                SetPaletteEntries(g_43bdf8, 0, 236, &g_43c650.peRed);
            }
            v464 = g_43c62c;
            v465 = g_4324fc;
            if (v454)
            {
                g_43ca08 = 1;
                g_434d30 = v454;
                sub_4165d0();
                v464 = g_43c62c;
                v465 = g_4324fc;
            }
            if (g_43ba30 == 40000)
            {
                v34 = g_4324f4 - v457 * 2;
                count2 = g_4324f2 - v44 * 2;
                v32 = v457;
                v31 = v44;
                v30 = g_43b62c;
                v29 = g_43b62a;
                v28 = g_43b640 + g_43be90;
                v27 = g_43b642;
            }
            else
            {
                v34 = g_4324f4 - v457 * 2;
                count2 = g_4324f2 - v44 * 2;
                v32 = v457;
                v31 = v44;
                v30 = g_43b62c;
                v29 = g_43b62a;
                v28 = 0;
                v27 = 0;
            }
            StretchDIBits(v43, v27, v28, v29, v30, v31, v32, count2, v34, v465, v464, DIB_PAL_COLORS, SRCCOPY);
            wait_since(v47, 2);
            if (v454)
            {
                g_43b652 = 1;
                g_434d30 = v454;
                sub_4165d0();
            }
        } while (v45);
        sub_41cdd0(g_43487c);
        g_4403f8(g_432384, v43);
        DrawMenuBar(g_432384);
        if (v454)
        {
            g_43ca08 = 1;
            g_434d30 = v454;
            sub_4165d0();
        }
        g_43b62e = 0;
        pal_restore();
        return;
    case 31:
        sub_40fb80();
        sub_403d00(g_43487c, g_43b630);
        blit_back_to_front(0);
        sub_4035d0();
        pal_fade_from_black(4);
        return;
    case 32:
        sub_40e790(&g_43ba40, &g_434890, 1);
        return;
    default:
        trans_in_fade();
        return;
    }
}
