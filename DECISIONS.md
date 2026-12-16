# Decisions

Minh makes every decision in this file. The AI researched options for some of
them; the research is recorded in `AI_LOG.md`.

| ID | Decision | Choice | Reason |
|---|---|---|---|
| D1 | Build system | CMake | Standard for C++, and CTest comes with it. |
| D2 | Language standard | C++20 | Modern standard, supported by GCC 13. |
| D3 | JSON parser | nlohmann/json v3.12.0, fetched by CMake `FetchContent` and pinned by SHA-256 | The most readable API. `at()` throws on missing keys. It can also write JSON. |
| D4 | Tests | Plain `assert`, run through CTest | Simple and readable. GoogleTest can replace it later if needed. |
| D5 | Algorithm | Breadth-first search (BFS) | Shortest path guaranteed with equal step costs, O(N) time, the least code. |
| D6 | Coordinates | `(x, y)`: x is the column, y is the row, origin top-left | Matches the editor's left-to-right, top-to-bottom tile order. |
| D6 | Start tile in output | Included: `[start, ..., target]` | The output shows the whole route. If start equals target, the output is `[start]`. |
| D7 to D12 | | Open | |
