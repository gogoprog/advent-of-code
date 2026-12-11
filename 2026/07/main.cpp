#include "../../common_fast.h"

struct Context {

    enum class SolveResult { UniqueSolution, MultipleSolutions, NoSolution };

    Vector<StringView> terms;
    Map<StringView, int> termsIndex;
    int unknowns;
    int rows;

    int getTermIndex(StringView name) {
        if (!termsIndex.contains(name)) {
            terms.push_back(name);
            int id = terms.size() - 1;
            termsIndex[name] = id;

            return id;
        }

        return termsIndex[name];
    }

    struct Equation {
        Array<float, 1024> coeffs;
        Point<float> constant;

        Equation() {
            std::fill(coeffs.begin(), coeffs.end(), 0);
        }

        void set(int col, float coeff) {
            coeffs[col] = coeff;
        }
    };

    using Equations = Vector<Equation *>;

    Equations equations;

    using Coordf = Point<float>;

    SolveResult solve(std::vector<Coordf> &solution, float eps = 1e-6f) {
        solution.assign(unknowns, Coordf{});
        std::vector<int> pivotRow(unknowns, -1);

        int r = 0;

        // Forward elimination
        for (int c = 0; c < unknowns && r < rows; ++c) {
            int best = r;

            for (int i = r + 1; i < rows; ++i) {
                if (std::abs(equations[i]->coeffs[c]) > std::abs(equations[best]->coeffs[c]))
                    best = i;
            }

            if (std::abs(equations[best]->coeffs[c]) <= eps)
                continue;

            std::swap(equations[r], equations[best]);

            Equation *p = equations[r];
            float divisor = p->coeffs[c];

            for (int j = c; j < unknowns; ++j)
                p->coeffs[j] /= divisor;
            p->constant = p->constant / divisor;

            for (int i = r + 1; i < rows; ++i) {
                Equation *e = equations[i];
                float factor = e->coeffs[c];

                for (int j = c; j < unknowns; ++j)
                    e->coeffs[j] -= factor * p->coeffs[j];
                e->constant = e->constant - p->constant * factor;
            }

            pivotRow[c] = r++;
        }

        for (int i = 0; i < rows; ++i) {
            bool zero = true;

            for (int c = 0; c < unknowns; ++c) {
                if (std::abs(equations[i]->coeffs[c]) > eps) {
                    zero = false;
                    break;
                }
            }
        }

        // Back-substitution. Free variables stay Coord{}.
        for (int c = unknowns - 1; c >= 0; --c) {
            if (pivotRow[c] == -1)
                continue;

            Equation *e = equations[pivotRow[c]];
            solution[c] = e->constant;

            for (int j = c + 1; j < unknowns; ++j)
                solution[c] = solution[c] - e->coeffs[j] * solution[j];
        }

        for (int c = 0; c < unknowns; ++c) {
            if (pivotRow[c] == -1)
                return SolveResult::MultipleSolutions;
        }

        return SolveResult::UniqueSolution;
    }

    void parse(auto lines) {
        for (auto line : lines) {
            auto parts = line | rv::split_string_view(' ');
            auto name = parts | rv::get0;
            auto part2 = parts | rv::get2;

            auto &equation = *new Equation();

            if (part2 == "at") {
                auto value = parts | rv::get3 | rv::to_coord;
                equation.set(getTermIndex(name), 1);
                equation.constant = Coordf{float(value.x), float(value.y)};
            } else if (part2 == "between") {
                auto a = (parts | rv::get3);
                auto b = (parts | rv::get5);

                // (a + b)/2 = c
                // a + b = 2c
                // a + b - 2c = 0

                equation.set(getTermIndex(name), -2);
                equation.set(getTermIndex(a), 1);
                equation.set(getTermIndex(b), 1);

                equation.constant = {0, 0};

            } else {
                auto other = (parts | rv::get4);
                auto value = part2 | rv::to_coord;

                // a = b + x
                // a - b = - x

                equation.set(getTermIndex(name), 1);
                equation.set(getTermIndex(other), -1);
                equation.constant = Coordf{float(value.x), float(value.y)};
            }

            equations.push_back(&equation);
        }

        unknowns = terms.size();
        rows = equations.size();
    }

    void finalize() {
        for (auto equation : equations) {
            delete equation;
        }
    }

    Coord resolve(StringView target) {

        Vector<Coordf> solutions;
        solve(solutions);

        auto s = solutions[getTermIndex(target)];

        return Coord{int(s.x), int(s.y)};
    }

    void part1(auto lines) {
        auto r = resolve("SHOVEL");
        log << "Part1: " << r << endl;
    }

    void part2(auto lines) {
        if (!termsIndex.contains("X")) {
            return;
        }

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
