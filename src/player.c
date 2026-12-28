/******************************************************************************/
// Syndicate Wars Fan Expansion, source port of the classic game from Bullfrog.
/******************************************************************************/
/** @file player.c
 *     Player state and information handling.
 * @par Purpose:
 *     Implement functions for getting and updating player state.
 * @par Comment:
 *     None.
 * @author   Tomasz Lis
 * @date     19 Apr 2022 - 27 Aug 2023
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#include "player.h"

#include <assert.h>
#include "bfutility.h"
#include "ssampply.h"

#include "bigmap.h"
#include "campaign.h"
#include "display.h"
#include "game.h"
#include "game_options.h"
#include "guitext.h"
#include "hud_panel.h"
#include "people.h"
#include "pepgroup.h"
#include "sound.h"
#include "thing.h"
#include "weapon.h"
#include "swlog.h"
/******************************************************************************/
ubyte default_agent_tiles_x[8] = {
    45, 64, 40, 60, 30, 70, 20, 80,
};
ubyte default_agent_tiles_z[8] = {
    46, 44, 60, 60, 30, 30, 70, 70,
};

ushort netgame_agent_pos_x[PLAYERS_LIMIT][4];
ushort netgame_agent_pos_z[PLAYERS_LIMIT][4];

struct AgentInfo cryo_agents;
ubyte playable_agents;

PlayerInfo players[PLAYERS_LIMIT];
PlayerIdx local_player_no;

char net_player_names[PLAYERS_LIMIT][16];
/******************************************************************************/

void player_mission_agents_toggle_reset(PlayerIdx plyr)
{
    PlayerInfo *p_plyr;

    p_plyr = &players[plyr];
    p_plyr->MissionAgents = 0x0F;
}

void cryo_agents_assign_random_names_and_sex(void)
{
    ushort name_rnd, name_rnd_limit;
    ushort i;

    if (background_type == 1) {
        name_rnd_limit = 51 - CRYO_PODS_MAX_COUNT;
    } else {
        name_rnd_limit = 101 - CRYO_PODS_MAX_COUNT;
    }
    name_rnd = LbRandomAnyShort() % name_rnd_limit;
    for (i = 0; i < CRYO_PODS_MAX_COUNT; i++)
    {
        cryo_agents.RandomName[i] = name_rnd + i;
    }
    for (i = 0; i < 32; i++)
    {
        ushort slot1, slot2;
        ubyte tmpval;

        slot1 = LbRandomAnyShort() % CRYO_PODS_MAX_COUNT;
        slot2 = LbRandomAnyShort() % CRYO_PODS_MAX_COUNT;
        if (slot1 == slot2)
            continue;
        tmpval = cryo_agents.RandomName[slot1];
        cryo_agents.RandomName[slot1] = cryo_agents.RandomName[slot2];
        cryo_agents.RandomName[slot2] = tmpval;
    }

    cryo_agents.Sex = (LbRandomAnyShort() << 16) | LbRandomAnyShort();
}

void cryo_agent_clear_wep_mod(ushort cryo_no)
{
    ushort wepfp;

    cryo_agents.Weapons[cryo_no] = 0;
    cryo_agents.Mods[cryo_no].Mods = 0;

    for (wepfp = 0; wepfp < WFRPK_COUNT; wepfp++) {
        cryo_agents.FourPacks[cryo_no].Amount[wepfp] = 0;
    }
}

void cryo_agents_clear_wep_mod(void)
{
    ushort cryo_no;

    for (cryo_no = 0; cryo_no < CRYO_PODS_MAX_COUNT; cryo_no++) {
        cryo_agent_clear_wep_mod(cryo_no);
    }
}

void player_update_from_cryo_agent(ushort cryo_no, PlayerInfo *p_player, ushort plagent)
{
    ushort wepfp;

    p_player->Weapons[plagent] = cryo_agents.Weapons[cryo_no];
    p_player->Mods[cryo_no].Mods = cryo_agents.Mods[cryo_no].Mods;

    for (wepfp = 0; wepfp < WFRPK_COUNT; wepfp++) {
        p_player->FourPacks[wepfp][plagent] = \
          cryo_agents.FourPacks[cryo_no].Amount[wepfp];
    }
}

