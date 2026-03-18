#include "mahjong.h"

namespace minizero::env::mahjong {

void initialize()
{
}

Player MahjongAction::nextPlayer() const
{
    return Player();
}

Move MahjongAction::_cvtActionId2Move(const int& action_id, const Player& player)
{
    /*
    List of action_id:

    [Player's actions]
    --- discard ---
    0-8: Man (characters) 1-9
    9-17: Pin (dots) 1-9
    18-26: Sou (bamboo) 1-9
    27-33: Honors (East, South, West, North, White, Green, Red)
    34-36: Aka dora (5mr, 5pr, 5sr)

    --- Riichi ---
    37: Riichi (declare ready)

    --- meld (steal) ---
    38: Eat right (chi low)
    39: Eat middle (chi middle)
    40: Eat left (chi high)
    41: Pong (pon)
    42: Kong (daiminkan), DarkKong (ankan), UpgradeKong (kakan)

    --- other actions ---
    43: Win by self (tsumo), Win by other (ron)
    44: Ryukyoku (special draw, e.g., 4 riichi, 9 terminals, etc.)
    45: Pass
    */
    const int player_id = player == Player::kPlayer1 ? 1 : 2;
    if (action_id >= 0 && action_id <= 36) {
        // discard action
        return Move(MoveType::Move_Throw, Tile(action_id), player_id);
    } else if (action_id == 37) {
        return Move(MoveType::Move_Riichi, player_id);
    } else if (action_id >= 38 && action_id <= 40) {
        return Move(static_cast<MoveType>(static_cast<int>(MoveType::Move_EatRight) + (action_id - 38)), player_id);
    } else if (action_id == 41) {
        return Move(MoveType::Move_Pong, player_id);
    } else if (action_id == 42) {
        // Kong (daiminkan)
        return Move(MoveType::Move_Kong, player_id);
        // DarkKong (ankan)
        // return Move(MoveType::Move_DarkKong, player_id);
        // UpgradeKong (kakan)
        // return Move(MoveType::Move_UpgradeKong, player_id);
    } else if (action_id == 43) {
        // Win by self (tsumo)
        return Move(MoveType::Move_WinBySelf, player_id);
        // Win by other (ron)
        // return Move(MoveType::Move_WinByOther, player_id);
    } else if (action_id == 44) {
        // Ryukyoku
        // return Move(MoveType::Move_DrawUselessTile, player == Player::kPlayerNone);
    } else if (action_id == 45) {
        return Move(MoveType::Move_Pass, player_id);
    }

    return Move();
}

} // namespace minizero::env::mahjong
