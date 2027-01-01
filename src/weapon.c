/******************************************************************************/
// Syndicate Wars Fan Expansion, source port of the classic game from Bullfrog.
/******************************************************************************/
/** @file weapon.c
 *     Weapons related functions.
 * @par Purpose:
 *     Implement functions for handling weapons.
 * @par Comment:
 *     None.
 * @author   Tomasz Lis
 * @date     27 May 2022 - 12 Jun 2023
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#include "weapon.h"

#include "bfmath.h"
#include "bfmemory.h"
#include "bfendian.h"
#include "bffile.h"
#include "bfini.h"
#include "bfutility.h"
#include "ssampply.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "engincam.h"
#include "engincolour.h"
#include "enginsngtxtr.h"
#include "engintrns.h"
#include "enginzoom.h"

#include "bigmap.h"
#include "bmbang.h"
#include "bmcrater.h"
#include "building.h"
#include "campaign.h"
#include "game.h"
#include "packet.h"
#include "game_data.h"
#include "game_speed.h"
#include "guitext.h"
#include "matrix.h"
#include "network.h"
#include "thing.h"
#include "pepgroup.h"
#include "player.h"
#include "plyr_net.h"
#include "research.h"
#include "thing_search.h"
#include "tngcolisn.h"
#include "wadfile.h"
#include "sound.h"
#include "swlog.h"
#include "vehicle.h"
/******************************************************************************/

struct WeaponDef weapon_defs[] = {
    { 0,    0,  0,  0,   0,  0, 0, 0, WEPDFLG_None,          0, 0,     0,     0,  0},
    { 5,   50,  4,  5,   8, 10, 1, 1, WEPDFLG_CanPurchease, 16, 1,    40,    40, 10},
    { 8,  100,  3,  8,  20, 10, 1, 1, WEPDFLG_CanPurchease, 17, 1,   120,   120, 10},
    { 9,  200,  5,  8,   2, 10, 2, 2, WEPDFLG_CanPurchease|0x01|0x02, 19, 7,   370,   370, 10},
    { 9,  200,  5,  8,   2, 10, 2, 2, WEPDFLG_CanPurchease|0x01|0x02, 20, 7,   420,   420, 10},
    {12,  800, 30,  8, 300, 10, 1, 1, WEPDFLG_CanPurchease,  24, 1,   750,   750, 10},
    { 6,  800, 40,  8, 600, 10, 1, 1, WEPDFLG_CanPurchease,  21, 3,  1000,  1000, 10},
    { 1,    0, 10,  8,   2, 10, 1, 1, WEPDFLG_CanPurchease,  15, 9,   150,   150, 10},
    { 4,   80,  1, 16,   6,  5, 0, 0, WEPDFLG_CanPurchease,  23, 2,   160,   160, 10},
    { 0, 9999,  3, 16,   4,  5, 0, 0, WEPDFLG_CanPurchease,  29, 7,   200,   200, 10},
    { 6,  800, 40,  8, 600, 10, 0, 0, WEPDFLG_CanPurchease,  33, 2,   100,   100, 10},
    { 6,  800, 40,  8, 600, 10, 0, 0, WEPDFLG_CanPurchease,  30, 2,    80,    80, 10},
    { 4,  300,  5, 16,   4,  5, 0, 0, WEPDFLG_CanPurchease,  25, 7,   620,   620, 10},
    { 4, 9999, 40, 16, 200,  5, 0, 0, WEPDFLG_CanPurchease,  27, 1,   480,   480, 10},
    { 4, 9999,  5, 16,   4,  5, 0, 0, WEPDFLG_None,          25, 2,   400,   400, 10},
    {16, 1300, 80,  8, 200, 10, 1, 1, WEPDFLG_CanPurchease,  28, 1,   300,   300, 10},
    { 4, 9999,  5, 16,   4,  5, 0, 0, WEPDFLG_CanPurchease,  35, 3,  1050,  1050, 10},
    {10,  550,  2, 16,   4,  5, 0, 0, WEPDFLG_CanPurchease,  26,10,  2000,  2000, 10},
    {10,   50,  1,  8,   4,  5, 0, 0, WEPDFLG_CanPurchease,  18, 1,   100,   100, 10},
    { 4, 9999,  1, 16,   4,  5, 0, 0, WEPDFLG_None,          24, 6,   850,   850, 10},
    {11, 1500, 10, 16,   4,  5, 0, 0, WEPDFLG_CanPurchease,  38, 6, 65535, 65535, 10},
    { 2,    0, 10,  8,   2, 10, 1, 1, WEPDFLG_CanPurchease,  41, 9,   450,   450, 10},
    { 8, 9999, 20, 16, 200,  5, 0, 0, WEPDFLG_CanPurchease,  39, 6,  1100,  1100, 10},
    { 0, 9999,  1, 16,   4,  5, 0, 0, WEPDFLG_None,          14,10,    80,    80, 10},
    { 4, 9999,  1, 16, 200,  5, 0, 0, WEPDFLG_CanPurchease,  37, 6,  1200,  1200, 10},
    { 8,   25, 80, 16, 600,  5, 0, 0, WEPDFLG_CanPurchease,  40, 6,  1300,  1300, 10},
    { 2,  500, 50, 16, 600,  5, 0, 0, WEPDFLG_CanPurchease,  36, 6,   650,   650, 10},
    { 1, 9999,  1, 16,  60,  5, 0, 0, WEPDFLG_CanPurchease,  22, 5,    30,    30, 10},
    { 1, 9999,  1, 16,  60,  5, 0, 0, WEPDFLG_CanPurchease,  31, 5,   130,   130, 10},
    {10,   50,  1,  8,   4,  5, 0, 0, WEPDFLG_CanPurchease,  32, 1,   950,   950, 10},
    { 4, 9999,  1, 16,   4,  5, 0, 0, WEPDFLG_CanPurchease,  34, 5,  1000,  1000, 10},
    { 0,    0,  0, 16,   4,  5, 0, 0, WEPDFLG_None,          72, 5,  3000,    10,  8},
    { 0,    0,  0, 16,   4,  5, 0, 0, WEPDFLG_None,          72, 5,  3000,    10,  8},
};

/** Tank rocket weapon settings.
 */
ushort weapon_tank_rocket_ReFireDelay = 20;

ubyte weapon_tech_level[33] = {
  0, 1, 1, 3, 3, 5, 6, 2, 4, 3, 3, 2, 4, 4, 255, 5, 7, 8, 1, 255, 9, 6, 6, 255, 8, 7, 5, 2, 6, 7, 5, 255, 255,
};

ushort weapon_nrg[WEP_TYPES_COUNT] = {
  0, 2, 4, 1, 1, 6, 7, 0,
  2, 1, 6, 6, 3, 3, 0, 3,
  1, 2, 2, 0, 2, 1, 4, 0,
  3, 5, 5, 1, 1, 2, 3, 0,
};

ushort weapon_range[WEP_TYPES_COUNT] = {
  0, 3, 4, 5, 5, 6, 3, 1,
  2, 0, 3, 3, 2, 2, 2, 8,
  7, 5, 0, 0, 6, 1, 3, 0,
  2, 3, 5, 0, 0, 0, 0, 0,
};

ushort weapon_damage[WEP_TYPES_COUNT] = {
  0, 1, 3, 4, 4, 5, 7, 0,
  2, 0, 0, 0, 1, 7, 0, 7,
  8, 6, 2, 0, 8, 0, 0, 0,
  0, 0, 5, 0, 0, 6, 0, 0,
};

ubyte weapon_sound[WEP_TYPES_COUNT] = {
   0, 10, 11, 14, 13, 16, 37, 12,
  36, 17, 18, 19, 20, 22, 22, 21,
  23, 15, 25,  0, 24, 26, 27,  0,
  28, 29, 30, 31, 32, 33, 34,  0,
};

ubyte weapon_sound_z[WEP_TYPES_COUNT] = {
   0, 10, 11, 14, 13, 16, 37, 35,
  36, 17, 18, 19, 20, 22, 22, 21,
  23, 15, 25,  0, 24, 35, 27,  0,
  28, 29, 30, 31, 32, 33, 34,  0,
};

struct WeaponDefAdd weapon_defs_a[33] = {0};
struct TbNamedEnum weapon_names[33] = {0};

short persuaded_person_weapons_sell_cost_permil = 0;

short low_energy_alarm_level = 50;

enum WeaponsConfigCmd {
    CCWep_WeaponsCount = 1,
    CCWep_Name,
    CCWep_Category,
    CCWep_RangeBlocks,
    CCWep_HitDamage,
    CCWep_ReFireDelay,
    CCWep_Weight,
    CCWep_EnergyUsed,
    CCWep_Accuracy,
    CCWep_TargetType,
    CCWep_TargetMode,
    CCWep_Sprite,
    CCWep_Cost,
    CCWep_Funding,
    CCWep_PercentPerDay,
};

const struct TbNamedEnum weapons_conf_common_cmds[] = {
  {"WeaponsCount",	CCWep_WeaponsCount},
  {NULL,		0},
};

const struct TbNamedEnum weapons_conf_weapon_cmds[] = {
  {"Name",			CCWep_Name},
  {"Category",	    CCWep_Category},
  {"RangeBlocks",	CCWep_RangeBlocks},
  {"HitDamage",		CCWep_HitDamage},
  {"ReFireDelay",	CCWep_ReFireDelay},
  {"Weight",		CCWep_Weight},
  {"EnergyUsed",	CCWep_EnergyUsed},
  {"Accuracy",		CCWep_Accuracy},
  {"TargetType",	CCWep_TargetType},
  {"TargetMode",	CCWep_TargetMode},
  {"Sprite",		CCWep_Sprite},
  {"Cost",			CCWep_Cost},
  {"ResearchFunding",		CCWep_Funding},
  {"ResearchPercentPerDay",	CCWep_PercentPerDay},
  {NULL,		0},
};

extern ubyte byte_1DD8F8;

/******************************************************************************/

void read_weapons_conf_file(void)
{
    char conf_fname[DISKPATH_SIZE];
    PathInfo *pinfo;
    TbFileHandle conf_fh;
    TbBool done;
    int i;
    long k;
    int cmd_num;
    char *conf_buf;
    struct TbIniParser parser;
    int conf_len;
    WeaponType weapons_count, wtype;

    pinfo = &game_dirs[DirPlace_Config];
    snprintf(conf_fname, DISKPATH_SIZE-1, "%s/weapons.ini", pinfo->directory);
    conf_fh = LbFileOpen(conf_fname, Lb_FILE_MODE_READ_ONLY);
    if (conf_fh != INVALID_FILE) {
        conf_len = LbFileLengthHandle(conf_fh);
        if (conf_len > 1024*1024)
            conf_len = 1024*1024;
        conf_buf = LbMemoryAlloc(conf_len+16);
        conf_len = LbFileRead(conf_fh, conf_buf, conf_len);
        LOGSYNC("Processing %s file, %d bytes", conf_fname, conf_len);
        LbFileClose(conf_fh);
    } else {
        LOGERR("Could not open weapons config file, going with defaults.");
        conf_buf = LbMemoryAlloc(16);
        conf_len = 0;
    }
    conf_buf[conf_len] = '\0';
    LbIniParseStart(&parser, conf_buf, conf_len);
#define CONFWRNLOG(format,args...) LOGWARN("%s(line %lu): " format, conf_fname, parser.line_num, ## args)
#define CONFDBGLOG(format,args...) LOGDBG("%s(line %lu): " format, conf_fname, parser.line_num, ## args)
    weapons_count = 0;
    // Parse the [common] section of loaded file
    if (LbIniFindSection(&parser, "common") != Lb_SUCCESS) {
        CONFWRNLOG("Could not find \"[%s]\" section, file skipped.", "common");
        LbIniParseEnd(&parser);
        LbMemoryFree(conf_buf);
        return;
    }
    done = false;
#define COMMAND_TEXT(cmd_num) LbNamedEnumGetName(weapons_conf_common_cmds,cmd_num)
    while (!done)
    {
        // Finding command number in this line
        i = 0;
        cmd_num = LbIniRecognizeKey(&parser, weapons_conf_common_cmds);
        // Now store the config item in correct place
        switch (cmd_num)
        {
        case CCWep_WeaponsCount:
            i = LbIniValueGetLongInt(&parser, &k);
            if (i <= 0) {
                CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                break;
            }
            weapons_count = k;
            CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), weapons_count);
            break;
        case 0: // comment
            break;
        case -1: // end of buffer
        case -3: // end of section
            done = true;
            break;
        default:
            CONFWRNLOG("Unrecognized command.");
            break;
        }
        LbIniSkipToNextLine(&parser);
    }
#undef COMMAND_TEXT

    for (wtype = 0; wtype < weapons_count; wtype++)
    {
        char sect_name[32];
        struct WeaponDef *wdef;
        struct WeaponDefAdd *wdefa;

        // Parse the [weaponN] sections of loaded file
        sprintf(sect_name, "weapon%d", (int)wtype);
        wdef = &weapon_defs[wtype];
        wdefa = &weapon_defs_a[wtype];
        if (LbIniFindSection(&parser, sect_name) != Lb_SUCCESS) {
            CONFWRNLOG("Could not find \"[%s]\" section.", sect_name);
            continue;
        }
        done = false;
#define COMMAND_TEXT(cmd_num) LbNamedEnumGetName(weapons_conf_weapon_cmds,cmd_num)
        while (!done)
        {
            // Finding command number in this line
            i = 0;
            cmd_num = LbIniRecognizeKey(&parser, weapons_conf_weapon_cmds);
            // Now store the config item in correct place
            switch (cmd_num)
            {
            case CCWep_Name:
                i = LbIniValueGetStrWord(&parser, wdefa->Name, sizeof(wdefa->Name));
                if (i <= 0) {
                    CONFWRNLOG("Couldn't read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                CONFDBGLOG("%s \"%s\"", COMMAND_TEXT(cmd_num), (int)wdefa->Name);
                break;
            case CCWep_Category:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                if ((k < 0) || (k > WEP_CATEGORIES_COUNT)) {
                    CONFWRNLOG("Outranged value of \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    k = WEP_CATEGORIES_COUNT;
                }
                wdef->Category = k;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)(wdef->Category));
                break;
            case CCWep_RangeBlocks:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                if ((k < 0) || (k > WEAPON_RANGE_BLOCKS_LIMIT)) {
                    CONFWRNLOG("Outranged value of \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    k = WEAPON_RANGE_BLOCKS_LIMIT;
                }
                wdef->RangeBlocks = k;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)wdef->RangeBlocks);
                break;
            case CCWep_HitDamage:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                wdef->HitDamage = k;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)wdef->HitDamage);
                break;
            case CCWep_ReFireDelay:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                wdef->ReFireDelay = k;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)wdef->ReFireDelay);
                break;
            case CCWep_Weight:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                wdef->Weight = k;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)wdef->Weight);
                break;
            case CCWep_EnergyUsed:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                wdef->EnergyUsed = k;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)wdef->EnergyUsed);
                break;
            case CCWep_Accuracy:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                wdef->Accuracy = k;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)wdef->Accuracy);
                break;
            case CCWep_TargetType:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                wdef->TargetType = k;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)wdef->TargetType);
                break;
            case CCWep_TargetMode:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                wdef->TargetMode = k;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)wdef->TargetMode);
                break;
            case CCWep_Sprite:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                wdef->Sprite = k;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)(wdef->Sprite));
                break;
            case CCWep_Cost:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                wdef->Cost = k / 100;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)wdef->Cost);
                break;
            case CCWep_Funding:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                wdef->Funding = k / 100;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)wdef->Funding);
                break;
            case CCWep_PercentPerDay:
                i = LbIniValueGetLongInt(&parser, &k);
                if (i <= 0) {
                    CONFWRNLOG("Could not read \"%s\" command parameter.", COMMAND_TEXT(cmd_num));
                    break;
                }
                wdef->PercentPerDay = k;
                CONFDBGLOG("%s %d", COMMAND_TEXT(cmd_num), (int)wdef->PercentPerDay);
                break;
            case 0: // comment
                break;
            case -1: // end of buffer
            case -3: // end of section
                done = true;
                break;
            default:
                CONFWRNLOG("Unrecognized command.");
                break;
            }
            LbIniSkipToNextLine(&parser);
        }
#undef COMMAND_TEXT
    }

#undef CONFDBGLOG
#undef CONFWRNLOG
    LbIniParseEnd(&parser);
    LbMemoryFree(conf_buf);

    i = 0;
    for (wtype = WEP_NULL + 1; wtype < weapons_count; wtype++)
    {
        struct WeaponDefAdd *wdefa;

        wdefa = &weapon_defs_a[wtype];
        if (strlen(wdefa->Name) > 0) {
            weapon_names[i].name = wdefa->Name;
            weapon_names[i].num = wtype;
            i++;
        }
    }
    weapon_names[i].name = NULL;
    weapon_names[i].num = 0;
}

const char *weapon_codename(WeaponType wtype)
{
    struct WeaponDefAdd *wdefa;

    if (wtype >= WEP_TYPES_COUNT)
        return "";

    wdefa = &weapon_defs_a[wtype];
    return wdefa->Name;
}

const char *weapon_full_name(WeaponType wtype)
{
    struct Campaign *p_campgn;
    ushort strid;

    if (wtype >= WEP_TYPES_COUNT)
        return "";

    p_campgn = &campaigns[background_type];
    strid = p_campgn->WeaponsTextIdShift + wtype - 1;

    return gui_strings[strid];
}

ushort weapon_sprite_index(WeaponType wtype, TbBool enabled)
{
    ushort sprid;
    struct WeaponDef *wdef;

    if (wtype >= WEP_TYPES_COUNT)
        return 0;

    wdef = &weapon_defs[wtype];
    // Block of normal weapon sprites is 15..41, lighter are 42..68.
    // Sprites added after that have normal image and ligher image adjacent.
    if (enabled) {
        if (wdef->Sprite < 42)
            sprid = 27 + wdef->Sprite;
        else
            sprid = wdef->Sprite + 1;
    } else {
        sprid = 0 + wdef->Sprite;
    }
    return sprid;
}

ushort weapon_sound_name_speech_index(WeaponType wtype)
{
    ushort smp;

    if (wtype >= WEP_TYPES_COUNT)
        return 0;

    if (background_type == 1)
        smp = weapon_sound_z[wtype];
    else
        smp = weapon_sound[wtype];
    return smp;
}

TbBool weapon_is_for_throwing(WeaponType wtype)
{
    return (wtype == WEP_NUCLGREN) || (wtype == WEP_CRAZYGAS) || (wtype == WEP_KOGAS);
}

TbBool weapon_is_for_planting(WeaponType wtype)
{
    return (wtype == WEP_ELEMINE) || (wtype == WEP_EXPLMINE);
}

TbBool weapon_is_for_deploying(WeaponType wtype)
{
    return (wtype == WEP_AIRSTRIKE) || (wtype == WEP_CEREBUSIFF);
}

TbBool weapon_is_for_spreading_on_ground(WeaponType wtype)
{
    return (wtype == WEP_RAZORWIRE) || (wtype == WEP_EXPLWIRE);
}

TbBool weapon_is_deployed_at_wielder_pos(WeaponType wtype)
{
    return weapon_is_for_planting(wtype) ||
      weapon_is_for_deploying(wtype) ||
      weapon_is_for_spreading_on_ground(wtype);
}

TbBool weapon_is_breaking_will(WeaponType wtype)
{
    return (wtype == WEP_PERSUADRTRN) || (wtype == WEP_PERSUADER2);
}

TbBool weapon_is_for_restoration(WeaponType wtype)
{
    return (wtype == WEP_MEDI1) || (wtype == WEP_MEDI2);
}

TbBool weapon_is_self_affecting(WeaponType wtype)
{
    return (wtype == WEP_MEDI1) || (wtype == WEP_MEDI2) || (wtype == WEP_CLONESHLD);
}

TbBool weapon_has_unstackable_effect(WeaponType wtype)
{
    return (wtype == WEP_STASISFLD) || (wtype == WEP_TIMEGUN);
}

ushort weapon_fourpack_index(WeaponType wtype)
{
    switch (wtype)
    {
    case WEP_NUCLGREN:
        return WFRPK_NUCLGREN;
    case WEP_ELEMINE:
        return WFRPK_ELEMINE;
    case WEP_EXPLMINE:
        return WFRPK_EXPLMINE;
    case WEP_KOGAS:
        return WFRPK_KOGAS;
    case WEP_CRAZYGAS:
        return WFRPK_CRAZYGAS;
    }
    return WFRPK_COUNT;
}

TbBool weapon_is_consumable(WeaponType wtype)
{
    ushort fp;

    if ((wtype == WEP_AIRSTRIKE) || (wtype == WEP_CEREBUSIFF)
      || (wtype == WEP_MEDI1) || (wtype == WEP_MEDI2))
        return true;

    fp = weapon_fourpack_index(wtype);
    if (fp < WFRPK_COUNT)
        return true;

    return false;
}

TbBool weapon_has_targetting(WeaponType wtype)
{
    return (wtype == WEP_RAP);
}

TbBool weapon_can_be_charged(WeaponType wtype)
{
    return (wtype == WEP_LASER) || (wtype == WEP_ELLASER)
      || (wtype == WEP_BEAM) || (wtype == WEP_QDEVASTATOR);
}

ubyte weapon_simultaneous_fire_in_group(WeaponType lead_wtype, WeaponType follwr_wtype)
{
    if (weapon_is_for_spreading_on_ground(lead_wtype)) {
        return 0;
    }
    if (weapon_is_for_planting(lead_wtype)) {
        return 0;
    }
    if (weapon_is_for_restoration(lead_wtype) && weapon_is_self_affecting(lead_wtype)) {
        return 0;
    }
    if (weapon_has_unstackable_effect(lead_wtype)) {
        return (lead_wtype == follwr_wtype) ? 3 : 1;
    }
    if (weapon_is_for_deploying(lead_wtype)) {
        if (lead_wtype == WEP_AIRSTRIKE)
            return 0;
        return (lead_wtype == follwr_wtype) ? 1 : 0;
    }
    return 1;
}

TbBool weapons_has_weapon(u32 weapons, WeaponType wtype)
{
    u32 wepflg = 1 << (wtype-1);
    return (weapons & wepflg) != 0;
}

ushort weapons_prev_weapon(u32 weapons, WeaponType last_wtype)
{
    WeaponType wtype;

    if (last_wtype < 2)
        return 0;

    for (wtype = last_wtype - 1; wtype > WEP_NULL; wtype--)
    {
        u32 wepflg = 1 << (wtype-1);
        if ((weapons & wepflg) != 0)
            return wtype;
    }
    return 0;
}

ushort weapons_count_used_slots(u32 weapons)
{
    ushort used_slots;
    WeaponType wtype;

    used_slots = 0;
    for (wtype = WEP_NULL + 1; wtype < WEP_TYPES_COUNT; wtype++)
    {
        if (weapons_has_weapon(weapons, wtype))
            used_slots++;
    }
    return used_slots;
}

void weapons_remove_weapon(u32 *p_weapons, struct WeaponsFourPack *p_fourpacks, WeaponType wtype)
{
    ushort fp;

    *p_weapons &= ~(1 << (wtype-1));

    fp = weapon_fourpack_index(wtype);
    if (fp < WFRPK_COUNT)
        p_fourpacks->Amount[fp] = 0;
}

TbBool weapons_remove_one_from_npc(u32 *p_weapons, WeaponType wtype)
{
    ushort fp;
    TbBool was_last;

    if ((*p_weapons & (1 << (wtype-1))) == 0)
        return false;

    was_last = true;
    fp = weapon_fourpack_index(wtype);
    if (fp < WFRPK_COUNT) {
        was_last = false;
    }
    if (was_last)
        *p_weapons &= ~(1 << (wtype-1));
    return true;
}

TbBool weapons_remove_one(u32 *p_weapons, struct WeaponsFourPack *p_fourpacks, WeaponType wtype)
{
    ushort fp;
    TbBool was_last;

    if ((*p_weapons & (1 << (wtype-1))) == 0)
        return false;

    was_last = true;
    fp = weapon_fourpack_index(wtype);
    if (fp < WFRPK_COUNT) {
        was_last = (p_fourpacks->Amount[fp] <= 1);
        p_fourpacks->Amount[fp]--;
    }
    if (was_last)
        *p_weapons &= ~(1 << (wtype-1));
    return true;
}

