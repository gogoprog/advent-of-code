#include "../../common_fast.h"

enum Direction { N = 0, E, S, W };
static const Vector<Coord> &deltas = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};

using Connection = Pair<int, int>;
using Connections = Map<Connection, Int64>;

struct Context {

    struct Room {
        char name;
        Grid recursive;
        Grid mundane;
        int size;

        Array<Connections, 10> connectionsCost;
        Array<UnorderedMap<int, Set<int>>, 10> connections;
    };

    Map<char, Room> rooms;
    int roomSize;

    static constexpr Array<int, 4> sides = {N, E, S, W};
    static constexpr Array<Pair<int, int>, 6> sideToSide = {Pair{N, S}, {N, W}, {N, E}, {W, E}, {S, E}, {S, W}};

    Vector<Coord> getCoords(int side) {
        Vector<Coord> result;
        auto size = roomSize;
        switch (side) {
            case N:
                for (int i = 0; i < size; ++i)
                    result.push_back({i, 0});
                break;
            case S:
                for (int i = 0; i < size; ++i)
                    result.push_back({i, size - 1});
                break;
            case W:
                for (int i = 0; i < size; ++i)
                    result.push_back({0, i});
                break;
            case E:
                for (int i = 0; i < size; ++i)
                    result.push_back({size - 1, i});
                break;
        }

        return result;
    }

    void parse(auto content) {

        auto parts = content | rv::split_sv("\n\n\n");

        for (auto part : parts) {
            auto blocks = part | rv::split_sv("\n\n");

            auto title = blocks | rv::get0 | rv::split_sv('\n') | rv::get0 | rv::split_sv(" ") | rv::get1;

            auto rec = blocks | rv::get1 | rv::split_sv('\n');
            auto mun = blocks | rv::get2 | rv::split_sv('\n');

            Room room;
            room.name = title[1];
            room.recursive.parse(rec);
            room.mundane.parse(mun);
            room.size = room.recursive.width;

            rooms[room.name] = room;
        }

        roomSize = rooms.begin()->second.size;
    }

    Int64 compute4(auto from, auto target, const Room &room) {
        static Coord ntarget;

        ntarget = target;

        struct Node {
            Coord pos;
            Int64 steps;

            int cost() const {
                auto distance = (ntarget - pos).manhattan();
                return steps + distance;
            }

            int distance() const {
                return (ntarget - pos).manhattan();
            };

            bool operator<(const Node &other) const {
                if (cost() != other.cost())
                    return cost() > other.cost();
                return distance() > other.distance();
            }
        };

        if (room.mundane.get(from) != '.')
            return 0;

        PriorityQueue<Node> q;

        Int64 best = 0;

        Map<Coord, Int64> visited;

        q.push({from, 0});

        while (!q.empty()) {
            const auto node = q.top();
            q.pop();

            auto &v = visited[node.pos];

            if (v && v <= node.steps) {
                continue;
            }

            if (best && node.steps >= best)
                continue;

            if (room.mundane.safeGet(node.pos) != '.')
                continue;

            v = node.steps;

            if (node.pos == target) {
                if (!best || node.steps < best) {
                    best = node.steps;
                }
            } else {
                for (int d = 0; d < 4; ++d) {
                    auto delta = deltas[d];
                    auto npos = node.pos + delta;

                    char c = room.mundane.safeGet(npos);

                    if (c == '.') {
                        auto copy = node;
                        copy.steps++;
                        copy.pos = npos;
                        q.push(copy);
                    }
                }
            }
        }

        return best;
    }

    Int64 compute5(auto from, auto from_side, auto target, auto target_side, const Room &room, const int depth) {
        struct Node {
            Coord pos;
            Int64 steps;
            int side;
        };

        Queue<Node> q;

        Int64 best = 0;

        Map<Pair<Coord, int>, Int64> visited;

        {
            char c = room.recursive.safeGet(from);

            if (!c)
                return 0;

            auto &conns = rooms[c].connections[depth - 1];
            if (!conns.contains(from_side))
                return 0;

            for (auto nside : rooms[c].connections[depth - 1][from_side]) {
                auto extracost = rooms[c].connectionsCost[depth - 1][{from_side, nside}];
                q.push({from, extracost, nside});
            }
        }

        while (!q.empty()) {
            const auto node = q.front();
            q.pop();

            auto &v = visited[{node.pos, node.side}];

            if (v && v < node.steps) {
                continue;
            }

            v = node.steps;

            char c = room.recursive.safeGet(node.pos);

            if (!c)
                continue;

            if (node.pos == target && node.side == target_side) {
                if (!best || node.steps < best) {
                    best = node.steps;
                }
            } else {
                auto nside = node.side;
                auto delta = deltas[nside];
                auto npos = node.pos + delta;

                char c2 = room.recursive.safeGet(npos);
                if (!c2)
                    continue;
                auto &conns = rooms[c2].connections[depth - 1];

                nside = (nside + 2) % 4;

                for (auto v : conns[nside]) {
                    auto r = rooms[c2].connectionsCost[depth - 1][{nside, v}];

                    if (r) {
                        auto copy = node;
                        copy.steps += r + 1;
                        copy.pos = npos;
                        copy.side = v;
                        q.push(copy);
                    }
                }
            }
        }

        return best;
    }

    void part1() {
        auto result{0_int64};

        for (int i = 0; i <= 9; ++i) {
            for (auto &kv : rooms) {
                auto &room = kv.second;

                // log << "Room " << room.name << "." << i << endl;

                for (auto [side, side2] : sideToSide) {
                    for (auto c : getCoords(side)) {
                        for (auto c2 : getCoords(side2)) {

                            Int64 r;

                            if (i == 0) {
                                r = compute4(c, c2, room);
                            } else {
                                r = compute5(c, side, c2, side2, room, i);
                            }

                            if (r) {
                                room.connectionsCost[i][{side, side2}] = r;
                                room.connectionsCost[i][{side2, side}] = r;
                                room.connections[i][side].insert(side2);
                                room.connections[i][side2].insert(side);
                            }
                        }
                    }
                }
            }
        }

        result = rooms['T'].connectionsCost[9][{W, E}];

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
        context.parse(content);
        context.part1();
        context.part2(lines);
    }
}

int main() {
    process("sample.txt");
    process("input.txt");
    return 0;
}
