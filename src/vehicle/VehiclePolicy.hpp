#pragma once
#include "Executor.hpp"
namespace adas {
// One plan is executed as individual unit moves, never as a coordinate jump.
struct MotionPlan { int before; int turn; int after; };
class VehiclePolicy {
public:
    virtual ~VehiclePolicy() = default;
    virtual MotionPlan Move(bool fast) const noexcept = 0;
    virtual MotionPlan Turn(bool fast, int quarterTurns) const noexcept = 0;
};
const VehiclePolicy& PolicyFor(VehicleType type) noexcept;
}
