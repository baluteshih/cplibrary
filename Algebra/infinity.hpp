#pragma once

template<typename T>
struct infinity_traits {
    template<bool positive>
    static constexpr T value() {
        static_assert(std::numeric_limits<T>::is_specialized);
        if constexpr (std::is_same_v<T, bool>)
            return positive;
        else if constexpr (std::numeric_limits<T>::has_infinity)
            return positive ? std::numeric_limits<T>::infinity() : -std::numeric_limits<T>::infinity();
        else if constexpr (positive)
            return std::numeric_limits<T>::max() / 2;
        else
            return std::numeric_limits<T>::lowest() / 2;
    }
};

template<typename T>
requires requires { std::tuple_size<T>::value; }
struct infinity_traits<T> {
    template<bool positive>
    static constexpr T value() {
        return []<std::size_t... I>(std::index_sequence<I...>) {
            return T{infinity_traits<std::tuple_element_t<I, T>>::template value<positive>()...};
        }(std::make_index_sequence<std::tuple_size_v<T>>{});
    }
};

template<typename T>
constexpr T negative_infinity() {
    return infinity_traits<T>::template value<false>();
}

template<typename T>
constexpr T positive_infinity() {
    return infinity_traits<T>::template value<true>();
}
