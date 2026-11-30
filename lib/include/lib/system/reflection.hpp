#ifndef REFLECTION_HPP
#define REFLECTION_HPP

#include <nameof.hpp>

#include <utility>
#include <string>
#include <vector>
#include <array>
#include <type_traits>

#define cswatch(x) cslog() << (#x) << " is " << (x)
#define csunused(x) (void)(x)

// Use the dynamic type of polymorphic objects when RTTI is enabled.
#if defined(NAMEOF_TYPE_RTTI_SUPPORTED)
namespace cs::detail {
template <typename T>
constexpr auto reflectedClassName(T& object) {
    if constexpr (std::is_polymorphic_v<T>) {
        return NAMEOF_TYPE_RTTI(object);
    } else {
        return NAMEOF_TYPE(T);
    }
}
}
#define className() ::cs::detail::reflectedClassName(*this)
#else
#define className() NAMEOF_TYPE_EXPR(*this)
#endif
#define classNameString() (std::string(className()) + ' ')

#define funcName() __func__

// pseudo definitions
#define csname() className() << "> "
#define csfunc() funcName() << "(): "

#define csreflection() className() << ", method " << csfunc()
#define csmeta(...) __VA_ARGS__() << csreflection()

#define csexpression(...) NAMEOF_TYPE_EXPR(__VA_ARGS__)
#define cstype(...) NAMEOF_FULL_TYPE(__VA_ARGS__)

namespace cs {

// vector
template <typename T>
struct IsVector : std::false_type {};

template <typename T, typename A>
struct IsVector<std::vector<T, A>> : std::true_type {};

template <typename T>
constexpr bool isVector() {
    return IsVector<T>::value;
}

// pair
template <typename T>
struct IsPair : std::false_type {};

template <typename T, typename A>
struct IsPair<std::pair<T, A>> : std::true_type {};

template <typename T>
constexpr bool isPair() {
    return IsPair<T>::value;
}

template <typename T>
struct IsArray : std::false_type {};

template <typename T, size_t size>
struct IsArray<std::array<T, size>> : std::true_type {};

template <typename T>
constexpr bool isArray() {
    return IsArray<T>::value;
}

template <typename T>
struct ArrayTraits;

template <typename T, size_t N>
struct ArrayTraits<std::array<T, N>> {
    static constexpr auto Count = N;
};

template<typename Array,
         typename = std::enable_if_t<std::is_same_v<Array, std::array<typename Array::value_type, ArrayTraits<Array>::Count>>>>
constexpr Array zero() {
    return Array{};
}

template<typename ... Ts>
using IsConvertToString = std::enable_if_t<(std::is_convertible_v<Ts, std::string>&& ...)>;

}

#endif  //  REFLECTION_HPP
