#pragma once
#include <array>

constexpr int kLevelStart = 1;
constexpr int kLevelMax = 99;
constexpr int kXpForLevelUp = 25;
constexpr int kXpGrowthFactor = 25;
constexpr int kHpGrowthFactor = 25;
constexpr int kMpGrowthFactor = 25;
constexpr int kDmgGrowthFactor = 5;
constexpr int kDmgToHealFactor = 2;
constexpr int kSpeedGrowthFactor = 1;
constexpr int kBasicSpeed = 2;
constexpr int kBasicHp = 25;
constexpr int kBasicDmg = 5;
constexpr int kBasicMp = 25;
constexpr int kXpForKilling = 25;
constexpr int kVisionRadius = 4;
constexpr int kMpRestorePerTurn = 5;

constexpr int kAbilCount = 4;
constexpr const char* kAStrike = "Area Strike";
constexpr const char* kRAtt = "Ranged Attack";
constexpr const char* kSHeal = "Self Heal";
constexpr const char* kTp = "Teleport";

constexpr std::array<const char*, 4> kAbilityNames = {
	kAStrike, kRAtt, kSHeal, kTp
};

constexpr int kAreaRad = 1;
constexpr int kAreaRadFactor = 1;
constexpr int kAreaDmg = 10;
constexpr int kAreaCost = 15;

constexpr int kRangedRad = 3;
constexpr int kRangedDmg = 10;
constexpr int kRangedDmgFactor = 5;
constexpr int kRangedCost = 15;

constexpr int kHealAmount = 5;
constexpr int kHealFactor = 5;
constexpr int kHealCost = 10;

constexpr int kTeleportRad = 5;
constexpr int kTeleportCost = 25;
constexpr int kTeleportCostFactor = 3;
constexpr int kTeleportCostMin = 5;

constexpr int kMaxStatusPerCell = 2;

constexpr int kSlowdownTurns = 1;

constexpr int kOverloadStacks = 1;

constexpr int kBurningTurns = 3;
constexpr int kBurningDmg = 2;

constexpr int kShieldAmount = 5;

constexpr int kMinWidth = 10;
constexpr int kMinHeight = 10;
constexpr int kMaxWidth = 30;
constexpr int kMaxHeight = 30;

constexpr char kMoveUp = 'W';
constexpr char kMoveLeft = 'A';
constexpr char kMoveDown = 'S';
constexpr char kMoveRight = 'D';
constexpr char kSkip = 'X';

constexpr char kEmptyCell = '.';
constexpr char kArena = '*';
constexpr char kWallCell = '#';
constexpr char kInvisibleCell = '?';
constexpr char kPlayer = 'P';
constexpr char kEnemy = 'E';
constexpr char kAlly = 'A';
constexpr const char* kMergeOffset = "  ";

constexpr const char* kColorDefault = "\033[0m";
constexpr const char* kColorRed = "\033[31m";
constexpr const char* kColorGreen = "\033[32m";
constexpr const char* kColorYellow = "\033[33m";
constexpr const char* kColorCyan = "\033[36m";
constexpr const char* kColorCursor = "\033[7m";
constexpr const char* kClearScreen = "\033[2J\033[H";

constexpr unsigned kHashPrime1 = 16127;
constexpr unsigned kHashPrime2 = 31337;
constexpr unsigned kHashMix = 65537;
constexpr unsigned kWallSalt = 1009;
constexpr unsigned kMoveCostSalt = 2003;

constexpr unsigned kCellStatusSalt = 3001;
constexpr int kCellOneStatusChance = 15;
constexpr int kCellTwoStatusChance = 5;

constexpr int kWallPercentage = 20;
constexpr int kBaseCostPercentage = 70;
constexpr int kMinMoveCost = 2;
constexpr int kMaxMoveCost = 5;

constexpr int kEnemyRankStep = 2;
constexpr int kCellOneStatusChanceStep = 3;
constexpr int kCellTwoStatusChanceStep = 2;
constexpr int kCellOneStatusChanceMax = 45;
constexpr int kCellTwoStatusChanceMax = 25;
constexpr unsigned kLevelSeedStep = 7919;
constexpr const char* kLevelsDirectoryPath = "levels";
constexpr const char* kLevelFileExtension = ".txt";

constexpr int kStepDelayMs = 250;
constexpr const char* kFixedModeName = "Fixed";
constexpr const char* kRandomModeName = "Random";
constexpr const char* kInfiniteModeName = "Infinite";
constexpr int kRandomLevelCount = 3;
constexpr int kGeneratedWidth = 15;
constexpr int kGeneratedHeight = 15;
constexpr const char* kFixedSaveFilePath = "fixed.sav";
constexpr const char* kInfiniteSaveFilePath = "infinite.sav";
constexpr const char* kControlsFilePath = "controls.cfg";
constexpr const char* kSaveFilePath = "savegame.sav";

constexpr int kSaveFormatVersion = 1;
constexpr int kMaxAbilityUpgrades = kLevelMax;
