#include "pch.h"
#include <Minhook.h>
#include <Windows.h>
#include <cstdio>
#include <string>

FILE* oldStdout;

uintptr_t baseAddress = (uintptr_t)GetModuleHandle(NULL);
uintptr_t GameAssembly = (uintptr_t)GetModuleHandle("GameAssembly.dll");

void createConsole() {
    AllocConsole();
    oldStdout = stdout;
    FILE* f;
    freopen_s(&f, "CONOUT$", "w", stdout);
}

void init() {
    MH_Initialize();
    createConsole();
    printf("Injection Started\n");
}

uintptr_t Camera$$set_fieldOfViewset = 0x22F7450;
void(__fastcall* set_fieldOfView_original)(void*, float, void*);
void __fastcall set_fieldOfView_hook(void* __this, float fov, void* method) {
    printf("FOV Hook Called\n");
    fov = 90;
    return set_fieldOfView_original(__this, fov, method);
}

uintptr_t PlayerInventory$$AddXpOffset = 0x4A3820;
void(__fastcall* add_xp_original)(void*, INT32, void*);
void __fastcall add_xp_hook(void* __this, INT32 amount, void* method) {
    printf("Add Xp Hook Called\n");
    amount = 0;
    return add_xp_original(__this, amount, method);
}

uintptr_t PlayerInventory$$ChangeGoldOffset = 0x4A3860;
void(__fastcall* change_gold_original)(void*, INT32, void*);
void __fastcall change_gold_hook(void* __this, INT32 amount, void* method) {
    printf("Change Gold Hook Called\n");
    amount = 1;
	return change_gold_original(__this, amount, method);
}

uintptr_t TomeData$$GetUpgradeOfferOffset = 0x54AEA0;
void*(__fastcall* tome_get_upgrade_offer_original)(void*, INT32, void*);
void* __fastcall tome_get_upgrade_offer_hook(void* __this, INT32 rarity, void* method) {
	printf("Tome Get Upgrade Offer Hook Called\n");
    rarity = 3;
	return tome_get_upgrade_offer_original(__this, rarity, method);
}


uintptr_t WeaponData$$GetUpgradeOfferOffset = 0x551490;
void* (__fastcall* weapon_get_upgrade_offer_original)(void*, INT32, void*);
void* __fastcall weapon_get_upgrade_offer_hook(void* __this, INT32 rarity, void* method) {
    printf("Weapon Get Upgrade Offer Hook Called\n");
    rarity = 3;
    return weapon_get_upgrade_offer_original(__this, rarity, method);
}

uintptr_t PlayerInventory$$AddUpgradeOffset = 0x4A36A0;
void (__fastcall* player_inventory_add_upgrade_original)(void*, void*, void*, INT32, void*);
void __fastcall player_inventory_add_upgrade_hook(void* __this, void* upgradable, void* upgradeOffer, INT32 rarity, void* method) {
    printf("Player Inventory Upgrade Offer Hook Called\n");
    rarity = 3;
    return player_inventory_add_upgrade_original(__this, upgradable, upgradeOffer, rarity, method);
}

uintptr_t WeaponData$$GetBaseStatOffset = 0x551290;
float(__fastcall* weapon_data_get_base_stat_original)(void*, INT32, void*);
float __fastcall weapon_data_get_base_stat_hook(void* __this, INT32 eStat, void* method) {
    //printf("Weapon Data Get Base Stat Hook Called\n eStat: %d\n", eStat);

    const int DAMAGE_MULTIPLIER_ID = 12;
    const int ATTACK_SPEED_ID = 15;
    const int SIZE_MULTIPLIER_ID = 9;
    const int PROJECTILES_ID = 16;

    
    if (eStat == DAMAGE_MULTIPLIER_ID) {
        return 99999.0f;
	}
    if (eStat == ATTACK_SPEED_ID) {
        return 99999.0f;
    }
    if (eStat == SIZE_MULTIPLIER_ID) {
        return 999.0f;
	}
    if (eStat == PROJECTILES_ID) {
        return 10.0f;
    }
    
    return weapon_data_get_base_stat_original(__this, eStat, method);
}

uintptr_t PlayerStats$$GetStatOffset = 0x403290;
float(__fastcall* player_stats_get_stat_original)(INT32, void*);
float __fastcall player_stats_get_stat_hook(INT32 eStat, void* method) {
    //printf("Player Stats Get Stat Hook Called\n eStat: %d\n", eStat);

	const int MAX_HEALTH_ID = 0;
	const int HEALTH_REGEN_ID = 1;
    const int SHIELD_ID = 2;
	const int ARMOR_ID = 4;
    const int MOVEMENT_SPEED_MULTIPLIER_ID = 25;
	const int EXTRA_JUMPS_ID = 46;
    const int LUCK_ID = 30;
	const int THORNS_ID = 3;

    if (eStat == MAX_HEALTH_ID) {
		return 999999.0f;
    }
    if(eStat == HEALTH_REGEN_ID) {
        return 99999.0f;
	}
    if (eStat == SHIELD_ID) {
        return 999999.0f;
	}
    if (eStat == ARMOR_ID) {
        return 999999.0f;
	}
    if (eStat == MOVEMENT_SPEED_MULTIPLIER_ID) {
        return 5.0f;
    }
    if (eStat == EXTRA_JUMPS_ID) {
        return 99.0f;
    }
    if (eStat == LUCK_ID) {
        return 9999.0f;
    }
    if (eStat == THORNS_ID) {
        return 99999.0f;
	}

    return player_stats_get_stat_original(eStat, method);
}

