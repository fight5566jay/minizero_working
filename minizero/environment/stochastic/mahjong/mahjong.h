#pragma once

#include "mjconfig.h"
#include "move.h"
#include "playerTile.h"
#include "stochastic_env.h"
#include "wall.h"
#include <string>
#include <vector>

namespace minizero::env::mahjong {

const std::string kMahjongName = "mahjong";
const uint32_t kMahjongActionSize = static_cast<uint32_t>(MoveType::Move_Size);
const uint32_t kMahjongChanceEventSize = PLAYER_NUM * DIFF_TILE_COUNT;
void initialize();

class MahjongAction : public BaseAction, public Move {
public:
    MahjongAction() : BaseAction(), Move() {}
    MahjongAction(int action_id, Player player) : BaseAction(action_id, player) {}
    MahjongAction(const std::vector<std::string>& action_string_args);

    Player nextPlayer() const override;
    std::string toConsoleString() const override;

protected:
    Move _cvtActionId2Move(const int& action_id, const Player& player);
};

class MahjongChanceEvent : public MahjongAction {
public:
    MahjongChanceEvent() : MahjongAction() {}
    MahjongChanceEvent(int action_id, Player player) : MahjongAction(action_id, player) {}
    MahjongChanceEvent(const std::vector<std::string>& action_string_args) : MahjongAction(action_string_args) {}

    Player nextPlayer() const override { return Player(); }
    std::string toConsoleString() const override { return ""; }
};

class MahjongEnv : public StochasticEnv<MahjongAction> {
public:
    MahjongEnv() { reset(); }

    void reset() override;
    void reset(int seed) override;
    bool act(const MahjongAction& action, bool with_chance = true) override;
    bool act(const std::vector<std::string>& action_string_args, bool with_chance = true) override { return act(MahjongAction(action_string_args), with_chance); }
    bool actChanceEvent(const MahjongAction& action) override;
    std::vector<MahjongAction> getLegalActions() const override;
    std::vector<MahjongAction> getLegalChanceEvents() const override;
    bool isLegalAction(const MahjongAction& action) const override;
    bool isLegalChanceEvent(const MahjongAction& action) const override;
    float getChanceEventProbability(const MahjongAction& action) const override;
    bool isTerminal() const override;
    float getReward() const override { return 0.0f; }
    float getEvalScore(bool is_resign = false) const override;
    std::vector<float> getFeatures(utils::Rotation rotation = utils::Rotation::kRotationNone) const override;
    std::vector<float> getActionFeatures(const MahjongAction& action, utils::Rotation rotation = utils::Rotation::kRotationNone) const override;
    std::vector<float> getChanceEventFeatures(const MahjongAction& event, utils::Rotation rotation = utils::Rotation::kRotationNone) const override;
    std::string toString() const override;

    inline std::string name() const override { return kMahjongName; }
    inline int getNumPlayer() const override { return PLAYER_NUM; }
    int getNumInputChannels() const override;
    inline int getNumActionFeatureChannels() const override { return 1; }
    inline int getNumChanceEventFeatureChannels() const override { return 1; }
    inline int getInputChannelHeight() const override { return 1; }
    inline int getInputChannelWidth() const override { return DIFF_TILE_COUNT; }
    inline int getHiddenChannelHeight() const override { return 1; }
    inline int getHiddenChannelWidth() const override { return DIFF_TILE_COUNT; }
    int getPolicySize() const override;
    int getChanceEventSize() const override;
    inline int getDiscreteValueSize() const override { return 1; }
    inline int getRotatePosition(int position, utils::Rotation rotation) const override { return position; }
    inline int getRotateAction(int action_id, utils::Rotation rotation) const override { return action_id; }
    inline int getRotateChanceEvent(int event_id, utils::Rotation rotation) const override { return event_id; }

protected:
    Wall m_oWall;
    std::array<PlayerTile, PLAYER_NUM> m_vPlayerTiles;
    std::array<int, PLAYER_NUM> m_iPlayerScores;
};

class MahjongEnvLoader : public StochasticEnvLoader<MahjongAction, MahjongEnv> {
public:
    std::vector<float> getActionFeatures(const int pos, utils::Rotation rotation = utils::Rotation::kRotationNone) const override;
    std::vector<float> getChanceEventFeatures(const int pos, utils::Rotation rotation = utils::Rotation::kRotationNone) const override;
    std::vector<float> getChance(const int pos, utils::Rotation rotation = utils::Rotation::kRotationNone) const override;
    inline std::vector<float> getValue(const int pos) const override { return {getReturn()}; }
    std::vector<float> getAfterstateValue(const int pos) const override;
    inline std::string name() const override { return kMahjongName; }
    int getPolicySize() const override;
    int getChanceEventSize() const override;
    inline int getRotatePosition(int position, utils::Rotation rotation) const override { return position; }
    inline int getRotateAction(int action_id, utils::Rotation rotation) const override { return action_id; }
    inline int getRotateChanceEvent(int event_id, utils::Rotation rotation) const override { return event_id; }
};

} // namespace minizero::env::mahjong
