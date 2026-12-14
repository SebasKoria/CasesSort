# CasesSort

First-person sorting game for PC, single-player and fully offline, inspired by *The Librarian: Tidy up the arcane library*. The player tidies a phone case shop whose cases start scattered on the floor. The game ends when every case is in its correct slot, then shows a simple victory screen with the total play time.

## Game rules

- One shop, fixed shelves. Each shelf belongs to one phone model.
- Each shelf has one row per case shape (pattern, camera protector, stand, etc.).
- Each row holds the 7 rainbow colors, ordered red to purple.
- Starting scope: 3 models × 10 shapes × 7 colors = 210 cases.
- A case can be left in a wrong slot. Feedback (animation and sound) only plays when a case lands in its correct slot.
- No levels, time limit or score. Play time accumulates across sessions.
- Phone models are fictional brands that closely resemble real ones.

## Expensive decisions

- PC (Windows) only.
- No monetization.
- Local save only, nothing online.
- English is the main language, in the game and in the code. Text must be localizable so other languages can be added later.
- New phone models and case shapes must be easy to define; their shelf, rows and colors are built automatically.

## Stack

- Unreal Engine 5.8, project `CasesSort.uproject`, startup map `/Game/Maps/Shop`.
- Gameplay logic in C++ only, no Blueprint logic.
- Git with Git LFS for binary assets (`.uasset`, `.umap`, art, audio). Repository: https://github.com/SebasKoria/CasesSort (public).

## Rules

- Never add Claude (or any AI) as co-author in commits: no `Co-Authored-By` lines, no AI attribution in commit messages or PR descriptions.
- Iterate and test in the editor (Play in Editor). Before closing any story, package a Windows build and check its acceptance criteria in the packaged game: some failures (cook errors, editor-only modules) only show up there.
- Input actions and key mappings are created in C++ (`BuildInput` in the character), not as input assets. Tests live in `Source/CasesSort/Tests/` and the module root is on the include path, so includes are plain (`#include "Case.h"`).

## Backlog

Stories live in ClickUp: folder **CasesSort**, list **Backlog**.