void cryo_update_from_player_agent(ushort cryo_no, PlayerInfo *p_player, ushort plagent)
{
    struct Thing *p_agent;
    ushort wepfp;

    p_agent = p_player->MyAgent[plagent];
    if (p_agent->Type != TT_PERSON)
        return;

    cryo_agents.Weapons[cryo_no] = p_agent->U.UPerson.WeaponsCarried & ~(1 << (WEP_ENERGYSHLD-1));
    cryo_agents.Mods[cryo_no].Mods = p_agent->U.UPerson.UMod.Mods;

    for (wepfp = 0; wepfp < WFRPK_COUNT; wepfp++) {
        cryo_agents.FourPacks[cryo_no].Amount[wepfp] = \
          p_player->FourPacks[wepfp][plagent];
    }
}

void player_update_agents_from_cryo(PlayerInfo *p_player)
{
    ushort plagent;

    for (plagent = 0; plagent < 4; plagent++) {
        ushort cryo_no = plagent;
        player_update_from_cryo_agent(cryo_no, p_player, plagent);
    }
}

void cryo_update_agents_from_player(PlayerInfo *p_player)
{
    ushort plagent, nremoved;

    nremoved = 0;
    for (plagent = 0; plagent < playable_agents; plagent++)
    {
        struct Thing *p_agent;

        p_agent = p_player->MyAgent[plagent];
        if (p_agent->Type != TT_PERSON)
            continue;
        if ((p_agent->Flag & TngF_Destroyed) != 0) {
            remove_agent(plagent);
            ++nremoved;
            continue;
        }
        if ((p_agent->SubType == SubTT_PERS_AGENT) || (p_agent->SubType == SubTT_PERS_ZEALOT))
        {
            ushort cryo_no;
            // Removing an agent from cryo shifted all further agents down; account for that
            cryo_no = plagent - nremoved;
            cryo_update_from_player_agent(cryo_no, p_player, plagent);
        }
    }
}

void player_agents_add_random_epidermises(PlayerInfo *p_player)
{
    ushort plagent;
    struct Thing *p_person;

    for (plagent = 0; plagent < playable_agents; plagent++)
    {
        p_person = p_player->MyAgent[plagent];
        if (p_person == NULL)
            continue;
        if (person_mod_skin_level(p_person) == 0)
        {
            ushort rnd;
            rnd = LbRandomAnyShort();
            set_person_mod_skin_level(p_person, 1 + (rnd & 3));
        }
    }
}

void players_sync_from_cryo(void)
{
    PlayerInfo *p_locplayer;

    p_locplayer = &players[local_player_no];
    player_update_agents_from_cryo(p_locplayer);
}

void player_agent_reset_prev_weapon(PlayerIdx plyr, ushort plagent)
{
    PlayerInfo *p_player;
    struct Thing *p_agent;
    WeaponType wtype;

    p_player = &players[plyr];
    p_agent = p_player->MyAgent[plagent];

    if (plagent >= playable_agents)
    {
        wtype = WEP_NULL;
    }
    else if (p_agent->Type == TT_PERSON)
    {
        wtype = find_nth_weapon_held(p_agent->ThingOffset, 1);
    }
    else
    {
        wtype = WEP_NULL;
    }
    p_player->PrevWeapon[plagent] = wtype;
}

void player_agent_update_prev_weapon(PlayerIdx plyr, ushort plagent)
{
    PlayerInfo *p_player;
    struct Thing *p_agent;
    WeaponType wtype;

    p_player = &players[plyr];
    p_agent = p_player->MyAgent[plagent];

    if (plagent >= playable_agents)
    {
        wtype = WEP_NULL;
    }
    else if (p_agent->Type == TT_PERSON)
    {
        if (p_agent->U.UPerson.CurrentWeapon != 0)
            wtype = p_agent->U.UPerson.CurrentWeapon;
        else
            wtype = find_nth_weapon_held(p_agent->ThingOffset, 1);
    }
    else
    {
        wtype = WEP_NULL;
    }
    p_player->PrevWeapon[plagent] = wtype;
}