/** Remove one weapon from player-controlled person in-game.
 * Player struct contains dumb own array rather than uniform WeaponsFourPack, so it requires
 * this special function. To be removed when possible.
 */
TbBool weapons_remove_one_for_player(u32 *p_weapons,
  ubyte p_plfourpacks[][4], ushort plagent, WeaponType wtype)
{
    ushort fp;
    TbBool was_last;

    if ((*p_weapons & (1 << (wtype-1))) == 0)
        return false;

    was_last = true;
    fp = weapon_fourpack_index(wtype);
    if (fp < WFRPK_COUNT) {
        was_last = (p_plfourpacks[fp][plagent] <= 1);
        p_plfourpacks[fp][plagent]--;
    }
    if (was_last)
        *p_weapons &= ~(1 << (wtype-1));
    return true;
}

TbBool weapons_add_one_for_npc(u32 *p_weapons, WeaponType wtype)
{
    ushort fp;
    TbBool is_first;

    is_first = ((*p_weapons & (1 << (wtype-1))) == 0);

    fp = weapon_fourpack_index(wtype);
    if (fp < WFRPK_COUNT) {
        // Always allow - fourpack count is not preserved for NPCs
    } else {
        if (!is_first)
            return false;
    }

    if (is_first)
        *p_weapons |= (1 << (wtype-1));

    return true;
}

TbBool weapons_add_one(u32 *p_weapons, struct WeaponsFourPack *p_fourpacks, WeaponType wtype)
{
    ushort fp;
    TbBool is_first;

    is_first = ((*p_weapons & (1 << (wtype-1))) == 0);

    if ((is_first) && (weapons_count_used_slots(*p_weapons) >= WEAPONS_CARRIED_MAX_COUNT))
        return false;

    fp = weapon_fourpack_index(wtype);
    if (fp < WFRPK_COUNT) {
        if ((!is_first) && (p_fourpacks->Amount[fp] >= WEAPONS_FOURPACK_MAX_COUNT))
            return false;

        if (is_first)
            p_fourpacks->Amount[fp] = 1;
        else
            p_fourpacks->Amount[fp]++;
    } else {
        if (!is_first)
            return false;
    }

    if (is_first)
        *p_weapons |= (1 << (wtype-1));

    return true;
}

/** Add one weapon to player-controlled person in-game.
 * Player struct contains dumb own array rather than uniform WeaponsFourPack, so it requires
 * this special function. To be removed when possible.
 */
TbBool weapons_add_one_for_player(u32 *p_weapons,
  ubyte p_plfourpacks[][4], ushort plagent, WeaponType wtype)
{
    ushort fp;
    TbBool is_first;

    is_first = ((*p_weapons & (1 << (wtype-1))) == 0);

    if ((is_first) && (weapons_count_used_slots(*p_weapons) >= WEAPONS_CARRIED_MAX_COUNT))
        return false;

    fp = weapon_fourpack_index(wtype);
    if (fp < WFRPK_COUNT) {
        if ((!is_first) && (p_plfourpacks[fp][plagent] >= WEAPONS_FOURPACK_MAX_COUNT))
            return false;

        if (is_first)
            p_plfourpacks[fp][plagent] = 1;
        else
            p_plfourpacks[fp][plagent]++;
    } else {
        if (!is_first)
            return false;
    }

    if (is_first)
        *p_weapons |= (1 << (wtype-1));

    return true;
}

void sanitize_weapon_quantities(u32 *p_weapons, struct WeaponsFourPack *p_fourpacks)
{
    WeaponType wtype;
    ushort n_weapons;

    n_weapons = 0;
    for (wtype = WEP_TYPES_COUNT-1; wtype > 0; wtype--)
    {
        ushort fp, n;
        TbBool has_weapon;

        has_weapon = weapons_has_weapon(*p_weapons, wtype);

        if (has_weapon && (n_weapons > WEAPONS_CARRIED_MAX_COUNT)) {
            weapons_remove_weapon(p_weapons, p_fourpacks, wtype);
            has_weapon = false;
        }

        fp = weapon_fourpack_index(wtype);
        if (fp >= WFRPK_COUNT)
            continue;

        n = p_fourpacks->Amount[fp];

        if (!has_weapon)
            n = 0;
        else if (n < 1)
            n = 1;
        else if (n > 4)
            n = 4;
        p_fourpacks->Amount[fp] = n;
    }
}

short get_hand_weapon_range(struct Thing *p_person, WeaponType wtype)
{
    struct WeaponDef *wdef;
    short range;

    if (wtype >= WEP_TYPES_COUNT)
        return 0;

    wdef = &weapon_defs[wtype];

    range = TILE_TO_MAPCOORD(wdef->RangeBlocks, 0);

    if (weapon_is_for_throwing(wtype))
        range = (85 * range * (3 + cybmod_arms_level(&p_person->U.UPerson.UMod)) + range) >> 8;

    if (weapon_is_breaking_will(wtype))
        range = (85 * range * (3 + cybmod_brain_level(&p_person->U.UPerson.UMod)) + range) >> 8;

    return range;
}

short get_vehicle_weapon_range(struct Thing *p_person, WeaponType wtype)
{
    struct WeaponDef *wdef;
    struct Thing *p_veh;
    short range;

    if (wtype >= WEP_TYPES_COUNT)
        return 0;

    wdef = &weapon_defs[wtype];

    p_veh = &things[p_person->U.UPerson.Vehicle];
    if (p_veh->SubType == SubTT_VEH_TANK)
    {
        if (wtype == WEP_RAP)
            range = TILE_TO_MAPCOORD(wdef->RangeBlocks * 2, 0);
        else
            range = 0;
    }
    else if (p_veh->SubType == SubTT_VEH_MECH)
    {
        if (wtype == WEP_RAP)
            range = TILE_TO_MAPCOORD(wdef->RangeBlocks * 2, 0);
        else
            range = 0;
    }
    else
    {
        range = get_hand_weapon_range(p_person, wtype);
    }

    return range;
}

int get_weapon_zoom_min(WeaponType wtype)
{
    struct WeaponDef *wdef;

    // There is no reason for those two to not be equal
    assert(WEAPON_RANGE_BLOCKS_LIMIT == ZOOM_RANGE_BLOCKS_LIMIT);
    wdef = &weapon_defs[wtype];
    return get_zoom_from_range_bloks(wdef->RangeBlocks);
}

short current_hand_weapon_range(struct Thing *p_person)
{
#if 0
    short ret;
    asm volatile ("call ASM_current_hand_weapon_range\n"
        : "=r" (ret) : "a" (p_person));
    return ret;
#endif
    return get_hand_weapon_range(p_person, p_person->U.UPerson.CurrentWeapon);
}

int get_persons_weapon_range(struct Thing *p_person, WeaponType wtype)
{
    if ((p_person->Flag & TngF_InVehicle) != 0)
    {
        return get_vehicle_weapon_range(p_person, wtype);
    }

    return get_hand_weapon_range(p_person, wtype);
}

int get_weapon_range(struct Thing *p_person)
{
#if 0
    int ret;
    asm volatile ("call ASM_get_weapon_range\n"
        : "=r" (ret) : "a" (p_person));
    return ret;
#endif
    WeaponType wtype;

    wtype = p_person->U.UPerson.CurrentWeapon;
    if ((p_person->Flag & TngF_InVehicle) != 0)
    {
        struct Thing *p_veh;
        p_veh = &things[p_person->U.UPerson.Vehicle];
        if ((p_veh->SubType == SubTT_VEH_TANK) || (p_veh->SubType == SubTT_VEH_MECH)) {
            wtype = WEP_RAP;
        }
    }
    return get_persons_weapon_range(p_person, wtype);
}

TbBool current_weapon_has_targetting(struct Thing *p_person)
{
    WeaponType wtype;

    wtype = p_person->U.UPerson.CurrentWeapon;
    if (wtype >= WEP_TYPES_COUNT)
        return false;

    return weapon_has_targetting(wtype);
}

WeaponType find_nth_weapon_held(ThingIdx person, ubyte n)
{
#if 0
    char ret;
    asm volatile ("call ASM_find_nth_weapon_held\n"
        : "=r" (ret) : "a" (person), "d" (n));
    return ret;
#endif
    struct Thing *p_person;
    u32 weapons;
    WeaponType wtype;
    ubyte count;

    if (person > THINGS_LIMIT)
        return 0;
    if (person <= 0)
        return 0;

    p_person = &things[person];
    if (p_person->State == PerSt_PERSON_BURNING)
        return 0;
    if ((p_person->Flag & TngF_Destroyed) != 0)
        return 0;

    weapons = p_person->U.UPerson.WeaponsCarried & ~(1 << (WEP_ENERGYSHLD-1));

    wtype = WEP_NULL;
    count = 0;
    while (1)
    {
        if (count >= n)
            break;
        wtype++;
        if (wtype >= WEP_TYPES_COUNT)
            break;
        if (weapons_has_weapon(weapons, wtype))
            count++;
    }
    if (count == n)
        return wtype;
    return 0;
}

ulong person_carried_weapons_pesuaded_sell_value(struct Thing *p_person)
{
    ulong credits;
    WeaponType wtype;

    credits = 0;
    for (wtype = WEP_TYPES_COUNT-1; wtype > 0; wtype--)
    {
        struct WeaponDef *wdef;

        if (!person_carries_weapon(p_person, wtype))
            continue;

        wdef = &weapon_defs[wtype];
        credits += wdef->Cost * persuaded_person_weapons_sell_cost_permil / 1000;
    }
    return credits;
}

void do_weapon_quantities_net_to_player(struct Thing *p_person)
{
    ushort plyr, plagent;
    WeaponType wtype;

    plyr = (p_person->U.UPerson.ComCur & 0x1C) >> 2;
    plagent = p_person->U.UPerson.ComCur & 3;

    for (wtype = WEP_TYPES_COUNT-1; wtype > 0; wtype--)
    {
        ushort fp, n;

        fp = weapon_fourpack_index(wtype);
        if (fp >= WFRPK_COUNT)
            continue;

        if (person_carries_weapon(p_person, wtype))
            n = net_agents__FourPacks[plyr][plagent].Amount[fp];
        else
            n = 0;
        players[plyr].FourPacks[fp][plagent] = n;
    }
}

void do_weapon_quantities_player_to_net(struct Thing *p_person)
{
    ushort plyr, plagent;
    WeaponType wtype;

    plyr = (p_person->U.UPerson.ComCur & 0x1C) >> 2;
    plagent = p_person->U.UPerson.ComCur & 3;

    for (wtype = WEP_TYPES_COUNT-1; wtype > 0; wtype--)
    {
        ushort fp, n;

        fp = weapon_fourpack_index(wtype);
        if (fp >= WFRPK_COUNT)
            continue;

        if (person_carries_weapon(p_person, wtype))
            n = players[plyr].FourPacks[fp][plagent];
        else
            n = 0;
        net_agents__FourPacks[plyr][plagent].Amount[fp] = n;
    }
}

void do_weapon_quantities_cryo_to_player(struct Thing *p_person)
{
    ushort plyr, plagent;
    WeaponType wtype;

    plyr = (p_person->U.UPerson.ComCur & 0x1C) >> 2;
    plagent = p_person->U.UPerson.ComCur & 3;

    for (wtype = WEP_TYPES_COUNT-1; wtype > 0; wtype--)
    {
        ushort fp, n;

        fp = weapon_fourpack_index(wtype);
        if (fp >= WFRPK_COUNT)
            continue;

        if (person_carries_weapon(p_person, wtype))
            n = cryo_agents.FourPacks[plagent].Amount[fp];
        else
            n = 0;
        players[plyr].FourPacks[fp][plagent] = n;
    }
}

void do_weapon_quantities_max_to_player(struct Thing *p_person)
{
    ushort plyr, plagent;
    WeaponType wtype;

    plyr = (p_person->U.UPerson.ComCur & 0x1C) >> 2;
    plagent = p_person->U.UPerson.ComCur & 3;

    for (wtype = WEP_TYPES_COUNT-1; wtype > 0; wtype--)
    {
        ushort fp, n;

        fp = weapon_fourpack_index(wtype);
        if (fp >= WFRPK_COUNT)
            continue;

        if (person_carries_weapon(p_person, wtype))
            n = WEAPONS_FOURPACK_MAX_COUNT;
        else
            n = 0;
        players[plyr].FourPacks[fp][plagent] = n;
    }
}

void player_agent_set_weapon_quantities_max(struct Thing *p_person)
{
    if ((in_network_game) || ((p_person->Flag & TngF_PlayerAgent) == 0))
    {
        // No action
    }
    else
    {
        do_weapon_quantities_max_to_player(p_person);
    }
}

void player_agent_set_weapon_quantities_proper(struct Thing *p_person)
{
    if ((p_person->Flag & TngF_PlayerAgent) == 0)
    {
        // No action - only player agents have quantities of weapons
    }
    else if (in_network_game)
    {
        do_weapon_quantities_player_to_net(p_person);
    }
    else
    {
        do_weapon_quantities_cryo_to_player(p_person);
    }
}

/** Alter target coordinates due to weapon shooting inaccuracy.
 */
void weapon_sweep(struct Thing *p_owner, int *vx, int *vy, int *vz)
{
#if 0
    asm volatile ("call ASM_weapon_sweep\n"
        : : "a" (p_owner), "d" (vx), "b" (vy), "c" (vz));
    return;
#endif
    int spread;
    struct MapCoords own_cor;
    int dist;
    int angle, noise, nsangle;

    spread = calc_person_heavy_weapon_spread(p_owner);
    if (spread < 10)
        return;

    own_cor.X = PRCCOORD_TO_MAPCOORD(p_owner->X);
    own_cor.Y = PRCCOORD_TO_MAPCOORD(p_owner->Y);
    own_cor.Z = PRCCOORD_TO_MAPCOORD(p_owner->Z);

    dist = map_distance_coords_fast(own_cor.X, own_cor.Y, own_cor.Z, *vx, *vy, *vz);

    angle = arctan(*vx - own_cor.X, own_cor.Z - *vz);

    // higher bits of deviation are not really random, making
    // a sweep within the code as game turn increases
    noise = ((p_owner->ThingOffset + gameturn) << 4) % (2 * spread);
    // lower bits - those are random
    noise += (LbRandomAnyShort() & 0x1f) - 0x10;
    // allow only deviations in range (-spread/2 .. spread/2)
    if (noise > spread)
        noise = 2 * spread - noise;
    noise -= spread >> 1;

    nsangle = (angle + noise) & LbFPMath_AngleMask;

    *vx = own_cor.X + ((dist * lbSinTable[nsangle]) >> 16);
    *vz = own_cor.Z + ((dist * lbSinTable[nsangle + LbFPMath_PI/2]) >> 16);
}

struct SimpleThing *init_spark(int x, int y, int z)
{
#if 0
    struct SimpleThing *ret;
    asm volatile ("call ASM_init_spark\n"
        : "=r" (ret) : "a" (x), "d" (y), "b" (z));
    return ret;
#endif
    struct SimpleThing *p_sthing;
    ThingIdx thing;
    int angle1, angle2;
    int vec_X, vec_Y, vec_Z;

    if ((x < 0) || (x >= MAP_COORD_WIDTH))
        return NULL;
    if ((z < 0) || (z >= MAP_COORD_HEIGHT))
        return NULL;

    // limit sparks to player view area - use future value of Radius for size
    if (!in_network_game && (pktrec_mode == PktR_NONE)) {
        if (!area_overlaps_render_area(x, z, (5 * overall_scale) >> 8))
            return NULL;
    }

    angle1 = LbRandomAnyShort() & LbFPMath_AngleMask;
    vec_X = lbSinTable[angle1] >> 8;
    vec_Y = lbSinTable[angle1 + LbFPMath_PI/2] >> 8;

    angle2 = LbRandomAnyShort() & LbFPMath_AngleMask;
    vec_Z = lbSinTable[angle2] >> 8;

    if (sthings_used > STHINGS_LIMIT - 5)
        return NULL;

    thing = get_new_sthing();
    if (thing == 0)
        return NULL;

    p_sthing = &sthings[thing];
    p_sthing->X = MAPCOORD_TO_PRCCOORD(x,0);
    p_sthing->Z = MAPCOORD_TO_PRCCOORD(z,0);
    p_sthing->Y = MAPCOORD_TO_PRCCOORD(y,0);
    p_sthing->U.UEffect.VX = vec_X * 8;
    p_sthing->U.UEffect.VY = vec_Y * 2;
    p_sthing->U.UEffect.VZ = vec_Z * 8;
    add_node_sthing(thing);
    p_sthing->Type = SmTT_SPARK;
    p_sthing->Radius = 5;
    p_sthing->Timer1 = 20;
    p_sthing->Flag = TngF_Unkn0004;
    p_sthing->Object = colour_lookup[ColLU_RED];

    return p_sthing;
}

void elec_hit_building(int x, int y, int z, short col)
{
    asm volatile ("call ASM_elec_hit_building\n"
        : "+a" (x), "+d" (y), "+b" (z), "+c" (col)
        :
        : "cc", "memory");
}

void init_shoot_recoil(struct Thing *p_person, short vx, short vy, short vz)
{
#if 0
    asm volatile ("call ASM_init_shoot_recoil\n"
        : : "a" (p_person), "d" (vx), "b" (vy), "c" (vz));
    return;
#endif
    int angle, octant;

    angle = arctan(vx, -vz);
    octant = ((angle >> 8) + 4) & 7;

    if ((p_person->Flag2 & TgF2_ExistsOffMap) != 0)
        return;
    if ((p_person->Flag & TngF_WepRecoil) != 0)
        return;

    p_person->U.UPerson.RecoilTimer = 3;
    p_person->U.UPerson.RecoilDir = angle >> 3;

    if (p_person->U.UPerson.AnimMode != ANIM_PERS_PUSH_BACK)
        p_person->U.UPerson.OldAnimMode = p_person->U.UPerson.AnimMode;
    p_person->U.UPerson.Angle = octant;
    set_person_anim_mode(p_person, ANIM_PERS_PUSH_BACK);

    p_person->Flag |= TngF_WepRecoil;
}

TbBool thing_fire_shot_start_position(struct M31 *prc_beg_pt, struct Thing *p_owner, WeaponType wtype, ushort barrel)
{
    switch (p_owner->Type)
    {
    case TT_PERSON:
        if ((p_owner->Flag2 & TgF2_ExistsOffMap) != 0)
        {
            prc_beg_pt->R[0] = p_owner->X;
            prc_beg_pt->R[1] = p_owner->Y + MAPCOORD_TO_PRCCOORD(PERSON_BOTTOM_TO_WEAPON_HEIGHT, 0);
            prc_beg_pt->R[2] = p_owner->Z;
        }
        else
        {
            ubyte angl;
            angl = p_owner->U.UPerson.Angle;

            switch (wtype)
            {
            case WEP_NUCLGREN:
                prc_beg_pt->R[0] = p_owner->X + PERSON_CENTER_TO_THROW_WEAPON_TIP_MAPCOORD * angle_direction[angl].DiX;
                prc_beg_pt->R[1] = p_owner->Y + MAPCOORD_TO_PRCCOORD(PERSON_BOTTOM_TO_THROW_HEIGHT, 0);
                prc_beg_pt->R[2] = p_owner->Z + PERSON_CENTER_TO_THROW_WEAPON_TIP_MAPCOORD * angle_direction[angl].DiY;
                break;
            case WEP_RAP:
                prc_beg_pt->R[0] = p_owner->X + PERSON_CENTER_TO_ROCKT_WEAPON_TIP_MAPCOORD * angle_direction[angl].DiX;
                prc_beg_pt->R[1] = p_owner->Y + MAPCOORD_TO_PRCCOORD(PERSON_BOTTOM_TO_WEAPON_HEIGHT, 0);
                prc_beg_pt->R[2] = p_owner->Z + PERSON_CENTER_TO_ROCKT_WEAPON_TIP_MAPCOORD * angle_direction[angl].DiY;
                break;
            default:
                prc_beg_pt->R[0] = p_owner->X + PERSON_CENTER_TO_BEAM_WEAPON_TIP_MAPCOORD * angle_direction[angl].DiX;
                prc_beg_pt->R[1] = p_owner->Y + MAPCOORD_TO_PRCCOORD(PERSON_BOTTOM_TO_WEAPON_HEIGHT, 0);
                prc_beg_pt->R[2] = p_owner->Z + PERSON_CENTER_TO_BEAM_WEAPON_TIP_MAPCOORD * angle_direction[angl].DiY;
                break;
            }
        }
        break;
    case TT_VEHICLE:
        if (p_owner->SubType == SubTT_VEH_TANK)
        {
            struct Thing *p_mgun;
            short angl;

            p_mgun = &things[p_owner->U.UVehicle.SubThing];

            if ((barrel & 1) != 0) // which rocket pack to shoot from
                angl = p_mgun->U.UMGun.AngleY + 7 * LbFPMath_PI / 16;
            else
                angl = p_mgun->U.UMGun.AngleY - 7 * LbFPMath_PI / 16;
            angl = (angl + 2 * LbFPMath_PI) & LbFPMath_AngleMask;

            // the mounted gun position is relative; use trigonometry to switch rocket packs
            prc_beg_pt->R[0] = p_owner->X + p_mgun->X - 3 * lbSinTable[angl] / 2;
            prc_beg_pt->R[2] = p_owner->Z + p_mgun->Z - 3 * lbSinTable[angl + LbFPMath_PI/2] / 2;
            if (p_mgun->StartFrame == VehOM_MBTANK)
            {
                 // MBT has 6-rocket pack; but simplify to 2 - select upper or lower rocket within pack
                if ((barrel & 2) != 0)
                    prc_beg_pt->R[1] = p_owner->Y + p_mgun->Y + (50 << 5);
                else
                    prc_beg_pt->R[1] = p_owner->Y + p_mgun->Y + (200 << 5);
            }
            else
            {
                // Claw tank (and others) do not have multiple rockets in a pack
                prc_beg_pt->R[1] = p_owner->Y + p_mgun->Y + (170 << 5);
            }
        }
        else if (p_owner->SubType == SubTT_VEH_MECH)
        {
            short angl;
            angl = p_owner->U.UVehicle.AngleY;
            angl = (angl + 2 * LbFPMath_PI) & LbFPMath_AngleMask;

            switch (wtype)
            {
            case WEP_RAP:
                assert(!"Not implemented");
                // pass
            default:
                prc_beg_pt->R[0] = p_owner->X + ((MECH_CENTER_TO_BEAM_WEAPON_TIP_MAPCOORD * lbSinTable[angl]) >> 8);
                prc_beg_pt->R[2] = p_owner->Z + ((MECH_CENTER_TO_BEAM_WEAPON_TIP_MAPCOORD * lbSinTable[angl + LbFPMath_PI/2]) >> 8);
                prc_beg_pt->R[1] = p_owner->Y + MAPCOORD_TO_PRCCOORD(MECH_BOTTOM_TO_BEAM_WEAPON_HEIGHT + barrel, 0);
                break;
            }
        }
        else
        {
            assert(!"Vehicle subtype with no shooting ability");
        }
        break;
    case TT_BUILDING:
        // The only building with shooting capability is mounted gun
        assert(p_owner->SubType == SubTT_BLD_MGUN);
        {
            short angl;
            if (barrel != 0) // which barrel to shoot from
                angl = p_owner->U.UMGun.AngleY + 48;
            else
                angl = p_owner->U.UMGun.AngleY - 48;
            angl = (angl + 2 * LbFPMath_PI) & LbFPMath_AngleMask;

            prc_beg_pt->R[0] = p_owner->X + 3 * lbSinTable[angl] / 2;
            prc_beg_pt->R[2] = p_owner->Z - 3 * lbSinTable[angl + LbFPMath_PI/2] / 2;
            prc_beg_pt->R[1] = p_owner->Y + MAPCOORD_TO_PRCCOORD(MGUN_BOTTOM_TO_WEAPON_HEIGHT, 0);
        }
        break;
    default:
        prc_beg_pt->R[0] = p_owner->X;
        prc_beg_pt->R[1] = p_owner->Y + MAPCOORD_TO_PRCCOORD(PERSON_BOTTOM_TO_WEAPON_HEIGHT, 0);
        prc_beg_pt->R[2] = p_owner->Z;
        break;
    }

    if ((PRCCOORD_TO_MAPCOORD(prc_beg_pt->R[0]) < 0) || (PRCCOORD_TO_MAPCOORD(prc_beg_pt->R[0]) >= MAP_COORD_WIDTH) ||
      (PRCCOORD_TO_MAPCOORD(prc_beg_pt->R[2]) < 0) || (PRCCOORD_TO_MAPCOORD(prc_beg_pt->R[2]) >= MAP_COORD_HEIGHT)) {
        LOGERR("Start position for %s shot is beyond map area", weapon_codename(wtype));
        return false;
    }
    return true;
}

