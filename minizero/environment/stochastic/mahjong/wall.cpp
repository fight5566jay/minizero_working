#include "wall.h"
#include <algorithm>
#include <cassert>
#include <ctime>
#include <iostream>
#include <random>
#include <sstream>
using std::stringstream;

Wall::Wall(const int& iSeed) : m_iSeed(iSeed)
{
    m_vTiles.clear();
    // suit
    for (int i = 1; i <= SUIT_COUNT; i++)
        for (int j = 1; j <= MAX_SUIT_RANK; j++)
            for (int k = 0; k < SAME_TILE_COUNT; k++)
                m_vTiles.push_back(i * 100 + j * 10 + k);
    // honor
    for (int i = SUIT_COUNT + 1; i <= TILE_TYPE_COUNT; i++)
        for (int j = 1; j <= MAX_HONOR_RANK; j++)
            for (int k = 0; k < SAME_TILE_COUNT; k++)
                m_vTiles.push_back(i * 100 + j * 10 + k);

    // std::random_shuffle(m_vTiles.begin(), m_vTiles.end());//until c++11
    std::random_device rd;
    std::mt19937 gen(rd());
    if (iSeed > 0) {
        gen.seed(iSeed);
    }
    std::shuffle(m_vTiles.begin(), m_vTiles.end(), gen);
    m_iFrontIndex = 0;
    m_iRearIndex = TOTAL_TILE_COUNT;
    m_iUsedTileCountforGame = TOTAL_TILE_COUNT - NONPICKABLE_TILE_COUNT;
    // std::cerr << "[Wall]" << std::endl << getSgfString() << std::endl;
}

string Wall::getSgfString() const
{
    if (m_iFrontIndex != 0) {
        std::cerr << "[Wall::getSgfString]Only use before first get tile!!" << std::endl;
        exit(1);
    }

    stringstream ss;
    string str = "SQRWALL";
    for (int i = 0; i < TOTAL_TILE_COUNT; i++) {
        string sTile = std::to_string(m_vTiles.at(i));
        str.append("[" + sTile + "]");
    }
    return str;
}

string Wall::toString() const
{
    if (m_iFrontIndex != 0) {
        std::cerr << "[Wall::toString]Only use before first get tile!!" << std::endl;
        assert(m_iFrontIndex == 0);
    }

    stringstream ss;
    ss << "SQRWALL:";
    for (int i = 0; i < TOTAL_TILE_COUNT; i++) {
        ss << "[" << m_vTiles.at(i) << "]";
    }
    return ss.str();
}