void player_agents_init_prev_weapon(PlayerIdx plyr)
{
    ushort plagent;

    for (plagent = 0; plagent < AGENTS_SQUAD_MAX_COUNT; plagent++)
    {
        player_agent_reset_prev_weapon(plyr, plagent);
    }
}

short player_agent_current_or_prev_weapon(PlayerIdx plyr, ushort plagent)
{
    PlayerInfo *p_player;
    struct Thing *p_agent;
    short curwep;

    p_player = &players[plyr];
    p_agent = p_player->MyAgent[plagent];
    if (p_agent->Type != TT_PERSON)
        return WEP_NULL;
    if (plagent != (p_agent->U.UPerson.ComCur & 3)) {
        LOGERR("Player %d agent (thing %d) claims it has slot %d while in fact it fills %d",
          (int)plyr, (int)p_agent->ThingOffset, (int)(p_agent->U.UPerson.ComCur & 3), (int)plagent);
        return WEP_NULL;
    }

    curwep = p_agent->U.UPerson.CurrentWeapon;
    if (curwep == WEP_NULL) {
        curwep = p_player->PrevWeapon[plagent];
    }
    return curwep;
}

short player_agent_weapon_delay(PlayerIdx plyr, ushort plagent, WeaponType wtype)
{
    PlayerInfo *p_player;

    p_player = &players[plyr];
    return p_player->WepDelays[plagent][wtype];
}

void player_agent_set_weapon_delay(PlayerIdx plyr, ushort plagent, WeaponType wtype, short delay_turns)
{
    PlayerInfo *p_player;

    if (delay_turns < 0)
        delay_turns = 0;
    else if (delay_turns > 255)
        delay_turns = 255;

    p_player = &players[plyr];
    p_player->WepDelays[plagent][wtype] = delay_turns;
}

void player_agent_clear_weapon_delays(PlayerIdx plyr, ushort plagent)
{
    PlayerInfo *p_player;
    WeaponType wtype;

    p_player = &players[plyr];
    for (wtype = WEP_NULL; wtype < WEP_TYPES_COUNT; wtype++)
    {
        p_player->WepDelays[plagent][wtype] = 0;
    }
}

void player_agents_clear_weapon_delays(PlayerIdx plyr)
{
    ushort plagent;

    for (plagent = 0; plagent < playable_agents; plagent++)
    {
        player_agent_clear_weapon_delays(plyr, plagent);
    }
}

TbBool player_agent_has_weapon(PlayerIdx plyr, ushort plagent, WeaponType wtype)
{
    PlayerInfo *p_player;

    p_player = &players[plyr];
    return weapons_has_weapon(p_player->Weapons[plagent], wtype);
}

TbBool player_agent_is_alive(PlayerIdx plyr, ushort plagent)
{
    PlayerInfo *p_player;
    struct Thing *p_agent;

    p_player = &players[plyr];
    p_agent = p_player->MyAgent[plagent];
    if (p_agent->Type != TT_PERSON)
        return false;

    return ((p_agent->Flag & TngF_Destroyed) == 0);
}

TbBool player_agent_is_executing_commands(PlayerIdx plyr, ushort plagent)
{
    PlayerInfo *p_player;
    struct Thing *p_agent;

    p_player = &players[plyr];
    p_agent = p_player->MyAgent[plagent];
    if (p_agent->Type != TT_PERSON)
        return false;

    return person_is_executing_commands(p_agent->ThingOffset);
}

