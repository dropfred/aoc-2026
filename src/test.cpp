// https://www.internalpointers.com/post/writing-custom-iterators-modern-cpp

// https://github.com/ggs67/cpp-iterator-boilerplates/blob/main/iterators.cpp
// https://caiorss.github.io/C-Cpp-Notes/STL%20Iterators%20and%20Algorithms.html


// #include <ranges>
// #include <string_view>

// #include <string>

// template <typename S>
// auto split_string(S const & text, bool skip_empty = true)
// {
//     auto v = std::views::split(text, '\n')
//            | std::views::filter([skip_empty] (auto r) {return (skip_empty? not r.empty() : true);})
//            | std::views::transform([] (auto r) {return std::string_view {r};})
//            ;
//     return v;
// }

// #include <iostream>
// #include <iomanip>

// #include <fstream>
// #include <sstream>

// int main()
// {
//     auto test = [] (std::string text, bool skip_empty = true)
//     {
//         std::cout << "<<<<\n";
//         for (const auto line : split_string(text, skip_empty))
//         {
//             std::cout << std::quoted(line) << '\n';
//         }
//         std::cout << ">>>>\n";
//     };

//     test("abc");
//     test("abc\ndef");
//     test("\nabc\n");
//     test("\nabc\n", false);

//     {
//         std::ifstream file("data/test.txt");
//         if (file.is_open())
//         {
//             std::ostringstream text;
//             text << file.rdbuf();
//             test(text.str());
//         }
//     }
//     {
//         std::ifstream file("data/test.txt", std::ios::binary);
//         if (file.is_open())
//         {
//             std::ostringstream text;
//             text << file.rdbuf();
//             test(text.str());
//         }
//     }

//     return 0;
// }


//#include <print>
//#include <ranges>
//#include <string_view>
//#include <list>
//
//int main()
//{
//    std::list<std::string_view> v{"cpp", "lib", "ranges", "join", "with"};
//    std::println("{:s}", v | std::views::join_with('_'));
//}


// #include <algorithm>
// #include <initializer_list>
// #include <iostream>
// #include <ranges>

// auto print_subrange = [](std::ranges::viewable_range auto&& r)
// {
//     std::cout << '[';
//     for (int pos{}; auto elem : r)
//         std::cout << (pos++ ? " " : "") << elem;
//     std::cout << "] ";
// };

// int main()
// {
//     const auto v = {1, 2, 3, 4, 5, 6};

//     for (const unsigned width : std::views::iota(1U, 2U + v.size()))
//     {
//         auto const chunks = v | std::views::chunk(width);
//         std::cout << "chunk(" << width << "): ";
//         std::ranges::for_each(chunks, print_subrange);
//         std::cout << '\n';
//     }
// }

// #include <algorithm>
// #include <print>
// #include <ranges>

// int main()
// {
//     const auto v = {1, 2, 3, 4, 5};
    
//     auto square = [](int i) -> int
//     {
//         const auto result{i * i};
//         std::print("T({} -> {}) ", i, result);
//         return result;
//     };
    
//     auto is_even = [](int i) -> bool
//     {
//         const bool pass{i % 2 == 0};
//         std::print("F({} {}) ", i, pass ? "✓" : "∅");
//         return pass;
//     };
    
//     auto print = [](auto v)
//     {
//         std::ranges::for_each(v, [](int i){ std::println("Out: {}", i); });
//         std::println();
//     };
    
//     std::println("Legend: T - transform, F - filter, ✓ - pass, ∅ - reject");
//     std::println("Without caching latest (note recomputations):");
//     auto even_squares = v
//                       | std::views::transform(square)
//                       | std::views::filter(is_even)
//                       ;
//     print(even_squares);
    
//     std::println("With caching latest:");
//     auto fast_even_squares = v
//                            | std::views::transform(square)
//                            | std::views::cache_latest
//                            | std::views::filter(is_even)
//                            ;
//     print(fast_even_squares);
// }




// #include <ranges>

// class LinesView : public std::ranges::view_interface<LinesView>
// {
// public:
//     LinesView() = default;

//     LinesView(const std::string & text) : m_begin(text.cbegin()), m_end(text.cend()) {}

//     auto begin() const {return m_begin;}

//     auto end() const {return m_end;}

// private:
//     typename std::string::const_iterator m_begin{}, m_end{};
// };


// #include <string>
// #include <cstring>

// #include <algorithm>
// #include <cctype>
// #include <cassert>

// inline void trim_left(std::string & s)
// {
//     // s.erase(s.begin(), std::find_if(s.begin(), s.end(), [] (unsigned char c) {return !std::isspace(c);}));
//     s.erase(s.begin(), std::find_if_not(s.begin(), s.end(), [] (unsigned char c) {return std::isspace(c);}));
// }

// inline void trim_right(std::string & s)
// {
//     s.erase(std::find_if_not(s.rbegin(), s.rend(), [] (unsigned char c) {return std::isspace(c);}).base(), s.end());
// }

// inline void trim(std::string & s)
// {
//     trim_left(s);
//     trim_right(s);
// }

// struct SplitLines
// {
//     struct I
//     {
//         I(char const * text, std::size_t size, std::size_t position = 0) : text(text), size(size), position(position), eol(position)
//         {
//             if (position < size) next();
//         }

//         bool operator == (I const & i) const
//         {
//             return ((text == i.text) && (size == i.size) && (position == i.position));
//         }

//         bool operator != (I const & i) const
//         {
//             return not (*this == i);
//         }

//         I & operator ++ ()
//         {
//             next();
//             return *this;
//         }

