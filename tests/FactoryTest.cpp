#include <gtest/gtest.h>
#include "command/CmderFactory.hpp"
#include "PoseEq.hpp"
#include <type_traits>
namespace adas {
static_assert(!std::is_copy_constructible<CmderFactory>::value, "singleton must not be copied");
static_assert(!std::is_default_constructible<CmderFactory>::value, "factory constructor must be private");
TEST(Lab4Factory, SingletonReusesFactoryAndCommand) {
    auto& a = Singleton<CmderFactory>::Instance(); auto& b = Singleton<CmderFactory>::Instance();
    EXPECT_EQ(&a, &b); EXPECT_EQ(a.Find('M'), b.Find('M'));
    EXPECT_EQ(nullptr, a.Find('?'));
}
TEST(Lab4Factory, StoredFunctorOutlivesTemporary) {
    const Cmder command = MoveCommand{};
    PoseHandler p({0, 0, 'N'}); command(p); EXPECT_EQ((Pose{0, 1, 'N'}), p.Query());
}
}
