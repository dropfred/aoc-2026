#include <string>
#include <string_view>
#include <ranges>
#include <vector>
#include <type_traits>
#include <iterator>
#include <tuple>
#include <bit>
#include <cstring>
#include <numeric>

using namespace std::literals;
using namespace std::string_literals;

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

    template <typename T>
    class Grid
    {
    public:

        struct XY
        {
            std::size_t x, y;

            bool operator == (XY xy) const
            {
                return (std::tuple {x, y} == std::tuple {xy.x, xy.y});
            }

            bool operator < (XY xy) const
            {
                return (std::tuple {x, y} < std::tuple {xy.x, xy.y});
            }
        };
    
        Grid(std::size_t width, std::size_t height, T value = T {}) : size {width, height}, buffer(width * height, value)
        {
        }

        std::size_t width () const {return size.x;}
        std::size_t height() const {return size.y;}

        void set(XY xy, T v)
        {
            get(xy) = v;
        }

        T & get(XY xy)
        {
            return buffer[index(xy)];
        }

        T get(XY xy) const
        {
            return buffer[index(xy)];
        }

        void fill(T * data)
        {
            std::memcpy(buffer.data(), data, width() * height() * sizeof (T));
        }

        T & operator [] (XY xy)
        {
            return get(xy);
        }

        T operator [] (XY xy) const
        {
            return get(xy);
        }

        T & operator [] (std::size_t x, std::size_t y)
        {
            return get({x, y});
        }

        T operator [] (std::size_t x, std::size_t y) const
        {
            return get({x, y});
        }

    private:

        template <bool R = true>
        struct I
        {
           using G = std::conditional_t<R, Grid, Grid const>;
           using V = std::conditional_t<R, T &, T>;
           using C = std::tuple<XY, V>;

           G & grid;
           XY xy;

           bool operator == (I const & i) const
           {
               return ((&grid == &i.grid) and (xy == i.xy));
           }

           I & operator ++ ()
           {
               next();
               return *this;
           }

           I operator ++ (int)
           {
               I i = *this;
               next();
               return i;
           }

           C operator * () const
           {
               return {xy, grid[xy]};
           }

           void next()
           {
               if (++xy.x == grid.width())
               {
                   xy.x = 0uz;
                   ++xy.y;
               }
           }
        };

    public:

        auto begin()
        {
            return I<> {*this, {0uz, 0uz}};
        }

        auto end()
        {
            return I<> {*this, {0uz, height()}};
        }

        auto begin() const
        {
            return I<false> {*this, {0uz, 0uz}};
        }

        auto end() const
        {
            return I<false> {*this, {0uz, height()}};
        }

    private:

        std::size_t index(XY xy) const
        {
            return (xy.y * width() + xy.x);
        }

        XY size;
        std::vector<T> buffer;
    };

    struct Trace
    {
        unsigned int ios;

        enum
        {
            LEFT    = 0b0001,
            RIGHT   = 0b0010,
            UP      = 0b0100,
            DOWN    = 0b1000,
            UNKNOWN = 0b1111
        };

        Trace(unsigned int ios = 0): ios {ios} {}

        bool is_valid() const
        {
            return (std::popcount(ios) == 2);
        }

        bool is_unknown() const
        {
            return (ios == UNKNOWN);
        }

        void add_ios(unsigned int ios)
        {
            this->ios |= ios;
        }

        void remove_ios(unsigned int ios)
        {
            this->ios &= ~ios;
        }

        bool has_ios(unsigned int ios)
        {
            return ((this->ios & ios) == ios);
        }

        std::size_t cost() const
        {
            auto c = (ios == (UP    + DOWN ))? 2uz
                   : (ios == (LEFT  + RIGHT))? 3uz
                   : (ios == (RIGHT + DOWN ))? 5uz
                   : (ios == (LEFT  + DOWN ))? 7uz
                   : (ios == (RIGHT + UP   ))? 11uz
                   : (ios == (LEFT  + UP   ))? 13uz
                   :                           0uz;
            return c;
        }

        static Trace from_char(char c)
        {
            unsigned int ios = (c == '#')? 0
                             : (c == '-')? LEFT + RIGHT
                             : (c == '|')? UP + DOWN
                             : (c == 'J')? LEFT + UP
                             : (c == '7')? LEFT + DOWN
                             : (c == 'L')? RIGHT + UP
                             : (c == 'F')? RIGHT + DOWN
                             :             UNKNOWN;
            return {ios};
        }
    };

    using Board = Grid<Trace>;

    std::size_t get_cost(Board const & board)
    {
        std::size_t cost = 0;
        for (auto [xy, t]: board)
        {
            if (t.is_valid())
            {
                cost += t.cost() * (1uz + xy.x * 1000uz + xy.y);
            }
        }
        return cost;
    }

    std::size_t part_1(std::string const & puzzle)
    {
        auto rs = split_string(puzzle) | std::ranges::to<std::vector>();
        Board board {rs[0].size(), rs.size()};
        auto mx = board.width() - 1uz, my = board.height() - 1uz;

        for (auto [xy, t]: board)
        {
            t = Trace::from_char(rs[xy.y][xy.x]);
        }

        while (true)
        {
            bool found = false;
            for (auto [xy, t]: board)
            {
                if (t.is_unknown())
                {
                    auto [x, y] = xy;
                    Trace t {};
                    auto l = (x > 0 )? board[x - 1, y    ] : Trace {};
                    auto r = (x < mx)? board[x + 1, y    ] : Trace {};
                    auto u = (y > 0 )? board[x    , y - 1] : Trace {};
                    auto d = (y < my)? board[x    , y + 1] : Trace {};
                    bool v;
                    if (not l.is_unknown() and l.has_ios(Trace::RIGHT)) t.add_ios(Trace::LEFT );
                    if (not r.is_unknown() and r.has_ios(Trace::LEFT )) t.add_ios(Trace::RIGHT);
                    if (not u.is_unknown() and u.has_ios(Trace::DOWN )) t.add_ios(Trace::UP   );
                    if (not d.is_unknown() and d.has_ios(Trace::UP   )) t.add_ios(Trace::DOWN );
                    v = t.is_valid();
                    if (not v)
                    {
                        if (l.has_ios(Trace::RIGHT)) t.add_ios(Trace::LEFT );
                        if (r.has_ios(Trace::LEFT )) t.add_ios(Trace::RIGHT);
                        if (u.has_ios(Trace::DOWN )) t.add_ios(Trace::UP   );
                        if (d.has_ios(Trace::UP   )) t.add_ios(Trace::DOWN );
                        v = t.is_valid();
                    }
                    if (v)
                    {
                        board[x, y] = t;
                        found = true;
                    }
                }
            }
            if (not found) break;
        }

        return get_cost(board);
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    std::cout << "part 1: " << part_1(puzzle) << '\n';

    return 0;
}
