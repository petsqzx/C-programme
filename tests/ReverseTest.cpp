#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include "PoseEq.hpp"
namespace adas {
struct ReverseCase { char heading; std::string command; Pose expected; };
std::vector<ReverseCase> ReverseCases() {
    // Literal outcomes for a north-facing car; rotate the whole scenario for E/S/W.
    const ReverseCase north[] = {
        {'N', "BM", {0, -1, 'N'}}, {'N', "BL", {0, 0, 'E'}},
        {'N', "BR", {0, 0, 'W'}}, {'N', "BFM", {0, -2, 'N'}},
        {'N', "BFL", {0, -1, 'E'}}, {'N', "BFR", {0, -1, 'W'}}};
    const std::string headings = "NESW";
    std::vector<ReverseCase> out;
    for (int d = 0; d < 4; ++d) for (auto c : north) {
        c.heading = headings[d];
        for (int i = 0; i < d; ++i) { const auto x=c.expected.x; c.expected.x=c.expected.y; c.expected.y=-x; }
        c.expected.heading = headings[(headings.find(c.expected.heading) + d) % 4];
        out.push_back(c);
    }
    return out;
}
class Lab4ReverseDirections : public testing::TestWithParam<ReverseCase> {};
TEST_P(Lab4ReverseDirections, ReverseAndFastComposition) {
    const auto c=GetParam();
    std::unique_ptr<Executor> e(Executor::NewExecutor({0, 0, c.heading})); ASSERT_NE(nullptr, e);
    e->Execute(c.command); EXPECT_EQ(c.expected, e->Query());
}
INSTANTIATE_TEST_SUITE_P(All, Lab4ReverseDirections, testing::ValuesIn(ReverseCases()));
TEST(Lab4Reverse, DoubleReverseRestoresForward) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    e->Execute("BBM"); EXPECT_EQ((Pose{0, 1, 'N'}), e->Query());
}
TEST(Lab4Reverse, TogglesDoNotMoveAndPersist) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    e->Execute("BF"); EXPECT_EQ((Pose{0, 0, 'N'}), e->Query());
    e->Execute("M"); EXPECT_EQ((Pose{0, -2, 'N'}), e->Query());
}
TEST(Lab4Reverse, ToggleOrderIsCommutative) {
    std::unique_ptr<Executor> a(Executor::NewExecutor()), b(Executor::NewExecutor());
    ASSERT_NE(nullptr, a); ASSERT_NE(nullptr, b);
    a->Execute("BFMLMR"); b->Execute("FBMLMR"); EXPECT_EQ(a->Query(), b->Query());
    EXPECT_EQ((Pose{-3, -3, 'N'}), a->Query());
}
TEST(Lab4Reverse, DisablingReverseDoesNotDisableFast) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    e->Execute("BFBM"); EXPECT_EQ((Pose{0, 2, 'N'}), e->Query());
}
TEST(Lab4Reverse, DisablingFastDoesNotDisableReverse) {
    std::unique_ptr<Executor> e(Executor::NewExecutor()); ASSERT_NE(nullptr, e);
    e->Execute("BFFM"); EXPECT_EQ((Pose{0, -1, 'N'}), e->Query());
}
}