uintptr_t EnemyStats$$GetHpOffset = 0x3F4BB0;
float(__fastcall* enemy_stats_get_hp_original)(void*, void*);
float __fastcall enemy_stats_get_hp_hook(void* enemy, void* method) {
    //printf("Enemy Stats Get Hp Hook Called\n Value: %f\n", enemy_stats_get_hp_original(enemy, method));
    return 1.0f;
}

uintptr_t StageSummoner$$GetBaseCreditsPerSecondUncappedOffset = 0x4622C0;
float(__fastcall* stage_summoner_get_base_credits_per_second_uncapped_original)(void*, void*);
float __fastcall stage_summoner_get_base_credits_per_second_uncapped_hook(void* __this, void* method) {
    //printf("Stage Summoner Get Base Credits Per Second Uncapped Hook Called\n Value: %f\n", stage_summoner_get_base_credits_per_second_uncapped_original(__this, method));
    return 1000.0f;
}


uintptr_t StageSummoner$$GetBaseCreditsPerSecondOffset = 0x462340;
float(__fastcall* stage_summoner_get_base_credits_per_second_original)(void*, void*);
float __fastcall stage_summoner_get_base_credits_per_second_hook(void* __this, void* method) {
    //printf("Stage Summoner Get Base Credits Per Second Hook Called\n");
    return 1000.0f;
}
uintptr_t StageSummoner$$GetSummonIntervalOffset = 0x4624F0;
float(__fastcall* stage_summoner_get_summon_interval_original)(void*, void*);
float __fastcall stage_summoner_get_summon_interval_hook(void* __this, void* method) {
    //printf("Stage Summoner Get Summon Interval Hook Called\n");
    return 0.0f;
}

uintptr_t SwarmSummoner$$GetBaseCreditsPerSecondOffset = 0x464CA0;
float(__fastcall* swarm_summoner_get_base_credits_per_second_original)(void*, void*);
float __fastcall swarm_summoner_get_base_credits_per_second_hook(void* __this, void* method) {
    //printf("Swarm Summoner Get Base Credits Per Second Hook Called\n");
    return 1000.0f;
}
uintptr_t SwarmSummoner$$GetSummonIntervalOffset = 0x465040;
float(__fastcall* swarm_summoner_get_summon_interval_original)(void*, void*);
float __fastcall swarm_summoner_get_summon_interval_hook(void* __this, void* method) {
    //printf("Swarm Summoner Get Summon Interval Hook Called\n");
    return 0.0f;
}

uintptr_t Potato_TypeInfo_Rva = 0x2FD4108;
const uintptr_t static_fields_offset = 0xB8;
const uintptr_t killCountOffset = 0x64;        // The final offset for the REAL kill count
uintptr_t Potato$$UpdateOffset = 0x3C79D0;
void(__fastcall* potato_update_original)(void* method);
void __fastcall potato_update_hook(void* method) {
    //printf("Potato.Update() hook called! Frame: %d\n", frame_counter++);
    uintptr_t pGlobalManagerAddr = GameAssembly + Potato_TypeInfo_Rva;
    uintptr_t pGlobalManager = *(uintptr_t*)pGlobalManagerAddr;
    if (pGlobalManager == 0) {
        return potato_update_original(method); // Don't do anything if the manager doesn't exist yet.
    }
    else {
        uintptr_t pPlayerStats = *(uintptr_t*)(pGlobalManager + static_fields_offset);
        if (pPlayerStats == 0) {
            return potato_update_original(method); // Don't do anything if the player stats object doesn't exist yet.
        }
        else {
            int* pKillCount = (int*)(pPlayerStats + killCountOffset);
            printf("pTotalKills: %d\n", *pKillCount);

            // *pKillCount = 9999;
            printf("pTotalKills: %d\n", *pKillCount);
        }

    }
    return ;
}

uintptr_t KillsAndGoldCounter$$UpdateKillCounterOffset = 0x4D8560;
void(__fastcall* updkill_original)(void*, void*);
void __fastcall updkill_hook(void* __this, void* method) {
    printf("upd kill Hook Called\n");

    return updkill_original(__this, method);
}

