#include "VehiclePolicy.hpp"
namespace adas {
namespace {
class NormalPolicy final : public VehiclePolicy {
public:
    MotionPlan Move(bool fast) const noexcept override { return {fast ? 2 : 1, 0, 0}; }
    MotionPlan Turn(bool fast, int turn) const noexcept override { return {fast ? 1 : 0, turn, 0}; }
};
class BusPolicy final : public VehiclePolicy {
public:
    MotionPlan Move(bool fast) const noexcept override { return {fast ? 2 : 1, 0, 0}; }
    MotionPlan Turn(bool fast, int turn) const noexcept override { return {fast ? 2 : 1, turn, 0}; }
};
class SportsCarPolicy final : public VehiclePolicy {
public:
    MotionPlan Move(bool fast) const noexcept override { return {fast ? 4 : 2, 0, 0}; }
    MotionPlan Turn(bool fast, int turn) const noexcept override { return {fast ? 1 : 0, turn, 1}; }
};
}
const VehiclePolicy& PolicyFor(VehicleType type) noexcept {
    static const NormalPolicy normal;
    static const BusPolicy bus;
    static const SportsCarPolicy sportsCar;
    switch (type) {
        case VehicleType::BUS: return bus;
        case VehicleType::SPORTS_CAR: return sportsCar;
        default: return normal;
    }
}
}
