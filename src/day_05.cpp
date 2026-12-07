#include <string>
#include <string_view>
#include <format>
#include <functional>
#include <algorithm>
#include <ranges>
#include <vector>
#include <set>
#include <numeric>

#include <iostream>

namespace
{
    bool isspace(char c) {return std::isspace(c);}

    void trim_left(std::string & s)
    {
        s.erase(s.begin(), std::find_if_not(s.begin(), s.end(), isspace));
    }

    void trim_right(std::string & s)
    {
        s.erase(std::find_if_not(s.rbegin(), s.rend(), isspace).base(), s.end());
    }

    void trim(std::string & s)
    {
        trim_left(s);
        trim_right(s);
    }

    std::function<unsigned int (unsigned int)> mk_cmd(std::string_view cmd)
    {
        auto c = cmd.substr(1, cmd.size() - 2);
        if (c == "oct")
        {
            return [] (unsigned int n)
            {
                return (unsigned int)(std::stoul(std::format("{:o}", n)));
            };
        }
        else if (c == "bksp")
        {
            return [] (unsigned int n)
            {
                return (n / 10);
            };
        }
        else if ((c.size() == 2) && c.starts_with('*'))
        {
            return [d = c[1] - '0'] (unsigned int n)
            {
                return (n * d);
            };
        }
        else if ((c.size() == 2) && c.starts_with('/'))
        {
            return [d = c[1] - '0'] (unsigned int n)
            {
                return (n / d);
            };
        }
        else if ((c.size() == 4) && (c.substr(1, 2) == "->"))
        {
            return [a = c[0], b = c[3]] (unsigned int n)
            {
                auto s = std::to_string(n);
                std::replace(s.begin(), s.end(), a, b);
                return (unsigned int)(std::stoul(s));
            };
        }
        else if (c.size() == 1)
        {
            return [d = c[0] - '0'] (unsigned int n)
            {
                return (n * 10 + d);
            };
        }
        throw "Invalid command";
    }

    unsigned int part_1(std::string const & puzzle)
    {
        auto cmds = std::ranges::to<std::vector>
        (
            puzzle |
            std::views::split(' ') |
            std::views::transform([] (auto c) {return mk_cmd(std::string_view {c}); })
        );

        std::set<unsigned int> nums {0};
        
        for (int i = 0; i < 3; ++i)
        {
            auto ns = nums;
            for (auto n: nums)
            {
                for (auto & c: cmds)
                {
                    ns.insert(c(n));
                }
            }
            nums = ns;
        }

        return std::accumulate(nums.begin(), nums.end(), 0);
    }

    unsigned int part_2(std::string const & puzzle)
    {
        auto cmds = std::ranges::to<std::vector>
        (
            puzzle |
            std::views::split(' ') |
            std::views::transform([] (auto c) {return mk_cmd(std::string_view {c}); })
        );

        std::set<unsigned int> nums {0};

        while (true)
        {
            std::set<unsigned int> nns {};
            for (auto n: nums)
            {
                for (auto & c: cmds)
                {
                    if (auto nn = c(n); (nn <= 9999) && !nums.contains(nn))
                    {
                        nns.insert(nn);
                    }
                }
            }
            if (nns.empty()) break;
            //for (auto n: nns)
            //{
            //    nums.insert(n);
            //}
            nums.insert_range(nns);
        }

        return std::accumulate(nums.begin(), nums.end(), 0);
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};
    trim(puzzle);

    std::cout << "part 1: " << part_1(puzzle) << '\n';
    std::cout << "part 2: " << part_2(puzzle) << '\n';

    return 0;
}
