#include <gtest/gtest.h>
#include <memory>
#include <limits>
#include <vector>
#include "PoseEq.hpp"
namespace adas {
struct VehicleCase { VehicleType type; char heading; std::string commands; Pose expected; };
void PrintTo(const VehicleCase& c, std::ostream* os) {
    *os << "vehicle=" << static_cast<int>(c.type) << " heading=" << c.heading << " commands=" << c.commands;
}
std::vector<VehicleCase> VehicleCases() {
    // Independent literal acceptance table from slide 66 (north-facing).
    const Pose expected[3][4][3] = {
        {{{0,1,'N'},{0,0,'W'},{0,0,'E'}},
         {{0,-1,'N'},{0,0,'E'},{0,0,'W'}},
         {{0,2,'N'},{0,1,'W'},{0,1,'E'}},
         {{0,-2,'N'},{0,-1,'E'},{0,-1,'W'}}},
        {{{0,1,'N'},{0,1,'W'},{0,1,'E'}},
         {{0,-1,'N'},{0,-1,'E'},{0,-1,'W'}},
         {{0,2,'N'},{0,2,'W'},{0,2,'E'}},
         {{0,-2,'N'},{0,-2,'E'},{0,-2,'W'}}},
        {{{0,2,'N'},{-1,0,'W'},{1,0,'E'}},
         {{0,-2,'N'},{-1,0,'E'},{1,0,'W'}},
         {{0,4,'N'},{-1,1,'W'},{1,1,'E'}},
         {{0,-4,'N'},{-1,-1,'E'},{1,-1,'W'}}}
    };
    const std::string headings="NESW", commands="MLR";
    const std::string modes[]={"", "B", "F", "BF"};
    std::vector<VehicleCase> out;
    for (int v=0; v<3; ++v) for (int mode=0; mode<4; ++mode)
        for (int d=0; d<4; ++d) for (int cmd=0; cmd<3; ++cmd) {
            Pose target=expected[v][mode][cmd];
            for (int j=0; j<d; ++j) { const auto x=target.x; target.x=target.y; target.y=-x; }
            target.heading=headings[(headings.find(target.heading)+d)%4];
            // Translation also checks initialization with nonzero coordinates.
            target.x+=5; target.y-=7;
            out.push_back({static_cast<VehicleType>(v), headings[d], modes[mode]+commands[cmd], target});
        }
    return out;
}
class Lab5Vehicles : public testing::TestWithParam<VehicleCase> {};
TEST_P(Lab5Vehicles, MatchesVehicleStateDirectionMatrix) {
    const auto c=GetParam();
    std::unique_ptr<Executor> e(Executor::NewExecutor({5,-7,c.heading},c.type)); ASSERT_NE(nullptr,e);
    e->Execute(c.commands); EXPECT_EQ(c.expected,e->Query());
}
INSTANTIATE_TEST_SUITE_P(All, Lab5Vehicles, testing::ValuesIn(VehicleCases()));
TEST(Lab5Sequences, BusAcceleratedLeftMovesBeforeTurning) {
    std::unique_ptr<Executor> e(Executor::NewExecutor({0,0,'N'},VehicleType::BUS)); ASSERT_NE(nullptr,e);
    e->Execute("FLM"); EXPECT_EQ((Pose{-2,2,'W'}),e->Query());
}
TEST(Lab5Sequences, SportsCarAcceleratedLeftMovesBeforeAndAfterTurning) {
    std::unique_ptr<Executor> e(Executor::NewExecutor({0,0,'N'},VehicleType::SPORTS_CAR)); ASSERT_NE(nullptr,e);
    e->Execute("FLM"); EXPECT_EQ((Pose{-5,1,'W'}),e->Query());
}
TEST(Lab5Sequences, SportsCarReverseFastPersistsAcrossCalls) {
    std::unique_ptr<Executor> e(Executor::NewExecutor({0,0,'N'},VehicleType::SPORTS_CAR)); ASSERT_NE(nullptr,e);
    e->Execute("BF"); e->Execute("L"); e->Execute("M");
    EXPECT_EQ((Pose{-5,-1,'E'}),e->Query());
}
TEST(Lab5Sequences, MixedVehicleStatesRemainIndependent) {
    std::unique_ptr<Executor> bus(Executor::NewExecutor({0,0,'N'},VehicleType::BUS));
    std::unique_ptr<Executor> sport(Executor::NewExecutor({0,0,'N'},VehicleType::SPORTS_CAR));
    ASSERT_NE(nullptr,bus); ASSERT_NE(nullptr,sport);
    bus->Execute("BFL"); sport->Execute("R");
    EXPECT_EQ((Pose{0,-2,'E'}),bus->Query()); EXPECT_EQ((Pose{1,0,'E'}),sport->Query());
}
TEST(Lab5Sequences, AllVehicleTogglesCancelIndependently) {
    for (auto type : {VehicleType::NORMAL,VehicleType::BUS,VehicleType::SPORTS_CAR}) {
        std::unique_ptr<Executor> a(Executor::NewExecutor({0,0,'N'},type));
        std::unique_ptr<Executor> b(Executor::NewExecutor({0,0,'N'},type));
        ASSERT_NE(nullptr,a); ASSERT_NE(nullptr,b);
        a->Execute("BFFBMLR"); b->Execute("MLR"); EXPECT_EQ(a->Query(),b->Query());
    }
}
TEST(Lab5Sequences, SafeMovementReachesInt32Boundary) {
    const auto high=std::numeric_limits<std::int32_t>::max();
    std::unique_ptr<Executor> e(Executor::NewExecutor({high-4,0,'E'},VehicleType::SPORTS_CAR));
    ASSERT_NE(nullptr,e); e->Execute("FM"); EXPECT_EQ((Pose{high,0,'E'}),e->Query());
}
}
