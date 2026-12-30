// libstdc++ defines std::map in what <regex> includes, and programs use it with only <regex>.
#include <regex>

int main() {
    std::map<int, std::string> names = {{1, "one"}, {2, "two"}};
    return !(std::regex_match(names[2], std::regex("t.o")) && names.size() == 2);
}
