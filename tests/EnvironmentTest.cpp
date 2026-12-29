#include <gtest/gtest.h>
#include "hello.h"
#include "func.hpp"
#include "dynamic.hpp"
TEST(Lab1Environment, StarterReturnsZero) { EXPECT_EQ(0, test()); }
TEST(Lab1Environment, StaticLibraryAddsNumbers) {
    EXPECT_EQ(2, SutAdd(1, 1)); EXPECT_EQ(-3, SutAdd(-1, -2));
    EXPECT_EQ(0, SutAdd(-2, 2));
}
TEST(Lab1Environment, MultipleSourcesAreLinked) {
    EXPECT_STREQ("You are enter func!", Func());
    EXPECT_STREQ("You are enter new func!", NewFunc());
    EXPECT_STREQ("You are enter lib func!", FuncLib());
}
TEST(Lab1Environment, SharedLibraryExportsFunction) {
    EXPECT_STREQ("You are enter func dynamic lib!", DynamicFunc());
}