uintptr_t SteamLeaderboardNew$$ctorOffset = 0x3EA430;
void(__fastcall* leaderboard_original)(void*, void*, bool, INT32, INT32, bool, void*);
void __fastcall leaderboard_hook(void* __this, void* name, bool singleBoard, INT32 entriesPerRequest, INT32 desiredNumEntries, bool scanForLegit, void* method) {
    printf("leaderboard kill Hook Called:\n %d, %d, %d, %d", singleBoard, entriesPerRequest, desiredNumEntries, scanForLegit);

    return leaderboard_original(__this, name, singleBoard, entriesPerRequest, desiredNumEntries, scanForLegit, method);
}

uintptr_t PlayerHealth$$KillPlayerOffset = 0x400B40;
void(__fastcall* player_health_kill_player_original)(void*, void*);
void __fastcall player_health_kill_player_hook(void* __this, void* method) {
    printf("Player Health Kill Hook Called\n");

	return player_health_kill_player_original(__this, method);
}

void newHook(uintptr_t targetFunctionOffset, LPVOID hookFastcallFunctionAddress, LPVOID* originalFastcallFunctionAddress) {
    LPVOID target = reinterpret_cast<LPVOID>(GameAssembly + targetFunctionOffset);
    MH_CreateHook(target, hookFastcallFunctionAddress, originalFastcallFunctionAddress);
}

void main() {

    init();

	//workin hooks
    newHook(PlayerStats$$GetStatOffset, &player_stats_get_stat_hook, reinterpret_cast<LPVOID*>(&player_stats_get_stat_original));
    newHook(PlayerInventory$$AddXpOffset, &add_xp_hook, reinterpret_cast<LPVOID*>(&add_xp_original));
	newHook(PlayerInventory$$ChangeGoldOffset, &change_gold_hook, reinterpret_cast<LPVOID*>(&change_gold_original));
    newHook(Camera$$set_fieldOfViewset, &set_fieldOfView_hook, reinterpret_cast<LPVOID*>(&set_fieldOfView_original));
    newHook(TomeData$$GetUpgradeOfferOffset, &tome_get_upgrade_offer_hook, reinterpret_cast<LPVOID*>(&tome_get_upgrade_offer_original));
    newHook(WeaponData$$GetUpgradeOfferOffset, &weapon_get_upgrade_offer_hook, reinterpret_cast<LPVOID*>(&weapon_get_upgrade_offer_original));
    newHook(PlayerInventory$$AddUpgradeOffset, &player_inventory_add_upgrade_hook, reinterpret_cast<LPVOID*>(&player_inventory_add_upgrade_original));
    newHook(WeaponData$$GetBaseStatOffset, &weapon_data_get_base_stat_hook, reinterpret_cast<LPVOID*>(&weapon_data_get_base_stat_original));
    newHook(EnemyStats$$GetHpOffset, &enemy_stats_get_hp_hook, reinterpret_cast<LPVOID*>(&enemy_stats_get_hp_original));
    newHook(StageSummoner$$GetBaseCreditsPerSecondOffset, &stage_summoner_get_base_credits_per_second_hook, reinterpret_cast<LPVOID*>(&stage_summoner_get_base_credits_per_second_original));
    newHook(SwarmSummoner$$GetBaseCreditsPerSecondOffset, &swarm_summoner_get_base_credits_per_second_hook, reinterpret_cast<LPVOID*>(&swarm_summoner_get_base_credits_per_second_original));
    newHook(StageSummoner$$GetSummonIntervalOffset, &stage_summoner_get_summon_interval_hook, reinterpret_cast<LPVOID*>(&stage_summoner_get_summon_interval_original));
    newHook(SwarmSummoner$$GetSummonIntervalOffset, &swarm_summoner_get_summon_interval_hook, reinterpret_cast<LPVOID*>(&swarm_summoner_get_summon_interval_original));
    newHook(SteamLeaderboardNew$$ctorOffset, &leaderboard_hook, reinterpret_cast<LPVOID*>(&leaderboard_original));
    /*

    */

    //testing
    //newHook(KillsAndGoldCounter$$UpdateKillCounterOffset, &updkill_hook, reinterpret_cast<LPVOID*>(&updkill_original));
    //newHook(Potato$$UpdateOffset, &potato_update_hook, reinterpret_cast<LPVOID*>(&potato_update_original));

    //newHook(PlayerHealth$$KillPlayerOffset, &player_health_kill_player_hook, reinterpret_cast<LPVOID*>(&player_health_kill_player_original));
    //newHook(StageSummoner$$GetBaseCreditsPerSecondUncappedOffset, &stage_summoner_get_base_credits_per_second_uncapped_hook, reinterpret_cast<LPVOID*>(&stage_summoner_get_base_credits_per_second_uncapped_original));

    MH_EnableHook(MH_ALL_HOOKS);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        CreateThread(0, 0, (LPTHREAD_START_ROUTINE)main, 0, 0, 0);
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}