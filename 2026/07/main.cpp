#include "../../common_fast.h"

struct Context {

    using Coords = Map<StringView, Coord>;

    Coords coords;
    using Resolved = Map<StringView, bool>;
    Resolved resolved;
    Set<StringView> resolvedSet;

    Map<StringView, StringView> aliases;

    StringView unalias(auto name) {
        auto r = aliases[name];
        if (r != "")
            return r;
        return name;
    }

    struct Equation {
        Map<StringView, float> coeffs;
        Coord result;

        void set(StringView name, float coeff) {
            assert(name != "");
            coeffs[name] = coeff;
        }

        float getCoeff(StringView name) {
            return coeffs[name];
        }

        void print() const {
            for (auto kv : coeffs) {
                log << " + " << kv.second << " " << kv.first;
            }
            log << " = " << result << endl;
        }

        bool solvable() const {
            int diffzero = 0;
            for (auto kv : coeffs) {
                if (kv.second != 0)
                    diffzero++;
            }

            return diffzero == 1;
        }

        void clean() {
            float c = (*coeffs.begin()).second;

            for (auto &kv : coeffs) {
                if (std::abs(kv.second) != std::abs(c))
                    return;
            }

            for (auto &kv : coeffs) {
                kv.second /= c;
            }
        }
    };

    using Equations = Vector<Equation *>;

    Equations equations;

    void parse(auto lines) {
        for (auto line : lines) {
            auto parts = line | rv::split_string_view(' ');
            auto name = parts | rv::get0;
            auto part2 = parts | rv::get2;

            auto &equation = *new Equation();

            if (part2 == "at") {
                auto coord = parts | rv::get3 | rv::to_coord;
                equation.set(name, 1);
                equation.result = coord;
            } else if (part2 == "between") {
                auto a = (parts | rv::get3);
                auto b = (parts | rv::get5);

                // (a + b)/2 = c
                // a + b = 2c
                // a + b - 2c = 0

                equation.set(name, -2);
                equation.set(a, 1);
                equation.set(b, 1);

                equation.result = {0, 0};

            } else {
                auto other = (parts | rv::get4);
                auto value = part2 | rv::to_coord;

                // a = b + x
                // a - b = - x

                equation.set(name, 1);
                equation.set(other, -1);
                equation.result = value;
            }

            equations.push_back(&equation);
        }
    }

    void finalize() {
        for (auto equation : equations) {
            delete equation;
        }
    }

    void part1(auto lines) {
        auto r = resolve("SHOVEL");
        log << "Part1: " << r << endl;
    }

    Coord resolve(StringView target) {

        return {};
    }

    void part2(auto lines) {
        auto r = resolve("X");
        log << "Part2: " << r << endl;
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