TbBool free_slot(ushort plagent, WeaponType wtype)
{
#if 0
    TbBool ret;
    asm volatile ("call ASM_free_slot\n"
        : "=r" (ret) : "a" (plagent & 0xff), "d" (wtype-1));
    return ret;
#endif
    PlayerInfo *p_locplyr;
    TbBool has_free;
    ushort fp;

    p_locplyr = &players[local_player_no];

    fp = weapon_fourpack_index(wtype);
    if ((fp < WFRPK_COUNT) && weapons_has_weapon(p_locplyr->Weapons[plagent], wtype))
    {
        has_free = cryo_agents.FourPacks[plagent].Amount[fp] < WEAPONS_FOURPACK_MAX_COUNT;
    }
    else
    {
        ushort used_slots;
        used_slots = weapons_count_used_slots(p_locplyr->Weapons[plagent]);
        has_free = used_slots < WEAPONS_CARRIED_MAX_COUNT;
    }
    return has_free;
}

TbBool player_cryo_add_weapon_one(ushort cryo_no, WeaponType wtype)
{
    TbBool added;

    added = weapons_add_one(&cryo_agents.Weapons[cryo_no], &cryo_agents.FourPacks[cryo_no], wtype);
    if (!added)
        return false;

    if (cryo_no < 4) {
        PlayerInfo *p_locplayer;
        p_locplayer = &players[local_player_no];
#if 0
        // TODO re-enable when player->FourPacks is unified and in the same format as cryo_agents.FourPacks
        weapons_add_one(&p_locplayer->Weapons[cryo_no], &p_player->FourPacks[cryo_no], weapon);
#else
        // Copying all weapons will work as well
        player_update_from_cryo_agent(cryo_no, p_locplayer, cryo_no);
#endif
    }
    return added;
}

TbBool player_cryo_add_cybmod(ushort cryo_no, ubyte cybmod)
{
    if (!check_mod_allowed_to_flags(&cryo_agents.Mods[cryo_no], cybmod))
        return false;

    add_mod_to_flags(&cryo_agents.Mods[cryo_no], cybmod);

    if (cryo_no < 4) {
        PlayerInfo *p_locplayer;
        p_locplayer = &players[local_player_no];

        add_mod_to_flags(&p_locplayer->Mods[cryo_no], cybmod);
    }

    return true;
}

TbBool player_cryo_remove_weapon_one(ushort cryo_no, WeaponType wtype)
{
    TbBool rmved;

    rmved = weapons_remove_one(&cryo_agents.Weapons[cryo_no], &cryo_agents.FourPacks[cryo_no], wtype);
    if (!rmved)
        return false;

    if (cryo_no < 4) {
        PlayerInfo *p_locplayer;
        p_locplayer = &players[local_player_no];
#if 0
        // TODO re-enable when player->FourPacks is unified and in the same format as cryo_agents.FourPacks
        weapons_remove_one(&p_locplayer->Weapons[cryo_no], &p_player->FourPacks[cryo_no], weapon);
#else
        // Copying all weapons will work as well
        player_update_from_cryo_agent(cryo_no, p_locplayer, cryo_no);
#endif
    }
    return rmved;
}

TbBool player_cryo_transfer_weapon_between_agents(ushort from_cryo_no,
  ushort to_cryo_no, ubyte weapon)
{
    TbBool added;

    added = player_cryo_add_weapon_one(to_cryo_no, weapon);
    if (!added)
        return false;
    player_cryo_remove_weapon_one(from_cryo_no, weapon);
    return added;
}

const char *get_cryo_agent_name(short cryo_no)
{
    ushort rndname;
    ushort strid;

    if ((cryo_no < 0) || (cryo_no >= CRYO_PODS_MAX_COUNT))
        return gui_strings[536];

    rndname = cryo_agents.RandomName[cryo_no];
    if (background_type == 1)
    {
        if (cryo_agents.Sex & (1 << cryo_no))
            strid = 227 + rndname;
        else
            strid = 177 + rndname;
    }
    else
    {
        strid = 77 + rndname;
    }
    return gui_strings[strid];
}

