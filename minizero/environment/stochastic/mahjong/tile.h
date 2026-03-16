#pragma once
#include "mjconfig.h"
#include <cassert>
#include <string>
//#include "../Base/Tools.h"
using std::string;

class Tile {
public:
    Tile();
    Tile(const int& iTileIndex, const bool& bIsRedDora = false);
    Tile(const int& tileType, const int& rank, const bool& bIsRedDora = false);
    Tile(const string& sTile);

    int getTileType() const;
    int getRank() const;
    inline bool isNull() const { return m_iIndex < 0; }
    inline bool isHonor() const { return m_iIndex >= static_cast<int>(DIFF_SUIT_TILE_COUNT); }
    inline bool isSuit() const { return m_iIndex >= 0 && m_iIndex < static_cast<int>(DIFF_SUIT_TILE_COUNT); }
    string toString() const;
    static bool tileIdIsSetupped();
    static int getId(const int& iRank);
    static int getDivId();
    inline int getSgfId() const { return (getTileType() + 1) * SGF_SYMBOL_PLACE + getRank() * SGF_NUMBER_PLACE; }
    char getTileTypeStr() const;

    inline void operator=(const int& rhs) { m_iIndex = rhs; }
    inline bool operator==(const int& rhs) const { return m_iIndex == rhs; }
    inline bool operator!=(const int& rhs) const { return !(*this == rhs); }
    inline Tile operator+(const int& rhs) const { return Tile(m_iIndex + rhs); }
    inline Tile operator-(const int& rhs) const { return Tile(m_iIndex - rhs); }
    inline operator int() const { return m_iIndex; }

    inline static Tile sgfIdToTile(const string& sTile) { return sgfIdToTile(std::stoi(sTile)); }
    static Tile sgfIdToTile(const int& iTile);

    static void setupTileIds();

private:
    void _init();

private:
    static bool g_bFirstSetup;
    static int g_vTileIds[MAX_RANK + 2];

protected:
    int m_iIndex;
    bool m_bIsRedDora;
};
