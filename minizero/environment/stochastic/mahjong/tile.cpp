#include "tile.h"
#include <cassert>
#include <iostream>
using std::cerr;
using std::endl;
bool Tile::g_bFirstSetup = true;
int Tile::g_vTileIds[MAX_RANK + 2];

Tile::Tile() : m_iIndex(-1)
{
    if (g_bFirstSetup) {
        _init();
        g_bFirstSetup = false;
    }
}

Tile::Tile(const int& iTileIndex, const bool& bIsRedDora) : m_iIndex(iTileIndex), m_bIsRedDora(bIsRedDora)
{
    assert(iTileIndex >= 0 && iTileIndex < DIFF_TILE_COUNT);

    // the rank of red dora should be 5.
    // equals to assert(!(m_bIsRedDora && iRank != 5));
    assert(!m_bIsRedDora || getRank() == 5);

    if (g_bFirstSetup) {
        _init();
        g_bFirstSetup = false;
    }
}

Tile::Tile(const int& iTileType, const int& iRank, const bool& bIsRedDora) : m_bIsRedDora(bIsRedDora)
{
    /*
    iTileType: 0, 1, 2 for suit tiles; 3 for honor tiles
    iRank: 1-9 for suit tiles; 1-7 for honor tiles
    */

    // the rank of red dora should be 5.
    // equals to assert(!(m_bIsRedDora && iRank != 5));
    assert(!m_bIsRedDora || iRank == 5);

    if (g_bFirstSetup) {
        _init();
        g_bFirstSetup = false;
    }

    if (iTileType >= 0 && iTileType < SUIT_COUNT) {
        assert(iRank >= 1 && iRank <= MAX_SUIT_RANK);
        m_iIndex = iTileType * MAX_SUIT_RANK + iRank - 1;
    } else if (iTileType < TILE_TYPE_COUNT) {
        assert(iRank >= 1 && iRank <= MAX_HONOR_RANK);
        m_iIndex = DIFF_SUIT_TILE_COUNT + (iTileType - SUIT_COUNT) * MAX_HONOR_RANK + iRank - 1;
    } else {
        std::cerr << "[Tile::Tile] invalid iTileType: iTileType = " << iTileType << ", but the valid range is [0, " << TILE_TYPE_COUNT - 1 << "]" << std::endl;
        assert(iTileType >= 0 && iTileType <= (TILE_TYPE_COUNT - 1));
    }
}

Tile::Tile(const string& sTile)
{
    if (g_bFirstSetup) {
        _init();
        g_bFirstSetup = false;
    }

    // [Format] (integer)(a~z||A~Z)
    // The first integer is tile's rank, where 0 represents red 5 (aka dora).
    // If the last char is lower case (a~z), then the tile is a suit tile.
    // If the last char is upper case (A~Z), then the tile is a honor tile.
    // [TODO] make three versions: general ver (abc, ABC), japanese ver (m, p, s, z), chinese ver (t, w, s, z)

    assert(!sTile.empty());
    size_t strLen = sTile.length();
    char cType = sTile[strLen - 1];

    int iRank = std::stoi(sTile.substr(0, strLen - 1).c_str());
    if (islower(cType)) { // suit
        int iType = cType - 'a';
        assert(iType >= 0 && iType < SUIT_COUNT);
        m_bIsRedDora = (iRank == 0);
        int iRealRank = m_bIsRedDora ? 5 : iRank; // red dora is represented as 0 in the input string, but it will be converted to 5 when constructing the tile, since red dora has the same rank as normal 5.
        m_iIndex = iType * MAX_SUIT_RANK + iRealRank - 1;
    } else { // honor
        int iType = cType - 'A' /* + SUIT_COUNT*/;
        assert(iType >= 0 && iType < HONOR_COUNT);
        m_iIndex = DIFF_SUIT_TILE_COUNT + iType * MAX_HONOR_RANK + iRank - 1;
    }
}

int Tile::getTileType() const
{
    if (isNull())
        return -1;
    if (isSuit())
        return m_iIndex / MAX_SUIT_RANK;                                    // ex: input: 15, output:15 / 9 = 1
    return SUIT_COUNT + (m_iIndex - DIFF_SUIT_TILE_COUNT) / MAX_HONOR_RANK; // ex: input: 33, output: 3 + (33-9*3) / 7 = 3
}

int Tile::getRank() const
{
    if (isNull())
        return -1;
    if (isSuit())
        return m_iIndex % MAX_SUIT_RANK + 1;                       // ex: input: 15, output:15 % 9 + 1 = 7
    return (m_iIndex - DIFF_SUIT_TILE_COUNT) % MAX_HONOR_RANK + 1; // ex: input: 33, output:(33-9*3) % 7 + 1 = 7
}

string Tile::toString() const
{
    if (isNull())
        return "()";

    string str("(");
    char cRank = '0' + getRank();
    str += cRank;
    str += getTileTypeStr();
    str.append(")");
    return str;
}

bool Tile::tileIdIsSetupped()
{
    return g_vTileIds[2] == SAME_TILE_COUNT + 1;
}

int Tile::getId(const int& iRank)
{
    assert(iRank > 0 && iRank <= MAX_RANK + 1);
    if (!tileIdIsSetupped()) {
        setupTileIds();
    }
    return g_vTileIds[iRank];
}

int Tile::getDivId()
{
    if (!tileIdIsSetupped()) {
        setupTileIds();
    }
    return g_vTileIds[2];
}

char Tile::getTileTypeStr() const
{
    return isSuit() ? 'a' + getTileType() : 'A' + getTileType() - SUIT_COUNT;
}

Tile Tile::sgfIdToTile(const int& iTile)
{
    int iType = iTile / SGF_SYMBOL_PLACE - 1;
    int iRank = (iTile / SGF_NUMBER_PLACE) % 10;
    return Tile(iType, iRank);
}

void Tile::_init()
{
    setupTileIds();
}

void Tile::setupTileIds()
{
    if (tileIdIsSetupped()) {
        // already setup
        return;
    }

    int id = 1;
    const int mul = SAME_TILE_COUNT + 1;
    g_vTileIds[0] = -1;
    for (int i = 1; i <= MAX_RANK + 2; i++) {
        g_vTileIds[i] = id;
        id *= mul;
    }
}