void thing_fire_shot_target_log(const struct M31 *prc_beg_pt, const struct M31 *prc_fin_pt,
  const struct Thing *p_owner, const struct Thing *p_target, WeaponType wtype,
   const char *result)
{
    if ((debug_log_things & 0x04) != 0) {
        LOGSYNC_F("Attacker %s %d shot %s from Coord(%d,%d,%d) to Coord(%d,%d,%d), target %s %d %s",
          thing_type_name(p_owner->Type, p_owner->SubType), (int)p_owner->ThingOffset,
          weapon_codename(wtype),
          PRCCOORD_TO_MAPCOORD(prc_beg_pt->R[0]),
          PRCCOORD_TO_MAPCOORD(prc_beg_pt->R[1]),
          PRCCOORD_TO_MAPCOORD(prc_beg_pt->R[2]),
          PRCCOORD_TO_MAPCOORD(prc_fin_pt->R[0]),
          PRCCOORD_TO_MAPCOORD(prc_fin_pt->R[1]),
          PRCCOORD_TO_MAPCOORD(prc_fin_pt->R[2]),
          thing_type_name(p_target->Type, p_target->SubType), (int)p_target->ThingOffset,
          result);
    }
}

void thing_fire_shot_at_spot_log(const struct M31 *prc_beg_pt, const struct M31 *prc_fin_pt,
  const struct Thing *p_owner, WeaponType wtype, const char *result)
{
    if ((debug_log_things & 0x04) != 0) {
        LOGSYNC_F("Attacker %s %d shot %s from Coord(%d,%d,%d) to Coord(%d,%d,%d), %s",
          thing_type_name(p_owner->Type, p_owner->SubType), (int)p_owner->ThingOffset,
          weapon_codename(wtype),
          PRCCOORD_TO_MAPCOORD(prc_beg_pt->R[0]),
          PRCCOORD_TO_MAPCOORD(prc_beg_pt->R[1]),
          PRCCOORD_TO_MAPCOORD(prc_beg_pt->R[2]),
          PRCCOORD_TO_MAPCOORD(prc_fin_pt->R[0]),
          PRCCOORD_TO_MAPCOORD(prc_fin_pt->R[1]),
          PRCCOORD_TO_MAPCOORD(prc_fin_pt->R[2]),
          result);
    }
}

void thing_fire_shot_finish_position_at_marked_spot(struct M31 *prc_fin_pt,
  const struct M31 *prc_beg_pt, struct Thing *p_owner, WeaponType wtype)
{
    short height;

    if (wtype == WEP_RAP)
        height = 20;
    else
        height = 0;

    prc_fin_pt->R[0] = MAPCOORD_TO_PRCCOORD(p_owner->VX, 0);
    prc_fin_pt->R[2] = MAPCOORD_TO_PRCCOORD(p_owner->VZ, 0);

    if (wtype == WEP_STASISFLD)
    {
        MapCoord user_vy;

        user_vy = 0;
        if (person_has_slot_in_any_player_dcontrol(p_owner->ThingOffset)) {
            user_vy = player_agent_person_clear_user_vect_y(p_owner);
        }
        if (user_vy != 0) {
            prc_fin_pt->R[1] = MAPCOORD_TO_PRCCOORD(user_vy,0);
        } else {
            prc_fin_pt->R[1] = alt_at_point(prc_fin_pt->R[0], prc_fin_pt->R[2]) + MAPCOORD_TO_PRCCOORD(20,0);
        }
    }
    else
    {
        prc_fin_pt->R[1] = MAPCOORD_TO_PRCCOORD(p_owner->VY, 0) + MAPCOORD_TO_PRCCOORD(height, 0);
    }

    thing_fire_shot_at_spot_log(prc_beg_pt, prc_fin_pt, p_owner, wtype, "at marked spot");
}

void thing_fire_shot_finish_position_straight_forward(struct M31 *prc_fin_pt,
  const struct M31 *prc_beg_pt, struct Thing *p_owner, WeaponType wtype)
{
    ushort range;
    ubyte angl;

    range = get_persons_weapon_range(p_owner, wtype);
    angl = p_owner->U.UPerson.Angle;
    prc_fin_pt->R[0] = prc_beg_pt->R[0] + range * angle_direction[angl].DiX;
    prc_fin_pt->R[1] = prc_beg_pt->R[1];
    prc_fin_pt->R[2] = prc_beg_pt->R[2] + range * angle_direction[angl].DiY;

    thing_fire_shot_at_spot_log(prc_beg_pt, prc_fin_pt, p_owner, wtype, "straight forward");
}

ThingIdx thing_fire_shot_finish_position_toward_target(struct M31 *prc_fin_pt,
  const struct M31 *prc_beg_pt, struct Thing *p_owner, struct Thing *p_target, WeaponType wtype)
{
    short height;

    if (wtype == WEP_RAP)
        height = 20;
    else if (wtype == WEP_STASISFLD)
        height = 0;
    else if ((p_target->Flag & TngF_Destroyed) != 0)
        height = 0;
    else if ((p_target->Type == TT_PERSON) &&
      ((p_target->Flag2 & TgF2_KnockedOut) != 0))
        height = 0;
    else
        height = 10;

    prc_fin_pt->R[0] = p_target->X;
    prc_fin_pt->R[1] = p_target->Y + MAPCOORD_TO_PRCCOORD(height, 0);
    prc_fin_pt->R[2] = p_target->Z;

    if ((p_owner->U.UPerson.Flag3 & PrsF3_Unkn40) == 0) {
        // No need for narrowing range
        thing_fire_shot_target_log(prc_beg_pt, prc_fin_pt, p_owner, p_target, wtype, "reached");
        return p_target->ThingOffset;
    }

    int dist, range;
    int dist_x, dist_y, dist_z;
    range = get_persons_weapon_range(p_owner, wtype);

    // Simplification to avoid multiplication and square root to get proper distance
     dist_x = prc_fin_pt->R[0] - prc_beg_pt->R[0];
     dist_y = prc_fin_pt->R[1] - prc_beg_pt->R[1];
     dist_z = prc_fin_pt->R[2] - prc_beg_pt->R[2];

    dist = map_distance_deltas_fast(PRCCOORD_TO_MAPCOORD(dist_x),
      PRCCOORD_TO_MAPCOORD(dist_y), PRCCOORD_TO_MAPCOORD(dist_z));

    if (dist <= range + p_target->Radius)
    {
        // The out of range flag could be set because of a different target, so this in not an error
        thing_fire_shot_target_log(prc_beg_pt, prc_fin_pt, p_owner, p_target, wtype, "unexpectedly reached");
        return p_target->ThingOffset;
    }

    prc_fin_pt->R[0] = prc_beg_pt->R[0] + range * dist_x / dist;
    prc_fin_pt->R[1] = prc_beg_pt->R[1] + range * dist_y / dist;
    prc_fin_pt->R[2] = prc_beg_pt->R[2] + range * dist_z / dist;

    thing_fire_shot_target_log(prc_beg_pt, prc_fin_pt, p_owner, p_target, wtype, "too far");

    return 0;
}

int bul_path_end(int x1, int y1, int z1, int *x2, int *y2, int *z2,
  int radius, struct Thing *p_owner, ubyte *status)
{
    int ret;
    // The five arguments which go on the stack are gathered first, and pushed
    // through a register holding the address of that array. A "g" operand may
    // be placed relative to the stack pointer, and each push moves it, so
    // pushing straight from the operands reads the wrong slot from the second
    // push on - which is what an optimised build does.
    int stkargs[5];

    stkargs[0] = (int)(intptr_t)y2;
    stkargs[1] = (int)(intptr_t)z2;
    stkargs[2] = radius;
    stkargs[3] = (int)(intptr_t)p_owner;
    stkargs[4] = (int)(intptr_t)status;

    asm volatile (
      "push 16(%5)\n"
      "push 12(%5)\n"
      "push 8(%5)\n"
      "push 4(%5)\n"
      "push 0(%5)\n"
      "call ASM_bul_path_end\n"
        : "=a" (ret), "+d" (y1), "+b" (z1), "+c" (x2)
        : "a" (x1), "S" (stkargs)
        : "cc", "memory");
    return ret;
}

/** Shot causes people in area around destination to be alert.
 *
 * To be used for all non-scanline weapons.
 */
void shot_alerts_peeps(struct Thing *p_shot)
{
    struct Thing *p_owner;
    MapCoord cor_x, cor_y, cor_z;

    if (p_shot->Owner <= 0)
        return;
    p_owner = &things[p_shot->Owner];

    if ((p_owner->Flag2 & TgF2_ExistsOffMap) != 0)
        return;

    switch (p_shot->Type)
    {
    case TT_LASER_ELEC:
    case TT_LASER11:
    case TT_LASER29:
    case TT_LASER38:
        cor_x = p_shot->VX;
        cor_y = p_shot->VY;
        cor_z = p_shot->VZ;
        alert_peeps(cor_x, cor_y, cor_z, p_owner);
        break;
    case TT_ROCKET:
    case TT_GRENADE:
        cor_x = p_shot->U.UEffect.GotoX;
        cor_y = p_shot->U.UEffect.GotoY;
        cor_z = p_shot->U.UEffect.GotoZ;
        alert_peeps(cor_x, cor_y, cor_z, p_owner);
        break;
    case TT_LASER_GUIDED:
        cor_x = PRCCOORD_TO_MAPCOORD(p_shot->PTarget->X);
        cor_y = PRCCOORD_TO_MAPCOORD(p_shot->PTarget->Y);
        cor_z = PRCCOORD_TO_MAPCOORD(p_shot->PTarget->Z);
        alert_peeps(cor_x, cor_y, cor_z, p_owner);
        break;
    case TT_AIR_STRIKE:
    default:
        break;
    }
}

/** Creates given amount of sparks or sprouts from given point, with given velocity factor.
 *
 * @param is_red Makes red blood sprouts instead of yellow sparks.
 */
void init_sparks(MapCoord cor_x, MapCoord cor_y, MapCoord cor_z, ushort count, short vel, TbBool is_red)
{
    ushort i;
    TbPixel col;
    if (is_red)
        col = colour_lookup[2];
    else
        col = colour_lookup[5];

    for (i = 0; i < count; i++)
    {
        struct SimpleThing *p_spark;
        short VX, VY, VZ;

        p_spark = init_spark(cor_x, cor_y, cor_z);
        if (p_spark == NULL)
            break;
        p_spark->Timer1 = 3;
        VX = p_spark->U.UEffect.VX;
        VY = p_spark->U.UEffect.VY;
        VZ = p_spark->U.UEffect.VZ;
        p_spark->Object = col;
        p_spark->U.UEffect.VX = vel * VX;
        p_spark->U.UEffect.VY = vel * VY;
        p_spark->U.UEffect.VZ = vel * VZ;
    }
}

void init_laser(struct Thing *p_owner, ushort start_age)
{
#if 0
    asm volatile ("call ASM_init_laser\n"
        : : "a" (p_owner), "d" (start_age));
#endif
    struct Thing *p_shot;
    struct WeaponDef *wdef;
    struct M31 prc_beg_pt, prc_fin_pt;
    MapCoord cor_x, cor_y, cor_z;
    u32 rhit;
    int damage;
    ThingIdx shottng, targetng;
    WeaponType wtype;
    ubyte wdmgtyp;

    // This function can be called for objects, IFF mines and people
    // not for mguns or vehicles - they have their own function
    assert(offsetof(struct Thing, U.UPerson.Angle) == offsetof(struct Thing, U.UObject.Angle));
    assert(offsetof(struct Thing, U.UPerson.Angle) == offsetof(struct Thing, U.UEffect.Angle));

    wtype = WEP_LASER;

    shottng = get_new_thing();
    if (shottng == 0) {
        LOGERR("No thing slots for a shot");
        return;
    }
    p_shot = &things[shottng];

    p_shot->U.UEffect.Angle = p_owner->U.UPerson.Angle;

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_owner, wtype, 0)) {
        remove_thing(shottng);
        return;
    }

    targetng = 0;
    wdef = &weapon_defs[wtype];
    wdmgtyp = DMG_LASER;

    if ((p_owner->Flag & TngF_ShootAtPos) != 0)
    {
        thing_fire_shot_finish_position_at_marked_spot(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        p_owner->Flag &= ~TngF_ShootAtPos;
    }
    else if (p_owner->PTarget != NULL)
    {
        targetng = thing_fire_shot_finish_position_toward_target(&prc_fin_pt,
          &prc_beg_pt, p_owner, p_owner->PTarget, wtype);
    }
    else if ((p_owner->Flag & TngF_SelectedAgent) != 0)
    {
        thing_fire_shot_finish_position_straight_forward(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
    }
    else
    {
        remove_thing(shottng);
        return;
    }

    p_shot->X = prc_beg_pt.R[0];
    p_shot->Y = prc_beg_pt.R[1];
    p_shot->Z = prc_beg_pt.R[2];

    p_shot->VX = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    p_shot->VY = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    p_shot->VZ = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);

    p_shot->Radius = 50;
    p_shot->Owner = p_owner->ThingOffset;

    cor_x = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    cor_y = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    cor_z = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);
    rhit = laser_hit_at(cor_x, cor_y, cor_z, &p_shot->VX, &p_shot->VY, &p_shot->VZ, p_shot);

    if (start_age > 15)
        start_age = 15;
    if (start_age < 5)
        start_age = 5;
    // For every consecutive turn of damage, deal more of it
    damage = wdef->HitDamage + ((wdef->HitDamage * (start_age - 5)) >> 3);

    if ((rhit & 0x80000000) != 0) // hit 3D object collision vector
    {
        short hitvec;

        hitvec = rhit;
        if ((p_owner->Flag2 & TgF2_ExistsOffMap) == 0) {
            bul_hit_vector(p_shot->VX, p_shot->VY, p_shot->VZ, -hitvec, 4 * start_age, wdmgtyp);
            p_owner->U.UPerson.Flag3 |= 0x40;
        }
    }
    else if ((rhit & 0x20000000) != 0)
    {
        // no action
    }
    else if ((rhit & 0x40000000) != 0) // hit SimpleThing
    {
        struct SimpleThing *p_hitstng;
        ThingIdx hittng;
        hittng = rhit | 0xE0000000;
        p_hitstng = &sthings[-hittng];
        thing_hit_by_bullet((struct Thing *)p_hitstng, damage,
          p_shot->VX - cor_x,
          p_shot->VY - cor_y,
          p_shot->VZ - cor_z, p_owner, wdmgtyp);
    }
    else if (rhit != 0) // hit normal thing
    {
        struct Thing *p_hittng;
        ThingIdx hittng;
        hittng = rhit & ~0xE0000000;
        p_hittng = &things[hittng];
        thing_hit_by_bullet(p_hittng, damage,
          p_shot->VX - cor_x,
          p_shot->VY - cor_y,
          p_shot->VZ - cor_z, p_owner, wdmgtyp);
    }
    else // if did not hit anything else, go for original target
    {
        if (targetng != 0)
        {
            thing_hit_by_bullet(&things[targetng], damage,
              p_shot->VX - cor_x,
              p_shot->VY - cor_y,
              p_shot->VZ - cor_z, p_owner, wdmgtyp);
        }
        else if ((p_owner->Flag2 & TgF2_ExistsOffMap) != 0)
        {
            p_shot->VY = PRCCOORD_TO_MAPCOORD(p_shot->Y);
        }
    }
    p_shot->StartTimer1 = start_age;
    p_shot->Timer1 = start_age;
    p_shot->Flag = TngF_Unkn0004;
    p_shot->Type = TT_LASER11;
    add_node_thing(p_shot->ThingOffset);

    if ((byte_1DD8F8 & 1) != 0)
        p_shot->Flag |= TngF_SelectedAgent;
    else
        p_shot->Flag &= ~TngF_SelectedAgent;

    if (damage > 0)
        shot_alerts_peeps(p_shot);
}

void init_mgun_laser(struct Thing *p_owner, ushort start_age)
{
#if 0
    asm volatile (
      "call ASM_init_mgun_laser\n"
        : : "a" (p_owner), "d" (start_age));
    return;
#endif
    struct Thing *p_shot;
    struct WeaponDef *wdef;
    struct M31 prc_beg_pt;
    MapCoord cor_x, cor_y, cor_z;
    short tgtng_x, tgtng_y, tgtng_z;
    u32 rhit;
    ThingIdx shottng;
    short damage;
    WeaponType wtype;
    ubyte wdmgtyp;

    wtype = WEP_LASER;

    if (p_owner->PTarget == NULL)
        return;

    shottng = get_new_thing();
    if (shottng == 0) {
        LOGERR("No thing slots for a shot");
        return;
    }
    p_shot = &things[shottng];

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_owner, wtype, p_owner->U.UMGun.ShotTurn)) {
        remove_thing(shottng);
        return;
    }

    wdef = &weapon_defs[wtype];
    wdmgtyp = DMG_LASER;

    get_thing_position_mapcoords(&tgtng_x, &tgtng_y, &tgtng_z, p_owner->PTarget->ThingOffset);

    p_shot->U.UEffect.Angle = p_owner->U.UMGun.AngleY;
    p_shot->X = prc_beg_pt.R[0];
    p_shot->Y = prc_beg_pt.R[1];
    p_shot->Z = prc_beg_pt.R[2];
    p_shot->VX = tgtng_x;
    p_shot->VY = (tgtng_y >> 3) + 10;
    p_shot->VZ = tgtng_z;
    p_shot->Radius = 50;
    p_shot->Owner = p_owner->ThingOffset;

    cor_x = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    cor_y = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    cor_z = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);
    rhit = laser_hit_at(cor_x, cor_y, cor_z, &p_shot->VX, &p_shot->VY, &p_shot->VZ, p_shot);

    if (start_age > 15)
        start_age = 15;
    if (start_age < 5)
        start_age = 5;
    // For every consecutive turn of damage, deal more of it
    damage = wdef->HitDamage + (wdef->HitDamage * (start_age - 5));

    if ((rhit & 0x80000000) != 0) // hit 3D object collision vector
    {
        short hitvec;

        hitvec = rhit;
        {
            bul_hit_vector(p_shot->VX, p_shot->VY, p_shot->VZ, -hitvec, 2 * start_age, wdmgtyp);
        }
    }
    else if ((rhit & 0x20000000) != 0)
    {
        // no action
    }
    else if ((rhit & 0x40000000) != 0) // hit SimpleThing
    {
        struct SimpleThing *p_hitstng;
        ThingIdx hittng;

        hittng = rhit | 0xE0000000;
        p_hitstng = &sthings[-hittng];
        thing_hit_by_bullet((struct Thing *)p_hitstng, damage,
          p_shot->VX - cor_x,
          p_shot->VY - cor_y,
          p_shot->VZ - cor_z, p_owner, wdmgtyp);
    }
    else if (rhit != 0) // hit normal thing
    {
        struct Thing *p_hittng;
        ThingIdx hittng;

        hittng = rhit & ~0xE0000000;
        p_hittng = &things[hittng];
        thing_hit_by_bullet(p_hittng, damage,
          p_shot->VX - cor_x,
          p_shot->VY - cor_y,
          p_shot->VZ - cor_z, p_owner, wdmgtyp);
    }
    p_shot->StartTimer1 = start_age;
    p_shot->Timer1 = start_age;
    p_shot->Flag = TngF_Unkn0004;
    p_shot->Type = TT_LASER11;
    add_node_thing(p_shot->ThingOffset);

    if (damage > 0)
        shot_alerts_peeps(p_shot);
}

void init_laser_6shot(struct Thing *p_person, ushort timer)
{
    struct Thing *p_target;
    struct Thing *p_thing;
    ThingIdx thing;
    short i;
    ushort group, n_targets;
    ushort range;
    WeaponType wtype;

    wtype = WEP_LASER;

    p_target = p_person->PTarget;
    if (p_target == NULL)
        return;

    range = get_persons_weapon_range(p_person, wtype);
    group = p_target->U.UPerson.EffectiveGroup & PEOPLE_GROUPS_INDEX_MASK;
    init_laser(p_person, timer);

    assert(group < PEOPLE_GROUPS_LIMIT);
    n_targets = 0;
    thing = same_type_head[256 + group];
    for (i = 0; thing > 0; thing = p_thing->LinkSameGroup, i++)
    {
        if (n_targets >= 5)
            break;
        p_thing = &things[thing];
        if ((p_thing->Flag & TngF_Destroyed) == 0)
        {
            int dist;
            // Simplification to avoid multiplication and square root to get proper distance
            dist = map_distance_deltas_fast(PRCCOORD_TO_MAPCOORD(p_thing->X - p_person->X),
              PRCCOORD_TO_MAPCOORD(p_thing->Y - p_person->Y), PRCCOORD_TO_MAPCOORD(p_thing->Z - p_person->Z));
            if (dist < range)
            {
                n_targets++;
                p_person->PTarget = p_thing;
                init_laser(p_person, timer);
            }
        }
    }
    p_person->PTarget = p_target;
}

void create_taser_strand_circle(struct Thing *p_person)
{
    MapCoord cor_x, cor_y, cor_z;
    ushort angl;
    ushort deviat_m;
    short deviat_sx, deviat_sz;
    short deviat_ex, deviat_ez;

    cor_x = PRCCOORD_TO_MAPCOORD(p_person->X);
    cor_y = PRCCOORD_TO_YCOORD(p_person->Y);
    cor_z = PRCCOORD_TO_MAPCOORD(p_person->Z);

    deviat_m = ((32 * gameturn) & 0xFF) + 50;
    angl = 0;
    deviat_sx = (deviat_m * lbSinTable[(angl & LbFPMath_AngleMask) + LbFPMath_PI/2]) >> 16;
    deviat_sz = (deviat_m * lbSinTable[(angl & LbFPMath_AngleMask)]) >> 16;
    for (angl += LbFPMath_PI/4; angl <= 2*LbFPMath_PI; angl += LbFPMath_PI/4)
    {
        struct SimpleThing *p_strand;

        deviat_ex = (deviat_m * lbSinTable[(angl & LbFPMath_AngleMask) + LbFPMath_PI/2]) >> 16;
        deviat_ez = (deviat_m * lbSinTable[(angl & LbFPMath_AngleMask)]) >> 16;
        p_strand = create_electric_strand(cor_x + deviat_sx, cor_y, cor_z + deviat_sz,
                          cor_x + deviat_ex, cor_y, cor_z + deviat_ez, 0);
        if (p_strand != NULL)
        {
            p_strand->Timer1 = (p_person->State != PerSt_WAIT) + 1;
            p_strand->Flag |= 0x2000;
        }
        deviat_sz = deviat_ez;
        deviat_sx = deviat_ex;
    }
}

void persons_taser_affecting_things(struct Thing *p_person)
{
    MapCoord cor_x, cor_y, cor_z;
    short dt_x, dt_z;

    cor_x = PRCCOORD_TO_MAPCOORD(p_person->X);
    cor_y = PRCCOORD_TO_YCOORD(p_person->Y);
    cor_z = PRCCOORD_TO_MAPCOORD(p_person->Z);
  
    // TODO switch to some generic function for affecting things within range
    for (dt_x = -1; dt_x < 1; dt_x++)
    {
        for (dt_z = -1; dt_z < 1; dt_z++)
        {
            uint k;
            ThingIdx thing;
            short tile_x, tile_z;

            tile_x = MAPCOORD_TO_TILE(cor_x) + dt_x;
            if (tile_x <= 0 && tile_x >= MAP_TILE_WIDTH)
                continue;
            tile_z = MAPCOORD_TO_TILE(cor_z) + dt_z;
            if (tile_z <= 0 && tile_z >= MAP_TILE_HEIGHT)
                continue;
            thing = get_mapwho_thing_index(tile_x, tile_z);
            k = 0;
            while (thing != 0)
            {
                if (thing <= 0)
                {
                    struct SimpleThing *p_sthing;
                    p_sthing = &sthings[thing];
                    thing = p_sthing->Next;
                }
                else
                {
                    struct Thing *p_thing;
                    p_thing = &things[thing];
                    if ((p_thing->Type == TT_PERSON) && (p_thing->Flag & TngF_Destroyed) == 0 && (p_thing != p_person))
                    {
                        int dist_x, dist_y, dist_z;
                        dist_x = PRCCOORD_TO_MAPCOORD(p_thing->X) - cor_x;
                        dist_y = PRCCOORD_TO_YCOORD(p_thing->Y) - cor_y;
                        dist_z = PRCCOORD_TO_MAPCOORD(p_thing->Z) - cor_z;
                        if ((dist_y < 55) && (dist_y > -55) && (dist_x * dist_x + dist_z * dist_z < 0x100*0x100))
                        {
                            if ((p_thing->Flag & TngF_Persuaded) != 0)
                                stop_being_persuaded(p_thing);
                            if (p_person->U.UPerson.PersuadePower > 0)
                                unpersuade_my_peeps(p_person);
                        }
                    }
                    thing = p_thing->Next;
                }
                k++;
                if (k >= MAX_THINGS_ON_TILE) {
                    bad_mapwho_tl_x = tile_x;
                    bad_mapwho_tl_z = tile_z;
                    break;
                }
            }
        }
    }
}

