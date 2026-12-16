// map_loader.cpp
// IO layer. Turns RiskyLab JSON into a core::Grid. This is the only file in
// the project that uses nlohmann/json.
//
// File shape:
//   layers[]   : one layer is used (named "world", else the first, D13)
//     tileset  : name of the tileset this layer uses
//     data[]   : width * height tile codes, row by row
//   tilesets[] : the one whose name matches the layer's tileset (W2)
//                gives tilewidth, tileheight in pixels
//   canvas     : width, height in pixels
// Grid size in tiles = canvas size / tile size.
#include "pathfinder/io/map_loader.hpp"

#include <cmath>
#include <fstream>
#include <limits>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace pathfinder::io {

namespace {

using nlohmann::json;

// Tile codes are decimals such as 8.1, so compare with a small tolerance
// instead of exact equality.
bool same_code(double value, double code) {
    return std::abs(value - code) < 1e-6;
}

// "(x, y)" for error messages.
std::string where(core::Position p) {
    return "(" + std::to_string(p.x) + ", " + std::to_string(p.y) + ")";
}

// Picks the layer named "world", or the first layer if none has that name.
const json& pick_layer(const json& doc) {
    const json& layers = doc.at("layers");
    if (!layers.is_array() || layers.empty()) throw MapError("map has no layers");
    for (const json& layer : layers) {
        if (layer.value("name", "") == "world") return layer;
    }
    return layers.at(0);
}

// Picks the tileset the layer uses, matched by name (weak spot W2): the
// layer's "tileset" field must equal a tileset's "name". A layer with no
// "tileset" field uses the first tileset.
const json& pick_tileset(const json& doc, const json& layer) {
    const json& tilesets = doc.at("tilesets");
    if (!tilesets.is_array() || tilesets.empty()) throw MapError("map has no tilesets");
    if (!layer.contains("tileset")) return tilesets.at(0);

    const std::string wanted = layer.at("tileset").get<std::string>();
    for (const json& tileset : tilesets) {
        if (tileset.value("name", "") == wanted) return tileset;
    }
    throw MapError("layer uses tileset '" + wanted + "', which is not in 'tilesets'");
}

// Reads a size field that must be a whole number that fits in an int.
// get<int>() alone would silently turn 1024.5 into 1024 (weak spot W1).
int read_int(const json& obj, const char* key) {
    const json& v = obj.at(key);
    if (!v.is_number_integer()) {
        throw MapError(std::string("'") + key + "' must be a whole number, got " + v.dump());
    }
    const auto n = v.get<long long>();
    if (n < std::numeric_limits<int>::min() || n > std::numeric_limits<int>::max()) {
        throw MapError(std::string("'") + key + "' is out of range: " + v.dump());
    }
    return static_cast<int>(n);
}

// Divides a canvas size by a tile size, checking both are usable (E10, E11).
int tiles_along(int canvas_px, int tile_px, const char* axis) {
    if (tile_px <= 0) {
        throw MapError(std::string("tile ") + axis + " must be positive, got " +
                       std::to_string(tile_px));
    }
    if (canvas_px <= 0 || canvas_px % tile_px != 0) {
        throw MapError(std::string("canvas ") + axis + " " + std::to_string(canvas_px) +
                       " is not a positive multiple of tile " + axis + " " +
                       std::to_string(tile_px));
    }
    return canvas_px / tile_px;
}

// Builds the Map from a parsed document. All JSON errors propagate to the
// caller, which turns them into MapError.
Map build_map(const json& doc) {
    const json& layer = pick_layer(doc);
    const json& tileset = pick_tileset(doc, layer);
    const json& canvas = doc.at("canvas");
    const int width = tiles_along(read_int(canvas, "width"), read_int(tileset, "tilewidth"),
                                  "width");
    const int height = tiles_along(read_int(canvas, "height"), read_int(tileset, "tileheight"),
                                   "height");
    if (width < kMinMapSize || height < kMinMapSize) {  // D14
        throw MapError("map is " + std::to_string(width) + "x" + std::to_string(height) +
                       " tiles; the minimum is " + std::to_string(kMinMapSize) + "x" +
                       std::to_string(kMinMapSize));
    }

    const json& data = layer.at("data");
    if (!data.is_array()) {  // W3: say what is wrong, not a meaningless count
        throw MapError("layer 'data' must be a list of tile values, got " +
                       std::string(data.type_name()));
    }
    const auto expected = static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
    if (data.size() != expected) {  // E8
        throw MapError("layer data has " + std::to_string(data.size()) + " tiles; a " +
                       std::to_string(width) + "x" + std::to_string(height) + " map needs " +
                       std::to_string(expected));
    }

    std::vector<core::Tile> tiles;
    tiles.reserve(expected);
    std::optional<core::Position> start;
    std::optional<core::Position> target;

    for (std::size_t i = 0; i < data.size(); ++i) {
        const core::Position p{static_cast<int>(i % width), static_cast<int>(i / width)};
        if (!data[i].is_number()) {  // E18
            throw MapError("tile at " + where(p) + " is not a number: " + data[i].dump());
        }
        const double v = data[i].get<double>();

        if (same_code(v, tile_code::kGround)) {
            tiles.push_back(core::Tile::Ground);
        } else if (same_code(v, tile_code::kElevated) || same_code(v, tile_code::kUnknownZero)) {
            tiles.push_back(core::Tile::Wall);
        } else if (same_code(v, tile_code::kStartA) || same_code(v, tile_code::kStartB)) {
            if (start) {  // E4
                throw MapError("more than one start tile: " + where(*start) + " and " + where(p));
            }
            start = p;
            tiles.push_back(core::Tile::Ground);  // E15: the unit stands on ground
        } else if (same_code(v, tile_code::kTarget)) {
            if (target) {  // E4
                throw MapError("more than one target tile: " + where(*target) + " and " +
                               where(p));
            }
            target = p;
            tiles.push_back(core::Tile::Ground);  // E15
        } else {  // E9, D12: unknown values make the map invalid
            throw MapError("unknown tile value " + data[i].dump() + " at " + where(p));
        }
    }
    return Map{core::Grid(width, height, std::move(tiles)), start, target};
}

}  // namespace

// Parses the stream as JSON, then builds the map. Library exceptions (bad
// JSON, missing keys, wrong types) are rethrown as MapError (E7).
Map load_map(std::istream& in) {
    try {
        return build_map(json::parse(in));
    } catch (const json::exception& e) {
        throw MapError(std::string("invalid map JSON: ") + e.what());
    }
}

// Opens the file and delegates to load_map (E20).
Map load_map_file(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw MapError("cannot open map file '" + path + "'");
    return load_map(file);
}

}  // namespace pathfinder::io
