#include "move.h"
#include <iostream>
#include <string>
using std::cerr;
using std::endl;
using std::string;

/*MoveType Move::toMoveType(const MeldType& oMeldType)
{
    switch (oMeldType) {
    case MeldType::Meld_EatRight:
        return MoveType::Move_EatRight;
    case MeldType::Meld_EatMiddle:
        return MoveType::Move_EatMiddle;
    case MeldType::Meld_EatLeft:
        return MoveType::Move_EatLeft;
    case MeldType::Meld_Pong:
        return MoveType::Move_Pong;
    case MeldType::Meld_Kong:
        return MoveType::Move_Kong;
    case MeldType::Meld_DarkKong:
        return MoveType::Move_DarkKong;
    case MeldType::Meld_Pass:
        return MoveType::Move_Pass;
    default:
        return MoveType::Move_Size;
    }
}*/

Move::Move(const MoveType& oMoveType, const vector<Tile>& vTiles, const int& iPlayer, const int& iRelatedPlayer) : m_oMoveType(oMoveType), m_vTiles(vTiles), m_iMainPlayer(iPlayer), m_iRelatedPlayer(iRelatedPlayer)
{
    _arrangeTilesForEatMove();
}

Move::Move(const MoveType& oMoveType, const Tile& oTile, const int& iPlayer, const int& iRelatedPlayer) : m_oMoveType(oMoveType), m_vTiles({oTile}), m_iMainPlayer(iPlayer), m_iRelatedPlayer(iRelatedPlayer)
{
    _arrangeTilesForEatMove();
}

string Move::toString() const
{
    switch (m_oMoveType) {
        case MoveType::Move_Init:
            return "Init";
        case MoveType::Move_Pass:
            return "Pass";
        case MoveType::Move_Draw:
            return "M" + m_vTiles.at(0).toString();
        case MoveType::Move_Throw:
            return "T" + m_vTiles.at(0).toString();
        case MoveType::Move_EatRight:
            return "ER" + m_vTiles.at(0).toString();
        case MoveType::Move_EatMiddle:
            return "EM" + m_vTiles.at(0).toString();
        case MoveType::Move_EatLeft:
            return "EL" + m_vTiles.at(0).toString();
        case MoveType::Move_Pong:
            return "P" + m_vTiles.at(0).toString();
        case MoveType::Move_Kong:
            return "K" + m_vTiles.at(0).toString();
        case MoveType::Move_DarkKong:
            return "DK" + m_vTiles.at(0).toString();
        case MoveType::Move_UpgradeKong:
            return "UK" + m_vTiles.at(0).toString();
        case MoveType::Move_WinByOther:
        case MoveType::Move_WinBySelf:
            return "W";
        case MoveType::Move_Riichi:
            return "R";
        case MoveType::Move_DrawUselessTile:
            return "M0";
        case MoveType::Move_Size:
            return "Unknown";
        default:
            std::cerr << "[Move::toString] Illegal type!" << std::endl;
            assert(0);
            return string();
    }
    return string();
}

void Move::_arrangeTilesForEatMove()
{
    if (m_oMoveType == MoveType::Move_EatRight || m_oMoveType == MoveType::Move_EatMiddle || m_oMoveType == MoveType::Move_EatLeft) {
        assert(m_vTiles.size() == 3 || m_vTiles.size() == 1);

        if (m_vTiles.size() == 3) {
            // Find the order of the three tiles.
            Tile oBig, oMid, oSmall;
            if (m_vTiles[0] < m_vTiles[1] && m_vTiles[0] < m_vTiles[2]) {
                oSmall = m_vTiles[0];
                if (m_vTiles[1] < m_vTiles[2]) {
                    // 0 < 1 < 2
                    oMid = m_vTiles[1];
                    oBig = m_vTiles[2];
                } else {
                    // 0 < 2 < 1
                    oMid = m_vTiles[2];
                    oBig = m_vTiles[1];
                }
            } else if (m_vTiles[1] < m_vTiles[0] && m_vTiles[1] < m_vTiles[2]) {
                oSmall = m_vTiles[1];
                if (m_vTiles[0] < m_vTiles[2]) {
                    // 1 < 0 < 2
                    oMid = m_vTiles[0];
                    oBig = m_vTiles[2];
                } else {
                    // 1 < 2 < 0
                    oMid = m_vTiles[2];
                    oBig = m_vTiles[0];
                }
            } else {
                oSmall = m_vTiles[2];
                if (m_vTiles[0] < m_vTiles[1]) {
                    // 2 < 0 < 1
                    oMid = m_vTiles[0];
                    oBig = m_vTiles[1];
                } else {
                    // 2 < 1 < 0
                    oMid = m_vTiles[1];
                    oBig = m_vTiles[0];
                }
            }

            // Rearrange: put the target tile at the first element of the vector, and the other two tiles in the right order.
            switch (m_oMoveType) {
                case MoveType::Move_EatRight:
                    m_vTiles = {oBig, oSmall, oMid};
                    break;
                case MoveType::Move_EatMiddle:
                    m_vTiles = {oMid, oSmall, oBig};
                    break;
                case MoveType::Move_EatLeft:
                    m_vTiles = {oSmall, oMid, oBig};
                    break;
                default:
                    // It could be other move types, but we don't care about the order of the tiles for those move types.
                    // Hence, doing nothing is fine.
                    break;
            }

        } else if (m_vTiles.size() == 1) {
            // only target tile is given, we can infer the other two tiles.
            switch (m_oMoveType) {
                case MoveType::Move_EatRight:
                    m_vTiles.push_back(m_vTiles[0] - 2);
                    m_vTiles.push_back(m_vTiles[0] - 1);
                    break;
                case MoveType::Move_EatMiddle:
                    m_vTiles.push_back(m_vTiles[0] - 1);
                    m_vTiles.push_back(m_vTiles[0] + 1);
                    break;
                case MoveType::Move_EatLeft:
                    m_vTiles.push_back(m_vTiles[0] + 1);
                    m_vTiles.push_back(m_vTiles[0] + 2);
                    break;
                default:
                    // It could be other move types, but we don't care about the order of the tiles for those move types.
                    // Hence, doing nothing is fine.
                    break;
            }
        }
    }
}
