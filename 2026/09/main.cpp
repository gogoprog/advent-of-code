#include "../../common_fast.h"

enum Direction { N = 0, S, W, E };
static const Vector<Coord> &deltas = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

Map<Set<int>, char> shapes_from_block = {
    {{N, S}, '-'}, //
    {{W, E}, '|'}, //
    {{N, W}, 'F'}, //
    {{N, E}, '7'}, //
    {{S, W}, 'L'}, //
    {{S, E}, 'J'}, //
};

Map<Set<int>, char> shapes_from_valid = {
    {{N, S}, '|'}, //
    {{W, E}, '-'}, //
    {{N, W}, 'J'}, //
    {{N, E}, 'L'}, //
    {{S, W}, '7'}, //
    {{S, E}, 'F'}, //
};

Map<int, Set<char>> blockers_from_dir = {
    {N, {0, '-', '#', 'L', 'J'}},
    {S, {0, '-', '#', 'F', '7'}},
    {W, {0, '|', '#', '7', 'J'}},
    {E, {0, '|', '#', 'L', 'F'}},
};

Map<int, Set<char>> valids_from_dir = {
    {N, {'|', 'F', '7'}},
    {S, {'|', 'L', 'J'}},
    {W, {'-', 'F', 'L'}},
    {E, {'-', '7', 'J'}},
};

Map<char, int> times = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};

using Grid3 = Map<Coord, char>;

struct Context {

    Grid grid;

    Int64 score(Grid3 &grid2) {
        Int64 r = 0;
        for (auto kv : grid2) {

            auto c = kv.first;

            int time = times[kv.second];

            Int64 factor = 1 + c.y + 1000 * c.x;

            r += factor * time;
        }

        return r;
    }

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

        // print();

        bool modified;
        do {
            modified = false;

            // log << "==============================" << endl;

            grid.for_each([&](auto coord, auto c) {
                c = solution[coord];
                if (c == '.') {
                    {
                        Set<int> blockeds;
                        Set<int> valids;

                        for (int dir = 0; dir < 4; dir++) {
                            auto c2 = solution[coord + deltas[dir]];

                            if (blockers_from_dir[dir].contains(c2)) {
                                blockeds.insert(dir);
                            }

                            if (valids_from_dir[dir].contains(c2)) {
                                valids.insert(dir);
                            }
                        }

                        if (blockeds.size() == 2) {
                            auto shape = shapes_from_block[blockeds];

                            if (shape) {
                                solution[coord] = shape;
                                modified = true;
                            }
                        }
                        if (valids.size() == 2) {
                            auto shape = shapes_from_valid[valids];

                            if (shape) {
                                solution[coord] = shape;
                                modified = true;
                            }
                        }
                    }
                }
            });

            // print();
        } while (modified);

        result = score(solution);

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
    process("sample2.txt");
    process("input.txt");
    return 0;
}
