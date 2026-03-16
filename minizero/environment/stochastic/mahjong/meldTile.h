#pragma once
#include "move.h"
#include <string>
#include <vector>
using std::string;
using std::vector;

// need to seperate enum class to MeldType (meld tiles (n.)) and MakeMeldType(meld (vt.))
// enum class MeldType { Meld_Pass, Meld_EatRight, Meld_EatMiddle, Meld_EatLeft, Meld_Pong, Meld_Kong, Meld_DarkKong, Meld_Undefined }

class MeldTile {
public:
    MeldTile();
    MeldTile(const Tile& oTargetTile, const MoveType& oMoveType, const int& iTargetPlayer = -1);
    MeldTile(const string& sInput);
    ~MeldTile() {}

    vector<Tile> getTiles() const;
    inline Tile getTargetTile() const { return m_oTargetTile; }
    inline MoveType getMoveType() const { return m_oMoveType; }
    inline int getTargetPlayer() const { return m_iTargetPlayer; }
    Tile getMinRankTile() const;
    void upgradeKong();
    string toString() const;

    bool operator==(const MeldTile& rhs) const { return m_oTargetTile == rhs.m_oTargetTile && m_oMoveType == rhs.m_oMoveType; }
    bool operator!=(const MeldTile& rhs) const { return !(*this == rhs); }

private:
    string getMeldString() const;

private:
    Tile m_oTargetTile;
    MoveType m_oMoveType;
    int m_iTargetPlayer;
};
