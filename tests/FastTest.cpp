#include <gtest/gtest.h>
#include <memory>
#include "PoseEq.hpp"
namespace adas {
struct FastCase { char heading; const char* command; Pose expected; };
class Lab3FastDirections : public testing::TestWithParam<FastCase> {};
TEST_P(Lab3FastDirections, AcceleratedCommandMatchesRequirement) {
    const auto c = GetParam();
    std::unique_ptr<Executor> e(Executor::NewExecutor({0, 0, c.heading})); ASSERT_NE(nullptr, e);
    e->Execute(c.command); EXPECT_EQ(c.expected, e->Query());
}
INSTANTIATE_TEST_SUITE_P(All, Lab3FastDirections, testing::Values(
    FastCase{'N', "FM", {0, 2, 'N'}}, FastCase{'E', "FM", {2, 0, 'E'}},
    FastCase{'S', "FM", {0, -2, 'S'}}, FastCase{'W', "FM", {-2, 0, 'W'}},
    FastCase{'N', "FL", {0, 1, 'W'}}, FastCase{'E', "FL", {1, 0, 'N'}},
    FastCase{'S', "FL", {0, -1, 'E'}}, FastCase{'W', "FL", {-1, 0, 'S'}},
    FastCase{'N', "FR", {0, 1, 'E'}}, FastCase{'E', "FR", {1, 0, 'S'}},
    FastCase{'S', "FR", {0, -1, 'W'}}, FastCase{'W', "FR", {-1, 0, 'N'}}));
TEST(Lab3Fast, ToggleAloneDoesNotMove) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    e->Execute("F"); EXPECT_EQ((Pose{0, 0, 'N'}), e->Query());
}
TEST(Lab3Fast, DoubleToggleCancelsAcceleration) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    e->Execute("FFM"); EXPECT_EQ((Pose{0, 1, 'N'}), e->Query());
}
TEST(Lab3Fast, AccelerationPersistsBetweenCalls) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    e->Execute("F"); e->Execute("M"); EXPECT_EQ((Pose{0, 2, 'N'}), e->Query());
}
TEST(Lab3Fast, SlideSequenceMatchesExample) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    e->Execute("FMLMLM"); EXPECT_EQ((Pose{-3, 1, 'S'}), e->Query());
}
TEST(Lab3Fast, InstancesHaveIndependentStates) {
    std::unique_ptr<Executor> a(Executor::NewExecutor()), b(Executor::NewExecutor());
    ASSERT_NE(nullptr, a); ASSERT_NE(nullptr, b);
    a->Execute("FM"); b->Execute("M");
    EXPECT_EQ((Pose{0, 2, 'N'}), a->Query()); EXPECT_EQ((Pose{0, 1, 'N'}), b->Query());
}
}