short init_taser(struct Thing *p_person)
{
#if 0
    short ret;
    asm volatile ("call ASM_init_taser\n"
        : "=r" (ret) : "a" (p_person));
    return ret;
#else
    create_taser_strand_circle(p_person);
    persons_taser_affecting_things(p_person);
    return 0;
#endif
}

void init_rocket(struct Thing *p_owner)
{
#if 0
    asm volatile ("call ASM_init_rocket\n"
        : : "a" (p_owner));
#endif
    struct Thing *p_shot;
    struct M31 prc_beg_pt, prc_fin_pt;
    int pos_dt_x, pos_dt_z, pos_dt_y;
    int dist;
    ThingIdx shottng;
    WeaponType wtype;

    wtype = WEP_RAP;

    LOGSYNC("Shot fired by %s offs=%d",
      thing_type_name(p_owner->Type, p_owner->SubType),
      (int)p_owner->ThingOffset);

    shottng = get_new_thing();
    if (shottng == 0) {
        LOGERR("No thing slots for a shot");
        return;
    }

    p_shot = &things[shottng];

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_owner, wtype, 0)) {
        remove_thing(shottng);
        return;
    }

    p_shot->PTarget = NULL;
    p_shot->Flag = 0;
    p_shot->U.UEffect.Angle = p_owner->U.UPerson.Angle;
    if ((p_owner->Flag & TngF_ShootAtPos) != 0)
    {
        thing_fire_shot_finish_position_at_marked_spot(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        // Transfer the flag from owner to shot
        p_shot->Flag |= TngF_ShootAtPos;
        p_owner->Flag &= ~TngF_ShootAtPos;
    }
    else if (p_owner->PTarget != NULL)
    {
        ThingIdx targetng;
        targetng = thing_fire_shot_finish_position_toward_target(&prc_fin_pt,
          &prc_beg_pt, p_owner, p_owner->PTarget, wtype);
        if (targetng != 0) {
            p_shot->PTarget = &things[targetng];
        }
    }
    else
    {
        thing_fire_shot_finish_position_straight_forward(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
    }

    p_shot->U.UEffect.GotoX = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    p_shot->U.UEffect.GotoY = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    p_shot->U.UEffect.GotoZ = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);

    pos_dt_x = p_shot->U.UEffect.GotoX - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    pos_dt_y = p_shot->U.UEffect.GotoY - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    pos_dt_z = p_shot->U.UEffect.GotoZ - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);

    dist = LbSqrL(pos_dt_z * pos_dt_z + pos_dt_x * pos_dt_x + pos_dt_y * pos_dt_y);
    if (dist == 0)
        dist = 1;

    p_shot->VX = (SHOT_ROCKED_SPEED * pos_dt_x) / dist;
    p_shot->VY = (SHOT_ROCKED_SPEED * pos_dt_y) / dist;
    p_shot->VZ = (SHOT_ROCKED_SPEED * pos_dt_z) / dist;

    init_shoot_recoil(p_owner, -p_shot->VX, 0, -p_shot->VZ);
    p_shot->X = prc_beg_pt.R[0];
    p_shot->Z = prc_beg_pt.R[2];
    p_shot->Y = prc_beg_pt.R[1];
    p_shot->StartTimer1 = 20;
    p_shot->Timer1 = 30;
    p_shot->Speed = 400;
    p_shot->Frame = 0;
    p_shot->StartFrame = 0;
    p_shot->U.UEffect.Object = 0;
    p_shot->U.UEffect.MatrixIndex = 0;
    p_shot->Parent = 0;
    p_shot->Owner = p_owner->ThingOffset;
    p_shot->Flag |= 0x0004;
    add_node_thing(shottng);
    p_shot->Type = TT_ROCKET;
    p_shot->Radius = 50;
    if (p_owner->U.UPerson.WeaponTimer <= 14)
    {
        p_shot->SubType = 0;
        p_shot->Timer1 = 20;
        p_shot->Speed = 700;
    }
    else
    {
        p_shot->SubType = 1;
        p_shot->Timer1 = 32;
    }
    play_dist_sample(p_shot, 0x18u, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 3);

    shot_alerts_peeps(p_shot);
}

static TbBool person_moved_lay_wire(struct Thing *p_person, struct Thing *p_wire)
{
    return  (p_wire->VX != PRCCOORD_TO_MAPCOORD(p_person->X))
     || (p_wire->VY != PRCCOORD_TO_MAPCOORD(p_person->Y))
     || (p_wire->VZ != PRCCOORD_TO_MAPCOORD(p_person->Z));
}

static TbBool razor_wire_length_too_small(struct Thing *p_wire)
{
    return  (p_wire->VX == PRCCOORD_TO_MAPCOORD(p_wire->X))
     && (p_wire->VY == PRCCOORD_TO_MAPCOORD(p_wire->Y))
     && (p_wire->VZ == PRCCOORD_TO_MAPCOORD(p_wire->Z));
}

static void update_razor_wire_end_to_thing(struct Thing *p_wire, struct Thing *p_thing)
{
    p_wire->VX = PRCCOORD_TO_MAPCOORD(p_thing->X);
    p_wire->VY = PRCCOORD_TO_MAPCOORD(p_thing->Y);
    p_wire->VZ = PRCCOORD_TO_MAPCOORD(p_thing->Z);
    p_wire->U.UEffect.Group = p_thing->U.UPerson.EffectiveGroup;
}

void init_razor_wire(struct Thing *p_person, ubyte subtype)
{
#if 0
    asm volatile ("call ASM_init_razor_wire\n"
        : : "a" (p_person), "d" (subtype));
    return;
#endif
    struct Thing *p_wire;
    ThingIdx wiretng;

    wiretng = get_new_thing();
    if (wiretng == 0)
        return;

    p_wire = &things[wiretng];
    p_wire->Type = TT_RAZOR_WIRE;
    p_wire->Flag = TngF_Unkn0004;
    p_wire->SubType = subtype;
    p_wire->X = p_person->X;
    p_wire->Z = p_person->Z;
    p_wire->Y = p_person->Y;
    p_wire->Health = -100;
    p_wire->Owner = p_person->ThingOffset;
    p_person->U.UPerson.SpecialOwner = wiretng;
    update_razor_wire_end_to_thing(p_wire, p_person);

    add_node_thing(p_wire->ThingOffset);

    play_dist_sample(p_person, 67, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_4EVER, 1);
    p_person->Flag2 |= TgF2_Unkn0001;
}

void finalise_razor_wire(struct Thing *p_person)
{
#if 0
    asm volatile ("call ASM_finalise_razor_wire\n"
        : : "a" (p_person));
    return;
#endif
    struct Thing *p_wire;
    s32 vec_x, vec_y, vec_z;
    short new_vect;

    p_person->Flag2 &= ~(TgF2_Unkn0001|TgF2_Unkn0004);
    stop_sample_using_heap(p_person->ThingOffset, 67);

    p_wire = &things[p_person->U.UPerson.SpecialOwner];

    if (razor_wire_length_too_small(p_wire)) {
        remove_thing(p_wire->ThingOffset);
        delete_node(p_wire);
        return;
    }

    vec_x = PRCCOORD_TO_MAPCOORD(p_wire->X);
    vec_y = PRCCOORD_TO_YCOORD(p_wire->Y);
    vec_z = PRCCOORD_TO_MAPCOORD(p_wire->Z);

    // Insert a collision vector spanning the wire,
    // from its origin point to where it was dragged to
    new_vect = dynamic_insert_vect(vec_x, vec_y + 60, vec_z,
      p_wire->VX + 50, p_wire->VY * 8 + 60, p_wire->VZ,
      -p_wire->ThingOffset, 2);
    if (new_vect == 0) {
        remove_thing(p_wire->ThingOffset);
        delete_node(p_wire);
        return;
    }

    p_wire->Timer1 = 2000;
    p_wire->Health = 20;
    p_wire->U.UEffect.Group = p_person->U.UPerson.EffectiveGroup;
    p_wire->Frame = new_vect;
}

void init_lay_razor(struct Thing *p_thing, short x, short y, short z, int flag)
{
#if 0
    asm volatile (
      "push %4\n"
      "call ASM_init_lay_razor\n"
        : : "a" (p_thing), "d" (x), "b" (y), "c" (z), "g" ((u32)flag));
    return;
#endif
    (void)y;
    p_thing->State = PerSt_GOTO_POINT;
    p_thing->U.UPerson.ComTimer = -1;
    p_thing->Timer1 = 0x30;
    p_thing->StartTimer1 = 0x30;
    p_thing->SubState = 0;
    p_thing->U.UPerson.ComRange = 1;
    p_thing->U.UPerson.GotoX = x;
    p_thing->U.UPerson.GotoZ = z;

    if (p_thing->U.UPerson.PathIndex != 0) {
        remove_path(p_thing);
        p_thing->U.UPerson.PathIndex = 0;
    }

    if ((p_thing->Flag2 & TgF2_Unkn0001) != 0) {
        finalise_razor_wire(p_thing);
    }

    init_razor_wire(p_thing, flag);
    p_thing->Flag2 |= TgF2_Unkn0004;
}

TbBool person_collect_energy_from_lay_wire(struct Thing *p_person, struct Thing *p_wire)
{
    // No energy cost for NPCs
    if ((p_person->Flag & TngF_PlayerAgent) == 0) {
        return true;
    }

    p_person->U.UPerson.Energy -= 15;
    if (p_wire->SubType == 0)
        p_person->U.UPerson.Energy -= 30;

    return (p_person->U.UPerson.Energy >= 0);
}

void update_razor_wire(struct Thing *p_person)
{
#if 0
    asm volatile ("call ASM_update_razor_wire\n"
        : : "a" (p_person));
    return;
#endif
    struct Thing *p_wire;

    p_wire = &things[p_person->U.UPerson.SpecialOwner];

    if (person_moved_lay_wire(p_person, p_wire))
    {
        if (!person_collect_energy_from_lay_wire(p_person, p_wire)) {
            finalise_razor_wire(p_person);
            return;
        }
    }

    update_razor_wire_end_to_thing(p_wire, p_person);
}

void init_laser_beam(struct Thing *p_owner, ushort start_age, ubyte stype)
{
#if 0
    asm volatile ("call ASM_init_laser_beam\n"
        : : "a" (p_owner), "d" (start_age), "b" (type));
#endif
    struct Thing *p_shot;
    struct WeaponDef *wdef;
    struct M31 prc_beg_pt, prc_fin_pt;
    WeaponType wtype;
    ubyte wdmgtyp;

    ushort shottng;
    int damage, dmg_delta;
    u32 rhit;
    int cor_x, cor_y, cor_z;
    int cor_beg_x, cor_beg_y, cor_beg_z;
    ThingIdx targetng;

    wtype = WEP_BEAM;
    targetng = 0;

    shottng = get_new_thing();
    if (shottng == 0) {
        LOGERR("No thing slots for a shot");
        return;
    }
    p_shot = &things[shottng];

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_owner, wtype, 0)) {
        remove_thing(shottng);
        return;
    }

    wdef = &weapon_defs[wtype];
    wdmgtyp = DMG_BEAM;
    p_shot->U.UEffect.Angle = p_owner->U.UObject.Angle;

    if ((p_owner->Flag & TngF_ShootAtPos) != 0)
    {
        thing_fire_shot_finish_position_at_marked_spot(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        p_owner->Flag &= ~TngF_ShootAtPos;
    }
    else if (p_owner->PTarget != NULL)
    {
        targetng = thing_fire_shot_finish_position_toward_target(&prc_fin_pt,
          &prc_beg_pt, p_owner, p_owner->PTarget, wtype);
    }
    else if ((p_owner->Flag & 0x1000) != 0)
    {
        thing_fire_shot_finish_position_straight_forward(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
    }
    else
    {
        remove_thing(shottng);
        return;
    }

    p_shot->X = prc_beg_pt.R[0];
    p_shot->Y = prc_beg_pt.R[1];
    p_shot->Z = prc_beg_pt.R[2];

    p_shot->VX = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    p_shot->VY = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    p_shot->VZ = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);

    p_shot->Owner = p_owner->ThingOffset;
    p_shot->Radius = 50;
    {
        int push_x, push_z;
        push_x = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]) - p_shot->VX;
        push_z = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]) - p_shot->VZ;
        init_shoot_recoil(p_owner, push_x, 0, push_z);
    }
    if (start_age > 15)
        start_age = 15;
    if (start_age < 5)
        start_age = 5;

    damage = wdef->HitDamage + (((start_age - 5) * wdef->HitDamage) >> 3);
    dmg_delta = 0;
    for (; ; damage -= dmg_delta)
    {
        cor_x = p_shot->VX;
        cor_y = p_shot->VY;
        cor_z = p_shot->VZ;
        cor_beg_z = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);
        cor_beg_y = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
        cor_beg_x = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
        rhit = laser_hit_at(PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]),
          PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]),
          PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]),
          &cor_x, &cor_y, &cor_z, p_shot);

        if ((rhit & 0x80000000) != 0) // hit 3D object collision vector
          break;
        if (damage <= 0)
          break;

        if ((rhit & 0x20000000) != 0)
        {
            p_shot->VX = cor_x;
            p_shot->VY = cor_y;
            p_shot->VZ = cor_z;
            break;
        }

        else if ((rhit & 0x40000000) != 0) // hit SimpleThing
        {
            struct SimpleThing *p_hitstng;
            ThingIdx hittng;
            hittng = rhit | 0xE0000000;
            p_hitstng = &sthings[-hittng];
            dmg_delta = thing_hit_by_bullet((struct Thing *)p_hitstng, damage,
              p_shot->VX - cor_beg_x,
              p_shot->VY - cor_beg_y,
              p_shot->VZ - cor_beg_z, p_owner, wdmgtyp);
            if (dmg_delta < 0)
                break;
        }
        else if (rhit != 0) // hit normal thing
        {
            struct Thing *p_hittng;
            ThingIdx hittng;
            hittng = rhit & ~0xE0000000;
            p_hittng = &things[hittng];
            dmg_delta = thing_hit_by_bullet(p_hittng, damage,
              p_shot->VX - cor_beg_x,
              p_shot->VY - cor_beg_y,
              p_shot->VZ - cor_beg_z, p_owner, wdmgtyp);
            if (dmg_delta < 0)
                break;
        }

        prc_beg_pt.R[0] = MAPCOORD_TO_PRCCOORD(cor_x, 0);
        prc_beg_pt.R[1] = MAPCOORD_TO_PRCCOORD(cor_y, 0);
        prc_beg_pt.R[2] = MAPCOORD_TO_PRCCOORD(cor_z, 0);

        if (dmg_delta == 0)
        {
          p_shot->VX = cor_x;
          p_shot->VY = cor_y;
          p_shot->VZ = cor_z;
          break;
        }
    }

    if ((rhit & 0x80000000) != 0) // hit 3D object collision vector
    {
        p_shot->VX = cor_x;
        p_shot->VY = cor_y;
        p_shot->VZ = cor_z;
    }

    damage = wdef->HitDamage + ((wdef->HitDamage * (start_age - 5)) >> 3);

    if ((rhit & 0x80000000) == 0)
    {
        if (targetng > 0)
        {
          thing_hit_by_bullet(&things[targetng], damage,
            p_shot->VX - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]),
            p_shot->VY - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]),
            p_shot->VZ - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]),
            p_owner, wdmgtyp);
        }
        else if ((p_owner->Flag2 & TgF2_ExistsOffMap) != 0)
        {
          p_shot->VY = PRCCOORD_TO_MAPCOORD(p_shot->Y);
        }
    }
    else
    {
        if ((p_owner->Flag2 & TgF2_ExistsOffMap) == 0)
        {
            short hitvec;

            hitvec = rhit & ~0xE0000000;
            p_owner->U.UPerson.Flag3 |= 0x0040;
            // Why laser damage, not beam damage?
            bul_hit_vector(p_shot->VX, p_shot->VY, p_shot->VZ, -hitvec, damage, DMG_LASER);
        }
    }
    p_shot->StartTimer1 = start_age;
    p_shot->Timer1 = start_age;
    p_shot->Flag = TngF_Unkn0004;
    add_node_thing(p_shot->ThingOffset);

    switch (stype)
    {
    case 17:
        p_shot->Type = TT_LASER29;
        break;
    case 20:
        p_shot->Type = TT_LASER38;
        play_dist_sample(p_shot, 0x25u, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 3);
        bang_new4(MAPCOORD_TO_PRCCOORD(p_shot->VX, 0),
          MAPCOORD_TO_PRCCOORD(p_shot->VY, 0),
          MAPCOORD_TO_PRCCOORD(p_shot->VZ, 0), 20);
        quick_crater(MAPCOORD_TO_TILE(p_shot->VX), MAPCOORD_TO_TILE(p_shot->VZ), 0);
        break;
    }

    if (damage > 0)
        shot_alerts_peeps(p_shot);
}

void init_laser_guided(struct Thing *p_owner, ushort count)
{
#if 0
    asm volatile ("call ASM_init_laser_guided\n"
        : : "a" (p_owner), "d" (count));
    return;
#endif
    struct Thing *p_startpostng;
    u32 group_bits;
    int a_dist;
    WeaponType wtype;

    wtype = WEP_LASER; // there is no weapon for q devastator energy spall
    a_dist = 0x10000;
    group_bits = ~(1 << p_owner->U.UPerson.EffectiveGroup);

    // Person must be given; for vehicles, use the driver
    assert(p_owner->Type == TT_PERSON);

    // Start position should be computed from the vehicle, if the owner sits in one
    if ((p_owner->Flag & TngF_InVehicle) != 0)
        p_startpostng = &things[p_owner->U.UPerson.Vehicle];
    else
        p_startpostng = p_owner;

    for (; count > 0; count--)
    {
        struct M31 prc_beg_pt;
        struct Thing *p_shot;
        struct Thing *p_target;
        ThingIdx person;
        ThingIdx shottng;

        person = find_nearest_person_min(
          PRCCOORD_TO_MAPCOORD(p_owner->X),
          PRCCOORD_TO_MAPCOORD(p_owner->Y),
          PRCCOORD_TO_MAPCOORD(p_owner->Z),
          a_dist, &a_dist, -1, group_bits);
        if (person == 0)
            break;

        shottng = get_new_thing();
        if (shottng == 0) {
            LOGERR("No thing slots for a shot");
            break;
        }
        p_shot = &things[shottng];

        p_shot->U.UEffect.Angle = p_owner->U.UObject.Angle;

        if (!thing_fire_shot_start_position(&prc_beg_pt, p_startpostng, wtype, count - 1)) {
            remove_thing(shottng);
            return;
        }

        p_shot->U.UEffect.AngleY = ((p_owner->U.UPerson.Angle + 4) & 7) << 8;
        if ((p_owner->Flag & TngF_PlayerAgent) == 0)
        {
            short dangl;

            dangl = (LbRandomAnyShort() & 0x01FF) - 255;
            p_shot->U.UEffect.AngleY = (p_shot->U.UEffect.AngleY + dangl) & 0x07FF;
        }
        p_shot->X = prc_beg_pt.R[0];
        p_shot->Z = prc_beg_pt.R[2];
        p_shot->Y = prc_beg_pt.R[1];

        p_target = &things[person];
        p_shot->StartTimer1 = 30;
        p_shot->Timer1 = 30;
        p_shot->Flag = TngF_Unkn0004;
        p_shot->Owner = p_owner->ThingOffset;
        p_shot->PTarget = p_target;
        add_node_thing(p_shot->ThingOffset);
        p_shot->Type = TT_LASER_GUIDED;

        shot_alerts_peeps(p_shot);
    }
}

TbBool weapon_shooting_floor_creates_smoke(MapCoord cor_x, MapCoord cor_z)
{
    struct SimpleThing *p_sthing;
    MapCoord cor_y;

    if (map_floor_is_water(cor_x, cor_z) ||	map_floor_is_sludge(cor_x, cor_z))
    {
        // Create small smoke effect for weapon discharge into water
        cor_y = alt_at_point(cor_x, cor_z) >> 8;
        p_sthing = create_scale_effect(cor_x, cor_y, cor_z, 1090, 8);
        if (p_sthing != NULL) {
            p_sthing->SubType = 58;
        }
        return true;
    }
    return false;
}

TbBool weapon_shooting_fluid_creates_splash(MapCoord cor_x, MapCoord cor_z, ushort first_size, short timer)
{
    struct SimpleThing *p_sthing;
    MapCoord cor_y;

    if (map_floor_is_water(cor_x, cor_z))
    {
        // Create water splash effect
        cor_y = alt_at_point(cor_x, cor_z) >> 8;
        p_sthing = create_scale_effect(cor_x, cor_y, cor_z, SPLASH_ANIM_WATER, timer);
        if (p_sthing != NULL) {
            p_sthing->Object = first_size + (LbRandomAnyShort() & 0x7F);
            p_sthing->SubType = 60;
            play_dist_ssample(p_sthing, 3, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 3);
        }
        return true;
    }
    if (map_floor_is_sludge(cor_x, cor_z))
    {
        // Create sludge bulge effect
        cor_y = alt_at_point(cor_x, cor_z) >> 8;
        p_sthing = create_scale_effect(cor_x, cor_y, cor_z, SPLASH_ANIM_SLUDGE, timer);
        if (p_sthing != NULL) {
            // Sludge is dense, so bulges are bulkier than water splashes
            p_sthing->Object = first_size + SPLASH_SLUDGE_EXTRA_SIZE + (LbRandomAnyShort() & 0x7F);
            // Splash type, spawns more bulges around like water splash does
            p_sthing->SubType = 60;
            play_dist_ssample(p_sthing, 25, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 3);
        }
        return true;
    }
    return false;
}

void weapon_shooting_creates_unkn2(MapCoord cor_x, MapCoord cor_y, MapCoord cor_z)
{
    struct SimpleThing *p_sthing;
    short dx, dz;

    dz = (LbRandomAnyShort() & 0x3F) - 32;
    dx = (LbRandomAnyShort() & 0x3F) - 32;
    p_sthing = create_scale_effect(cor_x + dx, cor_y, cor_z + dz, 1054, 40);
    if (p_sthing != NULL)
    {
        p_sthing->SubType = 58;
        p_sthing->Object = 256;
        play_dist_ssample(p_sthing, 0x44u, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 1);
    }
}

