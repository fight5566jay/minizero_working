#include "meldTile.h"
#include <cassert>
#include <iostream>
#include <string>
using std::cerr;
using std::endl;
using std::string;

MeldTile::MeldTile() : m_oTargetTile(Tile()), m_oMoveType(MoveType::Move_Size), m_iTargetPlayer(-1)
{
    std::cerr << "[MeldTile::MeldTile] Don't use default constructor, use MeldTile::MeldTile(const Tile& , const MoveType& , const Player& ) instead." << std::endl;
    assert(m_oMoveType != MoveType::Move_Size);
}

MeldTile::MeldTile(const Tile& oTargetTile, const MoveType& oMoveType, const int& iTargetPlayer) : m_oTargetTile(oTargetTile), m_oMoveType(oMoveType), m_iTargetPlayer(iTargetPlayer)
{
    // Check legality of the input parameters.
    switch (m_oMoveType) {
        case MoveType::Move_EatRight:
            assert(oTargetTile.isSuit() && oTargetTile.getRank() >= 2);
            break;
        case MoveType::Move_EatMiddle:
            assert(oTargetTile.isSuit() && oTargetTile.getRank() >= 1 && oTargetTile.getRank() <= MAX_SUIT_RANK - 1);
            break;
        case MoveType::Move_EatLeft:
            assert(oTargetTile.isSuit() && oTargetTile.getRank() <= MAX_SUIT_RANK - 2);
            break;
        case MoveType::Move_Pong:
        case MoveType::Move_Kong:
        case MoveType::Move_DarkKong:
            assert(!oTargetTile.isNull());
            break;
        // case MoveType::Move_Size:
        default:
            std::cerr << "[MeldTile::MeldTile] Illegal move type: " << getMeldString() << std::endl;
            assert(false);
            break;
    }
}

MeldTile::MeldTile(const string& sInput) : m_iTargetPlayer(-1)
{
    assert(!sInput.empty());

    // parse the input string
    // char cTileType = sInput.at(sInput.length() - 1);
    char cTileType = sInput.back();
    int iTileType;
    if (isupper(cTileType)) {
        iTileType = cTileType - 'A' + SUIT_COUNT;
    } else if (islower(cTileType)) {
        iTileType = cTileType - 'a';
    } else {
        std::cerr << "[MeldTile::MeldTile] illegal input string: " << sInput << std::endl;
        assert(isupper(cTileType) || islower(cTileType));
    }

    // setup m_oTargetTile
    int iTargetTileRank = sInput[0] - '0';
    m_oTargetTile = Tile(iTileType, iTargetTileRank);

    // setup m_oMoveType
    int iNextTileRank = sInput[1] - '0';
    if (sInput.length() == 5) {                    // 2222m
        m_oMoveType = MoveType::Move_Kong;         // BUG: darkKong?
    } else if (iNextTileRank == iTargetTileRank) { // 222m
        m_oMoveType = MoveType::Move_Pong;
    } else if (iTargetTileRank - iNextTileRank == 2) { // 312m
        m_oMoveType = MoveType::Move_EatRight;
    } else if (iTargetTileRank - iNextTileRank == 1) { // 213m
        m_oMoveType = MoveType::Move_EatMiddle;
    } else if (iTargetTileRank - iNextTileRank == -1) { // 123m
        m_oMoveType = MoveType::Move_EatLeft;
    }
}

vector<Tile> MeldTile::getTiles() const
{
    if (m_oMoveType == MoveType::Move_Pass) {
        return vector<Tile>();
    }

    vector<Tile> vTiles;
    vTiles.reserve(MAX_TILE_COUNT_IN_ONE_MELD);
    vTiles.push_back(m_oTargetTile);

    switch (m_oMoveType) {
        case MoveType::Move_EatRight:
            vTiles.push_back(m_oTargetTile - 2);
            vTiles.push_back(m_oTargetTile - 1);
            break;
        case MoveType::Move_EatMiddle:
            vTiles.push_back(m_oTargetTile - 1);
            vTiles.push_back(m_oTargetTile + 1);
            break;
        case MoveType::Move_EatLeft:
            vTiles.push_back(m_oTargetTile + 1);
            vTiles.push_back(m_oTargetTile + 2);
            break;
        case MoveType::Move_Pong:
            vTiles.push_back(m_oTargetTile);
            vTiles.push_back(m_oTargetTile);
            break;
        case MoveType::Move_Kong:
        case MoveType::Move_DarkKong:
            vTiles.push_back(m_oTargetTile);
            vTiles.push_back(m_oTargetTile);
            vTiles.push_back(m_oTargetTile);
            break;
        // case MoveType::Move_Size:
        default:
            std::cerr << "[MeldTile::getTiles] Illegal meld type: " << getMeldString() << std::endl;
            assert(m_oMoveType != MoveType::Move_Size);
            break;
    }

    return vTiles;
}

Tile MeldTile::getMinRankTile() const
{
    switch (m_oMoveType) {
        case MoveType::Move_Pass:
            return Tile();
        case MoveType::Move_EatRight:
            return m_oTargetTile - 2;
        case MoveType::Move_EatMiddle:
            return m_oTargetTile - 1;
        case MoveType::Move_EatLeft:
        case MoveType::Move_Pong:
        case MoveType::Move_Kong:
        case MoveType::Move_DarkKong:
            return m_oTargetTile;
        // case MoveType::Move_Size:
        default:
            std::cerr << "[MeldTile::getMinRankTile] Illegal meld type: " << getMeldString() << std::endl;
            break;
    }

    assert(m_oMoveType != MoveType::Move_Size);
    return Tile();
}

void MeldTile::upgradeKong()
{
    assert(m_oMoveType == MoveType::Move_Pong);
    m_oMoveType = MoveType::Move_Kong;
}

string MeldTile::toString() const
{
    if (m_oMoveType == MoveType::Move_Pass) {
        //[BUG]it should be happen
        // need to seperate enum class to MoveType (meld tiles (n.)) and MakeMoveType(meld (vt.))
        return "Pass";
    }

    if (m_oMoveType == MoveType::Move_Size) {
        return "UnknownMeld";
    }

    string str;
    vector<Tile> vTiles = getTiles();
    assert(!vTiles.empty());
    for (Tile oTile : vTiles) {
        str += std::to_string(oTile.getRank());
    }
    str += vTiles[0].getTileTypeStr();
    return str;
}

string MeldTile::getMeldString() const
{
    switch (m_oMoveType) {
        case MoveType::Move_Pass:
            return "Pass";
        case MoveType::Move_EatRight:
            return "EatRight";
        case MoveType::Move_EatMiddle:
            return "EatMiddle";
        case MoveType::Move_EatLeft:
            return "EatLeft";
        case MoveType::Move_Pong:
            return "Pong";
        case MoveType::Move_Kong:
            return "Kong";
        case MoveType::Move_DarkKong:
            return "DarkKong";
        case MoveType::Move_Size:
            return "Undefined";
        default:
            break;
    }
    return "Unknown";
}
