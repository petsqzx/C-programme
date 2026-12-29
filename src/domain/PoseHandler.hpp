#pragma once
#include "Executor.hpp"
#include "vehicle/VehiclePolicy.hpp"
#include <array>
namespace adas {
class PoseHandler final {
public:
    explicit PoseHandler(const Pose& p, VehicleType type = VehicleType::NORMAL) noexcept
        : pose(p), direction(Index(p.heading)), policy(PolicyFor(type)) {}
    Pose Query() const noexcept { return pose; }
    void Move() noexcept { Apply(policy.Move(fast)); }
    void TurnCommand(int turns) noexcept { Apply(policy.Turn(fast, turns)); }
    void Step() noexcept {
        constexpr int dx[] = {0, 1, 0, -1};
        constexpr int dy[] = {1, 0, -1, 0};
        pose.x += Sign() * dx[direction]; pose.y += Sign() * dy[direction];
    }
    void Turn(int quarterTurns) noexcept {
        direction = (direction + Sign() * quarterTurns + 4) % 4;
        pose.heading = headings[direction];
    }
    void ToggleFast() noexcept { fast = !fast; }
    bool IsFast() const noexcept { return fast; }
    void ToggleReverse() noexcept { reverse = !reverse; }
    bool IsReverse() const noexcept { return reverse; }
    int Sign() const noexcept { return reverse ? -1 : 1; }
private:
    void Apply(const MotionPlan& plan) noexcept {
        for (int i=0; i<plan.before; ++i) Step();
        if (plan.turn != 0) Turn(plan.turn);
        for (int i=0; i<plan.after; ++i) Step();
    }
    static int Index(char h) noexcept {
        for (int i = 0; i < 4; ++i) if (headings[i] == h) return i;
        return 0;
    }
    inline static constexpr std::array<char, 4> headings{{'N', 'E', 'S', 'W'}};
    Pose pose;
    int direction;
    bool fast{false};
    bool reverse{false};
    const VehiclePolicy& policy;
};
}
