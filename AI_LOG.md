# AI log

Tool: Claude Code (Opus 5.5). Started: 2026-12-16. Finished: .

Each entry has three parts:

1. **Prompt:** the exact prompt, copied verbatim.
2. **AI answer:** what the AI said back.
3. **Personal Takeaway:** what I took from the answer, in my own words, and what
   led to my next prompt.

The raw dump of the full session is kept separately.

---

## Entry 1

### Prompt

```
I'm doing a 3-hour embedded take-home for Globus Medical. The task is in
"Software Candidate Assessment v1.02.pdf" and the rules are in Vishnu_Email.txt
in this folder. Read both.

Rules for you: I drive the design, decisions and architecture. You help me
understand, speed up implementation of MY design, and review. Don't write
the solution or propose a full design unless I ask.

For now, no code. Give me:
1. A short summary of what the task asks for and what I must deliver.
2. Anything ambiguous or missing in the spec that I should either ask
   Vishnu about or document as an assumption.
3. The language options and any constraints (time, build, tests).
```

### AI answer

The AI read the PDF and the email. It then downloaded the example map from the
gist linked in the PDF and parsed it.

**Task summary.**

- Find a shortest path on a grid of at least 32x32 tiles.
- Moves are 4-way, one tile per step.
- Ground tiles are walkable. Elevated tiles are blocked.
- The map is read from RiskyLab Tilemap JSON.
- Start and target are user-set or random.
- The output is the list of positions from start to target.
- Multi-unit movement is optional. At most one unit may be on a tile at a time.

**What has to be delivered.**

- A public git repo.
- Build instructions.
- A README with design decisions and project structure.
- Sample inputs and outputs, plus screenshots.
- A note for each third-party library.
- Two AI records: a live interaction log and a raw dump.

**Gaps it found.**

1. The start code is `8.3` in the PDF but `8.1` in the example file, at row 25,
   column 0.
2. The example file has an undocumented `0` at row 6, column 28.
3. The grid width and height are not stored. They must be derived from
   `canvas.width / tilewidth`, which gives 32.
4. The flat array is probably stored row by row. This was only checked by eye
   against the PDF figure.
5. The output format is not specified. Open points are the coordinate order,
   whether the start tile is listed, and text versus JSON.
6. The PDF asks for JSON output if possible, but defines no tile value for
   marking the path.
7. Edge cases are not specified: no path, start equals target, start or target
   missing, more than one start, start on elevated terrain, a non-32-wide map.
8. Codes like `8.3` and `0.5` are decimals, so exact comparison is risky.
9. Random positions: should they always be on ground, and should a seed be
   settable?
10. Multi-unit: the format holds only one start. A shared target can hold only
    one unit. Swaps and waiting are undefined.
11. It is unclear whether a terminal display is enough for the screenshots, or
    whether a GUI is expected.

It suggested asking Vishnu only about #1 and #2, and writing the rest up as
assumptions in the README.

**Language and constraints.**

- Language: C, C++ or Rust.
- Time: 3 hours from the email at 3:01 PM, so about 6:01 PM local time.
- A JSON library is allowed if documented.
- Tests and the build system are graded under "Project setup".
- The AI log must follow the email's format and be kept up as I work.

### Personal Takeaway

First prompt to understand the scope and problem and deliverables of the challenge

---

## Entry 2

### Prompt

```
Give me a draft to ask Vishnu about the 2 questions, for now, have it as assumptions on a .md file as well as make sure you have AI_LOG.md updates with my prompts in this sessions and your answer and then have a field called "Personal Takeaway" for my what I took freom the answer in my own words and I will modify the AI_LOG.md
```

### AI answer

The AI drafted a short email to Vishnu about the two gaps: `8.1` vs `8.3` and
the undocumented `0` tile. It did not send the email.

It wrote `ASSUMPTIONS.md` with two provisional assumptions:

- **A1:** both `8.1` and `8.3` mark the start position.
- **A2:** `0` and any other undocumented value are treated as not traversable,
  and the program warns about them.

It restructured this log into one section per prompt, each with an empty
Personal Takeaway field.

### Personal Takeaway

Assumptions and problems and gaps that my AI session found

---

## Entry 3

### Prompt

```
I send it to Vishnu. Next thing I want to ask is, so for the code, the deliverables of the code, we need to input a map in JSON format, a start and a target positions, and then the output would just be a commands that you run on the terminal that would output the order list of positions the unit moves through from start to target, right? This is how it should look like. There's no UI whatsoever, so just purely terminal code execution. Is this a correct statement? And 2, can you give me an illustration or a drawing regarding of what is the issue here? Because you say number 1 and 2, there's an issue with 8.3, 8.1, and then has tile with value 0. What is tile with value 0 means? And also, do we need to input a grid width or height? Like how many grids, how many width grids and how many height grids do we have? Is it automatically 32 by 32 or something? Can you give me a much clearer understanding of what we need to do? In like make sure that we have illustrations and picture so that I can visually understand it.
```

