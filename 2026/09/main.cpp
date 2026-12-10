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
    Grid3 solution;
    Uint16 size;
    int circuitSize;

    inline Uint16 toIndex(Coord c) const {
        return c.y * size + c.x;
    }

    inline Coord toCoord(Uint16 index) const {
        return {index % size, index / size};
    }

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

    void print() {
        for (int y = 0; y < grid.height; ++y) {
            for (int x = 0; x < grid.width; ++x) {
                log << solution[{x, y}];
            }
            log << endl;
        }
    };

    void parse(auto lines) {
        grid.parse(lines);
        size = grid.width;

        circuitSize = 0;
        grid.for_each([&](auto coord, auto v) {
            if (v != '#')
                circuitSize++;
        });
    }

    void part1(auto lines) {
        auto result{0_int64};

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
        } while (modified);

        // print();

        result = score(solution);

        log << "Part1: " << result << endl;
    }

    using Path = Vector<Uint16>;

    // struct Node {
    //     Path path;
    //     Vector<char> values;
    //     Int8 dir;
    // };
    struct Node {
        // Path path;
        // Vector<char> values;
        Map<Coord, char> values;
    };

    void push_value(Node &node, Coord c, char v) {
        // node.path.push_back(toIndex(c));
        // node.values.push_back(v);
        node.values[c] = v;
    }

    char get_node_value(const Node &node, auto coord) {
        // auto it = rs::find(node.path, toIndex(coord));
        // if (it != node.path.end()) {
        //     int index = it - node.path.begin();
        //     return node.values[index];
        // }

        // return 0;

        auto it = node.values.find(coord);

        if (it != node.values.end())
            return it->second;

        return '.';
    };

    char get_value(const Node &node, auto coord) {
        char c = solution[coord];
        if (c == '.') {
            // auto it = rs::find(node.path, toIndex(coord));
            // if (it != node.path.end()) {
            //     int index = it - node.path.begin();
            //     return node.values[index];
            // }
            return get_node_value(node, coord);
        }

        return c;
    };

    void print(const Node &node) {
        log << "==============" << endl;
        for (int y = 0; y < grid.height; ++y) {
            for (int x = 0; x < grid.width; ++x) {
                auto v = get_value(node, Coord{x, y});
                if (!v)
                    v = '.';
                log << v;
            }
            log << endl;
        }
    };
    /*
        void part2_(auto lines) {
            auto result{0_int64};

            Queue<Node> q;

            q.push({{0}, {'F'}, S});

            int total = 0;
            int total2 = 0;

            for (auto kv : solution) {
                if (kv.second == '.') {
                    total2++;
                }
            }
            log << "Total . = " << total2 << endl;
            grid.for_each([&](auto coord, auto v) {
                if (v != '#')
                    total++;
            });

            auto compute_path = [&](const Node &node) {
                Coord start = {0, 0};
                int dir = S;

                auto current = start;
                int r = 0;

                do {
                    current += deltas[dir];
                    auto v = get_value(node, current);
                    r++;

                    switch (dir) {
                        case S: {
                            switch (v) {
                                case 'L':
                                    dir = E;
                                    break;
                                case 'J':
                                    dir = W;
                                    break;
                            }
                        } break;
                        case N: {
                            switch (v) {
                                case 'F':
                                    dir = E;
                                    break;
                                case '7':
                                    dir = W;
                                    break;
                            }
                        } break;
                        case W: {
                            switch (v) {
                                case 'L':
                                    dir = N;
                                    break;
                                case 'F':
                                    dir = S;
                                    break;
                            }
                        } break;
                        case E: {
                            switch (v) {
                                case 'J':
                                    dir = N;
                                    break;
                                case '7':
                                    dir = S;
                                    break;
                            }
                        } break;
                    }

                } while (current != start);

                return r;
            };

            Node best;

            while (!q.empty()) {
                const auto node = q.front();
                q.pop();

                auto current_coord = toCoord(node.path.back());
                int dir = node.dir;

                Coord next_coord;

                bool process = true;

                auto push_copy = [&](char c, int dir) {
                    auto copy = node;
                    copy.values.push_back(c);
                    copy.path.push_back(toIndex(next_coord));
                    copy.dir = dir;
                    if (1) {
                        // for (auto delta : deltas) {
                        for (int d = 0; d < 4; d++) {
                            // if (d == dir)
                            //     continue;
                            auto delta = deltas[d];
                            auto coord = next_coord + delta;
                            auto c = get_value(copy, coord);
                            if (c == '.') {
                                Set<int> blockeds;
                                Set<int> valids;

                                for (int dir = 0; dir < 4; dir++) {
                                    auto c2 = get_value(copy, coord + deltas[dir]);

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
                                        copy.path.insert(copy.path.begin(), toIndex(coord));
                                        copy.values.insert(copy.values.begin(), shape);
                                        // log << "it helped : " << coord << endl;
                                    }
                                } else if (valids.size() == 2) {
                                    auto shape = shapes_from_valid[valids];

                                    if (shape) {
                                        copy.path.insert(copy.path.begin(), toIndex(coord));
                                        copy.values.insert(copy.values.begin(), shape);
                                        // log << "it helped2 : " << coord << endl;
                                    }
                                }
                            }
                        }
                    }
                    q.push(copy);
                };

                // if ((node.path.size() % 100) == 0) {
                //     log << node.path.size() << "/" << total << endl;
                // }

                while (process) {
                    next_coord = current_coord + deltas[dir];
                    auto next = get_value(node, next_coord);
                    current_coord = next_coord;

                    // log << node.path << endl;

                    if (next_coord == Coord{0, 0}) {
                        auto l = compute_path(node);
                        if (compute_path(node) == total) {
                            best = node;
                            log << "found !" << endl;
                            break;
                        }
                        break;
                    }

                    switch (dir) {
                        case S: {
                            switch (next) {
                                case '|': {
                                    dir = S;
                                } break;
                                case 'J': {
                                    dir = W;
                                } break;
                                case 'L': {
                                    dir = E;
                                } break;
                                case '.': {
                                    {
                                        process = false;
                                        auto next2 = get_value(node, next_coord + deltas[S]);

                                        if (next2 == '|' || next2 == 'J' || next2 == 'L') {
                                            push_copy('|', S);
                                        } else {
                                            auto next3 = get_value(node, next_coord + deltas[W]);
                                            if (next3 == '-' || next3 == 'F' || next3 == 'L') {
                                                push_copy('J', W);
                                            } else {
                                                auto next4 = get_value(node, next_coord + deltas[E]);
                                                if (next4 == '-' || next4 == 'J' || next4 == '7') {
                                                    push_copy('L', E);
                                                } else {

                                                    if (next2 == '.')
                                                        push_copy('|', S);
                                                    if (next3 == '.')
                                                        push_copy('J', W);
                                                    if (next4 == '.')
                                                        push_copy('L', E);
                                                }
                                            }
                                        }
                                    }
                                } break;
                                default:
                                    process = false;
                                    break;
                            }
                        } break;
                        case N: {
                            switch (next) {
                                case '|': {
                                    dir = N;
                                } break;
                                case 'F': {
                                    dir = E;
                                } break;
                                case '7': {
                                    dir = W;
                                } break;
                                case '.': {
                                    {
                                        process = false;
                                        auto next2 = get_value(node, next_coord + deltas[N]);

                                        if (next2 == '|' || next2 == '7' || next2 == 'F') {
                                            push_copy('|', N);
                                        } else {
                                            auto next3 = get_value(node, next_coord + deltas[W]);
                                            if (next3 == '-' || next3 == 'F' || next3 == 'L') {
                                                push_copy('7', W);
                                            } else {
                                                auto next4 = get_value(node, next_coord + deltas[E]);
                                                if (next4 == '-' || next4 == 'J' || next4 == '7') {
                                                    push_copy('F', E);
                                                } else {
                                                    if (next2 == '.')
                                                        push_copy('|', N);
                                                    if (next3 == '.')
                                                        push_copy('7', W);
                                                    if (next4 == '.')
                                                        push_copy('F', E);
                                                }
                                            }
                                        }
                                    }
                                } break;
                                default:
                                    process = false;
                                    break;
                            }
                        } break;
                        case W: {
                            switch (next) {
                                case '-': {
                                    dir = W;
                                } break;
                                case 'F': {
                                    dir = S;
                                } break;
                                case 'L': {
                                    dir = N;
                                } break;
                                case '.': {
                                    {
                                        process = false;
                                        auto next2 = get_value(node, next_coord + deltas[W]);

                                        if (next2 == '-' || next2 == 'F' || next2 == 'L') {
                                            push_copy('-', W);
                                        } else {
                                            auto next3 = get_value(node, next_coord + deltas[N]);
                                            if (next3 == '|' || next3 == 'F' || next3 == '7') {
                                                push_copy('L', N);
                                            } else {
                                                auto next4 = get_value(node, next_coord + deltas[S]);
                                                if (next4 == '|' || next4 == 'L' || next4 == 'J') {
                                                    push_copy('F', S);
                                                } else {
                                                    if (next2 == '.')
                                                        push_copy('-', W);
                                                    if (next3 == '.')
                                                        push_copy('L', N);
                                                    if (next4 == '.')
                                                        push_copy('F', S);
                                                }
                                            }
                                        }
                                    }
                                } break;
                                default:
                                    process = false;
                                    break;
                            }
                        } break;
                        case E: {
                            switch (next) {
                                case '-': {
                                    dir = E;
                                } break;
                                case 'J': {
                                    dir = N;
                                } break;
                                case '7': {
                                    dir = S;
                                } break;
                                case '.': {
                                    {
                                        process = false;
                                        auto next2 = get_value(node, next_coord + deltas[E]);

                                        if (next2 == '-' || next2 == 'J' || next2 == '7') {
                                            push_copy('-', E);
                                        } else {
                                            auto next3 = get_value(node, next_coord + deltas[N]);
                                            if (next3 == '|' || next3 == 'F' || next3 == '7') {
                                                push_copy('J', N);
                                            } else {
                                                auto next4 = get_value(node, next_coord + deltas[S]);
                                                if (next4 == '|' || next4 == 'L' || next4 == 'J') {
                                                    push_copy('7', S);
                                                } else {
                                                    if (next2 == '.')
                                                        push_copy('-', E);
                                                    if (next3 == '.')
                                                        push_copy('J', N);
                                                    if (next4 == '.')
                                                        push_copy('7', S);
                                                }
                                            }
                                        }
                                    }
                                } break;
                                default:
                                    process = false;
                                    break;
                            }
                        } break;
                    }
                }
            }

            // log << best.path << endl;
            for (int i = 0; i < best.path.size(); ++i) {
                auto v = best.values[i];
                auto c = best.path[i];
                solution[toCoord(c)] = v;
            }

            // print();

            result = score(solution);

            log << "Part2: " << result << endl;
        }
        */

    using Zone = Set<Coord>;
    using Zones = Vector<Zone>;

    Vector<Node> solveZone(const Zone &zone) {

        Queue<Node> q;
        q.push({});

        Map<Map<Coord, char>, bool> visited;

        Vector<Node> result;

        while (!q.empty()) {
            auto node = q.front();
            q.pop();

            // log << "="<< endl;
            // print(node);
            // log << node.path << node.values << endl;

            auto &v = visited[node.values];

            if (v)
                continue;

            v = true;

            auto check_node = [&]() {
                if (node.values.size() == zone.size()) {
                    // log << "found!" << endl;
                    // print(node);
                    result.push_back(node);
                }
            };

            check_node();

            // print(node);

            for (auto coord : zone) {
                // log << coord << endl;
                auto v = get_node_value(node, coord);

                bool pushed = false;

                if (v == '.') {
                    auto push_copy = [&](char v) {
                        auto copy = node;
                        push_value(copy, coord, v);
                        q.push(copy);
                        pushed = true;
                    };

                    bool modified = false;
                    bool modified_once = false;

                    Set<int> blockeds;
                    Set<int> valids;

                    // log << "before" << endl;

                    do {
                        modified = false;
                        for (auto coord : zone) {
                            auto v = get_node_value(node, coord);
                            if (v == '.') {
                                blockeds.clear();
                                valids.clear();
                                for (int dir = 0; dir < 4; dir++) {
                                    auto c2 = get_value(node, coord + deltas[dir]);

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
                                        push_value(node, coord, shape);
                                        modified = true;
                                        modified_once = true;
                                    }
                                } else if (valids.size() == 2) {
                                    auto shape = shapes_from_valid[valids];

                                    if (shape) {
                                        push_value(node, coord, shape);
                                        modified = true;
                                        modified_once = true;
                                    }
                                }
                            }
                        }
                    } while (modified);

                    if (modified_once) {
                        // log << "after" << endl;
                        // print(node);
                        q.push(node);
                        pushed = true;
                    } else
                    // check_node();

                    {
                        blockeds.clear();
                        valids.clear();
                        for (int dir = 0; dir < 4; dir++) {
                            auto c2 = get_value(node, coord + deltas[dir]);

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
                                push_value(node, coord, shape);
                                modified = true;
                                modified_once = true;
                            }
                        } else if (valids.size() == 2) {
                            auto shape = shapes_from_valid[valids];

                            if (shape) {
                                push_value(node, coord, shape);
                                modified = true;
                                modified_once = true;
                            }
                        }

                        if (valids.contains(N)) {
                            if (blockeds.contains(E)) {
                                push_copy('|');
                                push_copy('J');
                            }
                            if (blockeds.contains(W)) {
                                push_copy('|');
                                push_copy('L');
                            }
                            if (blockeds.contains(S)) {
                                push_copy('L');
                                push_copy('J');
                            }
                        }
                        if (valids.contains(S)) {
                            if (blockeds.contains(E)) {
                                push_copy('|');
                                push_copy('7');
                            }
                            if (blockeds.contains(W)) {
                                push_copy('|');
                                push_copy('F');
                            }
                            if (blockeds.contains(N)) {
                                push_copy('F');
                                push_copy('7');
                            }
                        }
                        if (valids.contains(E)) {
                            if (blockeds.contains(N)) {
                                push_copy('F');
                                push_copy('-');
                            }
                            if (blockeds.contains(S)) {
                                push_copy('-');
                                push_copy('L');
                            }
                            if (blockeds.contains(W)) {
                                push_copy('F');
                                push_copy('L');
                            }
                        }
                        if (valids.contains(W)) {
                            if (blockeds.contains(N)) {
                                push_copy('7');
                                push_copy('-');
                            }
                            if (blockeds.contains(S)) {
                                push_copy('-');
                                push_copy('J');
                            }
                            if (blockeds.contains(E)) {
                                push_copy('7');
                                push_copy('J');
                            }
                        }

                        if (pushed)
                            break;
                    }
                }
            }
        }

        return result;
    }

    void part2(auto lines) {
        auto result{0_int64};

        Zones zones;

        auto get_zone = [&](auto coord) {
            for (auto &zone : zones) {
                if (zone.contains(coord)) {
                    return &zone;
                }
            }

            return (Zone *)nullptr;
        };

        auto get_zone_index = [&](auto coord) {
            int i = 0;
            for (auto &zone : zones) {
                if (zone.contains(coord)) {
                    return i;
                }
                ++i;
            }

            assert(false);
            return -1;
        };

        Function<void(Zone *, Coord)> expand_zone;

        expand_zone = [&](auto zone, auto coord) {
            if (solution[coord] == '.') {
                zone->insert(coord);
                for (auto delta : deltas) {
                    auto ncoord = coord + delta;
                    if (get_zone(ncoord) == nullptr) {
                        expand_zone(zone, ncoord);
                    }
                }
            }
        };

        for (auto kv : solution) {
            auto coord = kv.first;
            auto v = kv.second;

            if (v == '.') {
                auto zone = get_zone(coord);

                if (!zone) {
                    zones.push_back({});
                    zone = &zones.back();
                    expand_zone(zone, coord);
                }
            }
        }

        log << "zones = " << zones.size() << endl;

        Vector<Vector<Node>> possible;


        Uint64 p = 1;
        for (auto zone : zones) {
            auto r = solveZone(zone);
            log << "Zone with " << zone.size() << " -> " << r.size() << endl;
            possible.push_back(r);
            p *= r.size();

        log << "P= " << p << endl;
            if(!r.size()) {
                log << "FAILLLLLL" << endl;

            }
        }

        log << "P= " << p << endl;

        auto compute_path = [&](const Vector<int> &indices) {
            Coord start = {0, 0};
            int dir = S;

            auto current = start;
            int r = 0;

            do {
                current += deltas[dir];
                auto v = solution[current];
                if (v == '.') {
                    auto z = get_zone_index(current);
                    v = possible[z][indices[z]].values[current];

                    assert(v);
                }
                r++;

                switch (dir) {
                    case S: {
                        switch (v) {
                            case 'L':
                                dir = E;
                                break;
                            case 'J':
                                dir = W;
                                break;
                        }
                    } break;
                    case N: {
                        switch (v) {
                            case 'F':
                                dir = E;
                                break;
                            case '7':
                                dir = W;
                                break;
                        }
                    } break;
                    case W: {
                        switch (v) {
                            case 'L':
                                dir = N;
                                break;
                            case 'F':
                                dir = S;
                                break;
                        }
                    } break;
                    case E: {
                        switch (v) {
                            case 'J':
                                dir = N;
                                break;
                            case '7':
                                dir = S;
                                break;
                        }
                    } break;
                }

            } while (current != start);

            return r;
        };

        Function<void(Vector<int>)> resolve;

        auto score = [&](Vector<int> indices) {
            Int64 r = 0;
            grid.for_each([&](auto coord, auto _) {
                auto current = coord;
                auto v = solution[current];
                if (v == '.') {
                    auto z = get_zone_index(current);
                    v = possible[z][indices[z]].values[current];

                    assert(v);
                }

                int time = times[v];
                Int64 factor = 1 + current.y + 1000 * current.x;
                r += factor * time;
            });
            return r;
        };

        resolve = [&](auto indices) {
            int s = indices.size();

            if (s == zones.size()) {
                auto r = compute_path(indices);
                if (r == circuitSize) {
                    log << "OK" << endl;
                    result = score(indices);
                }
            } else {
                for (int i = 0; i < possible[s].size(); ++i) {
                    auto copy = indices;
                    copy.push_back(i);
                    resolve(copy);
                }
            }
        };

        resolve({});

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
