#include "../../common_fast.h"

struct Context {

    struct Button {
        StringView str;

        Uint64 apply(const Uint64 input) const {

            auto result = input;

            switch (str[1]) {
                case 'o': {
                    char buffer[64];
                    auto [ptr, ec] = std::to_chars(buffer, buffer + sizeof(buffer), input, 8);
                    String conv(buffer, ptr);
                    result = parseInt(conv);
                } break;

                case 'b': {
                    if (input < 10) {
                        result = 0;
                    } else {

                        String conv = std::to_string(input);
                        conv.pop_back();
                        result = parseInt(conv);
                    }
                } break;

                case '*': {
                    int b = str[2] - '0';
                    result *= b;
                } break;

                case '/': {
                    int b = str[2] - '0';
                    result /= b;
                } break;

                default: {
                    if (str[2] == '-') {
                        char buffer[64];
                        auto [ptr, ec] = std::to_chars(buffer, buffer + sizeof(buffer), input, 10);
                        String conv(buffer, ptr);

                        for (int i = 0; i < conv.length(); ++i) {
                            if (conv[i] == str[1]) {
                                conv[i] = str[4];
                            }
                        }

                        result = parseInt(conv);
                    } else {

                        if (!input) {
                            result = str[1] - '0';
                        } else {
                            char buffer[64];
                            auto [ptr, ec] = std::to_chars(buffer, buffer + sizeof(buffer), input, 10);
                            String conv(buffer, ptr);
                            conv.push_back(str[1]);
                            result = parseInt(conv);
                        }
                    }

                } break;
            }

            char buffer[64];
            auto [ptr, ec] = std::to_chars(buffer, buffer + sizeof(buffer), result, 10);
            String conv(buffer, ptr);
            if (conv.length() > 4) {
                return input;
            }

            return result;
        }
    };

    Vector<Button> buttons;

    void parse(auto lines) {

        auto buttons_v = lines | rv::get0 | rv::split_string_view(' ');

        for (auto v : buttons_v) {
            buttons.push_back({v});
        }
    }

    void part1(auto lines) {
        auto result{0_int64};

        Set<Uint64> values;

        std::function<void(Int64, int)> compute;

        compute = [&](auto input, int left) {
            if (!left) {
                values.insert(input);
                return;
            }

            for (auto b : buttons) {
                auto v = b.apply(input);
                compute(v, left - 1);
            }
        };

        compute(0, 3);

        for (auto v : values) {
            result += v;
        }

        log << "Part1: " << result << endl;
    }

    void part2(auto lines) {
        auto result{0_int64};

        Set<Uint64> values;
        Map<Uint64, bool> visited;
        Queue<Uint64> q;

        q.push(0);

        while (!q.empty()) {
            auto value = q.front();
            q.pop();

            if (!visited[value]) {
                visited[value] = true;
                values.insert(value);

                for (auto button : buttons) {
                    auto v2 = button.apply(value);
                    q.push(v2);
                }
            }
        }

        for (auto v : values) {
            result += v;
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
        context.parse(lines);
        context.part1(lines);
        context.part2(lines);
    }
}

int main() {
    process("sample.txt");
    process("input.txt");
    return 0;
}