void remove_agent(ubyte cryo_no)
{
    asm volatile ("call ASM_remove_agent\n"
        : "+a" (cryo_no)
        :
        : "ebx", "ecx", "edx", "cc", "memory");
}

void add_agent(ulong weapons, ushort mods)
{
    asm volatile ("call ASM_add_agent\n"
        : "+a" (weapons), "+d" (mods)
        :
        : "ebx", "ecx", "cc", "memory");
}

ThingIdx direct_control_thing_for_player(PlayerIdx plyr)
{
    PlayerInfo *p_player;
    ThingIdx dcthing;

    p_player = &players[plyr];
    if (p_player->DoubleMode)
        dcthing = p_player->DirectControl[byte_153198-1];
    else
        dcthing = p_player->DirectControl[0];
    return dcthing;
}

TbBool thing_is_player_agent_under_direct_control(ThingIdx thing)
{
    PlayerInfo *p_player;
    struct Thing *p_person;
    PlayerIdx plyr;
    ushort dmuser;

    if (thing <= 0)
        return false;
    p_person = &things[thing];
    if ((p_person->Flag & TngF_PlayerAgent) == 0)
        return false;

    plyr = p_person->U.UPerson.ComCur >> 2;
    p_player = &players[plyr];

    for (dmuser = 0; dmuser < p_player->DoubleMode + 1; dmuser++)
    {
        if (thing == (ThingIdx)p_player->DirectControl[dmuser])
            return true;
    }
    return false;
}

void players_init_default_control_mode(void)
{
    PlayerIdx plyr;

    reset_user_groups();
    reset_user_input();

    for (plyr = 0; plyr < PLAYERS_LIMIT; plyr++) {
        user_input_control_mode_set(plyr, 0, UInpCtr_Mouse);
    }
}

void set_default_player_control(void)
{
    PlayerInfo *p_locplayer;
    ubyte dmuser;

    p_locplayer = &players[local_player_no];
    p_locplayer->DoubleMode = 0;

    for (dmuser = 0; dmuser < LOCAL_USERS_MAX_COUNT; dmuser++) {
        user_input_control_mode_set(local_player_no, dmuser, UInpCtr_Mouse);
    }
}

void player_target_clear(PlayerIdx plyr)
{
    PlayerInfo *p_player;

    p_player = &players[plyr];
    p_player->Target = 0;
    p_player->TargetType = TrgTp_NONE;
}

void player_agent_set_user_vect(PlayerIdx plyr, short plagent,
  MapCoord vx, MapCoord vy, MapCoord vz)
{
    PlayerInfo *p_player;

    assert(plyr < PLAYERS_LIMIT);
    assert(plagent >= 0);
    assert(plagent < LOCAL_USERS_MAX_COUNT);

    p_player = &players[plyr];
    p_player->UserVX[plagent] = vx;
    p_player->UserVY[plagent] = vy;
    p_player->UserVZ[plagent] = vz;
}

void player_agent_clear_user_vect(PlayerIdx plyr, short plagent)
{
    PlayerInfo *p_player;

    assert(plyr < PLAYERS_LIMIT);
    assert(plagent >= 0);
    assert(plagent < LOCAL_USERS_MAX_COUNT);

    p_player = &players[plyr];
    p_player->UserVX[plagent] = 0;
    p_player->UserVY[plagent] = 0;
    p_player->UserVZ[plagent] = 0;
}

MapCoord player_agent_clear_user_vect_y(PlayerIdx plyr, short plagent)
{
    PlayerInfo *p_player;
    MapCoord vy;

    assert(plyr < PLAYERS_LIMIT);
    assert(plagent >= 0);
    assert(plagent < LOCAL_USERS_MAX_COUNT);

    p_player = &players[plyr];
    vy = p_player->UserVY[plagent];
    p_player->UserVY[plagent] = 0;
    return vy;
}

