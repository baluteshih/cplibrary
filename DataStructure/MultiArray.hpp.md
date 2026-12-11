---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"DataStructure/MultiArray.hpp\"\n\ntemplate<typename T, std::size_t\
    \ D, typename = std::make_index_sequence<D>>\nclass MultiArray;\n\ntemplate<typename\
    \ T, std::size_t D, std::size_t... I>\nclass MultiArray<T, D, std::index_sequence<I...>>\
    \ {\n    static_assert(D > 0);\npublic:\n    using Index = std::array<int, D>;\n\
    \    static constexpr std::size_t ndim = D;\nprivate:\n    Index shape_;\n   \
    \ std::vector<T> data_;\n\n    static std::size_t volume(const Index &shape) {\n\
    \        assert(std::ranges::all_of(shape, [](int n) { return n >= 0; }));\n \
    \       if (std::ranges::find(shape, 0) != shape.end()) return 0;\n        std::size_t\
    \ res = 1;\n        for (int n : shape) {\n            if (res > std::numeric_limits<std::size_t>::max()\
    \ / n)\n                throw std::length_error(\"MultiArray size overflow\");\n\
    \            res *= n;\n        }\n        return res;\n    }\n    std::size_t\
    \ offset(const Index &idx) const {\n        std::size_t res = 0;\n        for\
    \ (std::size_t i = 0; i < D; ++i)\n            res = res * shape_[i] + idx[i];\n\
    \        return res;\n    }\n\n    // Expand to exactly D integer parameters before\
    \ the optional fill value.\n    template<std::size_t> using Dim = int;\npublic:\n\
    \    explicit MultiArray(Dim<I>... dims) : shape_{dims...}, data_(volume(shape_))\
    \ {}\n    MultiArray(Dim<I>... dims, const T &val) : shape_{dims...}, data_(volume(shape_),\
    \ val) {}\n\n    decltype(auto) operator[](const Index &idx) { return data_[offset(idx)];\
    \ }\n    decltype(auto) operator[](const Index &idx) const { return data_[offset(idx)];\
    \ }\n    decltype(auto) operator()(Dim<I>... idx) { return (*this)[Index{idx...}];\
    \ }\n    decltype(auto) operator()(Dim<I>... idx) const { return (*this)[Index{idx...}];\
    \ }\n#ifdef __cpp_multidimensional_subscript\n    decltype(auto) operator[](Dim<I>...\
    \ idx) { return (*this)(idx...); }\n    decltype(auto) operator[](Dim<I>... idx)\
    \ const { return (*this)(idx...); }\n#endif\n\n    std::size_t size() const {\
    \ return data_.size(); }\n    int size(int dim) const { return shape_[dim]; }\n\
    \    const Index& shape() const { return shape_; }\n    bool empty() const { return\
    \ data_.empty(); }\n    void fill(const T &val) { std::fill(begin(), end(), val);\
    \ }\n    auto begin() { return data_.begin(); }\n    auto end() { return data_.end();\
    \ }\n    auto begin() const { return data_.begin(); }\n    auto end() const {\
    \ return data_.end(); }\n    auto data() requires (!std::is_same_v<T, bool>) {\
    \ return data_.data(); }\n    auto data() const requires (!std::is_same_v<T, bool>)\
    \ { return data_.data(); }\n};\n"
  code: "#pragma once\n\ntemplate<typename T, std::size_t D, typename = std::make_index_sequence<D>>\n\
    class MultiArray;\n\ntemplate<typename T, std::size_t D, std::size_t... I>\nclass\
    \ MultiArray<T, D, std::index_sequence<I...>> {\n    static_assert(D > 0);\npublic:\n\
    \    using Index = std::array<int, D>;\n    static constexpr std::size_t ndim\
    \ = D;\nprivate:\n    Index shape_;\n    std::vector<T> data_;\n\n    static std::size_t\
    \ volume(const Index &shape) {\n        assert(std::ranges::all_of(shape, [](int\
    \ n) { return n >= 0; }));\n        if (std::ranges::find(shape, 0) != shape.end())\
    \ return 0;\n        std::size_t res = 1;\n        for (int n : shape) {\n   \
    \         if (res > std::numeric_limits<std::size_t>::max() / n)\n           \
    \     throw std::length_error(\"MultiArray size overflow\");\n            res\
    \ *= n;\n        }\n        return res;\n    }\n    std::size_t offset(const Index\
    \ &idx) const {\n        std::size_t res = 0;\n        for (std::size_t i = 0;\
    \ i < D; ++i)\n            res = res * shape_[i] + idx[i];\n        return res;\n\
    \    }\n\n    // Expand to exactly D integer parameters before the optional fill\
    \ value.\n    template<std::size_t> using Dim = int;\npublic:\n    explicit MultiArray(Dim<I>...\
    \ dims) : shape_{dims...}, data_(volume(shape_)) {}\n    MultiArray(Dim<I>...\
    \ dims, const T &val) : shape_{dims...}, data_(volume(shape_), val) {}\n\n   \
    \ decltype(auto) operator[](const Index &idx) { return data_[offset(idx)]; }\n\
    \    decltype(auto) operator[](const Index &idx) const { return data_[offset(idx)];\
    \ }\n    decltype(auto) operator()(Dim<I>... idx) { return (*this)[Index{idx...}];\
    \ }\n    decltype(auto) operator()(Dim<I>... idx) const { return (*this)[Index{idx...}];\
    \ }\n#ifdef __cpp_multidimensional_subscript\n    decltype(auto) operator[](Dim<I>...\
    \ idx) { return (*this)(idx...); }\n    decltype(auto) operator[](Dim<I>... idx)\
    \ const { return (*this)(idx...); }\n#endif\n\n    std::size_t size() const {\
    \ return data_.size(); }\n    int size(int dim) const { return shape_[dim]; }\n\
    \    const Index& shape() const { return shape_; }\n    bool empty() const { return\
    \ data_.empty(); }\n    void fill(const T &val) { std::fill(begin(), end(), val);\
    \ }\n    auto begin() { return data_.begin(); }\n    auto end() { return data_.end();\
    \ }\n    auto begin() const { return data_.begin(); }\n    auto end() const {\
    \ return data_.end(); }\n    auto data() requires (!std::is_same_v<T, bool>) {\
    \ return data_.data(); }\n    auto data() const requires (!std::is_same_v<T, bool>)\
    \ { return data_.data(); }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: DataStructure/MultiArray.hpp
  requiredBy: []
  timestamp: '2026-12-11 20:55:43+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: DataStructure/MultiArray.hpp
layout: document
redirect_from:
- /library/DataStructure/MultiArray.hpp
- /library/DataStructure/MultiArray.hpp.html
title: DataStructure/MultiArray.hpp
---
