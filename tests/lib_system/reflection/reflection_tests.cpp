#include <sstream>
#include <string>

#include <lib/system/reflection.hpp>

#include <gtest/gtest.h>

namespace {

struct Plain {
    constexpr auto name() const { return className(); }
    std::string label() const { return classNameString(); }
};

struct Base {
    virtual ~Base() = default;

    std::string label() const { return classNameString(); }

    std::string log() const {
        std::ostringstream output;
        auto logger = [&]() -> std::ostream& { return output; };
        output << csname();
        csmeta(logger);
        return output.str();
    }
};

struct Derived : Base {};

TEST(Reflection, KeepsStaticNameForNonPolymorphicType) {
    constexpr auto expected = NAMEOF_TYPE(Plain);
    static_assert(Plain{}.name() == expected);
    EXPECT_EQ(std::string(expected) + ' ', Plain{}.label());
}

TEST(Reflection, FormatsClassNameThroughBaseReference) {
    const Derived derived;
    const Base& base = derived;
#if defined(NAMEOF_TYPE_RTTI_SUPPORTED)
    const auto expected = NAMEOF_TYPE_RTTI(derived);
#else
    const std::string expected(NAMEOF_TYPE(Base));
#endif
    EXPECT_EQ(expected + ' ', base.label());
    EXPECT_EQ(expected + "> " + expected + ", method log(): ", base.log());
}

} // namespace
