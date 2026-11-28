#pragma once

#include "String/kmp.hpp"

// Adapted from Kosolobov, "Online Detection of Repetitions with Backtracking",
// sections 2-3. Batch the catcher's anchor searches in stable windows with KMP.
// For fixed e = num / den > 1, q pushes/pops take O(q log(m+2)) total time
// and O(m) space, where m is the maximum length. Symbols need only equality.
template<typename T = char>
class RollbackRepetition {
public:
    struct Repetition {
        int l, r, period;
    };
private:
    struct Candidate {
        int period;
        long long ready;
        int mismatch;
    };
    struct Catcher {
        int center;
        std::vector<Candidate> candidates;
    };

    int extra, den;
    std::vector<T> text;
    std::vector<Catcher> levels;
    std::optional<Repetition> hit;

    long long overlap(int p) const {
        return (1LL * extra * p + den - 1) / den;
    }

    void record(int p) {
        int l = static_cast<int>(size() - p - overlap(p));
        if (!hit || l < hit->l) hit = Repetition{l, size(), p};
    }

    auto slice(int l, int r) const {
        return std::ranges::subrange(text.cbegin() + l, text.cbegin() + r);
    }

    void rebuild(Catcher &c, int b) {
        int n = size();
        int center = c.center = std::max(n, 4 * b);
        c.candidates.clear();
        long long low = (4LL * b - 1) * den / extra + 1;
        long long high = std::min<long long>((8LL * b - 1) * den / extra, center - 3 * b);
        for (long long base = low; base <= high; base += b) {
            int i = static_cast<int>(center - 3 * b - base);
            int from = center - 3 * b;
            int last = i + static_cast<int>(std::min(high, base + b - 1));
            auto offsets = match(slice(from, last + b), slice(i, i + b));
            for (int offset : offsets) {
                int p = static_cast<int>(base + offset);
                int left = from + offset, end = left + b;
                long long d = overlap(p);
                while (left > p && end - left < d && text[left - 1] == text[left - p - 1])
                    --left;
                int k = end;
                while (k < n && text[k] == text[k - p]) ++k;
                c.candidates.push_back({p, left + d, k < n ? k : -1});
            }
        }
    }

    void update(bool pushing) {
        int n = size();
        if (!levels.empty() && n < 3LL * (1LL << (levels.size() - 1)))
            levels.pop_back();
        if (n >= 4LL * (1LL << levels.size()))
            levels.push_back({-1, {}});

        int b = 1;
        for (auto &c : levels) {
            bool fresh = c.center < 0 || n < c.center - b || n > 1LL * c.center + b;
            if (fresh) rebuild(c, b);
            for (auto &x : c.candidates) {
                if (pushing) {
                    if (!fresh && x.mismatch < 0 && !(text[n - 1] == text[n - 1 - x.period]))
                        x.mismatch = n - 1;
                    if (x.mismatch < 0 && x.ready <= n) record(x.period);
                }
                else if (x.mismatch >= n) x.mismatch = -1;
            }
            b *= 2;
        }
        if (!pushing) return;

        int limit = static_cast<int>(std::min<long long>(n - 1, 3LL * den / extra));
        for (int p = 1; p <= limit; ++p) {
            int d = static_cast<int>(overlap(p));
            if (d > n - p) continue;
            int k = 0;
            while (k < d && text[n - 1 - k] == text[n - 1 - k - p]) ++k;
            if (k == d) record(p);
        }
    }

public:
    explicit RollbackRepetition(int num = 2, int denominator = 1) {
        assert(0 < denominator && denominator < num);
        int g = std::gcd(num, denominator);
        extra = (num - denominator) / g;
        den = denominator / g;
    }
    int size() const { return static_cast<int>(text.size()); }
    int version() const { return size(); }
    std::optional<Repetition> repetition() const { return hit; }
    bool push(const T &value) {
        text.push_back(value);
        if (!hit) update(true);
        return hit.has_value();
    }
    void pop() {
        assert(size() > 0);
        text.pop_back();
        if (hit && size() >= hit->r) return;
        hit.reset();
        update(false);
    }
    void undo(int v) {
        assert(0 <= v && v <= size());
        while (size() > v) pop();
    }
};
