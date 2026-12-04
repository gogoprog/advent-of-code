#include "../../common_fast.h"

struct Context {

    static constexpr String values = "roygbv";

    int resolve(auto target) {

        auto tlen = target.length();

        for (int i = 1; i <= tlen; i++) {
            bool valid = true;

            for (int j = 0; j < i; j++) {
                auto c = target[j];

                char unknown = 0;

                int k = j + i;
                while (k < tlen) {

                    auto t = target[k];
                    k += i;

                    if (c == '?' && t != '?') {
                        if (!unknown) {
                            unknown = t;
                        } else if (t != unknown) {
                            valid = false;
                            break;
                        }
                    } else

                        if (t != '?' && t != c) {
                        valid = false;
                        break;
                    }
                }

                if (!valid)
                    break;
            }

            if (valid) {
                auto v = target.substr(0, i);
                return i;
            }
        }

        return 0;
    }

    void parse(auto lines) {
    }

    void part1(auto lines) {
        auto result{0_int64};

        for (auto line : lines) {
            result += resolve(line);
        }

        log << "Part1: " << result << endl;
    }

    void part2(auto lines) {

        auto result{0_int64};

        auto target = lines | rv::join | rs::to<String>();

        result = resolve(target);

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
