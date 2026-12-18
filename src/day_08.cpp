#include <string>
#include <string_view>
#include <ranges>
#include <vector>
#include <cmath>
#include <charconv>

#include <iostream>

namespace
{
    using Size = std::size_t;

    template <typename S>
    auto split_string(S const & text, bool skip_empty = true)
    {
        auto v = std::views::split(text, '\n')
               | std::views::filter([skip_empty] (auto r) {return (skip_empty ? not r.empty() : true); })
               | std::views::transform([] (auto r) {return std::string_view {r}; })
               ;
        return v;
    }

    template <typename T>
    Size t_to_s(T const & txt)
    {
        std::string_view sv {txt};
        auto d = sv.data();
        Size s;
        std::from_chars(d, d + sv.size(), s);
        return s;
    };

    char get_char(auto const & seed, Size position)
    {
        auto const sum = [] (Size n)
        {
            return (n * (n + 1uz)) / 2uz;
        };

        auto const inv_sum = [] (Size s)
        {
            auto d = 1.0 + s * 8.0;
            return Size((std::sqrt(d) - 1.0) / 2.0);
        };

        Size ss = seed.size();
        Size p = position;

        while (p >= ss)
        {
            auto np = p - ss;
            auto n = inv_sum(np);
            auto d = np - sum(n);
            p = n * 2 - d;
        }

        return seed[p];
    }

    std::string get_password(std::string const & puzzle, Size offset = 0uz)
    {
        auto instructions = split_string(puzzle) | std::ranges::to<std::vector>();
        auto seed = instructions[0].substr(instructions[0].find(':') + 2);
        auto start = t_to_s(instructions[1].substr(instructions[1].find(':') + 2));
        auto length = t_to_s(instructions[2].substr(instructions[2].find(':') + 2));

        std::string pw {};

        pw.reserve(length);
        for (Size p = start + offset - 1uz, pe = p + length; p != pe; ++p)
        {
            pw += get_char(seed, p);
        }

        return pw;
    }

    std::string part_1(std::string const & puzzle)
    {
        return get_password(puzzle);
    }

    std::string part_2(std::string const & puzzle)
    {
        return get_password(puzzle, 100000000000000uz);
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    std::cout << "part 1: " << part_1(puzzle) << '\n';
    std::cout << "part 2: " << part_2(puzzle) << '\n';

    return 0;
}
