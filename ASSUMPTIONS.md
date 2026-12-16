# Assumptions

These cover gaps in the spec (`Software Candidate Assessment v1.02.pdf`) that were
asked of Vishnu by email. Each stands until he replies. If he does, the answer
replaces the assumption here.

Reference file: the example map linked from the PDF,
`https://gist.github.com/dgehriger/80817b039498ed60657da048f980233f`.

## A1. Start position tile code

**Gap.** The PDF says `8.3` marks the battle unit's start. The example map has no
`8.3`. It has `8.1` at row 25, column 0 (flat index 800).

**Assumption.** Both `8.1` and `8.3` mark the start position.

**Status.** Asked Vishnu. No reply yet.

## A2. Tile value `0`

**Gap.** The example map has one tile with value `0` at row 6, column 28 (flat
index 220). The PDF does not list `0`.

**Assumption.** `0` is a wall: it cannot be walked on, the same as elevated
terrain (`3`).

**Status.** Decided by Minh. Asked Vishnu. No reply yet.

**Open.** It is not yet decided what happens with other undocumented values.