### AI answer

The AI said the statement was mostly right, with one correction. The start and
target are usually stored inside the map file as tile values (`8.x` and `0.5`).
Passing them on the command line, or picking them at random, is an optional
extra that the spec allows.

**Input and output.**

- A terminal-only program is allowed, because the PDF lists the UI as "if
  applicable".
- Screenshots are still required. A terminal printout of the map with the path
  drawn on it counts as one.
- JSON output in the editor's format is suggested but not required.

**Grid size.** The file has no width or height field, only a flat list of 1024
numbers. The size comes from the pixel fields:

```
columns = canvas.width  / tilewidth  = 1024 / 32 = 32
rows    = canvas.height / tileheight = 1024 / 32 = 32
check:    32 * 32 = 1024 = number of values in data
```

Larger maps are allowed, so 32 should not be hard-coded.

**Map drawing.** The AI drew the example map as text from the gist. It marked:

- `S` (`8.1`) at row 25, column 0.
- `T` (`0.5`) at row 8, column 30.
- `?` (`0`) at row 6, column 28.

These positions match the PDF picture, checked by eye only.

**Tile `0`.** In the editor each number is a picture in the tileset, and `0` is
the first one. The AI guessed it was a stray tile placed while drawing the map.
This was labelled unverified.

### Personal Takeaway

Still trying to understand the problemsd and the deliverables and the gaps on the challenge

---

## Entry 4

### Prompt

```
Okay, so let's treat let's treat 0 as not traversable, meaning it's the wall, or I think it was 3. Let's treat the 0 at in flat index 220 as a wall and not traversable. And then I need you to give me what decisions, what actions should we start, and then give me how we like what how do we what the code. I think I'm going to go with C++, and then I want to make sure that we have like criteria and requirements here. Give me a list of them as well, and then can you put it in the? Can you update AI log.md along the way when we speak? You just have it on there as well on the AI log.md files, and make sure that we log everything we talk to, so like prompt and stuff.
```

### AI answer

The AI changed `ASSUMPTIONS.md` A2 to "`0` is a wall, decided by Minh". It
marked the handling of other undocumented values as open.

It wrote `REQUIREMENTS.md`, which contains:

- Functional requirements F1 to F12.
- Non-functional requirements N1 to N9, including C++.
- The eight grading criteria from the PDF.
- Edge cases E1 to E9.

It listed the open decisions for Minh to make, each with options and no pick:

- D1: build system.
- D2: C++ standard.
- D3: JSON library.
- D4: test framework.
- D5: algorithm.
- D6: coordinates and output format.
- D7: command-line interface.
- D8: error handling.
- D9: JSON output.
- D10: multi-unit scope.
- D11: how modules are split.
- D12: undocumented values other than `0`.

It suggested an order of actions:

1. Decide D1 to D4.
2. Scaffold and get the build green.
3. Parser and tests.
4. Pathfinder and tests.
5. Command-line interface and drawing the map.
6. Samples and screenshots.
7. README.
8. Optional multi-unit support.

It described how the work would be split: Minh decides, the AI implements that
design, and the AI reviews it.

### Personal Takeaway

Decisions to make and brainstorming with AI session to see options and directions to choose from


---

## Entry 5

### Prompt

```
Okay, D1. Let's do Let's do with CMake for decision 1, D1. D2 is C++ 20. D3 is, so I need an agent to help me find what is a good JSON parser that is efficient, optimized, and simple, that works well with this application. And can you give me a 1 to 2 to 3 options for this JSON parser? For each of the option, explain what it is, what is it good or not, and then pros and cons, so I can weigh it and see which one to use. D4 for tests, let's do plain asserts run through C test. Just do a simple test. We will update it into a much better test like Google test if need to, but like currently just plain asserts with different with well structure is good enough. So we want to have simple, and I can read through the code. And then for D5, give me again 3 to 4 options. Make sure you have one agent doing the research for this algorithm, which one to choose. I want to know what it is and then the pros and cons of doing it. There is a lot of algorithm that is like related to like Google Maps and stuff. So look into what we should use to find like the shortest distance and make sure the direction or the path we take is optimal and short. And then for D6 coordinates, let's do coordinates like the roll call x, y, and parameter that you just said, not the flat index. And then make sure that also what is the start style, is the start tile included in the output? What does that question mean? Can you elaborate? Let's start from here, and for D7 to D12, I will continue to decide once we get D1 to D6 completed. And then you can go ahead and scaffold everything. And yeah.
```

### AI answer

The AI recorded Minh's decisions:

- D1: CMake.
- D2: C++20.
- D4: plain asserts run through CTest.

It started two background research agents:

