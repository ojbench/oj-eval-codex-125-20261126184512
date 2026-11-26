#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <vector>

class FastInput {
    std::array<char, 1 << 16> buffer{};
    std::size_t position = 0, length = 0;

    char get() {
        if (position == length) {
            length = std::fread(buffer.data(), 1, buffer.size(), stdin);
            position = 0;
            if (length == 0) return 0;
        }
        return buffer[position++];
    }

public:
    int next() {
        char c = get();
        while (c && c <= ' ') c = get();
        int value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + c - '0';
            c = get();
        }
        return value;
    }
};

class DisjointSet {
    // Roots store negative component sizes; other entries store parents.
    std::vector<int> parent;

public:
    explicit DisjointSet(int size) : parent(size, -1) {}

    int find(int x) {
        int root = x;
        while (parent[root] >= 0) root = parent[root];
        while (x != root) {
            int next = parent[x];
            parent[x] = root;
            x = next;
        }
        return root;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (parent[a] > parent[b]) std::swap(a, b);
        parent[a] += parent[b];
        parent[b] = a;
    }
};

int main() {
    FastInput input;
    int tests = input.next();
    while (tests--) {
        const int n = input.next();
        std::vector<std::uint64_t> entries(2 * n), scratch(2 * n);
        std::vector<unsigned char> equal(n);
        for (int i = 0; i < n; ++i) {
            const auto a = static_cast<std::uint64_t>(input.next());
            const auto b = static_cast<std::uint64_t>(input.next());
            equal[i] = input.next();
            // Keep each endpoint's original position attached to its variable ID.
            entries[2 * i] = (a << 32) | static_cast<unsigned>(2 * i);
            entries[2 * i + 1] = (b << 32) | static_cast<unsigned>(2 * i + 1);
        }

        // Variable IDs use at most 30 bits, so two stable radix passes suffice.
        constexpr unsigned radix = 1 << 15;
        std::array<unsigned, radix> offsets{};
        for (unsigned shift : {32u, 47u}) {
            offsets.fill(0);
            for (auto entry : entries) ++offsets[(entry >> shift) & (radix - 1)];
            unsigned total = 0;
            for (auto &count : offsets) {
                const unsigned old = count;
                count = total;
                total += old;
            }
            for (auto entry : entries) {
                scratch[offsets[(entry >> shift) & (radix - 1)]++] = entry;
            }
            entries.swap(scratch);
        }

        std::vector<int> endpoints(2 * n);
        int distinct = 0;
        std::uint64_t previous = 0;
        for (auto entry : entries) {
            const auto variable = entry >> 32;
            if (variable != previous) {
                ++distinct;
                previous = variable;
            }
            endpoints[static_cast<std::uint32_t>(entry)] = distinct - 1;
        }
        DisjointSet components(distinct);
        for (int i = 0; i < n; ++i) {
            if (equal[i]) components.unite(endpoints[2 * i], endpoints[2 * i + 1]);
        }
        bool consistent = true;
        for (int i = 0; i < n; ++i) {
            if (!equal[i] && components.find(endpoints[2 * i]) ==
                                 components.find(endpoints[2 * i + 1])) {
                consistent = false;
                break;
            }
        }
        std::puts(consistent ? "YES" : "NO");
    }
}
