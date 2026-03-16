#pragma once
#include <algorithm> // std::max
#include <cstdint>   // uint32_t

constexpr const uint32_t PLAYER_NUM = 4;

// Tile related
constexpr const uint32_t SUIT_COUNT = 3;
constexpr const uint32_t MAX_SUIT_RANK = 9;
constexpr const uint32_t DIFF_SUIT_TILE_COUNT = SUIT_COUNT * MAX_SUIT_RANK;
constexpr const uint32_t RED_TILE_COUNT = 3;
constexpr const uint32_t HONOR_COUNT = 1;
constexpr const uint32_t TILE_TYPE_COUNT = SUIT_COUNT + HONOR_COUNT;
constexpr const uint32_t MAX_WIND_NUM = 4;
constexpr const uint32_t MAX_DRAGON_NUM = 3;
constexpr const uint32_t MAX_HONOR_RANK = MAX_WIND_NUM + MAX_DRAGON_NUM;
constexpr const uint32_t MAX_RANK = std::max(MAX_SUIT_RANK, MAX_HONOR_RANK);
constexpr const uint32_t DIFF_TILE_COUNT = DIFF_SUIT_TILE_COUNT + MAX_HONOR_RANK * HONOR_COUNT;
constexpr const uint32_t SAME_TILE_COUNT = 4;
constexpr const uint32_t TOTAL_TILE_COUNT = DIFF_TILE_COUNT * SAME_TILE_COUNT;

// Hand related
constexpr const uint32_t NEED_MELD_COUNT = 4;
constexpr const uint32_t NEED_PAIR_COUNT = 1;
constexpr const uint32_t MAX_HAND_TILE_COUNT = NEED_MELD_COUNT * 3 + NEED_PAIR_COUNT * 2;
constexpr const uint32_t INIT_HAND_TILE_COUNT = MAX_HAND_TILE_COUNT - 1;

// sgf related
constexpr const uint32_t SGF_SYMBOL_PLACE = 100;
constexpr const uint32_t SGF_NUMBER_PLACE = 10;
constexpr const uint32_t SGF_TILE_ID_PLACE = 1;

// others
constexpr const uint32_t NONPICKABLE_TILE_COUNT = 14;    // Wall related. Japanese rules
constexpr const uint32_t MAX_TILE_COUNT_IN_ONE_MELD = 4; // Meld related.
