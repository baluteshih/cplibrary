#pragma once

template<typename T>
struct and_v {
    T val;
    and_v(T _val = ~T(0)): val(_val) {}
    and_v operator+(const and_v &rhs) const {
        return and_v(val & rhs.val);
    }
    friend std::ostream& operator<<(std::ostream& os, const and_v &v) {
        os << v.val;
        return os;
    }
    friend std::istream& operator>>(std::istream& is, and_v &v) {
        is >> v.val;
        return is;
    }
    operator T() const {
        return val;
    }
};
