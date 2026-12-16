// Entry point. Temporary: only proves the JSON library is wired in.
// Replaced once the module layout (D11) and CLI (D7) are decided.
#include <fstream>
#include <iostream>

#include <nlohmann/json.hpp>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <map.json>\n";
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << "error: cannot open " << argv[1] << '\n';
        return 1;
    }
    const auto doc = nlohmann::json::parse(file);
    std::cout << "tiles in layer 0: " << doc.at("layers").at(0).at("data").size() << '\n';
    return 0;
}