- One compares C++ JSON parsers (D3).
- One compares shortest-path algorithms (D5).

Their results go in Entry 6.

It built a minimal scaffold:

- `CMakeLists.txt`: C++20, warnings switched on, CTest enabled.
- `src/main.cpp`: a placeholder that prints its usage.
- `tests/smoke_test.cpp`: one plain-assert test, with `NDEBUG` undefined so asserts still run in Release builds.

The build passed, and so did the test: `100% tests passed, 0 tests failed out of 1`.

**D6, coordinate order.** The AI asked Minh to choose between two orders:

- (row, col), which is (y, x).
- (x, y), which is (col, row).

The two orders swap the numbers.

**D6, start tile.** The AI explained the question with two ways to write the
same path:

- `[S, A, B, T]`: the list includes the start tile S. Its length is steps + 1.
- `[A, B, T]`: the list leaves the start out. Its length equals the number of
  steps.

### Personal Takeaway

Initial decisions to build the project from ground up including CMake, C++20, and Testing Environment and other design decisions such as coordinate and output formats. 


---

## Entry 6

### Prompt

None. This entry holds the two research results requested in Entry 5. They
arrived from background agents with no new prompt.

### AI answer

**D5, algorithm.** The agent ranked BFS and A* (Manhattan heuristic) as the
two that fit. Both are guaranteed to find a shortest path on a 4-way grid where
every step costs the same.

- BFS: O(N), and the least code.
- A*: O(N log N) worst case, and steers toward the target.
- A* extends to the optional multi-unit task as Cooperative A* with a
  reservation table (Silver 2005).

The agent rejected the rest as not worth it here:

- Dijkstra gives the same result as BFS, only slower.
- Bidirectional search: about 2x faster on a grid, but its stop rule is easy to
  get wrong.
- Jump Point Search: too complex for a 1024-cell map.
- Contraction Hierarchies, the road-network technique behind route planners,
  needs preprocessing and only pays off over many queries.

The AI added that the example map is maze-like, so A*'s speed gain over BFS is
probably small there. This was not measured.

On ties between equally short paths: a fixed neighbour order makes the output
deterministic, and it never changes the path length.

**D3, JSON parser.** The agent ranked three options:

1. nlohmann/json: header-only, MIT, v3.12.0. The most readable, and `at()`
   throws on a missing key. Slowest to compile, which does not matter at 5 KB.
2. simdjson: compiled, the fastest and most actively released (v5.4.1). Needs
   padded input and has a forward-only API, more ceremony than this needs.
3. RapidJSON: header-only and lean. No release since 2016, a clumsier API, and
   a wrong-type getter is undefined behaviour in Release builds.

It rejected two others:

- Glaze needs C++23.
- Boost.JSON pulls in other Boost libraries.

It also judged that writing a parser by hand means owning number parsing and
the error handling for malformed input (E7).

For tile values like `8.1` and `0.5`: all three libraries read them as
`double`. An exact `==` compare works on values parsed from the same text, but
a tolerance is safer.

### Personal Takeaway

Choose the BFS due to the simplicity nature as well as suitability and speed in the context of the challenge.

---

## Entry 7

### Prompt

```
Okay, so decision for D6 coordinate order is r- um, going to be X, Y, XY coordinates. And for D6, it's going to be option 1 includes start. For D5, Okay, so I think I would choose BFS for D5. Since it is smallest in code size, it fits what we're trying to do and it's very efficient in time. How also next question for BFS, how do you integrate it into our code base C++, C++, and then yeah, how do you do that? And how do you structure it in an organized way? For D3 JSON parser, let's do with the first option, Noman/JSON version 3.12.0. And then, yeah, go ahead.
```

### AI answer

The AI recorded these decisions in a new `DECISIONS.md`:

- D3: nlohmann/json v3.12.0.
- D5: BFS.
- D6: `(x, y)` coordinates, with the start tile included in the output.

It added nlohmann/json to `CMakeLists.txt` with `FetchContent`, pinned by
SHA-256. Minh had not said whether to fetch it or copy the header in, so the AI
chose fetching and said it can be switched.

The smoke test now parses `-1, 3, 8.1, 0.5, 0`. The test passed, and
`pathfinder take_home_project.json` printed `tiles in layer 0: 1024`.

It proposed a module layout for Minh to approve, without writing the BFS yet:

- `position`
- `grid`
- `map_loader`
- `bfs`
- `render`
- `main`

All modules except `main` are built into one library, so that both the program
and the tests can link to it.

It also gave a BFS outline:

1. A queue holds the cells still to visit.
2. A parent array records, for each cell, which cell it was reached from.
3. Neighbours are checked in a fixed order.
4. The search stops as soon as it reaches the target.
5. The path is rebuilt by walking the parent links back from the target.

### Personal Takeaway

Decisions made for options.