void init_laser_elec(struct Thing *p_owner, ushort start_age)
{
#if 0
    asm volatile ("call ASM_init_laser_elec\n"
        : : "a" (p_owner), "d" (start_age));
#endif
    struct Thing *p_shot;
    struct WeaponDef *wdef;
    struct M31 prc_beg_pt, prc_fin_pt;
    MapCoord cor_beg_x, cor_beg_y, cor_beg_z;
    u32 rhit;
    int damage;
    ThingIdx shottng, targetng;
    WeaponType wtype;
    ubyte wdmgtyp;
    TbBool allow_gnd_hit_eff;

    wtype = WEP_ELLASER;

    shottng = get_new_thing();
    if (shottng == 0) {
        LOGERR("No thing slots for a shot");
        return;
    }
    p_shot = &things[shottng];

    p_shot->U.UEffect.Angle = p_owner->U.UPerson.Angle;

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_owner, wtype, 0)) {
        remove_thing(shottng);
        return;
    }

    targetng = 0;
    allow_gnd_hit_eff = false;
    wdef = &weapon_defs[wtype];
    wdmgtyp = DMG_ELLASER;

    if ((p_owner->Flag & TngF_ShootAtPos) != 0)
    {
        thing_fire_shot_finish_position_at_marked_spot(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        p_owner->Flag &= ~TngF_ShootAtPos;
        allow_gnd_hit_eff = true;
    }
    else if (p_owner->PTarget != NULL)
    {
        targetng = thing_fire_shot_finish_position_toward_target(&prc_fin_pt,
          &prc_beg_pt, p_owner, p_owner->PTarget, wtype);
        allow_gnd_hit_eff = (targetng == 0);
    }
    else if ((p_owner->Flag & TngF_SelectedAgent) != 0)
    {
        thing_fire_shot_finish_position_straight_forward(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        allow_gnd_hit_eff = true;
    }
    else
    {
        remove_thing(shottng);
        return;
    }

    p_shot->X = prc_beg_pt.R[0];
    p_shot->Y = prc_beg_pt.R[1];
    p_shot->Z = prc_beg_pt.R[2];

    p_shot->VX = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    p_shot->VY = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    p_shot->VZ = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);

    p_shot->Radius = 50;
    p_shot->Owner = p_owner->ThingOffset;

    cor_beg_x = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    cor_beg_y = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    cor_beg_z = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);
    rhit = laser_hit_at(cor_beg_x, cor_beg_y, cor_beg_z, &p_shot->VX, &p_shot->VY, &p_shot->VZ, p_shot);

    if (start_age > 15)
        start_age = 15;
    if (start_age < 5)
        start_age = 5;
    // For every consecutive turn of damage, deal more of it
    damage = wdef->HitDamage + ((wdef->HitDamage * (start_age - 5)) >> 3);

    if ((rhit & 0x80000000) != 0) // hit 3D object collision vector
    {
        short hitvec;

        hitvec = rhit;
        if (hitvec != -9999) {
            elec_hit_building(p_shot->VX, p_shot->VY, p_shot->VZ, -hitvec);
        }
        // no exra flag set
    }
    else if ((rhit & 0x20000000) != 0)
    {
        // no action
    }
    else if ((rhit & 0x40000000) != 0) // hit SimpleThing
    {
        struct SimpleThing *p_hitstng;
        ThingIdx hittng;
        hittng = rhit | 0xE0000000;
        p_hitstng = &sthings[-hittng];
        thing_hit_by_bullet((struct Thing *)p_hitstng, damage,
          p_shot->VX - cor_beg_x,
          p_shot->VY - cor_beg_y,
          p_shot->VZ - cor_beg_z, p_owner, wdmgtyp);
    }
    else if (rhit != 0) // hit normal thing
    {
        struct Thing *p_hittng;
        ThingIdx hittng;
        hittng = rhit & ~0xE0000000;
        p_hittng = &things[hittng];
        thing_hit_by_bullet(p_hittng, damage,
          p_shot->VX - cor_beg_x,
          p_shot->VY - cor_beg_y,
          p_shot->VZ - cor_beg_z, p_owner, wdmgtyp);
    }
    else // if did not hit anything else, go for original target
    {
        if (targetng != 0)
        {
            thing_hit_by_bullet(&things[targetng], damage,
              p_shot->VX - cor_beg_x,
              p_shot->VY - cor_beg_y,
              p_shot->VZ - cor_beg_z, p_owner, wdmgtyp);
        }
        else
        {
            if ((p_owner->Flag2 & TgF2_ExistsOffMap) != 0) {
                p_shot->VY = PRCCOORD_TO_MAPCOORD(p_shot->Y);
            }
            if (allow_gnd_hit_eff) {
                weapon_shooting_floor_creates_smoke(p_shot->VX, p_shot->VZ);
            }
        }
    }
    p_shot->StartTimer1 = start_age;
    p_shot->Timer1 = start_age;
    if (start_age > 8)
        start_age = 8;
    p_shot->SubType = start_age;
    p_shot->Flag = TngF_Unkn0004;
    p_shot->Type = TT_LASER_ELEC;
    p_shot->State = 0;
    add_node_thing(p_shot->ThingOffset);

    if (damage > 0)
        shot_alerts_peeps(p_shot);
}

void init_laser_q_sep(struct Thing *p_owner, ushort count)
{
    init_laser_guided(p_owner, count);
    init_laser_guided(p_owner, count);
    init_laser_guided(p_owner, count);
    init_laser_guided(p_owner, count);
    init_laser_guided(p_owner, count);
    init_laser_beam(p_owner, count, 20);
}

void init_uzi(struct Thing *p_owner)
{
#if 0
    asm volatile ("call ASM_init_uzi\n"
        : : "a" (p_owner));
#endif
    struct WeaponDef *wdef;
    struct M31 prc_beg_pt, prc_fin_pt;
    u32 rhit;
    int cor_fin_x, cor_fin_y, cor_fin_z;
    int cor_beg_x, cor_beg_y, cor_beg_z;
    ThingIdx targetng;
    WeaponType wtype;
    ubyte wdmgtyp;
    ubyte status;
    TbBool allow_gnd_hit_eff, make_sparks_sprouts, blood_sprout;

    wtype = WEP_UZI;
    allow_gnd_hit_eff = false;
    make_sparks_sprouts = true;
    blood_sprout = false;
    targetng = 0;

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_owner, wtype, 0)) {
        return;
    }

    wdef = &weapon_defs[wtype];
    wdmgtyp = DMG_UZI;

    if ((p_owner->Flag & TngF_ShootAtPos) != 0)
    {
        thing_fire_shot_finish_position_at_marked_spot(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        p_owner->Flag &= ~TngF_ShootAtPos;
        allow_gnd_hit_eff = true;
    }
    else if (p_owner->PTarget != NULL)
    {
        targetng = thing_fire_shot_finish_position_toward_target(&prc_fin_pt,
          &prc_beg_pt, p_owner, p_owner->PTarget, wtype);
        allow_gnd_hit_eff = (targetng == 0);
    }
    else
    {
        thing_fire_shot_finish_position_straight_forward(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        allow_gnd_hit_eff = true;
    }

    cor_beg_x = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    cor_beg_y = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    cor_beg_z = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);

    cor_fin_x = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    cor_fin_y = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    cor_fin_z = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);
    rhit = bul_path_end(cor_beg_x, cor_beg_y, cor_beg_z, &cor_fin_x, &cor_fin_y, &cor_fin_z, 50, p_owner, &status);

    if ((rhit & 0x80000000) != 0) // hit 3D object collision vector
    {
        short hitvec;

        hitvec = rhit;
        if (status == 1) {
            bul_hit_vector(cor_fin_x, cor_fin_y, cor_fin_z, -hitvec, 4, wdmgtyp);
        }
        p_owner->U.UPerson.Flag3 |= 0x40;
    }
    else if ((rhit & 0x20000000) != 0)
    {
        // no action
    }
    else if ((rhit & 0x40000000) != 0) // hit SimpleThing
    {
        struct SimpleThing *p_hitstng;
        ThingIdx hittng;
        hittng = rhit | 0xE0000000;
        p_hitstng = &sthings[-hittng];
        thing_hit_by_bullet((struct Thing *)p_hitstng, wdef->HitDamage,
          cor_fin_x - cor_beg_x,
          cor_fin_y - cor_beg_y,
          cor_fin_z - cor_beg_z, p_owner, wdmgtyp);
    }
    else if (rhit != 0) // hit normal thing
    {
        struct Thing *p_hittng;
        ThingIdx hittng;
        hittng = rhit & ~0xE0000000;
        p_hittng = &things[hittng];
        thing_hit_by_bullet(p_hittng, wdef->HitDamage,
          cor_fin_x - cor_beg_x,
          cor_fin_y - cor_beg_y,
          cor_fin_z - cor_beg_z, p_owner, wdmgtyp);
        if (p_hittng->Type == TT_PERSON) {
            make_sparks_sprouts = blood_sprout =
              ((p_hittng->Flag & TngF_InVehicle) == 0) &&
              ((p_hittng->Flag & TngF_Destroyed) == 0) &&
              (p_hittng->U.UPerson.ShieldEnergy <= 0);
        }
    }
    else // if did not hit anything else, go for original target
    {
        if (targetng != 0)
        {
            struct Thing *p_hittng;
            p_hittng = &things[targetng];
            thing_hit_by_bullet(p_hittng, wdef->HitDamage,
              cor_fin_x - cor_beg_x,
              cor_fin_y - cor_beg_y,
              cor_fin_z - cor_beg_z, p_owner, wdmgtyp);
            if ((p_hittng->Flag & TngF_Destroyed) != 0)
            {
                MapCoord cor_eff_x, cor_eff_y, cor_eff_z;
                cor_eff_x = PRCCOORD_TO_MAPCOORD(p_hittng->X);
                cor_eff_y = PRCCOORD_TO_MAPCOORD(p_hittng->Y);
                cor_eff_z = PRCCOORD_TO_MAPCOORD(p_hittng->Z);
                weapon_shooting_creates_unkn2(cor_eff_x, cor_eff_y, cor_eff_z);
            }
            if (p_hittng->Type == TT_PERSON) {
                make_sparks_sprouts = blood_sprout =
                  ((p_hittng->Flag & TngF_InVehicle) == 0) &&
                  ((p_hittng->Flag & TngF_Destroyed) == 0) &&
                  (p_hittng->U.UPerson.ShieldEnergy <= 0);
            }
        }
    }

    if (allow_gnd_hit_eff)
    {
        if (weapon_shooting_fluid_creates_splash(cor_fin_x, cor_fin_z, 62, 8))
            return;
        do_shockwave(cor_fin_x, cor_fin_y, cor_fin_z, -50, 1, p_owner);
    }

    if (make_sparks_sprouts)
        init_sparks(cor_fin_x, cor_fin_y, cor_fin_z, 3, 2, blood_sprout);

    if ((wdef->HitDamage > 0) && ((p_owner->Flag2 & TgF2_ExistsOffMap) == 0))
        alert_peeps(cor_fin_x, cor_fin_y, cor_fin_z, p_owner);
}

void init_minigun(struct Thing *p_owner)
{
#if 0
    asm volatile ("call ASM_init_minigun\n"
        : : "a" (p_owner));
    return;
#endif
    struct WeaponDef *wdef;
    struct M31 prc_beg_pt, prc_fin_pt;
    u32 rhit;
    int cor_fin_x, cor_fin_y, cor_fin_z;
    int cor_beg_x, cor_beg_y, cor_beg_z;
    ThingIdx targetng;
    WeaponType wtype;
    ubyte wdmgtyp;
    ubyte status;
    TbBool allow_gnd_hit_eff, make_sparks_sprouts, blood_sprout;

    wtype = WEP_MINIGUN;
    allow_gnd_hit_eff = false;
    make_sparks_sprouts = true;
    blood_sprout = false;
    targetng = 0;

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_owner, wtype, 0)) {
        return;
    }

    wdef = &weapon_defs[wtype];
    wdmgtyp = DMG_MINIGUN;

    if ((p_owner->Flag & TngF_ShootAtPos) != 0)
    {
        thing_fire_shot_finish_position_at_marked_spot(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        p_owner->Flag &= ~TngF_ShootAtPos;
        allow_gnd_hit_eff = true;
    }
    else if (p_owner->PTarget != NULL)
    {
        targetng = thing_fire_shot_finish_position_toward_target(&prc_fin_pt,
          &prc_beg_pt, p_owner, p_owner->PTarget, wtype);
        allow_gnd_hit_eff = (targetng == 0);
    }
    else
    {
        thing_fire_shot_finish_position_straight_forward(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        allow_gnd_hit_eff = true;
    }
    cor_beg_x = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    cor_beg_y = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    cor_beg_z = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);

    cor_fin_x = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    cor_fin_y = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    cor_fin_z = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);
    weapon_sweep(p_owner, &cor_fin_x, &cor_fin_y, &cor_fin_z);
    rhit = bul_path_end(cor_beg_x, cor_beg_y, cor_beg_z, &cor_fin_x, &cor_fin_y, &cor_fin_z, 50, p_owner, &status);

    if ((rhit & 0x80000000) != 0) // hit 3D object collision vector
    {
        short hitvec;

        hitvec = rhit;
        if (status == 1) {
            bul_hit_vector(cor_fin_x, cor_fin_y, cor_fin_z, -hitvec, 4, wdmgtyp);
        }
        p_owner->U.UPerson.Flag3 |= 0x40;
    }
    else if ((rhit & 0x20000000) != 0)
    {
        // no action
    }
    else if ((rhit & 0x40000000) != 0) // hit SimpleThing
    {
        struct SimpleThing *p_hitstng;
        ThingIdx hittng;
        hittng = rhit | 0xE0000000;
        p_hitstng = &sthings[-hittng];
        thing_hit_by_bullet((struct Thing *)p_hitstng, wdef->HitDamage,
          cor_fin_x - cor_beg_x,
          cor_fin_y - cor_beg_y,
          cor_fin_z - cor_beg_z, p_owner, wdmgtyp);
    }
    else if (rhit != 0) // hit normal thing
    {
        struct Thing *p_hittng;
        ThingIdx hittng;
        hittng = rhit & ~0xE0000000;
        p_hittng = &things[hittng];
        thing_hit_by_bullet(p_hittng, wdef->HitDamage,
          cor_fin_x - cor_beg_x,
          cor_fin_y - cor_beg_y,
          cor_fin_z - cor_beg_z, p_owner, wdmgtyp);
        if (p_hittng->Type == TT_PERSON) {
            make_sparks_sprouts = blood_sprout =
              ((p_hittng->Flag & TngF_InVehicle) == 0) &&
              ((p_hittng->Flag & TngF_Destroyed) == 0) &&
              (p_hittng->U.UPerson.ShieldEnergy <= 0);
        }
    }
    else // if did not hit anything else, go for original target
    {
        if (targetng != 0)
        {
            struct Thing *p_hittng;
            p_hittng = &things[targetng];
            thing_hit_by_bullet(p_hittng, wdef->HitDamage,
              cor_fin_x - cor_beg_x,
              cor_fin_y - cor_beg_y,
              cor_fin_z - cor_beg_z, p_owner, wdmgtyp);
            if ((p_hittng->Flag & TngF_Destroyed) != 0)
            {
                MapCoord cor_eff_x, cor_eff_y, cor_eff_z;
                cor_eff_x = PRCCOORD_TO_MAPCOORD(p_hittng->X);
                cor_eff_y = PRCCOORD_TO_MAPCOORD(p_hittng->Y);
                cor_eff_z = PRCCOORD_TO_MAPCOORD(p_hittng->Z);
                weapon_shooting_creates_unkn2(cor_eff_x, cor_eff_y, cor_eff_z);
            }
            if (p_hittng->Type == TT_PERSON) {
                make_sparks_sprouts = blood_sprout =
                  ((p_hittng->Flag & TngF_InVehicle) == 0) &&
                  ((p_hittng->Flag & TngF_Destroyed) == 0) &&
                  (p_hittng->U.UPerson.ShieldEnergy <= 0);
            }
        }
    }

    if (allow_gnd_hit_eff)
    {
        if (weapon_shooting_fluid_creates_splash(cor_fin_x, cor_fin_z, 62, 8))
            return;
        do_shockwave(cor_fin_x, cor_fin_y, cor_fin_z, -50, 1, p_owner);
    }

    if (make_sparks_sprouts)
    {
        short vel = blood_sprout ? 2 : 3;
        init_sparks(cor_fin_x, cor_fin_y, cor_fin_z, 4, vel, blood_sprout);
    }

    if ((wdef->HitDamage > 0) && ((p_owner->Flag2 & TgF2_ExistsOffMap) == 0))
        alert_peeps(cor_fin_x, cor_fin_y, cor_fin_z, p_owner);
}

void init_flamer(struct Thing *p_owner)
{
    //TODO add alerting people
    asm volatile ("call ASM_init_flamer\n"
        : "+a" (p_owner)
        :
        : "ebx", "ecx", "edx", "cc", "memory");
}

void init_long_range(struct Thing *p_owner)
{
#if 0
    asm volatile ("call ASM_init_long_range\n"
        : : "a" (p_owner));
#endif
    struct WeaponDef *wdef;
    struct M31 prc_beg_pt, prc_fin_pt;
    u32 rhit;
    int cor_fin_x, cor_fin_y, cor_fin_z;
    int cor_beg_x, cor_beg_y, cor_beg_z;
    ThingIdx targetng;
    WeaponType wtype;
    ubyte wdmgtyp;
    ubyte status;
    TbBool allow_gnd_hit_eff, make_sparks_sprouts, blood_sprout;

    wtype = WEP_LONGRANGE;
    allow_gnd_hit_eff = false;
    make_sparks_sprouts = true;
    blood_sprout = false;
    targetng = 0;

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_owner, wtype, 0)) {
        return;
    }

    wdef = &weapon_defs[wtype];
    wdmgtyp = DMG_LONGRANGE;

    if ((p_owner->Flag & TngF_ShootAtPos) != 0)
    {
        thing_fire_shot_finish_position_at_marked_spot(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        p_owner->Flag &= ~TngF_ShootAtPos;
        allow_gnd_hit_eff = true;
    }
    else if (p_owner->PTarget != NULL)
    {
        targetng = thing_fire_shot_finish_position_toward_target(&prc_fin_pt,
          &prc_beg_pt, p_owner, p_owner->PTarget, wtype);
        allow_gnd_hit_eff = (targetng == 0);
    }
    else
    {
        thing_fire_shot_finish_position_straight_forward(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        allow_gnd_hit_eff = true;
    }

    cor_beg_x = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    cor_beg_y = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    cor_beg_z = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);

    cor_fin_x = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    cor_fin_y = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    cor_fin_z = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);
    rhit = bul_path_end(cor_beg_x, cor_beg_y, cor_beg_z, &cor_fin_x, &cor_fin_y, &cor_fin_z, 50, p_owner, &status);

    if ((rhit & 0x80000000) != 0) // hit 3D object collision vector
    {
        short hitvec;

        hitvec = rhit;
        if (status == 1) {
            bul_hit_vector(cor_fin_x, cor_fin_y, cor_fin_z, -hitvec, 4, wdmgtyp);
        }
        p_owner->U.UPerson.Flag3 |= 0x40;
    }
    else if ((rhit & 0x20000000) != 0)
    {
        // no action
    }
    else if ((rhit & 0x40000000) != 0) // hit SimpleThing
    {
        struct SimpleThing *p_hitstng;
        ThingIdx hittng;
        hittng = rhit | 0xE0000000;
        p_hitstng = &sthings[-hittng];
        thing_hit_by_bullet((struct Thing *)p_hitstng, wdef->HitDamage,
          cor_fin_x - cor_beg_x,
          cor_fin_y - cor_beg_y,
          cor_fin_z - cor_beg_z, p_owner, wdmgtyp);
    }
    else if (rhit != 0) // hit normal thing
    {
        struct Thing *p_hittng;
        ThingIdx hittng;
        hittng = rhit & ~0xE0000000;
        p_hittng = &things[hittng];
        thing_hit_by_bullet(p_hittng, wdef->HitDamage,
          cor_fin_x - cor_beg_x,
          cor_fin_y - cor_beg_y,
          cor_fin_z - cor_beg_z, p_owner, wdmgtyp);
        if (p_hittng->Type == TT_PERSON) {
            make_sparks_sprouts = blood_sprout =
              ((p_hittng->Flag & TngF_InVehicle) == 0) &&
              ((p_hittng->Flag & TngF_Destroyed) == 0) &&
              (p_hittng->U.UPerson.ShieldEnergy <= 0);
        }
    }
    else // if did not hit anything else, go for original target
    {
        if (targetng != 0)
        {
            struct Thing *p_hittng;
            p_hittng = &things[targetng];
            thing_hit_by_bullet(p_hittng, wdef->HitDamage,
              cor_fin_x - cor_beg_x,
              cor_fin_y - cor_beg_y,
              cor_fin_z - cor_beg_z, p_owner, wdmgtyp);
            if ((p_hittng->Flag & TngF_Destroyed) != 0)
            {
                MapCoord cor_eff_x, cor_eff_y, cor_eff_z;
                cor_eff_x = PRCCOORD_TO_MAPCOORD(p_hittng->X);
                cor_eff_y = PRCCOORD_TO_MAPCOORD(p_hittng->Y);
                cor_eff_z = PRCCOORD_TO_MAPCOORD(p_hittng->Z);
                weapon_shooting_creates_unkn2(cor_eff_x, cor_eff_y, cor_eff_z);
            }
            if (p_hittng->Type == TT_PERSON) {
                make_sparks_sprouts = blood_sprout =
                  ((p_hittng->Flag & TngF_InVehicle) == 0) &&
                  ((p_hittng->Flag & TngF_Destroyed) == 0) &&
                  (p_hittng->U.UPerson.ShieldEnergy <= 0);
            }
        }
    }

    if (allow_gnd_hit_eff)
    {
        if (weapon_shooting_fluid_creates_splash(cor_fin_x, cor_fin_z, 62, 1))
            return;
        do_shockwave(cor_fin_x, cor_fin_y, cor_fin_z, -50, 1, p_owner);
    }

    if (make_sparks_sprouts)
    {
        short vel = blood_sprout ? 2 : 4;
        init_sparks(cor_fin_x, cor_fin_y, cor_fin_z, 3, vel, blood_sprout);
    }

    if ((wdef->HitDamage > 0) && ((p_owner->Flag2 & TgF2_ExistsOffMap) == 0))
        alert_peeps(cor_fin_x, cor_fin_y, cor_fin_z, p_owner);
}

void init_air_strike(struct Thing *p_owner)
{
#if 0
    asm volatile ("call ASM_init_air_strike\n"
        : : "a" (p_owner));
#endif
    ThingIdx shottng;
    struct Thing *p_thing;
    ubyte grp;

    shottng = get_new_thing();
    if (shottng == 0) {
        LOGERR("No thing slots for a shot");
        return;
    }
    p_thing = &things[shottng];
    p_thing->Type = TT_AIR_STRIKE;
    p_thing->X = p_owner->X;
    p_thing->Z = p_owner->Z;
    p_thing->Y = p_owner->Y;
    p_thing->Owner = p_owner->ThingOffset;
    p_thing->Timer1 = 400;
    set_thing_frame(p_thing, 1004);
    p_thing->U.UEffect.Object = 0;
    p_thing->Flag = TngF_Unkn0004;
    p_thing->Radius = 50;
    grp = p_owner->U.UPerson.EffectiveGroup;
    p_thing->U.UEffect.EffectiveGroup = grp;
    p_thing->U.UEffect.Group = grp;

    play_dist_sample(p_thing, 66, FULL_VOL, EQUL_PAN, NORM_PTCH, 990, 3);

    shot_alerts_peeps(p_thing);
}

void init_stasis_gun(struct Thing *p_owner)
{
#if 0
    asm volatile ("call ASM_init_stasis_gun\n"
        : : "a" (p_owner));
#endif
    struct M31 prc_beg_pt, prc_fin_pt;
    struct Thing *p_target;
    int cor_fin_x, cor_fin_y, cor_fin_z;
    int cor_beg_x, cor_beg_y, cor_beg_z;
    WeaponType wtype;
    ubyte status;

    wtype = WEP_STASISFLD;

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_owner, wtype, 0)) {
        return;
    }

    if ((p_owner->Flag & TngF_ShootAtPos) != 0)
    {
        thing_fire_shot_finish_position_at_marked_spot(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        p_owner->Flag &= ~TngF_ShootAtPos;
    }
    else if (p_owner->PTarget != NULL)
    {
        thing_fire_shot_finish_position_toward_target(&prc_fin_pt,
          &prc_beg_pt, p_owner, p_owner->PTarget, wtype);
    }
    else
    {
        thing_fire_shot_finish_position_straight_forward(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
    }

    cor_beg_x = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    cor_beg_y = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    cor_beg_z = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);

    cor_fin_x = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    cor_fin_y = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    cor_fin_z = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);

    cor_fin_y += 30;
    bul_path_end(cor_beg_x, cor_beg_y, cor_beg_z,
      &cor_fin_x, &cor_fin_y, &cor_fin_z, 50, p_owner, &status);
    cor_fin_y -= 30;

    struct SimpleThing *p_pod;
    p_pod = create_stasis_pod(cor_fin_x, cor_fin_y, cor_fin_z, 50, p_owner);
    if (p_pod != NULL) {
        p_pod->Owner2 = p_owner->ThingOffset;
    }
    p_target = p_owner->PTarget;
    p_owner->Flag |= TngF_ShootAtPos;
    p_owner->PTarget = NULL;
    p_owner->VX = cor_fin_x;
    p_owner->VY = cor_fin_y;
    p_owner->VZ = cor_fin_z;
    init_laser(p_owner, 1);
    p_owner->PTarget = p_target;
}

