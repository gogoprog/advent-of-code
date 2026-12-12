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

        Coord getEntry(int d) const {
            switch (d) {
                case N:
                    return {size / 2, 0};
                case S:
                    return {size / 2, size - 1};
                case W:
                    return {0, size / 2};
                case E:
                    return {size - 1, size / 2};
            }

            assert(false);
            return {0, 0};
        }

        Array<Connections, 9> connectionsCost;
        Array<Map<int, Coord>, 9> entrances;
        Array<Map<int, int>, 9> connections;
    };

    int roomSize;

    Vector<int> getSides() {
        return {N, E, S, W};
    }

    Vector<Coord> getCoords(int side) {
        Vector<Coord> result;
        auto size = roomSize * roomSize;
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

    Vector<Coord> getCoords2(int side) {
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

    int getSide(Coord c) const {

        if (c.x != 0) {
            if (c.y == 0) {
                return N;
            } else if (c.y == roomSize - 1) {
                return S;
            }
        }

        if (c.y != 0) {
            if (c.x == 0) {
                return W;
            } else if (c.x == roomSize - 1) {
                return E;
            }
        }

        return -1;
    }

    bool isSide(const Coord &coord, int side) const {
        switch (side) {
            case N:
                return coord.y == 0;
            case S:
                return coord.y == roomSize - 1;
            case W:
                return coord.x == 0;
            case E:
                return coord.x == roomSize - 1;
        }

        assert(false);
        return false;
    }

    Map<char, Room> rooms;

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

    static Coord toCoord(const Coord64 coord) {
        return Coord{int(coord.x), int(coord.y)};
    }

    char get(const Coord64 coord) {
        auto *room = &rooms['T'];

        Int64 size = room->size;
        const int recs = 1;

        auto rest = coord;

        for (int i = 0; i < recs + 1; ++i) {
            rest = (rest / ipow(size, recs + 1 - i));
            room = &rooms[room->recursive.get(toCoord(rest))];
        }

        return room->mundane.get(toCoord({coord.x % size, coord.y % size}));
    }

    char get(Room &start_room, const Coord coord) {
        auto room = &start_room;
        int size = room->size;

        const int recs = 1;
        int size2 = ipow(size, recs + 1);

        if (coord.x < 0 || coord.y < 0 || coord.x >= size2 || coord.y >= size2)
            return 0;

        auto rest = coord;

        for (int i = 0; i < recs; ++i) {
            rest = (rest / size);
            room = &rooms[room->recursive.get(rest)];
            break;
        }

        return room->mundane.get(toCoord({coord.x % size, coord.y % size}));
    }

    void print() {
        for (int y = 0; y < 25; ++y) {
            for (int x = 0; x < 25; ++x) {

                log << get(rooms['T'], Coord{x, y});
            }

            log << endl;
        }
    }

    Int64 compute4(auto from, auto target, Room &room) {
        static Coord ntarget = target;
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

            // log << node.pos << endl;

            if (get(room, node.pos) != '.')
                continue;

            // log << node.pos << endl;

            v = node.steps;

            if (node.pos == target) {
                if (!best || node.steps < best) {
                    best = node.steps;
                }
            } else {
                for (int d = 0; d < 4; ++d) {
                    auto delta = deltas[d];
                    auto npos = node.pos + delta;

                    char c = get(room, npos);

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

    Int64 compute5(auto from, auto from_side, auto target, auto target_side, Room &room, const int depth) {
        struct Node {
            Coord pos;
            Int64 steps;
            int side;
        };

        Queue<Node> q;

        Int64 best = 0;

        Map<Pair<Coord, int>, Int64> visited;

        // log << "compute " << endl;

        {
            char c = room.recursive.safeGet(from);

            if (!c)
                return 0;

            auto &conns = rooms[c].connections[depth - 1];
            if (conns.find(from_side) == conns.end()) {
                return 0;
            }

            auto nside = rooms[c].connections[depth - 1][from_side];
            auto extracost = rooms[c].connectionsCost[depth - 1][{from_side, nside}];

            q.push({from, extracost, nside});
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

            // auto exit = rooms[c].entrances[depth - 1][nside];
            if (!c)
                continue;

            if (node.pos == target && node.side == target_side) {
                // log << "oui" << endl;
                if (!best || node.steps < best) {
                    best = node.steps;
                    // log << "found !" << best << endl;
                }
            } else {
                auto nside = node.side;
                auto delta = deltas[nside];
                auto npos = node.pos + delta;

                char c2 = room.recursive.safeGet(npos);
                auto &conns = rooms[c2].connections[depth - 1];

                auto exit = rooms[c].entrances[depth - 1][nside];
                nside = (nside + 2) % 4;

                if (conns.find(nside) != conns.end()) {
                    auto v = conns[nside];
                    auto r = rooms[c2].connectionsCost[depth - 1][{nside, v}];

                    auto entrance = rooms[c2].entrances[depth - 1][nside];

                    // log << exit << " vs " << entrance << endl;
                    assert(exit.x == entrance.x || exit.y == entrance.y);

                    if (r) {
                        // log << r << endl;
                        auto copy = node;
                        // copy.steps += r;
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

        // print2();

        // log << "-" << endl;
        // print();
        // return;
        //

        log << "Rooms = " << rooms.size() << endl;

        for (auto &kv : rooms) {
            auto &room = kv.second;

            log << "Room " << room.name << endl;

            for (auto side : getSides()) {
                for (auto side2 : getSides()) {

                    if (side != side2) {
                        for (auto c : getCoords(side)) {
                            for (auto c2 : getCoords(side2)) {

                                if (c == c2)
                                    continue;

                                auto r = compute4(c, c2, room);

                                if (r) {
                                    room.connectionsCost[0][{side, side2}] = r;
                                    room.connectionsCost[0][{side, side2}] = r;
                                    room.connections[0][side] = side2;
                                    room.connections[0][side2] = side;
                                    room.entrances[0][side] = c;
                                    room.entrances[0][side2] = c2;

                                    log << side << "-" << side2 << " -> " << r << endl;
                                }
                            }
                        }
                    }
                }
            }
        }

        for (int i = 1; i <= 8; ++i) {
            log << "==-===============================" << endl;
            for (auto &kv : rooms) {
                auto &room = kv.second;

                log << "Room " << room.name << endl;

                for (auto side : getSides()) {
                    for (auto side2 : getSides()) {

                        if (side != side2) {
                            for (auto c : getCoords2(side)) {
                                for (auto c2 : getCoords2(side2)) {

                                    auto r = compute5(c, side, c2, side2, room, i);

                                    if (r) {
                                        room.connectionsCost[i][{side, side2}] = r;
                                        room.connectionsCost[i][{side, side2}] = r;
                                        room.connections[i][side] = side2;
                                        room.connections[i][side2] = side;
                                        room.entrances[i][side] = c;
                                        room.entrances[i][side2] = c2;
                                        log << c << "-" << c2 << " -> " << r << endl;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        // for (auto side : getCoords(W)) {
        //     for (auto side2 : getCoords(E)) {
        //         auto r = compute4(side, side2, rooms['T'], 1);

        //         if (r) {
        //             rooms['T'].connections[1][{W, E}] = r;
        //             rooms['T'].connections[1][{E, W}] = r;
        //             log << side << side2 << r << endl;
        //         }
        //     }
        // }

        result = rooms['T'].connectionsCost[8][{W, E}];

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
