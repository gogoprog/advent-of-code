#include "../../common_fast.h"

struct Context {

    static constexpr String waypoints = "roygbv";
    static constexpr int len = waypoints.length();

    void parse(auto lines) {
    }

    void part1(auto lines) {
        auto result{0_int64};

        for (auto program : lines) {

            int pos = 0;

            for (auto c : program) {

                while (waypoints[(++pos) % len] != c) {
                }
            }

            result = pos;

            log << "Part1: " << result << endl;
        }
    }

    void part2(auto lines) {
        auto result{0_int64};

        std::map<char, int> values;

        for (int i = 0; i < len; ++i) {
            values[waypoints[i]] = i;
        }

        values['r'] += len;

        for (auto program : lines) {

            String program2;
            program2 = program;

            std::sort(program2.begin(), program2.end(), [&](auto a, auto b) { return values[a] > values[b]; });

            int pos = 0;

            for (auto c : program2) {
                while (waypoints[(++pos) % len] != c) {
                }
            }

            result = pos;

            log << "Part2: " << result << endl;
        }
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