//         I operator ++ (int)
//         {
//             I i = *this;
//             ++(*this);
//             return i;
//         }

//         std::string_view operator * () const
//         {
//             assert(position < eol);
//             std::string_view s {text + position, eol - position};
//             return s;
//         }

//         void next()
//         {
//             assert(position < size);
//             auto nl = [] (char c) {return ((c == '\n') || (c == '\r'));};
//             for (position = eol; (position < size) && nl(text[position]); ++position) {}
//             for (eol = position + 1; (eol < size) && not nl(text[eol]); ++eol) {}
//         }

//         char const * text;
//         std::size_t size;
//         std::size_t position, eol;
//     };

//     SplitLines(char const * text, std::size_t size) : text(text), size(size) {}

//     SplitLines(char const * text) : SplitLines(text, std::strlen(text)) {}

//     template <typename S>
//     SplitLines(S const & s) : SplitLines(s.data(), s.size()) {}

//     I begin() const
//     {
//         return I {text, size};
//     }

//     I end() const
//     {
//         return I {text, size, size};
//     }

//     I cbegin() const
//     {
//         return begin();
//     }

//     I cend() const
//     {
//         return end();
//     }

//     char const * text;
//     std::size_t size;
// };

// #include <iostream>

// void test_split(std::string const & text)
// {
//     std::cout << "<<<<\n";
//     for (auto s : SplitLines {text})
//     {
//         std::cout << '\'' << s << "'\n";
//     }
//     std::cout << ">>>>\n";
// }

// int main()
// {
//     {
//         std::string s = "  abc def  ";
//         trim(s);
//         std::cout << "s: '" << s << "'\n";

//     }

//     test_split("abc");
//     test_split("abc\ndef\nghi");
//     test_split("\n\nabc\n\ndef\n\nghi\n\n");
//     test_split("");
//     test_split("\n\n");

//     return 0;
// }

#include <string>
#include <string_view>
#include <ranges>
// #include <utility>
#include <charconv>
#include <map>
#include <set>
#include <algorithm>
#include <cmath>

#include <vector>

using namespace std::literals;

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

    // struct Light
    // {
    //     int id;
    //     int neighbors[4] = {0};
    // };

    // int part_1(std::string const & puzzle)
    // {
    //     auto to_view = [] (auto && s) {return std::string_view {s};};
    //     // auto s_to_i = [] (auto && s) {return std::stoi(std::string {s});};
    //     auto s_to_i = [] (auto && s) {int i; auto d = s.data(); std::from_chars(d, d + s.size(), i); return i;};
    //     auto num_ns = [] (Light const & light)
    //     {
    //         return int(light.neighbors[0] != 0) + int(light.neighbors[1] != 0) + int(light.neighbors[2] != 0) + int(light.neighbors[3] != 0);
    //     };

    //     std::vector<Light> lights {0};
    //     for (auto i_ns: split_string(puzzle))
    //     {
    //         Light light {};
    //         auto id = i_ns.substr(0, i_ns.find('-'));
    //         light.id = s_to_i(id);
    //         std::cout << light.id << '\n';
    //         auto ns = i_ns.substr(id.size() + 1);
    //         for (auto [i, id]: std::views::enumerate(std::views::split(ns, ',') | std::views::transform(to_view)))
    //         {
    //             // std::cout << "    " << id << '\n';
    //             light.neighbors[i] = s_to_i(id);
    //             std::cout << "  " << light.neighbors[i] << '\n';
    //         }
    //         lights.push_back(light);
    //     }

    //     // std::sort(lights.begin(), lights.end(), [num_ns] (auto && a, auto && b) {return num_ns(a) < num_ns(b);});
    //     // for (auto & light: lights)
    //     // {
    //     //     std::cout << light.id << '\n';
    //     // }
    //     auto m = std::partition(lights.begin(), lights.end(), [num_ns] (auto && light) {return num_ns(light) == 4;});
    //     std::cout << "<<<<\n";
    //     for (auto i = std::begin(lights), ie = m; i != ie; ++i)
    //     {
    //         std::cout << i->id << ": " << num_ns(*i) << '\n';
    //     }
    //     std::cout << "----\n";
    //     for (auto i = m, ie = std::end(lights); i != ie; ++i)
    //     {
    //         std::cout << i->id << ": " << num_ns(*i) << '\n';
    //     }


    //     return 0;
    // }

    int part_1(std::string const & puzzle)
    {
        std::map<int, std::set<int>> connections {};
        for (auto i_ns: split_string(puzzle))
        {
            auto to_view = [] (auto && s) {return std::string_view {s};};
            auto s_to_i = [] (auto && s) {int i; auto d = s.data(); std::from_chars(d, d + s.size(), i); return i;};

            auto sid = i_ns.substr(0, i_ns.find('-'));
            auto sns = i_ns.substr(sid.size() + 1);
            int id = s_to_i(sid);
            for (auto nid: std::views::split(i_ns.substr(sid.size() + 1), ',') | std::views::transform(to_view) | std::views::transform(s_to_i))
            {
                connections[id].insert(nid);
                connections[nid].insert(id);
            }

            std::set<int> placed {};
            int size = int(std::sqrt(connections.size()));
            // int grid[size][size];
            std::vector<int> grid {size * size};
        }

        return 0;
    }

    int part_2(std::string const & puzzle)
    {
        return 0;
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    std::cout << "part 1: " << part_1(puzzle) << '\n';
    std::cout << "part 2: " << part_2(puzzle) << '\n';

    return 0;
}
