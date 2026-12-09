#include "../../common_fast.h"

enum Direction { N = 0, S, W, E };
static const Vector<Coord> &deltas = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
Map<Set<int>, char> shapes_from_block = {
    {{N, S}, '-'}, {{W, E}, '|'}, {{N, W}, 'F'}, {{N, E}, '7'}, {{S, W}, 'L'}, {{S, E}, 'J'},
};

Map<int, Set<char>> blockers_from_dir = {
    {N, {0, '-', '#', 'L', 'J'}},
    {S, {0, '-', '#', 'F', '7'}},
    {W, {0, '|', '#', '7', 'J'}},
    {E, {0, '|', '#', 'L', 'F'}},
};

struct Context {

    Grid grid;

    void parse(auto lines) {
        grid.parse(lines);
    }

    void part1(auto lines) {
        auto result{0_int64};

        Map<Coord, char> solution;

        auto print = [&]() {
            for (int y = 0; y < grid.height; ++y) {
                for (int x = 0; x < grid.width; ++x) {
                    log << solution[{x, y}];
                }
                log << endl;
            }
        };

        grid.for_each([&](auto coord, auto c) { solution[coord] = c; });

        print();

        for (int i = 0; i < 3; ++i) {

            log << i << endl;

            grid.for_each([&](auto coord, auto c) {
                c = solution[coord];
                if (c == '.') {

                    Set<int> blockeds;
                    for (int dir = 0; dir < 4; dir++) {
                        auto c2 = solution[coord + deltas[dir]];
                        // grid.safeGet(coord + deltas[dir]);

                        if (blockers_from_dir[dir].contains(c2)) {
                            blockeds.insert(dir);
                        }
                    }

                    auto shape = shapes_from_block[blockeds];

                    if (shape) {
                        solution[coord] = shape;
                    }
                }
            });

            print();
        }

        log << "Part1: " << result << endl;
    }

    void part2(auto lines) {
        auto result{0_int64};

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
    // process("input.txt");
    return 0;
}
