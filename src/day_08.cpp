#include <string>
#include <string_view>
#include <ranges>
#include <array>
// #include <vector>
#include <algorithm>
#include <iterator>

#include <iostream>

namespace
{
    template <typename S>
    auto split_string(S const & text, bool skip_empty = true)
    {
        auto v = std::views::split(text, '\n')
               | std::views::filter([skip_empty] (auto r) {return (skip_empty ? not r.empty() : true); })
               | std::views::transform([] (auto r) {return std::string_view {r}; })
               ;
        return v;
    }

    template <typename S>
    auto s_to_i(S const & s)
    {
        int i;
        std::string_view sv {s};
        auto d = sv.data();
        std::from_chars(d, d + s.size(), i);
        return i;
    };

    std::string part_1(std::string const & puzzle)
    {
        auto lines = split_string(puzzle);
        std::array<std::string_view, 3> instructions;
        std::copy(lines.begin(), lines.end(), instructions.begin()); // ko
        auto seed = instructions[0].substr(instructions[0].find(':') + 2);
        auto start = s_to_i(instructions[1].substr(instructions[1].find(':') + 2));
        auto size = s_to_i(instructions[2].substr(instructions[2].find(':') + 2));
        // std::cout << "seed: " << seed << '\n';
        // std::cout << "start: " << start << '\n';
        // std::cout << "size: " << size << '\n';

        std::string code {seed};

        // https://cppreference.com/cpp/algorithm/copy_backward
        
        for (int i = 0; code.size() < start + size; ++i)
        {
            std::string rs {};
            std::copy(std::reverse_iterator(code.begin() + 2 * i + 1), std::reverse_iterator(code.begin() + i), std::back_insert_iterator<std::string>(rs));
            // std::cout << "step " << i << ": " << code << " -> " << code + rs << '\n';
            code += rs;
        }

        return code.substr(start - 1, size);
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    std::cout << "part 1: " << part_1(puzzle) << '\n';

    return 0;
}
