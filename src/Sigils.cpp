#include "stdafx.h"

// Base item indexes for sigils (you said 2504-2508)
const int SIGIL_BASE_MIN = 2504;
const int SIGIL_BASE_MAX = 2508;

// (thmod) Chances below are out of 100'000: 1000 = 1%
const int DropChanceBase = 100'000;

static int SigilDropChance(bool fromBoss)
{
    switch (GameMode) {
    case GM_EASY:      return fromBoss ?  500 : 150;
    case GM_HARD:      return fromBoss ? 1250 : 200;
    case GM_SURVIVAL:  return fromBoss ? 1250 : 215;
    case GM_HARDCORE:  return fromBoss ? 1500 : 165;
    case GM_IRONMAN:
    case GM_SPEEDRUN:
    case GM_NIGHTMARE: return fromBoss ? 2000 : 245;
    default:           return fromBoss ? 1000 : 155; // Normal
    }
}

//----- (thmod) -----------------------------------------------------------
// Elixirs from monsters (not bosses). They used to share the pool with all other items, so the
// chance depended on the class and the stats of the hero; now it is the same for everyone.
void TryToDropElixir(int monsterIndex, bool sendMsg)
{
    const Monster& monster = Monsters[monsterIndex];
    if (Difficulty == DL_0_HORROR) return;
    if (Players[CurrentPlayerIndex].gameChanger & BIT(GC_7_PROHIBITION)) return;
    if (monster.BasePtr->ItemDropSpecials & 0xC000) return; // monsters without drop or with a fixed unique

    int chance = by(Difficulty, 0, 200, 210, 210, 220, 220, 220, 220, 230);
    switch (GameMode) {
    case GM_HARDCORE:  chance +=  50; break;
    case GM_HARD:      chance += 100; break;
    case GM_SURVIVAL:  chance += 120; break;
    case GM_IRONMAN:
    case GM_SPEEDRUN:
    case GM_NIGHTMARE: chance +=  30; break;
    }
    if (RNG(DropChanceBase) >= chance) return;

    // the spectral one keeps its old share: 1/9 of a single stat elixir, from monsters of level 63+
    const int elixir = monster.MonsterLevel >= BaseItems[BI_20_SPECTRAL_ELIXIR].itemLevel && RNG(37) == 0
        ? BI_20_SPECTRAL_ELIXIR
        : BI_87_ELIXIR_OF_STRENGTH + RNG(4);
    SpawnSomethingQlvl(elixir, monster.Row, monster.Col, MonsterDropLevel(monsterIndex), sendMsg);
}

//----- (th4) -------------------------------------------------------------
void TryToDropSigil(int row, int col, bool fromBoss)
{
    if (RNG(DropChanceBase) < SigilDropChance(fromBoss))
    {
        int sigilIndex = BI_2504_SIGIL_FIRST + (GetRndSeed() % 5);
        int qlvl = ItemLevelByDungeonLevel();

        // Use the same pattern as CreatePepinRing
        int itemIndex = -1;
        if (GetItemSpace(row, col, itemIndex))
        {
            // Parameters: itemIndex, baseItemIndex, seed, qlvl*2, chance, isGoodMagic, allowDup, delta, identified, playerMask, magicFind, rare, genVersion, uniqIndex, difficulty
            SetupAllItems(itemIndex, sigilIndex, GetRndSeed(), qlvl * 2, 1, 1, 0, 0, false, 0, 0, 0, -1, 0, Difficulty);

            if (NetItem) NetSendCmdDItem(FALSE, itemIndex);
        }
    }
}