void player_agent_get_user_vect(PlayerIdx plyr, short plagent, struct MapCoords *p_usrv)
{
    PlayerInfo *p_player;

    assert(plyr < PLAYERS_LIMIT);
    assert(plagent >= 0);
    assert(plagent < LOCAL_USERS_MAX_COUNT);

    p_player = &players[plyr];

    p_usrv->X = p_player->UserVX[plagent];
    p_usrv->Z = p_player->UserVZ[plagent];
    p_usrv->Y = p_player->UserVY[plagent];
}

void kill_my_players(PlayerIdx plyr)
{
#if 0
    asm volatile ("call ASM_kill_my_players\n"
        : : "a" (plyr));
#endif
    PlayerInfo *p_player;
    ushort plagent;

    p_player = &players[plyr];
    for (plagent = 0; plagent < AGENTS_SQUAD_MAX_COUNT; plagent++)
    {
        struct Thing *p_agent;

        p_agent = p_player->MyAgent[plagent];
        if ((p_agent->Flag & TngF_Destroyed) == 0)
        {
            if ((p_agent->Flag & TngF_InVehicle) != 0)
                person_self_destruct(p_agent);
            else
                set_person_dead(p_agent, ANIM_PERS_Unkn12);
        }
        p_agent->Flag &= ~(TngF_SelectedAgent|TngF_PlayerAgent);
    }
}

TbBool player_can_toggle_thermal(PlayerIdx plyr)
{
    PlayerInfo *p_player;
    ThingIdx dcthing;

    // Cannot enable in network mode - this would lead to desync
    if (in_network_game)
        return false;
    // Only local player can enable thermal - state is stored outside of players array
    if (plyr != local_player_no)
        return false;

    p_player = &players[plyr];
    dcthing = p_player->DirectControl[mouser];
    if (!person_can_sustain_thermal(dcthing))
        return false;

    return true;
}

void player_toggle_thermal(PlayerIdx plyr)
{
    //TODO thermal view state should be stored in player - now it cannot be used in net games
    if ((ingame.Flags & GamF_ThermalView) == 0) {
        ingame.Flags |= GamF_ThermalView;
    } else {
        ingame.Flags &= ~GamF_ThermalView;
    }
    if ((ingame.Flags & GamF_ThermalView) != 0) {
        play_sample_using_heap(0, 35, FULL_VOL, EQUL_PAN, NORM_PTCH, LOOP_NO, 1);
    }
    // Make zero change to brightness - will reload palette and apply momentary brightness
    change_brightness(0);
}

void player_update_thermal(PlayerIdx plyr)
{
    PlayerInfo *p_player;
    ThingIdx dcthing;

    if (plyr != local_player_no) {
        return;
    }
    if ((ingame.Flags & GamF_ThermalView) == 0) {
        return;
    }

    p_player = &players[plyr];
    dcthing = p_player->DirectControl[mouser];

    if (!person_update_thermal(dcthing))
    {
        ingame.Flags &= ~GamF_ThermalView;
        change_brightness(0);
    }
}

/** Figure out how many agents are attending the mission.
 */
ushort player_agents_place_in_mission_count(PlayerIdx plyr)
{
    PlayerInfo *p_player;
    ushort nagents;

    p_player = &players[plyr];
    if (p_player->DoubleMode)
        nagents = p_player->DoubleMode + 1;
    else
        nagents = 4;

    if (p_player->MissionAgents < (1 << nagents) - 1)
    {
        switch (p_player->MissionAgents)
        {
        case 1:
            nagents = 1;
            break;
        case 3:
            nagents = 2;
            break;
        case 7:
            nagents = 3;
            break;
        }
    }
    return nagents;
}

