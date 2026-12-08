// https://www.internalpointers.com/post/writing-custom-iterators-modern-cpp

// https://github.com/ggs67/cpp-iterator-boilerplates/blob/main/iterators.cpp
// https://caiorss.github.io/C-Cpp-Notes/STL%20Iterators%20and%20Algorithms.html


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

#include "day_06.cpp"
