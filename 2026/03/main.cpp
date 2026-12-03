#include "../../common_fast.h"

struct Context {
    Grid grid;

    void parse(auto lines) {
        grid.parse(lines);
    }

    void part1(auto lines) {
        auto result{0_int64};

        grid.for_each([&](auto pos, auto value) {
            if (value == '#') {
                for (int i = 1; i < grid.width - pos.x; i++) {
                    auto pos1 = pos + Coord{i, 0};
                    auto pos2 = pos + Coord{i, i};
                    auto pos3 = pos + Coord{0, i};
                    if (grid.isValid(pos1) && grid.isValid(pos2) && grid.isValid(pos3)) {
                        if (grid.get(pos1) == '#' && grid.get(pos2) == '#' && grid.get(pos3) == '#') {
                            result++;
                        }
                    }
                }
            }
        });

        log << "Part1: " << result << endl;
    }

    void part2(auto lines) {
        auto result{0_int64};

        Set<Coord> trees;

        grid.for_each([&](auto pos, auto value) {
            if (value == '#') {
                trees.insert(pos);
            };
        });

        for (auto tree1 : trees) {
            for (auto tree2 : trees) {
                auto delta = tree2 - tree1;

                if (delta.x > 0 && delta.y >= 0) {
                    auto pos3 = tree1 + Coord{-delta.y, delta.x};
                    auto pos4 = pos3 + delta;

                    if (grid.safeGet(pos3) == '#' && grid.safeGet(pos4) == '#') {
                        result++;
                    }
                }
            }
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
