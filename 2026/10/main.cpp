#include "../../common_fast.h"

static const Vector<Coord> &deltas = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

struct Context {

    Vector<Grid> grids;

    void parse(auto content) {

        auto parts = content | rv::split_sv("\n\n");

        for (auto part : parts) {
            auto lines = rs::split_string_view(part, '\n');
            grids.push_back({});
            grids.back().parse(lines);
        }
    }

    int solve(const Grid &grid, const Coord start) {
        int best = 10000000;

        struct Node {
            Vector<Coord> path;
        };

        Queue<Node> q;
        q.push({{start}});

        Map<Coord, int> visited;

        while (!q.empty()) {
            const auto node = q.front();
            q.pop();

            auto current = node.path.back();

            auto &v = visited[current];

            if (v && v < node.path.size()) {
                continue;
            }

            v = node.path.size();

            if (grid.get(current) == 'S') {
                if (node.path.size() < best) {
                    best = node.path.size();
                }
                continue;
            }

            for (auto delta : deltas) {
                auto ncoord = current + delta;
                if (grid.get(ncoord) != '#') {
                    auto copy = node;
                    copy.path.push_back(ncoord);
                    q.push(copy);
                }
            }
        }

        return best - 1;
    }

    Int64 solve(const Grid &grid) {

        int robots = grid.count('@');

        int result = 0;
        grid.for_each([&](auto coord, auto v) {
            if (v == '@') {
                result += solve(grid, coord);
            }
        });

        return result;
    }

    void part1() {
        auto result{1_int64};

        for (auto &grid : grids) {
            result *= solve(grid);
        }

        log << "Part1: " << result << endl;
    }

    int solve2(const Grid &grid) {
        int best = 100000000;

        Vector<Coord> positions;
        static Vector<Coord> targets;

        targets.clear();

        grid.for_each([&](auto coord, auto v) {
            if (v == '@') {
                positions.push_back(coord);
            }
            if (v == 'S') {
                targets.push_back(coord);
            }
        });

        static int robots;
        robots = positions.size();

        struct Node {
            Vector<Coord> positions;
            int steps{0};

            int distanceToTarget() const {
                int result = 0;

                for (int i = 0; i < robots; ++i) {
                    auto delta = targets[i] - positions[i];
                    result += delta.manhattan();
                }

                return result;
            }

            bool operator<(const Node &other) const {
                // if (steps == other.steps) {
                return distanceToTarget() > other.distanceToTarget();
                // }
                // return steps > other.steps;
            }
        };

        PriorityQueue<Node> q;
        q.push({{positions}, 0});

        Map<Vector<Coord>, int> visited;

        while (!q.empty()) {
            const auto node = q.top();
            q.pop();

            auto current = node.positions;

            auto &v = visited[current];

            if (v && v <= node.steps) {
                continue;
            }

            if (node.steps >= best) {
                continue;
            }

            v = node.steps;

            auto check =
                std::all_of(current.begin(), current.end(), [&](auto coord) { return grid.get(coord) == 'S'; });
            if (check) {
                if (node.steps < best) {
                    log << "found " << node.steps << endl;
                    best = node.steps;
                }
                continue;
            }

            for (auto delta : deltas) {
                auto copy = node;
                for (auto &position : copy.positions) {
                    auto ncoord = position + delta;
                    if (grid.get(ncoord) != '#') {
                        position = ncoord;
                    }
                }
                copy.steps++;
                q.push(copy);
            }
        }

        return best;
    }

    void part2() {
        auto result{1};

        for (auto &grid : grids) {
            result *= solve2(grid);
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
        context.parse(content);
        context.part1();
        context.part2();
    }
}

int main() {
    process("sample.txt");
    process("input.txt");
    return 0;
}
