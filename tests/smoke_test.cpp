// Plain-assert tests run by CTest. NDEBUG is undefined so the asserts still
// fire in Release builds.
#undef NDEBUG
#include <cassert>
#include <iostream>

#include <nlohmann/json.hpp>

static void test_json_library_parses_tile_values() {
    const auto doc = nlohmann::json::parse(R"({"data": [-1, 3, 8.1, 0.5, 0]})");
    const auto& data = doc.at("data");
    assert(data.size() == 5);
    assert(data[0].get<double>() == -1.0);
    assert(data[2].get<double>() == 8.1);
    assert(data[3].get<double>() == 0.5);
}

int main() {
    test_json_library_parses_tile_values();
    std::cout << "smoke_test: all passed\n";
    return 0;
}
