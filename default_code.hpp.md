---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: assumption.hpp
    title: assumption.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/geometry/euclidean_mst.test.cpp
    title: test/1_library_checker/geometry/euclidean_mst.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"default_code.hpp\"\n\n#line 2 \"assumption.hpp\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#line 4 \"default_code.hpp\"\nusing namespace\
    \ std;\ntypedef long long ll;\ntypedef pair<int, int> pii;\ntypedef pair<ll, ll>\
    \ pll;\n#define X first\n#define Y second\n#define SZ(a) ((int)a.size())\n#define\
    \ ALL(v) v.begin(), v.end()\ntemplate <typename T>\nconcept PrintableContainer\
    \ = requires(T& a) {\n    a.begin();\n    a.end();\n} && !std::convertible_to<std::remove_cvref_t<T>,\
    \ std::string_view>; \ntemplate<class A, class B>\nostream& operator<<(ostream&\
    \ os, const pair<A, B> &a);\ntemplate <PrintableContainer T>\nstd::ostream& operator<<(std::ostream&\
    \ os, const T& a);\ntemplate<class A, class B>\nostream& operator<<(ostream& os,\
    \ const pair<A, B> &a) {\n    os << \"(\" << a.first << \", \" << a.second <<\
    \ \")\";\n    return os;\n}\ntemplate <PrintableContainer T>\nstd::ostream& operator<<(std::ostream&\
    \ os, const T& a) {\n    os << \"[ \";\n    bool first = true;\n    for (const\
    \ auto& item : a) {\n        if (!first) os << \", \";\n        os << item;\n\
    \        first = false;\n    }\n    return os << \" ]\";\n}\n#ifdef bbq\n#include\
    \ <experimental/iterator>\n#define safe cerr<<__PRETTY_FUNCTION__<<\" line \"\
    <<__LINE__<<\" safe\\n\"\n#define sepline sepline_() \n#define debug(a...) debug_(#a,\
    \ a)\n#define orange(a...) orange_(#a, a)\nvoid debug_(auto s, auto ...a) {\n\
    \    cerr << \"\\e[1;32m(\" << s << \") = (\";\n    int f = 0;\n    (..., (cerr\
    \ << (f++ ? \", \" : \"\") << a));\n    cerr << \")\\e[0m\\n\";\n}\nvoid orange_(auto\
    \ s, auto L, auto R) {\n    cerr << \"\\e[1;33m[ \" << s << \" ] = [ \";\n   \
    \ using namespace experimental;\n    copy(L, R, make_ostream_joiner(cerr, \",\
    \ \"));\n    cerr << \" ]\\e[0m\\n\";\n}\nvoid sepline_(int length = 50) {\n \
    \   cerr << \"\\e[1;35m\";\n    cerr << string(length, '=');\n    cerr << \"\\\
    e[0m\\n\";\n}\n#else\n#define safe ((void)0)\n#define sepline safe\n#define debug(...)\
    \ safe\n#define orange(...) safe\n#endif\nvoid chmax(auto &x, auto val) { x =\
    \ max(x, val); }\nvoid chmin(auto &x, auto val) { x = min(x, val); }\nauto floor_div(auto\
    \ a, auto b) { return a / b - (a % b && (a < 0) ^ (b < 0)); }\nauto ceil_div(auto\
    \ a, auto b) { return a / b + (a % b && (a < 0) ^ (b > 0)); }\nstring bitstring(auto\
    \ x, int width = -1) {\n    assert(x >= 0);\n    string res;\n    while (x) res.push_back((x\
    \ & 1) + '0'), x >>= 1;\n    if (res.empty()) res = \"0\";\n    if (width != -1)\
    \ res.resize(width, '0');\n    ranges::reverse(res);\n    return res;\n}\nvector<int>\
    \ count_array(const auto &container, int sz = -1) {\n    if (container.empty())\
    \ return {};\n    if (sz == -1) sz = *ranges::max_element(container) + 1;\n  \
    \  vector<int> res(sz);\n    for (auto x : container) ++res[x];\n    return res;\n\
    }\n"
  code: "#pragma once\n\n#include \"assumption.hpp\"\nusing namespace std;\ntypedef\
    \ long long ll;\ntypedef pair<int, int> pii;\ntypedef pair<ll, ll> pll;\n#define\
    \ X first\n#define Y second\n#define SZ(a) ((int)a.size())\n#define ALL(v) v.begin(),\
    \ v.end()\ntemplate <typename T>\nconcept PrintableContainer = requires(T& a)\
    \ {\n    a.begin();\n    a.end();\n} && !std::convertible_to<std::remove_cvref_t<T>,\
    \ std::string_view>; \ntemplate<class A, class B>\nostream& operator<<(ostream&\
    \ os, const pair<A, B> &a);\ntemplate <PrintableContainer T>\nstd::ostream& operator<<(std::ostream&\
    \ os, const T& a);\ntemplate<class A, class B>\nostream& operator<<(ostream& os,\
    \ const pair<A, B> &a) {\n    os << \"(\" << a.first << \", \" << a.second <<\
    \ \")\";\n    return os;\n}\ntemplate <PrintableContainer T>\nstd::ostream& operator<<(std::ostream&\
    \ os, const T& a) {\n    os << \"[ \";\n    bool first = true;\n    for (const\
    \ auto& item : a) {\n        if (!first) os << \", \";\n        os << item;\n\
    \        first = false;\n    }\n    return os << \" ]\";\n}\n#ifdef bbq\n#include\
    \ <experimental/iterator>\n#define safe cerr<<__PRETTY_FUNCTION__<<\" line \"\
    <<__LINE__<<\" safe\\n\"\n#define sepline sepline_() \n#define debug(a...) debug_(#a,\
    \ a)\n#define orange(a...) orange_(#a, a)\nvoid debug_(auto s, auto ...a) {\n\
    \    cerr << \"\\e[1;32m(\" << s << \") = (\";\n    int f = 0;\n    (..., (cerr\
    \ << (f++ ? \", \" : \"\") << a));\n    cerr << \")\\e[0m\\n\";\n}\nvoid orange_(auto\
    \ s, auto L, auto R) {\n    cerr << \"\\e[1;33m[ \" << s << \" ] = [ \";\n   \
    \ using namespace experimental;\n    copy(L, R, make_ostream_joiner(cerr, \",\
    \ \"));\n    cerr << \" ]\\e[0m\\n\";\n}\nvoid sepline_(int length = 50) {\n \
    \   cerr << \"\\e[1;35m\";\n    cerr << string(length, '=');\n    cerr << \"\\\
    e[0m\\n\";\n}\n#else\n#define safe ((void)0)\n#define sepline safe\n#define debug(...)\
    \ safe\n#define orange(...) safe\n#endif\nvoid chmax(auto &x, auto val) { x =\
    \ max(x, val); }\nvoid chmin(auto &x, auto val) { x = min(x, val); }\nauto floor_div(auto\
    \ a, auto b) { return a / b - (a % b && (a < 0) ^ (b < 0)); }\nauto ceil_div(auto\
    \ a, auto b) { return a / b + (a % b && (a < 0) ^ (b > 0)); }\nstring bitstring(auto\
    \ x, int width = -1) {\n    assert(x >= 0);\n    string res;\n    while (x) res.push_back((x\
    \ & 1) + '0'), x >>= 1;\n    if (res.empty()) res = \"0\";\n    if (width != -1)\
    \ res.resize(width, '0');\n    ranges::reverse(res);\n    return res;\n}\nvector<int>\
    \ count_array(const auto &container, int sz = -1) {\n    if (container.empty())\
    \ return {};\n    if (sz == -1) sz = *ranges::max_element(container) + 1;\n  \
    \  vector<int> res(sz);\n    for (auto x : container) ++res[x];\n    return res;\n\
    }\n"
  dependsOn:
  - assumption.hpp
  isVerificationFile: false
  path: default_code.hpp
  requiredBy: []
  timestamp: '2026-12-14 18:44:42+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/1_library_checker/geometry/euclidean_mst.test.cpp
documentation_of: default_code.hpp
layout: document
redirect_from:
- /library/default_code.hpp
- /library/default_code.hpp.html
title: default_code.hpp
---
