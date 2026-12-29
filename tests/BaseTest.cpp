#include <gtest/gtest.h>
#include <memory>
#include "PoseEq.hpp"
namespace adas {
TEST(Lab2Base, DefaultPoseIsOriginNorth) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    EXPECT_EQ((Pose{0, 0, 'N'}), e->Query());
}
TEST(Lab2Base, InitializationPreservesPose) {
    std::unique_ptr<Executor> e(Executor::NewExecutor({-3, 7, 'W'})); ASSERT_NE(nullptr, e);
    EXPECT_EQ((Pose{-3, 7, 'W'}), e->Query());
}
struct BaseCase { char heading; const char* commands; Pose expected; };
class Lab2Directions : public testing::TestWithParam<BaseCase> {};
TEST_P(Lab2Directions, AppliesBasicCommand) {
    const auto c = GetParam();
    std::unique_ptr<Executor> e(Executor::NewExecutor({0, 0, c.heading})); ASSERT_NE(nullptr, e);
    e->Execute(c.commands); EXPECT_EQ(c.expected, e->Query());
}
INSTANTIATE_TEST_SUITE_P(All, Lab2Directions, testing::Values(
    BaseCase{'N', "M", {0, 1, 'N'}}, BaseCase{'E', "M", {1, 0, 'E'}},
    BaseCase{'S', "M", {0, -1, 'S'}}, BaseCase{'W', "M", {-1, 0, 'W'}},
    BaseCase{'N', "L", {0, 0, 'W'}}, BaseCase{'E', "L", {0, 0, 'N'}},
    BaseCase{'S', "L", {0, 0, 'E'}}, BaseCase{'W', "L", {0, 0, 'S'}},
    BaseCase{'N', "R", {0, 0, 'E'}}, BaseCase{'E', "R", {0, 0, 'S'}},
    BaseCase{'S', "R", {0, 0, 'W'}}, BaseCase{'W', "R", {0, 0, 'N'}}));
TEST(Lab2Base, EmptyCommandsLeavePoseUnchanged) {
    std::unique_ptr<Executor> e(Executor::NewExecutor({9, -2, 'S'})); ASSERT_NE(nullptr, e);
    e->Execute(""); EXPECT_EQ((Pose{9, -2, 'S'}), e->Query());
}
TEST(Lab2Base, ExecutesSlideExampleInOrder) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    e->Execute("MLMMRM"); EXPECT_EQ((Pose{-2, 2, 'N'}), e->Query());
}
TEST(Lab2Base, FourTurnsRestoreHeading) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    e->Execute("LLLLRRRR"); EXPECT_EQ((Pose{0, 0, 'N'}), e->Query());
}
TEST(Lab2Base, SeparateCallsPreservePose) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    e->Execute("ML"); e->Execute("M"); EXPECT_EQ((Pose{-1, 1, 'W'}), e->Query());
}
}
