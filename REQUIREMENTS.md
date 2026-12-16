# Requirements

Every requirement below has an ID. Tests and the README can point back to these
IDs. The Source column says where each one comes from:

- `PDF` is `Software Candidate Assessment v1.02.pdf`.
- `Email` is Vishnu's email.
- `Assumption` points to an entry in `ASSUMPTIONS.md`.

## Functional

| ID | Requirement | Source |
|---|---|---|
| F1 | Read a map in RiskyLab Tilemap JSON format. | PDF |
| F2 | Support maps of 32x32 or larger. Work out the size from the file, not a constant. | PDF |
| F3 | `-1` is ground and can be walked on. | PDF |
| F4 | `3` is elevated terrain and cannot be walked on. | PDF |
| F5 | `8.3` and `8.1` mark the unit's start. | PDF, Assumption A1 |
| F6 | `0.5` marks the target. | PDF |
| F7 | `0` cannot be walked on. | Assumption A2 |
| F8 | Start and target can come from the user or be picked at random. | PDF |
| F9 | Output the ordered list of positions from start to target. | PDF |
| F10 | Moves are one tile at a time. | PDF |
| F11 | Moves are only up, down, left or right. | PDF |
| F12 | Optional: several units move at once, with at most one unit on a tile at a time. | PDF |

## Non-functional

| ID | Requirement | Source |
|---|---|---|
| N1 | Written in C++. | Email (C, C++ or Rust), chosen by Minh |
| N2 | A knowledgeable engineer can build and run it from the README alone. | PDF |
| N3 | Third-party libraries are allowed. Each one is documented. | PDF |
| N4 | Sample inputs and outputs are included, ideally in the RiskyLab JSON format. | PDF |
| N5 | Screenshots show the program running. | PDF |
| N6 | The README covers design decisions, project structure and build steps. | PDF |
| N7 | Tests are part of the build setup. | PDF, grading item 8 |
| N8 | Code is pushed to a public git repo within 3 hours of the email. | Email |
| N9 | AI use is logged live in `AI_LOG.md`, plus a raw dump of the session. | Email |

## Grading criteria

These come from the PDF, page 3.

| # | Criterion | What it looks at |
|---|---|---|
| 1 | Code structure | Clarity, modularity, best practice |
| 2 | Code quality | Readability, consistency, comments |
| 3 | Algorithm | Efficiency, accuracy, edge cases |
| 4 | UI, if any | Usability, responsiveness, looks |
| 5 | Documentation | README, build steps, design decisions |
| 6 | Completeness | All requirements met, works as expected |
| 7 | Third-party libraries | Integration and documentation |
| 8 | Project setup | Build system, tooling, tests |

## Edge cases the program must handle

The PDF names edge cases as a grading point but lists none. These came out of
reading the spec.

| ID | Case |
|---|---|
| E1 | No path exists between start and target. |
| E2 | Start and target are the same tile. |
| E3 | The start or the target is missing from the map. |
| E4 | The map has more than one start or more than one target. |
| E5 | The start or target given by the user is on terrain that cannot be walked on. |
| E6 | The start or target given by the user is outside the map. |
| E7 | The file is not valid JSON, or required fields are missing. |
| E8 | The number of tiles does not equal width times height. |
| E9 | The map contains a tile value that is not documented. |