void init_time_gun(struct Thing *p_owner)
{
#if 0
    asm volatile ("call ASM_init_time_gun\n"
        : : "a" (p_owner));
#endif
    struct M31 prc_beg_pt, prc_fin_pt;
    int cor_fin_x, cor_fin_y, cor_fin_z;
    int cor_beg_x, cor_beg_y, cor_beg_z;
    WeaponType wtype;
    ubyte status;

    wtype = WEP_TIMEGUN;

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_owner, wtype, 0)) {
        return;
    }

    if ((p_owner->Flag & TngF_ShootAtPos) != 0)
    {
        thing_fire_shot_finish_position_at_marked_spot(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        p_owner->Flag &= ~TngF_ShootAtPos;
    }
    else if (p_owner->PTarget != NULL)
    {
        thing_fire_shot_finish_position_toward_target(&prc_fin_pt,
          &prc_beg_pt, p_owner, p_owner->PTarget, wtype);
    }
    else
    {
        thing_fire_shot_finish_position_straight_forward(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
    }
    cor_beg_x = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    cor_beg_y = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    cor_beg_z = PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);

    cor_fin_x = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    cor_fin_y = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    cor_fin_z = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);

    cor_fin_y += 30;
    bul_path_end(cor_beg_x, cor_beg_y, cor_beg_z,
      &cor_fin_x, &cor_fin_y, &cor_fin_z, 50, p_owner, &status);
    cor_fin_y -= 30;

    create_time_pod(cor_fin_x, cor_fin_y, cor_fin_z, 50u);
    {
        struct Thing *p_target;

        p_target = p_owner->PTarget;

        p_owner->PTarget = NULL;
        p_owner->Flag |= TngF_ShootAtPos;
        p_owner->VX = cor_fin_x;
        p_owner->VY = cor_fin_y + 10;
        p_owner->VZ = cor_fin_z;
        byte_1DD8F8 |= 0x01;
        init_laser(p_owner, 1);
        byte_1DD8F8 &= ~0x01;

        p_owner->PTarget = p_target;
    }
}

void init_c_iff(struct Thing *p_owner)
{
    asm volatile ("call ASM_init_c_iff\n"
        : "+a" (p_owner)
        :
        : "ebx", "ecx", "edx", "cc", "memory");
}

void init_grenade(struct Thing *p_owner, ushort gtype)
{
#if 0
    asm volatile ("call ASM_init_grenade\n"
        : : "a" (p_owner), "d" (gtype));
#endif
    struct Thing *p_shot;
    struct M31 prc_beg_pt, prc_fin_pt;
    int pos_dt_x, pos_dt_z, pos_dt_y;
    ThingIdx shottng;
    WeaponType wtype;

    wtype = WEP_NUCLGREN;

    shottng = get_new_thing();
    if (shottng == 0) {
        LOGERR("No thing slots for a shot");
        return;
    }
    p_shot = &things[shottng];

    p_shot->U.UEffect.Angle = p_owner->U.UPerson.Angle;

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_owner, wtype, 0)) {
        remove_thing(shottng);
        return;
    }

    p_shot->PTarget = NULL;
    p_shot->Flag = 0;

    if ((p_owner->Flag & TngF_ShootAtPos) != 0)
    {
        thing_fire_shot_finish_position_at_marked_spot(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
        p_owner->Flag &= ~TngF_ShootAtPos;
    }
    else if (p_owner->PTarget != NULL)
    {
        ThingIdx targetng;
        targetng = thing_fire_shot_finish_position_toward_target(&prc_fin_pt,
          &prc_beg_pt, p_owner, p_owner->PTarget, wtype);
        if (targetng != 0) {
            p_shot->PTarget = &things[targetng];
        }
    }
    else
    {
        thing_fire_shot_finish_position_straight_forward(&prc_fin_pt,
          &prc_beg_pt, p_owner, wtype);
    }

    p_shot->U.UEffect.GotoX = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    p_shot->U.UEffect.GotoY = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    p_shot->U.UEffect.GotoZ = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);

    pos_dt_x = p_shot->U.UEffect.GotoX - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    pos_dt_y = p_shot->U.UEffect.GotoY - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    pos_dt_z = p_shot->U.UEffect.GotoZ - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);

    // Grenade is thown in a way so that it always gives the same explosion delay,
    // (assuming it will not collide earlier).
    p_shot->VX = pos_dt_x / SHOT_GRENADE_FLIGHT_GTURNS;
    // Add acceleration such that half of expected turns the shot will fly up.
    p_shot->VY = pos_dt_y + SHOT_THROWN_GRAVITY * SHOT_GRENADE_FLIGHT_GTURNS / 2;
    p_shot->VZ = pos_dt_z / SHOT_GRENADE_FLIGHT_GTURNS;

    p_shot->X = prc_beg_pt.R[0];
    p_shot->Z = prc_beg_pt.R[2];
    p_shot->Y = prc_beg_pt.R[1];

    p_shot->StartTimer1 = 999;
    p_shot->Timer1 = 999;
    p_shot->Owner = p_owner->ThingOffset;
    p_shot->Speed = 400;
    set_thing_frame(p_shot, 1068);
    p_shot->U.UEffect.Object = 0;
    p_shot->Parent = 0;
    p_shot->Flag |= 0x0004;
    add_node_thing(p_shot->ThingOffset);
    p_shot->Type = TT_GRENADE;
    p_shot->Radius = 50;
    p_shot->SubType = gtype;

    shot_alerts_peeps(p_shot);
}

void init_v_rocket(struct Thing *p_owner)
{
#if 0
    asm volatile ("call ASM_init_v_rocket\n"
        : : "a" (p_owner));
#else
    ThingIdx shottng;
    struct M31 prc_beg_pt, prc_fin_pt;
    struct Thing *p_shot;
    struct Thing *p_veh;
    struct Thing *p_mgun;
    int pos_dt_x, pos_dt_z, pos_dt_y;
    int dist;
    WeaponType wtype;

    wtype = WEP_RAP;

    LOGSYNC("Shot fired by %s offs=%d", thing_type_name(p_owner->Type, p_owner->SubType),
      (int)p_owner->ThingOffset);

    shottng = get_new_thing();
    if (shottng == 0) {
        LOGERR("No thing slots for a shot");
        return;
    }

    p_shot = &things[shottng];
    p_veh = &things[p_owner->U.UPerson.Vehicle];

    p_mgun = &things[p_veh->U.UVehicle.SubThing];
    LOGDBG("Shot from vehicle %s offs=%d, mgun %s offs=%d",
      thing_type_name(p_veh->Type, p_veh->SubType), (int)p_veh->ThingOffset,
      thing_type_name(p_mgun->Type, p_mgun->SubType), (int)p_mgun->ThingOffset);

    if (!thing_fire_shot_start_position(&prc_beg_pt, p_veh, wtype, p_mgun->U.UMGun.ShotTurn)) {
        remove_thing(shottng);
        return;
    }

    p_shot->PTarget = NULL;
    p_shot->U.UEffect.Angle = p_owner->U.UPerson.Angle;

    if ((p_owner->Flag & TngF_ShootAtPos) != 0)
    {
        prc_fin_pt.R[0] = MAPCOORD_TO_PRCCOORD(p_veh->U.UVehicle.TargetDX,0);
        prc_fin_pt.R[1] = MAPCOORD_TO_PRCCOORD(p_veh->U.UVehicle.TargetDY,0);
        prc_fin_pt.R[2] = MAPCOORD_TO_PRCCOORD(p_veh->U.UVehicle.TargetDZ,0);
        // Transfer the flag from owner to shot
        p_owner->Flag &= ~TngF_ShootAtPos;
        p_shot->Flag |= TngF_ShootAtPos;
    }
    else if (p_veh->PTarget != NULL)
    {
        struct Thing *p_target;
        p_target = p_veh->PTarget;
        prc_fin_pt.R[0] = p_target->X;
        prc_fin_pt.R[1] = p_target->Y;
        prc_fin_pt.R[2] = p_target->Z;
        p_shot->PTarget = p_target;
    }
    else
    {
        // The function should be only called if the vehicle has a target set,
        // so this should be safe
        prc_fin_pt.R[0] = MAPCOORD_TO_PRCCOORD(p_veh->U.UVehicle.TargetDX,0);
        prc_fin_pt.R[1] = MAPCOORD_TO_PRCCOORD(p_veh->U.UVehicle.TargetDY,0);
        prc_fin_pt.R[2] = MAPCOORD_TO_PRCCOORD(p_veh->U.UVehicle.TargetDZ,0);
    }

    p_shot->U.UEffect.GotoX = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    p_shot->U.UEffect.GotoY = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    p_shot->U.UEffect.GotoZ = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);

    pos_dt_x = p_shot->U.UEffect.GotoX - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    pos_dt_y = p_shot->U.UEffect.GotoY - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    pos_dt_z = p_shot->U.UEffect.GotoZ - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);

    dist = map_distance_deltas_fast(pos_dt_x, pos_dt_y, pos_dt_z);
    if (dist == 0)
        dist = 1;
    p_shot->VX = (SHOT_ROCKED_SPEED * pos_dt_x) / dist;
    p_shot->VY = (SHOT_ROCKED_SPEED * pos_dt_y) / dist;
    p_shot->VZ = (SHOT_ROCKED_SPEED * pos_dt_z) / dist;
    p_shot->X = prc_beg_pt.R[0];
    p_shot->Y = prc_beg_pt.R[1];
    p_shot->Z = prc_beg_pt.R[2];

    p_shot->StartTimer1 = 20;
    p_shot->Timer1 = 30;
    p_shot->Speed = 600;
    p_shot->Frame = 0;
    p_shot->StartFrame = 0;
    p_shot->U.UEffect.Object = 0;
    p_shot->U.UEffect.MatrixIndex = 0;
    p_shot->Parent = 0;
    p_shot->Owner = p_owner->ThingOffset;
    p_shot->Flag |= 0x0004;
    p_shot->Type = TT_ROCKET;
    p_shot->Radius = 50;
    add_node_thing(p_shot->ThingOffset);

    play_dist_sample(p_shot, 24, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 3);

    shot_alerts_peeps(p_shot);
#endif
}

void init_mech_rocket(struct Thing *p_owner, struct Thing *p_mech, int x, int y, int z)
{
#if 0
    asm volatile (
      "push %4\n"
      "call ASM_init_mech_rocket\n"
        : : "a" (p_owner), "d" (p_mech), "b" (x), "c" (y), "g" (z));
#endif
    struct M31 prc_beg_pt, prc_fin_pt;
    ThingIdx shottng;
    struct Thing *p_shot;
    int pos_dt_x, pos_dt_z, pos_dt_y;
    int dist;

    LOGSYNC("Shot fired by %s offs=%d", thing_type_name(p_owner->Type, p_owner->SubType),
      (int)p_owner->ThingOffset);

    shottng = get_new_thing();
    if (shottng == 0) {
        LOGERR("No thing slots for a shot");
        return;
    }

    p_shot = &things[shottng];

    prc_beg_pt.R[0] = MAPCOORD_TO_PRCCOORD(x, 0);
    prc_beg_pt.R[1] = MAPCOORD_TO_PRCCOORD(y >> 3, 0);
    prc_beg_pt.R[2] = MAPCOORD_TO_PRCCOORD(z, 0);

    p_shot->X = prc_beg_pt.R[0];
    p_shot->Y = prc_beg_pt.R[1];
    p_shot->Z = prc_beg_pt.R[2];
    p_shot->Type = TT_ROCKET;
    p_shot->Radius = 50;
    p_shot->Owner = p_owner->ThingOffset;
    p_shot->StartTimer1 = 20;
    p_shot->Timer1 = 60;
    p_shot->Speed = 700;
    p_shot->Frame = 0;
    p_shot->StartFrame = 0;
    p_shot->U.UEffect.Object = 0;
    p_shot->Parent = 0;
    p_shot->U.UEffect.Angle = p_owner->U.UPerson.Angle;
    p_shot->Flag |= 0x0004;

    if ((p_mech->Flag & TngF_ShootAtPos) != 0)
    {
        prc_fin_pt.R[0] = MAPCOORD_TO_PRCCOORD(p_mech->U.UVehicle.TargetDX,0);
        prc_fin_pt.R[1] = MAPCOORD_TO_PRCCOORD(p_mech->U.UVehicle.TargetDY,0);
        prc_fin_pt.R[2] = MAPCOORD_TO_PRCCOORD(p_mech->U.UVehicle.TargetDZ,0);
        p_owner->Flag &= ~TngF_ShootAtPos;
        p_shot->PTarget = NULL;
        p_shot->Flag |= TngF_ShootAtPos;
    }
    else if (p_mech->PTarget != NULL)
    {
        struct Thing *p_target;
        p_target = p_mech->PTarget;
        prc_fin_pt.R[0] = p_target->X;
        prc_fin_pt.R[1] = p_target->Y;
        prc_fin_pt.R[2] = p_target->Z;
        p_shot->PTarget = p_target;
        p_shot->Flag &= ~TngF_ShootAtPos;
    }
    else
    {
        // The function should be only called if the vehicle has a target set,
        // so this should be safe
        prc_fin_pt.R[0] = MAPCOORD_TO_PRCCOORD(p_mech->U.UVehicle.TargetDX,0);
        prc_fin_pt.R[1] = MAPCOORD_TO_PRCCOORD(p_mech->U.UVehicle.TargetDY,0);
        prc_fin_pt.R[2] = MAPCOORD_TO_PRCCOORD(p_mech->U.UVehicle.TargetDZ,0);
    }

    p_shot->U.UEffect.GotoX = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[0]);
    p_shot->U.UEffect.GotoY = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[1]);
    p_shot->U.UEffect.GotoZ = PRCCOORD_TO_MAPCOORD(prc_fin_pt.R[2]);

    pos_dt_x = p_shot->U.UEffect.GotoX - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[0]);
    pos_dt_y = p_shot->U.UEffect.GotoY - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[1]);
    pos_dt_z = p_shot->U.UEffect.GotoZ - PRCCOORD_TO_MAPCOORD(prc_beg_pt.R[2]);

    dist = map_distance_deltas_fast(pos_dt_x, pos_dt_y, pos_dt_z);
    if (dist == 0)
        dist = 1;

    p_shot->VZ = (pos_dt_z << 8) / dist;
    p_shot->VX = (pos_dt_x << 8) / dist;
    p_shot->VY = (pos_dt_y << 8) / dist;
    add_node_thing(p_shot->ThingOffset);

    play_dist_sample(p_shot, 24, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 3);

    shot_alerts_peeps(p_shot);
}

void give_take_me_weapon(struct Thing *p_person, int item, int giveortake, short id)
{
    asm volatile (
      "call ASM_give_take_me_weapon\n"
        : "+a" (p_person), "+d" (item), "+b" (giveortake), "+c" (id)
        :
        : "cc", "memory");
}

ushort set_player_weapon_turn(struct Thing *p_person, ushort delay_turns)
{
#if 0
    ushort ret;
    asm volatile ("call ASM_set_player_weapon_turn\n"
        : "=r" (ret) : "a" (p_person), "d" (delay_turns));
    return ret;
#endif
    PlayerIdx plyr;
    ushort plagent;
    WeaponType wtype;

    if ((p_person->Flag2 & TngF_TriggerUse) != 0) {
        return 0;
    }

    wtype = p_person->U.UPerson.CurrentWeapon;
    plyr = p_person->U.UPerson.ComCur >> 2;
    plagent = p_person->U.UPerson.ComCur & 3;

    player_agent_set_weapon_delay(plyr, plagent, wtype, delay_turns);
    p_person->U.UPerson.WeaponTurn = delay_turns;

    return 0;
}

void init_fire_weapon(struct Thing *p_person)
{
    struct WeaponDef *wdef;
    int plagent;
    struct Thing *p_target;
    WeaponType wtype;
    short i;

    wtype = p_person->U.UPerson.CurrentWeapon;
    wdef = &weapon_defs[wtype];
    if ((p_person->Flag & TngF_Unkn0001) != 0)
        return;

    if (((gameturn + p_person->ThingOffset) & 0x7F) == 0)
        process_random_speech(p_person, 1);

    if ((p_person->Type != TT_MINE) && ((p_person->State == PerSt_WAIT) || (p_person->State == PerSt_NONE)))
    {
        set_person_anim_mode(p_person, gun_out_anim(p_person, 1));
    }
    if (p_person->U.UPerson.Energy <= wdef->EnergyUsed)
    {
        if (wtype == WEP_MINIGUN) {
            plagent = p_person->U.UPerson.ComCur & 3;
            play_dist_sample(p_person, 88 + plagent, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 2);
        }
    }
    else
    {
        if (!in_network_game && !is_single_game && (p_person->Flag & TngF_PlayerAgent) != 0
          && !is_research_weapon_completed(wtype) && (LbRandomAnyShort() % 17 < 4))
        {
            // Deplete energy to the level which is barely enough for the shot
            // After the shot takes its energy, the level remaining will be near zero
            p_person->U.UPerson.Energy = wdef->EnergyUsed + 1;
        }

        if (weapon_can_be_charged(wtype) || weapon_has_targetting(wtype)) {
            p_person->Flag |= TngF_WepCharging;
            p_person->U.UPerson.WeaponTimer = 0;
        }

        switch (wtype)
        {
        case WEP_UZI:
            p_person->U.UPerson.Energy -= wdef->EnergyUsed;
            p_person->Flag &= ~TngF_WepCharging;
            if ((p_person->Flag & TngF_PlayerAgent) != 0)
            {
                p_target = p_person->PTarget;
                if (p_target != NULL)
                {
                    if ((p_target->Flag & TngF_Destroyed) == 0)
                        p_person->Flag2 |= TgF2_Unkn00200000;
                }
            }
            p_person->U.UPerson.FrameId.Version[4] = 1;
            init_uzi(p_person);
            p_person->U.UPerson.WeaponTurn = wdef->ReFireDelay;
            if ((p_person->Flag2 & TgF2_Unkn0200) == 0)
            {
                if ((p_person->Flag & TngF_PlayerAgent) != 0)
                    i = 0;
                else
                    i = 10;

                if ((p_person->Flag & TngF_PlayerAgent) != 0)
                    plagent = p_person->U.UPerson.ComCur & 3;
                else
                    plagent = 0;

                play_dist_sample(p_person, 80 + plagent, FULL_VOL, EQUL_PAN, NORM_PTCH + i, LOOP_4EVER, 3);
            }
            p_person->Flag2 |= TgF2_Unkn0200;
            break;
        case WEP_MINIGUN:
            p_person->U.UPerson.Energy -= wdef->EnergyUsed;
            p_person->Flag &= ~TngF_WepCharging;
            if ((p_person->Flag & TngF_PlayerAgent) != 0)
            {
                p_target = p_person->PTarget;
                if (p_target != NULL)
                {
                    if ((p_target->Flag & TngF_Destroyed) == 0)
                        p_person->Flag2 |= TgF2_Unkn00200000;
                }
            }
            p_person->U.UPerson.FrameId.Version[4] = 3;
            init_minigun(p_person);
            p_person->U.UPerson.WeaponTurn = wdef->ReFireDelay;
            if ((p_person->Flag2 & TgF2_Unkn0200) == 0)
            {
                if ((p_person->Flag & TngF_PlayerAgent) != 0)
                    plagent = p_person->U.UPerson.ComCur & 3;
                else
                    plagent = 0;

                play_dist_sample(p_person, 84 + plagent, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_4EVER, 3);
            }
            p_person->Flag2 |= TgF2_Unkn0200;
            break;
        case WEP_LASER:
            if ((p_person->Flag & TngF_PlayerAgent) != 0)
            {
                p_target = p_person->PTarget;
                if (p_target != NULL)
                {
                    if ((p_target->Flag & TngF_Destroyed) == 0)
                        p_person->Flag2 |= TgF2_Unkn00200000;
                }
            }
            if ((p_person->Flag & TngF_SelectedAgent) != 0)
                play_dist_sample(p_person, 7, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_4EVER, 3);
            break;
        case WEP_ELLASER:
            if ((p_person->Flag & TngF_PlayerAgent) != 0)
            {
                p_target = p_person->PTarget;
                if (p_target != NULL)
                {
                    if ((p_target->Flag & TngF_Destroyed) == 0)
                        p_person->Flag2 |= TgF2_Unkn00200000;
                }
            }
            if (((p_person->Flag2 & TgF2_ExistsOffMap) == 0)
              && ((p_person->Flag & TngF_SelectedAgent) != 0))
                play_dist_sample(p_person, 7, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_4EVER, 3);
            break;
        case WEP_RAP:
            // Targetted shots are created somewhere else
            break;
        case WEP_NUCLGREN:
            if ((p_person->Flag & TngF_PlayerAgent) != 0)
            {
                person_weapons_remove_one(p_person, wtype);
            }
            p_person->U.UPerson.Energy -= wdef->EnergyUsed;
            init_grenade(p_person, 3);
            play_dist_sample(p_person, 36, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 2);
            p_person->U.UPerson.WeaponTurn = wdef->ReFireDelay;
            if ((p_person->Flag & TngF_PlayerAgent) == 0)
                choose_best_weapon_for_range(p_person, 5 * 256);
            break;
        case WEP_FLAMER:
            p_person->U.UPerson.Energy -= wdef->EnergyUsed;
            init_flamer(p_person);
            if (p_person->U.UPerson.WeaponTurn == 0)
                p_person->U.UPerson.WeaponTurn = 10;
            break;
        case WEP_CRAZYGAS:
            if ((p_person->Flag & TngF_PlayerAgent) != 0)
            {
                person_weapons_remove_one(p_person, wtype);
            }
            p_person->U.UPerson.Energy -= wdef->EnergyUsed;
            init_grenade(p_person, 4);
            play_dist_sample(p_person, 36, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 2);
            p_person->U.UPerson.WeaponTurn = wdef->ReFireDelay;
            if ((p_person->Flag & TngF_PlayerAgent) == 0)
                choose_best_weapon_for_range(p_person, 1280);
            break;
        case WEP_KOGAS:
            if ((p_person->Flag & TngF_PlayerAgent) != 0)
            {
                person_weapons_remove_one(p_person, wtype);
            }
            p_person->U.UPerson.Energy -= wdef->EnergyUsed;
            init_grenade(p_person, 5);
            play_dist_sample(p_person, 36, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 2);
            p_person->U.UPerson.WeaponTurn = wdef->ReFireDelay;
            if ((p_person->Flag & TngF_PlayerAgent) == 0)
                choose_best_weapon_for_range(p_person, 1280);
            break;
        case WEP_ELEMINE:
        case WEP_EXPLMINE:
            if ((p_person->Flag2 & TgF2_DroppedActivate) == 0)
            {
                person_init_plant_mine_where_standing(p_person, wtype);
            }
            break;
        case WEP_LONGRANGE:
            p_person->Flag &= ~TngF_WepCharging;
            p_person->U.UPerson.Energy -= wdef->EnergyUsed;
            if ((p_person->Flag & TngF_PlayerAgent) != 0)
            {
                p_target = p_person->PTarget;
                if (p_target != NULL)
                {
                    if ((p_target->Flag & TngF_Destroyed) == 0)
                        p_person->Flag2 |= TgF2_Unkn00200000;
                }
            }
            p_person->U.UPerson.FrameId.Version[4] = 1;
            init_long_range(p_person);
            p_person->U.UPerson.WeaponTurn = wdef->ReFireDelay;
            play_dist_sample(p_person, 33, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 3);
            break;
        case WEP_AIRSTRIKE:
            give_take_me_weapon(p_person, wtype, -1, p_person->ThingOffset);
            init_air_strike(p_person);
            break;
        case WEP_BEAM:
            if ((p_person->Flag & TngF_PlayerAgent) != 0)
            {
                p_target = p_person->PTarget;
                if (p_target != NULL)
                {
                    if ((p_target->Flag & TngF_Destroyed) == 0)
                        p_person->Flag2 |= TgF2_Unkn00200000;
                }
            }
            if ((p_person->Flag & TngF_SelectedAgent) != 0)
                play_dist_sample(p_person, 7, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_4EVER, 3);
            break;
        case WEP_QDEVASTATOR:
            if ((p_person->Flag & TngF_PlayerAgent) != 0)
            {
                p_target = p_person->PTarget;
                if (p_target != NULL)
                {
                    if ((p_target->Flag & TngF_Destroyed) == 0)
                        p_person->Flag2 |= TgF2_Unkn00200000;
                }
            }
            if ((p_person->Flag & TngF_SelectedAgent) != 0)
                play_dist_sample(p_person, 7, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_4EVER, 3);
            break;
        case WEP_STASISFLD:
            p_person->U.UPerson.Energy -= wdef->EnergyUsed;
            p_person->Flag &= ~TngF_WepCharging;
            p_person->U.UPerson.FrameId.Version[4] = 1;
            init_stasis_gun(p_person);
            p_person->U.UPerson.WeaponTurn = wdef->ReFireDelay;
            break;
        case WEP_TIMEGUN:
            p_person->U.UPerson.Energy -= wdef->EnergyUsed;
            p_person->Flag &= ~TngF_WepCharging;
            p_person->U.UPerson.FrameId.Version[4] = 1;
            init_time_gun(p_person);
            p_person->U.UPerson.WeaponTurn = wdef->ReFireDelay;
            break;
        case WEP_CEREBUSIFF:
            //TODO all other consumables are kept if NPC uses them; why do we break the rule for IFF?
            { // Remove weapon even if it is NPC
                person_weapons_remove_one(p_person, WEP_CEREBUSIFF);
            }
            p_person->U.UPerson.Energy -= wdef->EnergyUsed;
            p_person->Flag &= ~TngF_WepCharging;
            p_person->U.UPerson.FrameId.Version[4] = 1;
            init_c_iff(p_person);
            p_person->U.UPerson.FrameId.Version[4] = 0;
            p_person->U.UPerson.WeaponTurn = wdef->ReFireDelay;
            break;
        default:
          break;
        }
    }
    if (((p_person->Flag & TngF_WepCharging) == 0) && (p_person->U.UPerson.CurrentWeapon != WEP_FLAMER))
        p_person->Flag &= ~TngF_ShootAtPos;
    if ((p_person->Flag & TngF_PlayerAgent) != 0)
        set_player_weapon_turn(p_person, p_person->U.UPerson.WeaponTurn);
}

