#include "../../common_fast.h"

struct Context {

    struct Light {
        int id;
        Set<Light *> links;
    };

    Map<int, Light *> lights;

    Vector<Light *> corners;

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

    int compute(Light *start, Light *target) {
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

        context.finalize();
    }
}

int main() {
    process("sample.txt");
    process("input.txt");
    return 0;
}
