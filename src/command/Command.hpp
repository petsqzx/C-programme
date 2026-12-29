#pragma once
#include "domain/PoseHandler.hpp"
namespace adas {
struct MoveCommand final {
    void operator()(PoseHandler& p) const noexcept {
        p.Move();
    }
};
struct TurnLeftCommand final {
    void operator()(PoseHandler& p) const noexcept {
        p.TurnCommand(-1);
    }
};
struct TurnRightCommand final {
    void operator()(PoseHandler& p) const noexcept {
        p.TurnCommand(1);
    }
};
struct FastCommand final {
    void operator()(PoseHandler& p) const noexcept { p.ToggleFast(); }
};
struct ReverseCommand final {
    void operator()(PoseHandler& p) const noexcept { p.ToggleReverse(); }
};
}