void init_clone_disguise(struct Thing *p_person)
{
    if ((p_person->Flag2 & TgF2_AlteredSubType) != 0)
        return;

    p_person->U.UPerson.OldSubType = p_person->SubType;
    switch (LbRandomAnyShort() & 3)
    {
    case 0:
        p_person->SubType = SubTT_PERS_BRIEFCASE_M;
        break;
    case 1:
        p_person->SubType = SubTT_PERS_WHITE_BRUN_F;
        break;
    case 2:
        p_person->SubType = SubTT_PERS_WHIT_BLOND_F;
        break;
    case 3:
        p_person->SubType = SubTT_PERS_LETH_JACKT_M;
        break;
    default:
        break;
    }
    p_person->Flag2 |= TgF2_AlteredSubType;

    set_person_anim_mode(p_person, ANIM_PERS_IDLE);
    p_person->Speed = calc_person_speed(p_person);
}

void reset_clone_disguise(struct Thing *p_person)
{
    if ((p_person->Flag2 & TgF2_AlteredSubType) == 0)
        return;

    p_person->Flag2 &= ~TgF2_AlteredSubType;
    p_person->SubType = p_person->U.UPerson.OldSubType;
    p_person->Speed = calc_person_speed(p_person);
    reset_person_frame(p_person);
}

int gun_out_anim(struct Thing *p_person, ubyte shoot_flag)
{
#if 0
    int ret;
    asm volatile ("call ASM_gun_out_anim\n"
        : "=r" (ret) : "a" (p_person), "d" (shoot_flag));
    return ret;
#endif
    if ((p_person->Flag & TngF_Destroyed) != 0) {
        return p_person->U.UPerson.AnimMode;
    }

    switch (p_person->U.UPerson.CurrentWeapon)
    {
    case WEP_FLAMER:
    case WEP_QDEVASTATOR:
    case WEP_MINIGUN:
    case WEP_LASER:
    case WEP_ELLASER:
    case WEP_LONGRANGE:
    case WEP_BEAM:
        if (p_person->SubType == SubTT_PERS_AGENT)
            p_person->U.UPerson.FrameId.Version[3] = 1;
        if (shoot_flag == 2)
            return ANIM_PERS_WEPHEAVY_Unkn07;
        if (shoot_flag == 1)
            return ANIM_PERS_WEPHEAVY_Unkn15;
        return ANIM_PERS_WEPHEAVY_IDLE;

    default:
    case WEP_NULL:
    case WEP_NUCLGREN:
    case WEP_H2HTASER:
    case WEP_CRAZYGAS:
    case WEP_KOGAS:
    case WEP_ELEMINE:
    case WEP_EXPLMINE:
    case WEP_NAPALMMINE:
    case WEP_AIRSTRIKE:
    case WEP_RAZORWIRE:
    case WEP_PERSUADER2:
    case WEP_ENERGYSHLD:
    case WEP_CEREBUSIFF:
    case WEP_MEDI1:
    case WEP_MEDI2:
    case WEP_EXPLWIRE:
    case WEP_CLONESHLD:
    case WEP_UNUSED1F:
        if (p_person->SubType == SubTT_PERS_AGENT)
            p_person->U.UPerson.FrameId.Version[3] = 0;
        if (p_person->State == PerSt_WAIT)
            return ANIM_PERS_Unkn21;
        return ANIM_PERS_IDLE;

    case WEP_UZI:
    case WEP_RAP:
    case WEP_PERSUADRTRN:
    case WEP_SONICBLAST:
    case WEP_STASISFLD:
    case WEP_SOULGUN:
    case WEP_TIMEGUN:
        if (p_person->SubType == SubTT_PERS_AGENT)
            p_person->U.UPerson.FrameId.Version[3] = 0;
        if (shoot_flag == 2)
            return ANIM_PERS_Unkn06;
        if (shoot_flag == 1)
            return ANIM_PERS_Unkn14;
        return ANIM_PERS_WEPLIGHT_IDLE;
    }
}

ushort player_weapon_time(struct Thing *p_person)
{
    ushort ret;
    asm volatile ("call ASM_player_weapon_time\n"
        : "=a" (ret)
        : "a" (p_person)
        : "ebx", "ecx", "edx", "cc", "memory");
    return ret;
}

ThingIdx person_is_non_selected_agent(struct Thing *p_person)
{
    return ((p_person->Flag & TngF_PlayerAgent) != 0) && ((p_person->Flag & TngF_SelectedAgent) == 0);
}

ThingIdx person_is_selected_agent(struct Thing *p_person)
{
    return ((p_person->Flag & TngF_PlayerAgent) != 0) && ((p_person->Flag & TngF_SelectedAgent) != 0);
}

ThingIdx get_vehicle_passenger_in_player_control(struct Thing *p_vehicle)
{
    ThingIdx passener;

    passener = p_vehicle->U.UVehicle.PassengerHead;
    while (passener != 0)
    {
        struct Thing *p_passenger;

        p_passenger = &things[passener];
        if (p_passenger->Type == TT_PERSON)
        {
            if (person_is_selected_agent(p_passenger))
                return passener;
        }
        passener = p_passenger->U.UPerson.LinkPassenger;
    }
    return 0;
}

ubyte vehicle_with_person_shoot_at_target(struct Thing *p_owner)
{
    struct Thing *p_veh;
    struct Thing *p_mgun;
    ubyte turn;

    if (p_owner->U.UPerson.WeaponTurn != 0) {
        return 0;
    }

    p_veh = &things[p_owner->U.UPerson.Vehicle];

    if (p_veh->U.UVehicle.SubThing == 0) {
        return 0;
    }

    p_mgun = &things[p_veh->U.UVehicle.SubThing];

    turn = p_mgun->U.UMGun.ShotTurn;
    init_v_rocket(p_owner);
    p_mgun->U.UMGun.ShotTurn = (turn + 1) & 0x03;
    p_owner->U.UPerson.WeaponTurn = weapon_tank_rocket_ReFireDelay;
    return 0;
}

void process_vehicle_weapon(struct Thing *p_vehicle, struct Thing *p_person)
{
#if 0
    asm volatile ("call ASM_process_vehicle_weapon\n"
        : : "a" (p_vehicle), "d" (p_person));
#else
    // If another passenger controls the weapon of this vehicle, no action
    if (person_is_non_selected_agent(p_person)
      && (get_vehicle_passenger_in_player_control(p_vehicle) != 0))
        return;

    if ((p_person->Flag & TngF_ShootAtPos) != 0)
    {
        struct MapCoords trgtd;

        if (person_has_slot_in_any_player_dcontrol(p_person->ThingOffset))
        {
            player_agent_person_get_user_vect(p_person, &trgtd);
            if (trgtd.Y != 0) {
                player_agent_person_clear_user_vect_y(p_person);
            } else {
                trgtd.Y = (alt_at_point(trgtd.X, trgtd.Z) >> 8) + 20;
            }
        }
        else
        {
            trgtd.X = p_vehicle->U.UVehicle.TargetDX;
            trgtd.Y = p_vehicle->U.UVehicle.TargetDY;
            trgtd.Z = p_vehicle->U.UVehicle.TargetDZ;
        }

        if (p_vehicle->U.UVehicle.TargetDX != trgtd.X || p_vehicle->U.UVehicle.TargetDZ != trgtd.Z)
            p_vehicle->OldTarget = 20000;
        p_vehicle->PTarget = NULL;
        p_vehicle->U.UVehicle.TargetDX = trgtd.X;
        p_vehicle->U.UVehicle.TargetDZ = trgtd.Z;
        p_vehicle->U.UVehicle.TargetDY = trgtd.Y;
        p_vehicle->Flag |= TngF_ShootAtPos;
    }
    else if (p_person->PTarget != NULL)
    {
        struct Thing *p_target;

        p_vehicle->Flag &= ~TngF_ShootAtPos;
        p_target = p_person->PTarget;
        if (p_vehicle->PTarget != p_target)
        {
            p_vehicle->OldTarget = 2000;
            p_vehicle->PTarget = p_target;
        }
    }

    if (((p_person->Flag & TngF_TriggerUse) != 0)
      && (p_vehicle->OldTarget < 24)
      && ((p_vehicle->PTarget != NULL && p_person->PTarget != NULL)
      || (p_vehicle->Flag & TngF_ShootAtPos) != 0))
    {
        vehicle_with_person_shoot_at_target(p_person);
    }
#endif
}

void mech_unkn_func_05(int owntng, int a2, int a3)
{
    asm volatile ("call ASM_mech_unkn_func_05\n"
        : "+a" (owntng), "+d" (a2), "+b" (a3)
        :
        : "ecx", "cc", "memory");
}

void process_mech_weapon(struct Thing *p_vehicle, struct Thing *p_person)
{
#if 0
    asm volatile ("call ASM_process_mech_weapon\n"
        : : "a" (p_vehicle), "d" (p_person));
#else
    if ((p_person->Flag & TngF_ShootAtPos) != 0)
    {
        struct MapCoords trgtd;

        p_vehicle->PTarget = NULL;
        p_vehicle->Flag |= TngF_ShootAtPos;

        if (person_has_slot_in_any_player_dcontrol(p_person->ThingOffset))
        {
            player_agent_person_get_user_vect(p_person, &trgtd);
            if (trgtd.Y != 0) {
                player_agent_person_clear_user_vect_y(p_person);
            } else {
                trgtd.Y = (alt_at_point(trgtd.X, trgtd.Z) >> 8) + 20;
            }
        }
        else
        {
            trgtd.Y = p_person->VY;
            trgtd.Z = p_person->VZ;
            trgtd.X = p_person->VX;
        }
        if ((p_vehicle->U.UVehicle.TargetDX != trgtd.X) || (p_vehicle->U.UVehicle.TargetDZ != trgtd.Z))
        {
            p_vehicle->OldTarget = 20000;
            p_vehicle->U.UVehicle.TargetDY = trgtd.Y;
            p_vehicle->U.UVehicle.TargetDZ = trgtd.Z;
            p_vehicle->U.UVehicle.TargetDX = trgtd.X;
        }
        p_vehicle->PTarget = NULL;
    }
    else if (p_person->PTarget != NULL)
    {
        struct Thing *p_target;

        p_vehicle->Flag &= ~TngF_ShootAtPos;
        p_target = p_person->PTarget;
        if (p_vehicle->PTarget != p_target)
        {
            p_vehicle->OldTarget = 20000;
            p_vehicle->PTarget = p_target;
        }
    }

    if ((p_person->Flag & TngF_PlayerAgent) == 0)
        p_person->Flag |= TngF_TriggerUse;

    if (((p_person->Flag & TngF_TriggerUse) != 0) && ((p_vehicle->U.UVehicle.TNode & 0x0004) != 0)
      && (p_person->U.UPerson.WeaponTurn == 0)
      && ((p_vehicle->PTarget != NULL && p_person->PTarget != NULL) || (p_vehicle->Flag & TngF_ShootAtPos) != 0))
    {
        p_person->U.UVehicle.WeaponTurn = 10;
        if (p_vehicle->OldTarget < 24)
        {
            int val;

            // Select rocket or guided lasers for next weapon animation
            if ((LbRandomAnyShort() & 0x1F) != 0)
                val = ((gameturn & 1) != 0) + 5;
            else
                val = 7;
            mech_unkn_func_05(p_vehicle->Owner, 0, val);
            p_vehicle->U.UVehicle.TNode &= ~0x0004;
        }
    }
    if ((p_vehicle->U.UVehicle.TNode & 0x0001) != 0)
    {
        p_vehicle->U.UVehicle.TNode &= ~0x0001;
        init_mech_rocket(p_person, p_vehicle, mech_rocket1_launch_cor_x,
          mech_rocket1_launch_cor_y, mech_rocket1_launch_cor_z);
    }
    if ((p_vehicle->U.UVehicle.TNode & 0x0002) != 0)
    {
        p_vehicle->U.UVehicle.TNode &= ~0x0002;
        init_mech_rocket(p_person, p_vehicle, mech_rocket2_launch_cor_x,
          mech_rocket2_launch_cor_y, mech_rocket2_launch_cor_z);
    }
    if ((p_vehicle->U.UVehicle.TNode & 0x0008) != 0)
    {
        p_vehicle->U.UVehicle.TNode &= ~0x0008;
        init_laser_guided(p_person, 32);
        init_laser_guided(p_person, 32);
        init_laser_guided(p_person, 32);
        init_laser_guided(p_person, 32);
    }
#endif
}

ushort persuade_power_required(ThingIdx victim)
{
    struct Thing *p_victim;
    ushort ptype;
    ushort persd_pwr_rq;
    short brain_lv;

    if (victim <= 0)
        return 9999;

    p_victim = &things[victim];
    if ((p_victim->Flag2 & TgF2_AlteredSubType) != 0)
        ptype = p_victim->U.UPerson.OldSubType;
    else
        ptype = p_victim->SubType;

    persd_pwr_rq = peep_type_stats[ptype].PersuadeReqd;
    brain_lv = cybmod_brain_level(&p_victim->U.UPerson.UMod);
    if (brain_lv == 5)
        return 9999;
    if (brain_lv == 4)
        persd_pwr_rq = peep_type_stats[SubTT_PERS_AGENT].PersuadeReqd;

    return persd_pwr_rq;
}

TbBool person_can_be_persuaded_now(ThingIdx attacker, ThingIdx target,
  short weapon_range, ubyte target_select, ushort *energy_reqd)
{
    struct Thing *p_target;
    struct Thing *p_attacker;
    short target_persd_pwr_rq;

    if ((target <= 0) || (attacker <= 0))
        return false;

    p_attacker = &things[attacker];

    p_target = &things[target];
    if (p_target->Type != TT_PERSON)
        return false;

    {
        int dist_y;
        short cntr_cor_y;

        cntr_cor_y = PRCCOORD_TO_YCOORD(p_attacker->Y);
        dist_y = abs(PRCCOORD_TO_YCOORD(p_target->Y) - cntr_cor_y);
        if (dist_y >= 1240)
            return false;
    }

    if (((target_select == PTargSelect_Persuader) || (target_select == PTargSelect_PersuadeAdv)) &&
      ((p_target->Flag & (TngF_Unkn40000000|TngF_Persuaded|TngF_Destroyed)) != 0))
        return false;

    // If already harvested the soul
    if ((target_select == PTargSelect_SoulCollect) && ((p_target->Flag2 & TgF2_SoulDepleted) != 0))
        return false;

    // Cannot persuade people from own group
    if (((target_select == PTargSelect_Persuader) || (target_select == PTargSelect_PersuadeAdv)) &&
      things_check_same_group(p_target->ThingOffset, p_attacker->ThingOffset))
        return false;

    // Holding a taser prevents both persuasion and soul harvest
    if (p_target->U.UPerson.CurrentWeapon == WEP_H2HTASER)
        return false;

    // Self-affecting not allowed for both persuasion and soul harvest
    if (target == attacker)
        return false;

    // Some people can only be affected by advanced persuader
    if ((target_select == PTargSelect_Persuader) &&
      person_only_affected_by_adv_persuader(target))
        return false;

    target_persd_pwr_rq = persuade_power_required(target);

    // Check if we have enough persuade power to overwhelm the target
    if (((target_select == PTargSelect_Persuader) || (target_select == PTargSelect_PersuadeAdv)) &&
      (target_persd_pwr_rq > p_attacker->U.UPerson.PersuadePower))
        return false;

    // Only player agents require energy to persuade
    *energy_reqd = 0;
    if ((p_attacker->Flag & TngF_PlayerAgent) != 0)
        *energy_reqd = 30 * (target_persd_pwr_rq + 1);
    if (*energy_reqd > 600)
        *energy_reqd = 600;

    // Check if we have enough weapon energy
    if (*energy_reqd > p_attacker->U.UPerson.Energy)
        return false;

    // If under commands to persuade a specific person, accept only that person ignoring anyone else
    if (((target_select == PTargSelect_Persuader) || (target_select == PTargSelect_PersuadeAdv)) &&
      (p_attacker->State == PerSt_PERSUADE_PERSON) && (target != p_attacker->GotoThingIndex))
        return false;

    return true;
}

short process_persuadertron(struct Thing *p_person, ubyte target_select, ushort *energy_reqd)
{
#if 0
    short ret;
    asm volatile ("call ASM_process_persuadertron\n"
        : "=r" (ret) : "a" (p_person), "d" (target_select), "b" (energy_reqd));
    return ret;
#endif
    short cor_x, cor_z;
    short weapon_range;

    cor_x = PRCCOORD_TO_MAPCOORD(p_person->X);
    cor_z = PRCCOORD_TO_MAPCOORD(p_person->Z);

    switch (target_select)
    {
    case PTargSelect_Persuader:
    default:
        weapon_range = get_hand_weapon_range(p_person, WEP_PERSUADRTRN);
        break;
    case PTargSelect_PersuadeAdv:
        weapon_range = get_hand_weapon_range(p_person, WEP_PERSUADER2);
        break;
    case PTargSelect_SoulCollect:
        weapon_range = get_hand_weapon_range(p_person, WEP_SOULGUN);
        break;
    }

    return find_person_which_can_be_persuaded_now(cor_x, cor_z, weapon_range,
      p_person->ThingOffset, target_select, energy_reqd);
}

void get_soul(struct Thing *p_dead, struct Thing *p_person)
{
    asm volatile ("call ASM_get_soul\n"
        : "+a" (p_dead), "+d" (p_person)
        :
        : "ebx", "ecx", "cc", "memory");
}

void choose_best_weapon_for_range(struct Thing *p_person, int dist)
{
#if 0
    asm volatile ("call ASM_choose_best_weapon_for_range\n"
        : : "a" (p_person), "d" (dist));
#endif
    u32 wmask;
    int best_range;
    int best_damage;
    WeaponType wtype;
    WeaponType best_r_wtype;
    WeaponType best_d_wtype;

    best_range = -10000;
    best_r_wtype = WEP_NULL;

    best_damage = -10000;
    best_d_wtype = WEP_NULL;

    //TODO check properties of each weapon instead of masking
    wmask = p_person->U.UPerson.WeaponsCarried & 0xF29D799F;

    if ((p_person->Flag & TngF_Persuaded) != 0)
        wmask &= ~(1 << (WEP_H2HTASER-1));

    for (wtype = WEP_NULL + 1; wtype < WEP_TYPES_COUNT && wmask; wtype++, wmask >>= 1)
    {
        struct WeaponDef *wdef;

        wdef = &weapon_defs[wtype];

        if ((wmask & 1) == 0)
            continue;

        if (wdef->RangeBlocks > best_range)
        {
            best_range = wdef->RangeBlocks;
            best_r_wtype = wtype;
        }
        if ((TILE_TO_MAPCOORD(wdef->RangeBlocks,0) > dist) && (wdef->HitDamage > best_damage))
        {
            best_damage = wdef->HitDamage;
            best_d_wtype = wtype;
        }
    }

    if (best_d_wtype != WEP_NULL)
    {
        wtype = best_d_wtype;
    }
    else if (best_r_wtype != WEP_NULL)
    {
        wtype = best_r_wtype;
    }
    else
    {
        return;
    }
    p_person->U.UPerson.CurrentWeapon = wtype;
}

void process_weapon_recoil(struct Thing *p_person)
{
    if (((p_person->Flag2 & TgF2_Unkn0800) == 0) &&
      ((p_person->Flag & (TngF_ShootAtPos|TngF_PlayerAgent)) == (TngF_ShootAtPos|TngF_PlayerAgent)))
    {
        PlayerInfo *p_player;
        ushort plyr, plagent;

        plyr = (p_person->U.UPerson.ComCur & 0x1C) >> 2;
        plagent = p_person->U.UPerson.ComCur & 3;
        p_player = &players[plyr];
        p_person->U.UPerson.ComTimer = -1;
        p_person->VX = p_player->UserVX[plagent];
        p_person->VY = p_player->UserVY[plagent];
        p_person->VZ = p_player->UserVZ[plagent];
    }
    else if ((p_person->Flag & (TngF_ShootAtPos|TngF_Persuaded)) == (TngF_ShootAtPos|TngF_Persuaded))
    {
        PlayerInfo *p_player;
        struct Thing *p_owner;
        ushort plyr;
        short cor_x, cor_y, cor_z;
        short src_x, src_y, src_z;
        int range;

        p_owner = &things[p_person->Owner];
        plyr = (p_owner->U.UPerson.ComCur & 0x1C) >> 2;
        p_player = &players[plyr];
        cor_x = p_player->SpecialItems[0];
        cor_y = p_player->SpecialItems[1];
        cor_z = p_player->SpecialItems[2];

        range = get_weapon_range(p_person);
        src_x = PRCCOORD_TO_MAPCOORD(p_person->X);
        src_y = PRCCOORD_TO_MAPCOORD(p_person->Y);
        src_z = PRCCOORD_TO_MAPCOORD(p_person->Z);
        map_limit_distance_to_target_fast(src_x, src_y, src_z,
          &cor_x, &cor_y, &cor_z, range);

        p_person->U.UPerson.ComTimer = -1;
        p_person->VX = cor_x;
        p_person->VY = cor_y;
        p_person->VZ = cor_z;
    }
}

static void process_energy_recovery(struct Thing *p_person)
{
    if (p_person->U.UPerson.Energy < p_person->U.UPerson.MaxEnergy)
    {
        if ((p_person->Flag2 & TgF2_ExistsOffMap) != 0)
        {
            p_person->U.UPerson.Energy = p_person->U.UPerson.MaxEnergy;
        }
        else if (p_person->U.UPerson.WeaponTurn == 0)
        {
            p_person->U.UPerson.Energy += 2;
        }
    }
}

static void process_health_recovery(struct Thing *p_person)
{
    u32 mask;

    if ((p_person->Flag & TngF_PlayerAgent) != 0)
        mask = 1;
    else
        mask = 7;
    // Chest level 4 means invincible
    if (cybmod_chest_level(&p_person->U.UPerson.UMod) == 4)
    {
        person_set_helath_to_max_limit(p_person);
    }
    if (((mask & gameturn) == 0) && p_person->Health < p_person->U.UPerson.MaxHealth)
    {
        int i;

        i = 4 * (cybmod_chest_level(&p_person->U.UPerson.UMod) + 1);
        if (abs(p_person->U.UPerson.Mood) > 32)
            i >>= 2;
        else if (abs(p_person->U.UPerson.Mood) > 16)
            i >>= 1;
        if (abs(p_person->U.UPerson.Mood) > 64 && (gameturn & 2) != 0)
            i = 0;
        p_person->Health += i;
    }
}

