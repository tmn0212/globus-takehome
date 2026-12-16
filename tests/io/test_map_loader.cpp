// test_map_loader.cpp
// Unit tests for pathfinder::io::load_map. Each test builds a small JSON map
// in code, changes one thing, and checks the loader accepts or rejects it.
// Plain asserts; NDEBUG is undefined so they also run in Release builds.
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

#include <nlohmann/json.hpp>

#include "pathfinder/io/map_loader.hpp"

using nlohmann::json;
using pathfinder::core::Position;
using namespace pathfinder::io;

// A valid all-ground map of w x h tiles (32 px each) with one layer "world".
static json make_map(int w = 32, int h = 32) {
    return json{{"layers", json::array({json{{"name", "world"},
                                             {"data", std::vector<double>(w * h, -1.0)}}})},
                {"tilesets", json::array({json{{"tilewidth", 32}, {"tileheight", 32}}})},
                {"canvas", json{{"width", w * 32}, {"height", h * 32}}}};
}

// Sets the tile at (x, y) in layer 0 of a map built by make_map.
static void set_tile(json& doc, int x, int y, double code) {
    const int w = doc["canvas"]["width"].get<int>() / 32;
    doc["layers"][0]["data"][y * w + x] = code;
}

// Loads a document from its JSON text, as a file would be loaded.
static Map load(const json& doc) {
    std::istringstream in(doc.dump());
    return load_map(in);
}

// True if loading doc throws MapError whose message contains `expected`.
static bool rejects(const std::string& text, const std::string& expected) {
    try {
        std::istringstream in(text);
        load_map(in);
    } catch (const MapError& e) {
        return std::string(e.what()).find(expected) != std::string::npos;
    }
    return false;
}
static bool rejects(const json& doc, const std::string& expected) {
    return rejects(doc.dump(), expected);
}

// The real example map: 32x32, start (0,25), target (30,8), tile 0 at (28,6) is a wall.
static void test_example_file() {
    const Map m = load_map_file(SAMPLE_DIR "/take_home_project.json");
    assert(m.grid.width() == 32 && m.grid.height() == 32);
    assert((m.start == Position{0, 25}));
    assert((m.target == Position{30, 8}));
    assert(m.grid.is_walkable(*m.start) && m.grid.is_walkable(*m.target));  // E15
    assert(!m.grid.is_walkable({28, 6}));  // assumption A2
}

// Both start codes are accepted (assumption A1), and start/target are ground.
static void test_codes_and_start_variants() {
    json doc = make_map();
    set_tile(doc, 1, 2, 8.3);
    set_tile(doc, 5, 6, 0.5);
    set_tile(doc, 3, 3, 3);
    set_tile(doc, 4, 4, 0);
    const Map m = load(doc);
    assert((m.start == Position{1, 2} && m.target == Position{5, 6}));
    assert(!m.grid.is_walkable({3, 3}) && !m.grid.is_walkable({4, 4}));
    assert(m.grid.is_walkable({1, 2}) && m.grid.is_walkable({5, 6}));
}

// No start or target in the file is not an error here: the CLI may supply them (E3).
static void test_missing_start_and_target_are_empty() {
    const Map m = load(make_map());
    assert(!m.start && !m.target);
}

// Non-square maps load with the right size (E12).
static void test_non_square() {
    const Map m = load(make_map(40, 32));
    assert(m.grid.width() == 40 && m.grid.height() == 32);
}

// The layer named "world" is used even if it is not first (D13).
static void test_picks_world_layer() {
    json doc = make_map();
    json other = doc["layers"][0];
    other["name"] = "decor";
    other["data"][0] = 3;
    doc["layers"].insert(doc["layers"].begin(), other);
    assert(load(doc).grid.is_walkable({0, 0}));
}

// Every way a map can be broken gives a MapError that names the problem.
static void test_rejections() {
    json doc;

    doc = make_map(); set_tile(doc, 2, 1, 7);
    assert(rejects(doc, "unknown tile value 7.0 at (2, 1)"));        // E9, D12

    doc = make_map(); set_tile(doc, 0, 0, 8.1); set_tile(doc, 1, 0, 8.3);
    assert(rejects(doc, "more than one start"));                   // E4

    doc = make_map(); set_tile(doc, 0, 0, 0.5); set_tile(doc, 1, 0, 0.5);
    assert(rejects(doc, "more than one target"));                  // E4

    assert(rejects(make_map(31, 32), "minimum is 32x32"));         // D14

    doc = make_map(); doc["layers"][0]["data"].erase(0);
    assert(rejects(doc, "needs 1024"));                            // E8

    doc = make_map(); doc["tilesets"][0]["tilewidth"] = 0;
    assert(rejects(doc, "tile width must be positive"));           // E10

    doc = make_map(); doc["canvas"]["width"] = 1000;
    assert(rejects(doc, "not a positive multiple"));               // E11

    doc = make_map(); doc["canvas"]["width"] = 1024.5;
    assert(rejects(doc, "'width' must be a whole number"));        // W1

    doc = make_map(); doc["tilesets"][0]["tileheight"] = "32";
    assert(rejects(doc, "'tileheight' must be a whole number"));   // W1

    doc = make_map(); doc["layers"][0]["data"][5] = nullptr;
    assert(rejects(doc, "not a number"));                          // E18

    doc = make_map(); doc.erase("canvas");
    assert(rejects(doc, "invalid map JSON"));                      // E7, missing key

    assert(rejects(std::string("{not json"), "invalid map JSON")); // E7, bad syntax

    doc = make_map(); doc["layers"] = json::array();
    assert(rejects(doc, "no layers"));

    doc = make_map(); doc["layers"][0]["data"] = "abc";
    assert(rejects(doc, "'data' must be a list of tile values, got string"));  // W3

    doc = make_map(); doc["layers"][0]["tileset"] = "missing.png";
    assert(rejects(doc, "layer uses tileset 'missing.png'"));      // W2

    bool threw = false;                                            // E20
    try { load_map_file("/no/such/file.json"); } catch (const MapError&) { threw = true; }
    assert(threw);
}

// The tile size comes from the tileset the layer names, not simply the first (W2).
static void test_tileset_matched_by_name() {
    json doc = make_map();
    doc["tilesets"] = json::array({json{{"name", "ui.png"}, {"tilewidth", 16}, {"tileheight", 16}},
                                   json{{"name", "world.png"}, {"tilewidth", 32}, {"tileheight", 32}}});
    doc["layers"][0]["tileset"] = "world.png";
    const Map m = load(doc);
    assert(m.grid.width() == 32 && m.grid.height() == 32);  // 1024 / 32, not 1024 / 16
}

int main() {
    test_example_file();
    test_codes_and_start_variants();
    test_missing_start_and_target_are_empty();
    test_non_square();
    test_picks_world_layer();
    test_tileset_matched_by_name();
    test_rejections();
    std::cout << "test_map_loader: all passed\n";
    return 0;
}
