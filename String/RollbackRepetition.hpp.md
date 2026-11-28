---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: String/kmp.hpp
    title: String/kmp.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/RollbackRepetition.hpp\"\n\n#line 2 \"String/kmp.hpp\"\
    \n\nstd::vector<int> build_fail(const auto &B) {\n    std::vector<int> fail(B.size()\
    \ + 1);\n    fail[0] = -1;\n    if (B.empty()) return fail;\n    fail[1] = 0;\n\
    \    for (int i = 1, j = 0; i < int(B.size()); fail[++i] = ++j)\n        while\
    \ (j != -1 && B[i] != B[j]) j = fail[j];\n    return fail;\n}\n\nstd::vector<int>\
    \ match(const auto &A, const auto &B, std::vector<int> fail = {}) {\n    if (B.empty())\
    \ {\n        std::vector<int> ans(A.size() + 1);\n        std::iota(ans.begin(),\
    \ ans.end(), 0);\n        return ans;\n    }\n    if (fail.empty()) fail = build_fail(B);\n\
    \    std::vector<int> ans;\n    for (int i = 0, j = 0; i < int(A.size()); ++i)\
    \ {\n        while (j != -1 && A[i] != B[j]) j = fail[j];\n        if (++j ==\
    \ int(B.size())) ans.push_back(i + 1 - j), j = fail[j];\n    }\n    return ans;\n\
    }\n#line 4 \"String/RollbackRepetition.hpp\"\n\n// Adapted from Kosolobov, \"\
    Online Detection of Repetitions with Backtracking\",\n// sections 2-3. Batch the\
    \ catcher's anchor searches in stable windows with KMP.\n// For fixed e = num\
    \ / den > 1, q pushes/pops take O(q log(m+2)) total time\n// and O(m) space, where\
    \ m is the maximum length. Symbols need only equality.\ntemplate<typename T =\
    \ char>\nclass RollbackRepetition {\npublic:\n    struct Repetition {\n      \
    \  int l, r, period;\n    };\nprivate:\n    struct Candidate {\n        int period;\n\
    \        long long ready;\n        int mismatch;\n    };\n    struct Catcher {\n\
    \        int center;\n        std::vector<Candidate> candidates;\n    };\n\n \
    \   int extra, den;\n    std::vector<T> text;\n    std::vector<Catcher> levels;\n\
    \    std::optional<Repetition> hit;\n\n    long long overlap(int p) const {\n\
    \        return (1LL * extra * p + den - 1) / den;\n    }\n\n    void record(int\
    \ p) {\n        int l = static_cast<int>(size() - p - overlap(p));\n        if\
    \ (!hit || l < hit->l) hit = Repetition{l, size(), p};\n    }\n\n    auto slice(int\
    \ l, int r) const {\n        return std::ranges::subrange(text.cbegin() + l, text.cbegin()\
    \ + r);\n    }\n\n    void rebuild(Catcher &c, int b) {\n        int n = size();\n\
    \        int center = c.center = std::max(n, 4 * b);\n        c.candidates.clear();\n\
    \        long long low = (4LL * b - 1) * den / extra + 1;\n        long long high\
    \ = std::min<long long>((8LL * b - 1) * den / extra, center - 3 * b);\n      \
    \  for (long long base = low; base <= high; base += b) {\n            int i =\
    \ static_cast<int>(center - 3 * b - base);\n            int from = center - 3\
    \ * b;\n            int last = i + static_cast<int>(std::min(high, base + b -\
    \ 1));\n            auto offsets = match(slice(from, last + b), slice(i, i + b));\n\
    \            for (int offset : offsets) {\n                int p = static_cast<int>(base\
    \ + offset);\n                int left = from + offset, end = left + b;\n    \
    \            long long d = overlap(p);\n                while (left > p && end\
    \ - left < d && text[left - 1] == text[left - p - 1])\n                    --left;\n\
    \                int k = end;\n                while (k < n && text[k] == text[k\
    \ - p]) ++k;\n                c.candidates.push_back({p, left + d, k < n ? k :\
    \ -1});\n            }\n        }\n    }\n\n    void update(bool pushing) {\n\
    \        int n = size();\n        if (!levels.empty() && n < 3LL * (1LL << (levels.size()\
    \ - 1)))\n            levels.pop_back();\n        if (n >= 4LL * (1LL << levels.size()))\n\
    \            levels.push_back({-1, {}});\n\n        int b = 1;\n        for (auto\
    \ &c : levels) {\n            bool fresh = c.center < 0 || n < c.center - b ||\
    \ n > 1LL * c.center + b;\n            if (fresh) rebuild(c, b);\n           \
    \ for (auto &x : c.candidates) {\n                if (pushing) {\n           \
    \         if (!fresh && x.mismatch < 0 && !(text[n - 1] == text[n - 1 - x.period]))\n\
    \                        x.mismatch = n - 1;\n                    if (x.mismatch\
    \ < 0 && x.ready <= n) record(x.period);\n                }\n                else\
    \ if (x.mismatch >= n) x.mismatch = -1;\n            }\n            b *= 2;\n\
    \        }\n        if (!pushing) return;\n\n        int limit = static_cast<int>(std::min<long\
    \ long>(n - 1, 3LL * den / extra));\n        for (int p = 1; p <= limit; ++p)\
    \ {\n            int d = static_cast<int>(overlap(p));\n            if (d > n\
    \ - p) continue;\n            int k = 0;\n            while (k < d && text[n -\
    \ 1 - k] == text[n - 1 - k - p]) ++k;\n            if (k == d) record(p);\n  \
    \      }\n    }\n\npublic:\n    explicit RollbackRepetition(int num = 2, int denominator\
    \ = 1) {\n        assert(0 < denominator && denominator < num);\n        int g\
    \ = std::gcd(num, denominator);\n        extra = (num - denominator) / g;\n  \
    \      den = denominator / g;\n    }\n    int size() const { return static_cast<int>(text.size());\
    \ }\n    int version() const { return size(); }\n    std::optional<Repetition>\
    \ repetition() const { return hit; }\n    bool push(const T &value) {\n      \
    \  text.push_back(value);\n        if (!hit) update(true);\n        return hit.has_value();\n\
    \    }\n    void pop() {\n        assert(size() > 0);\n        text.pop_back();\n\
    \        if (hit && size() >= hit->r) return;\n        hit.reset();\n        update(false);\n\
    \    }\n    void undo(int v) {\n        assert(0 <= v && v <= size());\n     \
    \   while (size() > v) pop();\n    }\n};\n"
  code: "#pragma once\n\n#include \"String/kmp.hpp\"\n\n// Adapted from Kosolobov,\
    \ \"Online Detection of Repetitions with Backtracking\",\n// sections 2-3. Batch\
    \ the catcher's anchor searches in stable windows with KMP.\n// For fixed e =\
    \ num / den > 1, q pushes/pops take O(q log(m+2)) total time\n// and O(m) space,\
    \ where m is the maximum length. Symbols need only equality.\ntemplate<typename\
    \ T = char>\nclass RollbackRepetition {\npublic:\n    struct Repetition {\n  \
    \      int l, r, period;\n    };\nprivate:\n    struct Candidate {\n        int\
    \ period;\n        long long ready;\n        int mismatch;\n    };\n    struct\
    \ Catcher {\n        int center;\n        std::vector<Candidate> candidates;\n\
    \    };\n\n    int extra, den;\n    std::vector<T> text;\n    std::vector<Catcher>\
    \ levels;\n    std::optional<Repetition> hit;\n\n    long long overlap(int p)\
    \ const {\n        return (1LL * extra * p + den - 1) / den;\n    }\n\n    void\
    \ record(int p) {\n        int l = static_cast<int>(size() - p - overlap(p));\n\
    \        if (!hit || l < hit->l) hit = Repetition{l, size(), p};\n    }\n\n  \
    \  auto slice(int l, int r) const {\n        return std::ranges::subrange(text.cbegin()\
    \ + l, text.cbegin() + r);\n    }\n\n    void rebuild(Catcher &c, int b) {\n \
    \       int n = size();\n        int center = c.center = std::max(n, 4 * b);\n\
    \        c.candidates.clear();\n        long long low = (4LL * b - 1) * den /\
    \ extra + 1;\n        long long high = std::min<long long>((8LL * b - 1) * den\
    \ / extra, center - 3 * b);\n        for (long long base = low; base <= high;\
    \ base += b) {\n            int i = static_cast<int>(center - 3 * b - base);\n\
    \            int from = center - 3 * b;\n            int last = i + static_cast<int>(std::min(high,\
    \ base + b - 1));\n            auto offsets = match(slice(from, last + b), slice(i,\
    \ i + b));\n            for (int offset : offsets) {\n                int p =\
    \ static_cast<int>(base + offset);\n                int left = from + offset,\
    \ end = left + b;\n                long long d = overlap(p);\n               \
    \ while (left > p && end - left < d && text[left - 1] == text[left - p - 1])\n\
    \                    --left;\n                int k = end;\n                while\
    \ (k < n && text[k] == text[k - p]) ++k;\n                c.candidates.push_back({p,\
    \ left + d, k < n ? k : -1});\n            }\n        }\n    }\n\n    void update(bool\
    \ pushing) {\n        int n = size();\n        if (!levels.empty() && n < 3LL\
    \ * (1LL << (levels.size() - 1)))\n            levels.pop_back();\n        if\
    \ (n >= 4LL * (1LL << levels.size()))\n            levels.push_back({-1, {}});\n\
    \n        int b = 1;\n        for (auto &c : levels) {\n            bool fresh\
    \ = c.center < 0 || n < c.center - b || n > 1LL * c.center + b;\n            if\
    \ (fresh) rebuild(c, b);\n            for (auto &x : c.candidates) {\n       \
    \         if (pushing) {\n                    if (!fresh && x.mismatch < 0 &&\
    \ !(text[n - 1] == text[n - 1 - x.period]))\n                        x.mismatch\
    \ = n - 1;\n                    if (x.mismatch < 0 && x.ready <= n) record(x.period);\n\
    \                }\n                else if (x.mismatch >= n) x.mismatch = -1;\n\
    \            }\n            b *= 2;\n        }\n        if (!pushing) return;\n\
    \n        int limit = static_cast<int>(std::min<long long>(n - 1, 3LL * den /\
    \ extra));\n        for (int p = 1; p <= limit; ++p) {\n            int d = static_cast<int>(overlap(p));\n\
    \            if (d > n - p) continue;\n            int k = 0;\n            while\
    \ (k < d && text[n - 1 - k] == text[n - 1 - k - p]) ++k;\n            if (k ==\
    \ d) record(p);\n        }\n    }\n\npublic:\n    explicit RollbackRepetition(int\
    \ num = 2, int denominator = 1) {\n        assert(0 < denominator && denominator\
    \ < num);\n        int g = std::gcd(num, denominator);\n        extra = (num -\
    \ denominator) / g;\n        den = denominator / g;\n    }\n    int size() const\
    \ { return static_cast<int>(text.size()); }\n    int version() const { return\
    \ size(); }\n    std::optional<Repetition> repetition() const { return hit; }\n\
    \    bool push(const T &value) {\n        text.push_back(value);\n        if (!hit)\
    \ update(true);\n        return hit.has_value();\n    }\n    void pop() {\n  \
    \      assert(size() > 0);\n        text.pop_back();\n        if (hit && size()\
    \ >= hit->r) return;\n        hit.reset();\n        update(false);\n    }\n  \
    \  void undo(int v) {\n        assert(0 <= v && v <= size());\n        while (size()\
    \ > v) pop();\n    }\n};\n"
  dependsOn:
  - String/kmp.hpp
  isVerificationFile: false
  path: String/RollbackRepetition.hpp
  requiredBy: []
  timestamp: '2026-11-29 00:13:15+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: String/RollbackRepetition.hpp
layout: document
redirect_from:
- /library/String/RollbackRepetition.hpp
- /library/String/RollbackRepetition.hpp.html
title: String/RollbackRepetition.hpp
---
