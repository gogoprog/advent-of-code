#include "../../common_fast.h"

Int64 sum_below(Int64 n) {
    if (n < 2)
        return 0;
    return (n % 2 == 0) ? (n / 2) * (n - 1) : n * ((n - 1) / 2);
}

Int64 triangular(Int64 n) {
    return (n % 2 == 0) ? (n / 2) * (n + 1) : n * ((n + 1) / 2);
}

static Int64 tri_floor_index(Int64 x) {
    if (x <= 0)
        return 0;
    Int64 n = (Int64)((sqrtl(8.0L * x + 1.0L) - 1.0L) / 2.0L);
    while (n > 0 && triangular(n) > x)
        n--;
    while (triangular(n + 1) <= x)
        n++;
    return n;
}

struct Context {
    StringView seed;
    Int64 start;
    int length;

    void parse(auto lines) {
        seed = lines | rv::get0 | rv::split_string_view(' ') | rv::get1;
        start = lines | rv::get1 | rv::split_string_view(' ') | rv::get2 | rv::to_int;
        length = lines | rv::get2 | rv::split_string_view(' ') | rv::get2 | rv::to_int;
    }

    // Int64 computeIndex(const int slen, const Int64 j) {
    // }

    void part1(auto lines) {
        String password;

        password = seed;

        int slen = seed.length();

        int step = 1;

        while (password.length() <= start + length) {
            for (int i = 0; i < step; i++) {
                int pindex = step + step - i - 2;
                char c = password[pindex];
                password += c;
            }

            step += 1;
        }

        auto result = password.substr(start - 1, length);

        log << "Part1: " << result << endl;
    }

    void part2(auto lines) {
        String password;

        password = seed;

        int slen = seed.length();
        int step = 1;

        auto back_index = [&](auto index) {
            index -= slen;
            Int64 f = tri_floor_index(index) + 1;
            Int64 start = triangular(f - 1);
            Int64 o = index - start;
            Int64 start_v = f * 2 - 2;
            Int64 v = start_v - o;
            return v;
        };

        start += 100000000000000;

        String result;

        for (Int64 i = start - 1; i < start - 1 + length; ++i) {
            Int64 index = i;
            while (index >= slen) {
                index = back_index(index);
            }

            result += seed[index];
        }

        log << "Part2: " << result << endl;
    }
};

void process(const char *filename) {
    log << "Processing " << filename << endl;
    auto content = getFileContent(filename);
    auto lines = rs::split_string_view(content, '\n');
    {
        Context context;
        context.parse(lines);
        context.part1(lines);
        context.part2(lines);
    }
}

int main() {
    process("sample.txt");
    process("input.txt");
    return 0;
}
