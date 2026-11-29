#pragma once

template<typename T>
struct or_v {
    T val;
    or_v(T _val = 0): val(_val) {}
    or_v operator+(const or_v &rhs) const {
        return or_v(val | rhs.val);
    }
    friend std::ostream& operator<<(std::ostream& os, const or_v &v) {
        os << v.val;
        return os;
    }
    friend std::istream& operator>>(std::istream& is, or_v &v) {
        is >> v.val;
        return is;
    }
    operator T() const {
        return val;
    }
};
