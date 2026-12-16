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