int place_default_player(PlayerIdx plyr, TbBool replace)
{
#if 0
    int ret;
    asm volatile ("call ASM_place_default_player\n"
        : "=r" (ret) : "a" (plyr), "d" (replace));
    return ret;
#endif
    PlayerInfo *p_player;
    int cor_x, cor_z;
    ushort nagents, plagent;
    short new_type;
    ubyte net_plyr_id;

    nagents = player_agents_place_in_mission_count(plyr);
    if (in_network_game)
        nagents = 4;

    cor_x = TILE_TO_MAPCOORD(default_agent_tiles_x[plyr], 0);
    cor_z = TILE_TO_MAPCOORD(default_agent_tiles_z[plyr], 0);

    net_plyr_id = plyr;
    if (in_network_game)
    {
        if ((net_game_play_flags & NGPF_Unkn20) != 0)
            net_plyr_id = LbRandomAnyShort() & 7;
    }

    p_player = &players[plyr];
    if (in_network_game)
        new_type = group_factions[plyr];
    else
        new_type = -1;

    for (plagent = 0; plagent < nagents; plagent++)
    {
        struct Thing *p_pv_agent;
        struct Thing *p_agent;

        if (in_network_game) {
            cor_x = netgame_agent_pos_x[net_plyr_id][plagent];
            cor_z = netgame_agent_pos_z[net_plyr_id][plagent];
        }
        p_pv_agent = p_player->MyAgent[plagent];
        if ((p_pv_agent == NULL) || ((p_pv_agent->Flag & TngF_Destroyed) != 0) || (replace))
        {
            ThingIdx pv_agent;

            if (p_pv_agent != NULL)
                pv_agent = p_pv_agent->ThingOffset;
            else
                pv_agent = 0;
            p_agent = replace_thing_given_thing_idx(cor_x, 0, cor_z, 1, pv_agent);
            reset_default_player_agent(plyr, plagent, p_agent, new_type);
        }
        cor_x += 256;
    }
    // Fill the rest of agents array, to avoid using leftovers
    for (; plagent < AGENTS_SQUAD_MAX_COUNT; plagent++)
        p_player->MyAgent[plagent] = &things[0];

    playable_agents = AGENTS_SQUAD_MAX_COUNT;
    player_agents_init_prev_weapon(plyr);
    player_agents_clear_weapon_delays(plyr);
    return 0;
}

void place_single_player(void)
{
    ulong n;
    ushort nagents, pl_agents, pl_group;

    nagents = player_agents_place_in_mission_count(local_player_no);

    pl_group = level_def.PlayableGroups[0];
    pl_agents = make_group_into_players(pl_group, local_player_no, nagents, -1);
    if (pl_agents == 0) {
        struct Thing *p_person;
        LOGERR("Player %d group %d playable agents not found amongst %d things",
          (int)local_player_no, (int)pl_group, (int)things_used_head);
        p_person = new_sim_person(513, 1, 513, SubTT_PERS_AGENT);
        p_person->U.UPerson.Group = pl_group;
        p_person->U.UPerson.EffectiveGroup = pl_group;
        pl_agents = make_group_into_players(pl_group, local_player_no, 1, -1);
    } else {
        LOGSYNC("Player %d group %d playable agents found %d expected %d",
          (int)local_player_no, (int)pl_group, (int)pl_agents, (int)nagents);
    }

    n = things_used_head;
    while (n != 0)
    {
        struct Thing *p_thing;

        p_thing = &things[n];
        n = p_thing->LinkChild;
        if ((p_thing->U.UPerson.Group == pl_group) && (p_thing->Type == TT_PERSON)
          && !(p_thing->Flag & TngF_PlayerAgent))
        {
            remove_thing(p_thing->ThingOffset);
            delete_node(p_thing);
        }
    }
    playable_agents = pl_agents;
    if (pl_agents == 0)
      place_default_player(0, 1);
}

void net_player_names_clear(void)
{
    ushort plyr;

    for (plyr = 0; plyr < PLAYERS_LIMIT; plyr++) {
        net_player_names[plyr][0] = '\0';
    }
}

void net_player_name_set(PlayerIdx plyr, const char *nname)
{
    assert(plyr < PLAYERS_LIMIT);
    strncpy(net_player_names[plyr], nname, sizeof(net_player_names[0]));
}

/******************************************************************************/
