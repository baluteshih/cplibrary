#pragma once

template<typename T, std::size_t D, typename = std::make_index_sequence<D>>
class MultiArray;

template<typename T, std::size_t D, std::size_t... I>
class MultiArray<T, D, std::index_sequence<I...>> {
    static_assert(D > 0);
public:
    using Index = std::array<int, D>;
    static constexpr std::size_t ndim = D;
private:
    Index shape_;
    std::vector<T> data_;

    static std::size_t volume(const Index &shape) {
        assert(std::ranges::all_of(shape, [](int n) { return n >= 0; }));
        if (std::ranges::find(shape, 0) != shape.end()) return 0;
        std::size_t res = 1;
        for (int n : shape) {
            if (res > std::numeric_limits<std::size_t>::max() / n)
                throw std::length_error("MultiArray size overflow");
            res *= n;
        }
        return res;
    }
    std::size_t offset(const Index &idx) const {
        std::size_t res = 0;
        for (std::size_t i = 0; i < D; ++i)
            res = res * shape_[i] + idx[i];
        return res;
    }

    // Expand to exactly D integer parameters before the optional fill value.
    template<std::size_t> using Dim = int;
public:
    explicit MultiArray(Dim<I>... dims) : shape_{dims...}, data_(volume(shape_)) {}
    MultiArray(Dim<I>... dims, const T &val) : shape_{dims...}, data_(volume(shape_), val) {}

    decltype(auto) operator[](const Index &idx) { return data_[offset(idx)]; }
    decltype(auto) operator[](const Index &idx) const { return data_[offset(idx)]; }
    decltype(auto) operator()(Dim<I>... idx) { return (*this)[Index{idx...}]; }
    decltype(auto) operator()(Dim<I>... idx) const { return (*this)[Index{idx...}]; }
#ifdef __cpp_multidimensional_subscript
    decltype(auto) operator[](Dim<I>... idx) { return (*this)(idx...); }
    decltype(auto) operator[](Dim<I>... idx) const { return (*this)(idx...); }
#endif

    std::size_t size() const { return data_.size(); }
    int size(int dim) const { return shape_[dim]; }
    const Index& shape() const { return shape_; }
    bool empty() const { return data_.empty(); }
    void fill(const T &val) { std::fill(begin(), end(), val); }
    auto begin() { return data_.begin(); }
    auto end() { return data_.end(); }
    auto begin() const { return data_.begin(); }
    auto end() const { return data_.end(); }
    auto data() requires (!std::is_same_v<T, bool>) { return data_.data(); }
    auto data() const requires (!std::is_same_v<T, bool>) { return data_.data(); }
};
