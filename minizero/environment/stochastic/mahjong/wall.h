#pragma once

#include "mjconfig.h"
#include <string>
#include <vector>

using std::string;
using std::vector;

class Wall {
public:
    Wall(const int& iSeed = -1);

public:
    inline int getTileFromFront() { return m_vTiles[m_iFrontIndex++]; }
    inline int getTileFromRear() { return m_vTiles[--m_iRearIndex]; }
    inline bool isEnd() const { return static_cast<int>(TOTAL_TILE_COUNT) - m_iRearIndex + m_iFrontIndex >= m_iUsedTileCountforGame; }
    inline void setTileCountUsedInGame(const int& iTileCount) { m_iUsedTileCountforGame = iTileCount; }
    inline int getLeftDrawCount() const { return m_iRearIndex - m_iFrontIndex - static_cast<int>(TOTAL_TILE_COUNT) + m_iUsedTileCountforGame; }

    string getSgfString() const;
    string toString() const;
    inline int getTile(const int i) const { return m_vTiles.at(i); }
    inline vector<int> getTiles() const { return m_vTiles; }
    inline int getSeed() const { return m_iSeed; }

private:
    int m_iSeed;
    vector<int> m_vTiles;
    int m_iFrontIndex;
    int m_iRearIndex;
    int m_iUsedTileCountforGame;
};