void set_person_weapon_turn(struct Thing *p_person, short n_turn)
{
    if ((p_person->Flag & TngF_PlayerAgent) == 0)
    {
        p_person->U.UPerson.WeaponTurn = n_turn;
    }
    else if ((p_person->Flag2 & TgF2_Unkn0800) == 0)
    {
        PlayerIdx plyr;
        ushort plagent;
        WeaponType wtype;

        plyr = (p_person->U.UPerson.ComCur & 0x1C) >> 2;
        plagent = p_person->U.UPerson.ComCur & 3;
        wtype = p_person->U.UPerson.CurrentWeapon;

        p_person->U.UPerson.WeaponTurn = n_turn;
        player_agent_set_weapon_delay(plyr, plagent, wtype, n_turn);
    }
}

void weapon_consume_energy(struct Thing *p_person, WeaponType wtype)
{
    struct WeaponDef *wdef;
    short en_used;

    wdef = &weapon_defs[wtype];

    switch (wtype)
    {
    case WEP_CLONESHLD:
        if (in_network_game)
            en_used = wdef->EnergyUsed >> 1;
        else
            en_used = wdef->EnergyUsed;
        break;
    default:
        en_used = wdef->EnergyUsed;
        break;
    }
    p_person->U.UPerson.Energy -= en_used;
}

void process_clone_disguise(struct Thing *p_person)
{
    if ((p_person->Flag2 & TgF2_AlteredSubType) == 0)
        return;

    weapon_consume_energy(p_person, WEP_CLONESHLD);

    if (((p_person->Flag & TngF_PlayerAgent) != 0) && (p_person->U.UPerson.Energy < 0))
        p_person->U.UPerson.CurrentWeapon = WEP_NULL;

    if (p_person->U.UPerson.CurrentWeapon != WEP_CLONESHLD)
    {
        reset_clone_disguise(p_person);
    }
}

TbBool person_weapons_remove_one(struct Thing *p_person, WeaponType wtype)
{
    PlayerInfo *p_player;
    ushort plagent;
    TbBool done;

    p_player = NULL;
    plagent = 0;
    if ((p_person->Flag & TngF_PlayerAgent) != 0)
    {
        PlayerIdx plyr;
        plyr = (p_person->U.UPerson.ComCur & 0x1C) >> 2;
        plagent = p_person->U.UPerson.ComCur & 3;
        p_player = &players[plyr];
    }

    if (p_player != NULL)
        //TODO replace  with weapons_remove_one() call, when FourPacks have unified format
        done = weapons_remove_one_for_player(&p_person->U.UPerson.WeaponsCarried, p_player->FourPacks, plagent, wtype);
    else
        done = weapons_remove_one_from_npc(&p_person->U.UPerson.WeaponsCarried, wtype);

    // If the weapon got depleted, remove it from all properties
    if (!person_carries_weapon(p_person, wtype)) {
        if (p_person->U.UPerson.CurrentWeapon == wtype)
            p_person->U.UPerson.CurrentWeapon = WEP_NULL;
        if ((p_player != NULL) && (p_player->PrevWeapon[plagent] == wtype))
            person_weapons_reset_previous(p_person);
    }

    return done;
}

void process_automedkit(struct Thing *p_person)
{
    if (!weapons_has_weapon(p_person->U.UPerson.WeaponsCarried, WEP_MEDI2))
        return;
    if (p_person->Health >= p_person->U.UPerson.MaxHealth / 8)
        return;

    p_person->Health = p_person->U.UPerson.MaxHealth;
    person_weapons_remove_one(p_person, WEP_MEDI2);
    play_dist_sample(p_person, 2, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 1);
}

void low_energy_alarm_stop(void)
{
    if (IsSamplePlaying(0, 93, 0))
        stop_sample_using_heap(0, 93);
}

void low_energy_alarm_play(void)
{
    if (!IsSamplePlaying(0, 93, 0))
        play_sample_using_heap(0, 93, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_4EVER, 3);
}

void process_energy_alarm(struct Thing *p_person)
{
    ThingIdx dcthing;

    if ((p_person->Flag & TngF_SelectedAgent) == 0)
        return;

    dcthing = players[local_player_no].DirectControl[0];
    if (p_person->ThingOffset == dcthing)
    {
        if (p_person->U.UPerson.Energy >= low_energy_alarm_level)
        {
            if ((gameturn & 7) == 0)
                low_energy_alarm_stop();
        }
        else
        {
            low_energy_alarm_play();
        }
    }
}

void process_move_while_firing(struct Thing *p_person)
{
    struct Thing *p_vehicle;
    WeaponType wtype;

    if (((p_person->Flag & TngF_TriggerUse) == 0) &&
      ((p_person->Flag & TngF_WepCharging) == 0))
        return;

    wtype = p_person->U.UPerson.CurrentWeapon;
    if (wtype != WEP_NULL && !weapon_is_for_spreading_on_ground(wtype) &&
      (p_person->Flag2 & TgF2_Unkn00080000) != 0)
    {
        set_person_anim_mode(p_person, gun_out_anim(p_person, 0));
        p_person->Timer1 = 48;
        p_person->StartTimer1 = 48;
        p_person->Flag2 &= ~TgF2_Unkn00080000;
        p_person->Speed = calc_person_speed(p_person);
    }
    p_vehicle = &things[p_person->U.UPerson.Vehicle];
    if (((p_person->Flag & TngF_InVehicle) != 0) && (p_vehicle->State == VehSt_UNKN_45))
    {
        p_person->Flag &= ~TngF_TriggerUse;
    }
    else
    {
        if ((p_person->Flag & TngF_ShootAtPos) == 0)
        {
            check_persons_target(p_person);
        }
        if (p_person->U.UPerson.Target2 != 0)
        {
            check_persons_target2(p_person);
        }
        else if ((p_person->Type != TT_MINE) && (p_person->Flag & TngF_PlayerAgent) == 0)
        {
            struct Thing *p_target;

            p_target = p_person->PTarget;
            if (p_target != NULL)
            {
                short full_angle;

                full_angle = angle_between_points(
                  PRCCOORD_TO_MAPCOORD(p_person->X),
                  PRCCOORD_TO_MAPCOORD(p_person->Z),
                  PRCCOORD_TO_MAPCOORD(p_target->X),
                  PRCCOORD_TO_MAPCOORD(p_target->Z));
                change_person_angle_full(p_person, full_angle);
            }
        }
    }
}

void process_weapon_wind_down(struct Thing *p_person)
{
    ushort plagent;

    if ((p_person->Flag2 & TgF2_Unkn0200) == 0)
        return;

    switch (p_person->U.UPerson.CurrentWeapon)
    {
    case WEP_UZI:
        if ((p_person->Flag & TngF_PlayerAgent) != 0)
            plagent = p_person->U.UPerson.ComCur & 3;
        else
            plagent = 0;
        ReleaseLoopedSample(p_person->ThingOffset, 80 + plagent);
        p_person->Flag2 &= ~TgF2_Unkn0200;
        break;
    case WEP_MINIGUN:
        if ((p_person->Flag & TngF_PlayerAgent) != 0)
            plagent = p_person->U.UPerson.ComCur & 3;
        else
            plagent = 0;
        ReleaseLoopedSample(p_person->ThingOffset, 84 + plagent);
        plagent = p_person->U.UPerson.ComCur & 3;
        play_dist_sample(p_person, 88 + plagent, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 1);
        p_person->Flag2 &= ~TgF2_Unkn0200;
        break;
    }
}

void process_weapon_continuous_fire(struct Thing *p_person)
{
    struct WeaponDef *wdef;
    short prevWepTurn;

    wdef = &weapon_defs[p_person->U.UPerson.CurrentWeapon];
    prevWepTurn = p_person->U.UPerson.WeaponTurn;
    if ((p_person->Flag & TngF_PlayerAgent) != 0)
        p_person->U.UPerson.WeaponTurn = player_weapon_time(p_person);
    if (prevWepTurn)
    {
        if ((p_person->Flag & TngF_PlayerAgent) == 0)
            p_person->U.UPerson.WeaponTurn--;
        if (p_person->U.UPerson.WeaponTurn == 0)
        {
            int animMode;

            animMode = p_person->U.UPerson.AnimMode;
            if ((animMode == ANIM_PERS_Unkn14 || animMode == ANIM_PERS_WEPHEAVY_Unkn15)
              && p_person->Type != TT_MINE)
            {
                set_person_anim_mode(p_person, gun_out_anim(p_person, 0));
            }
            switch (p_person->U.UPerson.CurrentWeapon)
            {
            case WEP_UZI:
                if ((p_person->U.UPerson.Energy <= wdef->EnergyUsed) ||
                  ((p_person->Flag & TngF_TriggerUse) == 0))
                {
                    ushort plagent;

                    if ((p_person->Flag & TngF_PlayerAgent) != 0)
                        plagent = p_person->U.UPerson.ComCur & 3;
                    else
                        plagent = 0;
                    ReleaseLoopedSample(p_person->ThingOffset, 80 + plagent);
                    p_person->Flag2 &= ~TgF2_Unkn0200;
                }
                break;
            case WEP_MINIGUN:
                if ((p_person->U.UPerson.Energy <= wdef->EnergyUsed) ||
                  ((p_person->Flag & TngF_TriggerUse) == 0))
                {
                    ushort plagent;

                    if ((p_person->Flag & TngF_PlayerAgent) != 0)
                        plagent = p_person->U.UPerson.ComCur & 3;
                    else
                        plagent = 0;
                    ReleaseLoopedSample(p_person->ThingOffset, 84 + plagent);
                    plagent = p_person->U.UPerson.ComCur & 3;
                    play_dist_sample(p_person, 88 + plagent, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 1);
                    p_person->Flag2 &= ~TgF2_Unkn0200;
                }
                break;
            case WEP_FLAMER:
                if ((p_person->U.UPerson.Energy <= wdef->EnergyUsed) ||
                  ((p_person->Flag & TngF_TriggerUse) == 0))
                {
                    stop_sample_using_heap(p_person->ThingOffset, 14);
                    play_dist_sample(p_person, 15, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 2);
                    p_person->Flag2 &= ~TgF2_Unkn0200;
                }
                break;
            }
        }
    }
}

void process_weapon_wield_affecting_area(struct Thing *p_person, WeaponType wtype)
{
    ThingIdx targtng;
    ushort energy_rq;

    switch (wtype)
    {
    case WEP_SOULGUN:
        if ((p_person->Health < 2 * p_person->U.UPerson.MaxHealth) &&
          (((gameturn + p_person->ThingOffset) & 7) == 0))
        {
            targtng = process_persuadertron(p_person, PTargSelect_SoulCollect, &energy_rq);
            if (targtng > 0)
                get_soul(&things[targtng], p_person);
        }
        return;
    case WEP_PERSUADRTRN:
        {
            targtng = process_persuadertron(p_person, PTargSelect_Persuader, &energy_rq);
            if (targtng > 0)
                set_person_persuaded(&things[targtng], p_person, energy_rq);
        }
        return;
    case WEP_PERSUADER2:
        {
            targtng = process_persuadertron(p_person, PTargSelect_PersuadeAdv, &energy_rq);
            if (targtng > 0)
                set_person_persuaded(&things[targtng], p_person, energy_rq);
        }
        return;
    case WEP_H2HTASER:
        init_taser(p_person);
        break;
    case WEP_CLONESHLD:
        init_clone_disguise(p_person);
        break;
    default:
        break;
    }
}

void weapon_init_shot(struct Thing *p_person, WeaponType wtype)
{
    switch (wtype)
    {
    case WEP_LASER:
        if (p_person->SubType == SubTT_PERS_MECH_SPIDER)
            init_laser_6shot(p_person, p_person->U.UPerson.WeaponTimer);
        else
            init_laser(p_person, p_person->U.UPerson.WeaponTimer);
        stop_sample_using_heap(p_person->ThingOffset, 7);
        stop_sample_using_heap(p_person->ThingOffset, 52);
        play_dist_sample(p_person, 18, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 3);
        break;
    case WEP_ELLASER:
        init_laser_elec(p_person, p_person->U.UPerson.WeaponTimer);
        stop_sample_using_heap(p_person->ThingOffset, 7);
        stop_sample_using_heap(p_person->ThingOffset, 52);
        if ((p_person->Flag2 & TgF2_ExistsOffMap) == 0)
            play_dist_sample(p_person, 6, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 3);
        break;
    case WEP_RAP:
        init_rocket(p_person);
        stop_sample_using_heap(p_person->ThingOffset, 7);
        stop_sample_using_heap(p_person->ThingOffset, 52);
        break;
    case WEP_BEAM:
         init_laser_beam(p_person, p_person->U.UPerson.WeaponTimer, 17);
         stop_sample_using_heap(p_person->ThingOffset, 7);
         stop_sample_using_heap(p_person->ThingOffset, 52);
         play_dist_sample(p_person, 5, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 3);
        break;
    case WEP_QDEVASTATOR:
        init_laser_q_sep(p_person, p_person->U.UPerson.WeaponTimer);
        stop_sample_using_heap(p_person->ThingOffset, 7);
        stop_sample_using_heap(p_person->ThingOffset, 52);
        play_dist_sample(p_person, 28, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 3);
        break;
    default:
        break;
    }
}

void process_wielded_weapon_fire(struct Thing *p_person, WeaponType wtype)
{
    struct WeaponDef *wdef;
    short wepTurn;

    wdef = &weapon_defs[wtype];
    wepTurn = p_person->U.UPerson.WeaponTurn;
    if ((wepTurn == 0) || (wepTurn < wdef->ReFireDelay - 6))
        p_person->U.UPerson.FrameId.Version[4] = 0;

    switch (wtype)
    {
    case WEP_EXPLWIRE:
        if ((p_person->Flag2 & TgF2_Unkn0001) == 0)
        {
            if ((p_person->Flag & TngF_TriggerUse) != 0)
                init_razor_wire(p_person, 1);
        }
        else if (((p_person->Flag & TngF_TriggerUse) != 0)
            || ((p_person->Flag2 & TgF2_Unkn0004) != 0))
        {
            update_razor_wire(p_person);
        }
        else
        {
            finalise_razor_wire(p_person);
        }
        break;
    case WEP_RAZORWIRE:
        if ((p_person->Flag2 & TgF2_Unkn0001) == 0)
        {
            if ((p_person->Flag & TngF_TriggerUse) != 0)
                init_razor_wire(p_person, 0);
        }
        else if (((p_person->Flag & TngF_TriggerUse) != 0)
            || ((p_person->Flag2 & TgF2_Unkn0004) != 0))
        {
            update_razor_wire(p_person);
        }
        else
        {
            finalise_razor_wire(p_person);
        }
        break;
    case WEP_FLAMER:
        if (p_person->U.UPerson.WeaponTurn == 1)
        {
            if ((p_person->Flag & TngF_PlayerAgent) == 0)
                p_person->Flag &= ~TngF_TriggerUse;
        }
        if (p_person->U.UPerson.WeaponTurn <= 1)
        {
            if ((p_person->Flag & TngF_TriggerUse) != 0)
            {
                if ((p_person->U.UPerson.WeaponTurn == 0)
                    && ((p_person->Flag2 & TgF2_Unkn0400) == 0))
                {
                    play_dist_sample(p_person, 14, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_4EVER, 2);
                    play_dist_sample(p_person, 13, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 2);
                    p_person->Flag2 |= TgF2_Unkn0200;
                }
                init_fire_weapon(p_person);
                p_person->U.UPerson.WeaponTurn = 5;
            }
            else
            {
                p_person->U.UPerson.WeaponDir = 32
                    * p_person->U.UPerson.Angle;
            }
        }
        else
        {
            init_fire_weapon(p_person);
        }
        break;
    default:
        if (((p_person->Flag & TngF_TriggerUse) != 0) &&
          (p_person->U.UPerson.WeaponTurn == 0) &&
          ((p_person->Flag & TngF_WepCharging) == 0))
        {
            if (p_person->U.UPerson.CurrentWeapon != WEP_NULL)
            {
                process_weapon_recoil(p_person);
                init_fire_weapon(p_person);
            }
            else
            {
                short tng_x, tng_y, tng_z;
                get_thing_position_mapcoords(&tng_x, &tng_y, &tng_z, p_person->ThingOffset);
                alert_peeps(tng_x, tng_y, tng_z, p_person);
            }
        }
        break;
    }
}

void weapon_inc_timer(struct Thing *p_person, WeaponType wtype)
{
    p_person->U.UPerson.WeaponTimer++;
    if (wtype == WEP_RAP)
        p_person->U.UPerson.WeaponTimer++;
}

void weapon_set_timer_for_refire(struct Thing *p_person, WeaponType wtype)
{
    struct WeaponDef *wdef;
    int i;
    short reFireShift;

    wdef = &weapon_defs[wtype];

    reFireShift = 0;
    if (p_person->U.UPerson.WeaponTimer >= 5)
    {
        i = p_person->U.UPerson.WeaponTimer - 3;
        set_person_weapon_turn(p_person, i);
    }
    else
    {
        i = p_person->U.UPerson.WeaponTimer;
        set_person_weapon_turn(p_person, i);
        p_person->U.UPerson.WeaponTimer = 5;
        reFireShift = 5 - i;
    }

    switch (wtype)
    {
    case WEP_LASER:
        if (p_person->SubType == SubTT_PERS_MECH_SPIDER)
            p_person->U.UPerson.WeaponTurn = 1;
        else
            p_person->U.UPerson.WeaponTurn = reFireShift + wdef->ReFireDelay;
        break;
    case WEP_RAP:
    case WEP_ELLASER:
    case WEP_BEAM:
    case WEP_QDEVASTATOR:
        p_person->U.UPerson.WeaponTurn = reFireShift + wdef->ReFireDelay;
        break;
    default:
        break;
    }
    // We probably updated WeaponTurn, now do the update properly
    set_person_weapon_turn(p_person, p_person->U.UPerson.WeaponTurn);
}

void process_wielded_weapon(struct Thing *p_person)
{
    WeaponType wtype;

    wtype = p_person->U.UPerson.CurrentWeapon;

    process_weapon_wield_affecting_area(p_person, wtype);

    process_clone_disguise(p_person);

    process_wielded_weapon_fire(p_person, wtype);

    if ((p_person->Flag & TngF_WepCharging) != 0)
    {
        if (!weapon_has_targetting(wtype))
        {
            if (p_person->U.UPerson.WeaponTimer > 15)
                p_person->U.UPerson.WeaponTimer = 15;
            else
                p_person->U.UPerson.Energy -= 8;
        }

        switch (wtype)
        {
        case WEP_LASER:
            p_person->U.UPerson.FrameId.Version[4] = 2;
            break;
        case WEP_RAP:
            p_person->U.UPerson.FrameId.Version[4] = 0;
            break;
        default:
            p_person->U.UPerson.FrameId.Version[4] = 4;
            break;
        }

        if ((p_person->Flag & TngF_TriggerUse) != 0)
        {
            if (p_person->U.UPerson.WeaponTimer == 14)
            {
                stop_sample_using_heap(p_person->ThingOffset, 7);
                play_dist_sample(p_person, 52, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_4EVER, 3);
            }
            else
            {
                SetSamplePitch(p_person->ThingOffset, 7,
                    2 * p_person->U.UPerson.WeaponTimer + 100);
            }
            weapon_inc_timer(p_person, wtype);

            if ((p_person->Flag & (TngF_ShootAtPos|TngF_PlayerAgent)) != (TngF_ShootAtPos|TngF_PlayerAgent))
            {
                int resp_time;

                if ((p_person->Health < (p_person->U.UPerson.MaxHealth >> 1)
                    || ((p_person->Flag & TngF_InVehicle) != 0)
                    || (p_person->ThingOffset & 3) != 0)
                    && ((p_person->Flag & TngF_PlayerAgent) == 0))
                {
                    resp_time = 5;
                }
                else
                {
                    resp_time = 4 * (person_mod_brain_level(p_person) + 1);
                    if (resp_time > 15)
                        resp_time = 15;
                }
                if (p_person->U.UPerson.WeaponTimer >= resp_time)
                {
                    if ((p_person->Flag & TngF_SelectedAgent) == 0)
                        p_person->Flag &= ~TngF_TriggerUse;
                }
            }
            if (weapon_has_targetting(wtype) && (p_person->PTarget == NULL))
                p_person->U.UPerson.WeaponTimer = 0;
        }

        if ((p_person->Flag & TngF_TriggerUse) == 0)
        {
            process_weapon_recoil(p_person);

            weapon_init_shot(p_person, wtype);

            if (wtype == WEP_RAP)
                weapon_consume_energy(p_person, wtype);

            weapon_set_timer_for_refire(p_person, wtype);

            p_person->Flag &= ~TngF_WepCharging;
            if ((p_person->U.UPerson.WeaponTimer > 5)
              && (wtype != WEP_RAP))
                p_person->Flag |= TngF_StationrSht;
        }
    }
}

void process_weapon(struct Thing *p_person)
{
#if 0
    asm volatile ("call ASM_process_weapon\n"
        : : "a" (p_person));
    return;
#endif
    process_energy_alarm(p_person);

    p_person->U.UPerson.Flag3 &= ~PrsF3_Unkn40;

    process_move_while_firing(p_person);

    // Normal protect/presuade state does not transfer shooting dead bodies from owner.
    // Handle such transfer here, if neccessary.
    if (((p_person->Flag & TngF_Persuaded) != 0) || (p_person->State == PerSt_PROTECT_PERSON))
    {
        struct Thing *p_target;
        struct Thing *p_owner;

        if (p_person->Owner > 0) {
            p_owner = &things[p_person->Owner];
            p_target = p_owner->PTarget;
        } else {
            p_owner = NULL;
            p_target = NULL;
        }
        if (p_target != NULL)
        {
            if ((p_target->State == PerSt_DEAD) && (p_owner->Flag & (TngF_WepCharging|TngF_TriggerUse)) != 0)
            {
                if (person_has_weapon_target_within_range(p_person, p_target->ThingOffset))
                {
                    p_person->Flag |= TngF_TriggerUse;
                    p_person->PTarget = p_target;
                    p_person->Flag &= ~TngF_ShootAtPos;
                }
            }
        }
    }
    process_automedkit(p_person);

    if (p_person->U.UPerson.WeaponTurn == 0)
        process_weapon_wind_down(p_person);

    if (p_person->U.UPerson.MaxStamina != 0)
        process_stamina(p_person);
    process_energy_recovery(p_person);
    process_health_recovery(p_person);

    process_weapon_continuous_fire(p_person);

    if ((p_person->Flag & TngF_Unkn40000000) == 0)
    {
        if ((p_person->Flag & TngF_InVehicle) != 0)
        {
            struct Thing *p_vehicle;

            p_vehicle = &things[p_person->U.UPerson.Vehicle];
            if ((p_vehicle->Flag2 & TgF2_Unkn0002) != 0)
                return;
            switch (p_vehicle->SubType)
            {
            case SubTT_VEH_TANK:
                process_vehicle_weapon(p_vehicle, p_person);
                return;
            case SubTT_VEH_MECH:
                process_mech_weapon(p_vehicle, p_person);
                return;
            default:
                break;
            }
        }
        process_wielded_weapon(p_person);
    }
}

s32 laser_hit_at(s32 cor1_x, s32 cor1_y, s32 cor1_z,
  s32 *p_cor2_x, s32 *p_cor2_y, s32 *p_cor2_z,
  struct Thing *p_shot)
{
#if 1
    s32 ret;
    // Pushed through a register holding them: a "g" operand may be placed
    // relative to the stack pointer, which each push moves.
    int stkargs[3];

    stkargs[0] = (int)(intptr_t)p_cor2_y;
    stkargs[1] = (int)(intptr_t)p_cor2_z;
    stkargs[2] = (int)(intptr_t)p_shot;

    asm volatile (
      "push 8(%5)\n"
      "push 4(%5)\n"
      "push 0(%5)\n"
      "call ASM_laser_hit_at\n"
        : "=a" (ret), "+d" (cor1_y), "+b" (cor1_z), "+c" (p_cor2_x)
        : "a" (cor1_x), "S" (stkargs)
        : "cc", "memory");
    return ret;
#endif
}

/******************************************************************************/
