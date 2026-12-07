#include "../../common_fast.h"

struct Context {

    struct Light {
        int id;
        Set<Light *> links;
    };

    using Lights = Vector<Light *>;

    Map<int, Light *> lights;

    Lights corners;

    void print(const Lights &lights) {

        log << "[";

        for (auto light : lights) {
            log << light->id << ',';
        }

        log << ']' << endl;
    }

    bool isCorner(Light *light) {
        return std::find(corners.begin(), corners.end(), light) != corners.end();
    }

    Light &getNode(int id) {

        if (lights[id] == nullptr) {
            lights[id] = new Light{id};
        }

        return *lights[id];
    }

    void parse(auto lines) {

        for (auto line : lines) {

            auto parts = line | rv::split_string_view('-');

            auto a = parts | rv::get0 | rv::to_int;
            auto bs = parts | rv::get1 | rv::split_string_view(',') | rv::to_ints;

            auto &light_a = getNode(a);
            for (auto b : bs) {
                auto &light_b = getNode(b);

                light_a.links.insert(&light_b);
                light_b.links.insert(&light_a);
            }
        }
        for (auto kv : lights) {
            auto light = kv.second;

            if (light->links.size() == 2) {
                corners.push_back(light);
            }
        }
    }

    void finalize() {
        for (auto kv : lights) {
            delete kv.second;
        }
        lights.clear();
    }

    int compute(Light *start, Light *target, Lights *path = nullptr) {
        int best = 10000000;

        struct Node {
            Vector<Light *> path;

            bool operator<(const Node &other) const {
                return path.size() > other.path.size();
            }
        };

        Map<Light *, int> visited;

        PriorityQueue<Node> q;
        q.push({{start}});

        while (!q.empty()) {
            auto node = q.top();
            q.pop();

            auto &v = visited[node.path.back()];

            if (v && node.path.size() >= v) {
                continue;
            }

            v = node.path.size();

            if (node.path.back() == target) {
                if (node.path.size() < best) {
                    best = node.path.size();
                    if (path)
                        *path = node.path;
                }
            } else {
                if (node.path.size() < best) {
                    auto current = node.path.back();
                    for (auto link : current->links) {
                        auto copy = node;
                        copy.path.push_back(link);
                        q.push(copy);
                    }
                }
            }
        }

        return best;
    }

    void part1(auto lines) {
        auto result{0_int64};

        for (auto kv : lights) {
            auto light = kv.second;

            if (light->links.size() == 4) {

                int last = 0;

                bool valid = true;

                for (auto corner : corners) {

                    auto r = compute(light, corner);

                    if (!last) {
                        last = r;

                    } else {

                        if (r != last) {
                            valid = false;
                            break;
                        }
                    }
                }

                if (valid) {
                    result = light->id;
                    break;
                }
            }
        }

        log << "Part1: " << result << endl;
    }

    void part2(auto lines) {
        auto result{0_int64};

        auto a = corners[0];

        Lights closests;
        Vector<Lights> paths;
        int best = 1000000000;

        for (int i = 1; i < 4; ++i) {
            Lights path;
            auto r = compute(a, corners[i], &path);

            if (r <= best) {
                if (r < best) {
                    closests.clear();
                    paths.clear();
                    best = r;
                }
                paths.push_back(path);
                closests.push_back(corners[i]);
            }
        }

        log << a->id << endl;

        for (int i = 0; i < 2; ++i) {
            // log << "clos: " << closests[i]->id << endl;
            // print(paths[i]);
        }

        int size = paths[0].size();

        Map<Light *, Coord> coords;
        Map<Coord, Light *> grid;
        Map<Light *, bool> dones;

        auto mark = [&](auto light, auto coord) {
            coords[light] = coord;
            dones[light] = true;
            grid[coord] = light;
        };

        auto get_unknown_link_count = [&](auto light) {
            int r = 0;

            for (auto link : light->links) {
                if (!dones[link]) {
                    r++;
                }
            }

            return r;
        };

        auto get_known_link_count = [&](auto light) {
            int r = 0;

            for (auto link : light->links) {
                if (dones[link]) {
                    r++;
                }
            }

            return r;
        };

        auto get_unknown_link = [&](auto light) {
            for (auto link : light->links) {
                if (!dones[link]) {
                    return link;
                }
            }

            return (Light *)nullptr;
        };

        {
            auto &path = paths[0];

            for (int i = 0; i < size; ++i) {
                mark(path[i], Coord{i, 0});
            }

            auto &path2 = paths[1];

            for (int i = 0; i < size; ++i) {
                mark(path2[i], Coord{0, i});
            }

            for (auto corner : corners) {
                if (!dones[corner]) {
                    mark(corner, Coord{size - 1, size - 1});
                }
            }
        }

        for (int i = 0; i < size; ++i) {
            for (int j = 1; j < size; j++) {
                auto light = grid[{i, j}];

                auto unknown = get_unknown_link(light);

                if (unknown) {
                    mark(unknown, Coord{i + 1, j});
                }
            }
        }

        Coord d1, d2, d3;
        Coord final_delta;

        if (lights.size() > 100) {
            d1 = {47, 30};
            d2 = {29, 59};
            d3 = {56, 35};
        } else {
            d1 = {11, 20};
            d2 = {10, 22};
            d3 = {12, 20};
        }

        {
            auto delta = d1 - d2;
            auto delta2 = coords[lights[1]] - coords[lights[2]];

            final_delta = d1 - coords[lights[1]];
        }
        {
            auto delta = d1 - d3;
            auto delta2 = coords[lights[1]] - coords[lights[3]];
        }

        for (auto kv : lights) {
            if (kv.second->id == 1) {
                log << kv.second->id << " = " << coords[kv.second] << endl;
            }

            if (kv.second->id == 7) {
                log << "Part2: " << coords[kv.second] + final_delta << endl;
            }

            if (kv.second->id == 2026) {
                log << "Part2: " << coords[kv.second] + final_delta << endl;
            }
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
        // context.part1(lines);
        context.part2(lines);

        context.finalize();
    }
}

int main() {
    process("sample.txt");
    process("input.txt");
    return 0;
}
