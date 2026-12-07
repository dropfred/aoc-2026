#include <string>
#include <string_view>
#include <ranges>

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

    std::size_t get_code_size(std::string_view barcode)
    {
        auto size = 0uz;

        for (auto s = 1uz; s < barcode.size(); ++s)
        {
            std::string code {barcode.data(), s};

            bool ok = true;
            for (auto [i, c]: std::views::enumerate(barcode))
            {
                auto ci = i % s;
                if (code[ci] == '?')
                {
                    code[ci] = c;
                }
                if ((c != '?') && (c != code[ci]))
                {
                    ok = false;
                    break;
                }
            }
            if (ok)
            {
                size = s;
                break;
            }
        }

        return (size != 0uz) ? size : barcode.size();
    }

    std::size_t part_1(std::string const & puzzle)
    {
        auto total = 0uz;

        for (auto barcode : split_string(puzzle))
        {
            total += get_code_size(barcode);
        }
        return total;
    }

    std::size_t part_2(std::string const & puzzle)
    {
        auto barcode = std::ranges::to<std::string>(puzzle | std::views::filter([] (char c) {return (c != '\n');}));

        return get_code_size(barcode);
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    std::cout << "part 1: " << part_1(puzzle) << '\n';
    std::cout << "part 2: " << part_2(puzzle) << '\n';

    return 0;
}
