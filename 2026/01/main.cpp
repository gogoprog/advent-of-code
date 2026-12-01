#include "../../common_fast.h"

struct Context {

    Map<int, int> occurences;

    void parse(auto lines) {
        for (auto line : lines) {
            auto i = line | rv::to_int;
            occurences[i]++;
        }
    }

    void part1(auto lines) {
        auto result{0_int64};

        Vector<int> list;

        for (auto kv : occurences) {
            list.push_back(kv.first);
        }

        std::sort(list.begin(), list.end(), [&](auto a, auto b) { return occurences[a] > occurences[b]; });

        result = list[0] * list[1] * list[2];

        log << "Part1: " << result << endl;
    }

    void part2(auto lines) {
        auto result{0_int64};

        Vector<int> list;

        for (auto kv : occurences) {
            list.push_back(kv.first);
        }

        std::sort(list.begin(), list.end(), [&](auto a, auto b) { return occurences[a] < occurences[b]; });

        result = list[0] * list[1] * list[2];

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
