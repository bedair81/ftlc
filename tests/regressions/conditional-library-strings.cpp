// flags: -std=c++20
// The type of `c ? s : nullptr` for a const library string, and classes that inherit from one. C++23 deletes the
// constructor from nullptr.
#include <initializer_list>
#include <string>
#include <string_view>
#include <type_traits>
struct Name : std::wstring {
    using std::wstring::wstring;
};
struct Text : std::string {
    using std::string::string;
};
int main(int argc, char**) {
    const std::wstring w = L"x";
    const std::u8string b = u8"xy";
    const std::wstring_view v = L"xyz";
    static_assert(std::is_same_v<decltype(argc ? w : nullptr), const std::wstring>);
    static_assert(std::is_same_v<decltype(argc ? b : nullptr), const std::u8string>);
    static_assert(std::is_same_v<decltype(argc ? v : L"z"), const std::wstring_view>);
    static_assert(std::is_same_v<decltype(argc ? v : nullptr), const std::wstring_view>);
    auto size = (argc ? w : nullptr).size() + (argc ? b : nullptr).size() + (argc ? v : L"z").size();
    if (size != 6) return 1;

    // The class of one operand inherits the constructors of a library string.
    std::initializer_list<wchar_t> list = {'a', 'b', 'c'};
    Name name = L"de", chosen = argc > 5 ? name : list;
    Text text = "ab", other = argc > 5 ? text : "xyz";
    return chosen.size() != 3 || other.size() != 3 ? 2 : 0;
}
