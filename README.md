# Vocab App

A terminal vocabulary trainer written in C++. It ships with a dictionary of **30,852 English words**, lets you search it, practise with three different games, and study subject-specific word lists for computer science and engineering courses. Your progress (coins, scores, per-word statistics) is saved between sessions.

```
##################################################
VOCAB APP for Computer Science Students
   1. Search a word
   2. Play Games
   3. Learn Subject Specific Words
   0. Exit
 >
```

## Features

### 1. Word search
- Type a word to see its part of speech, CEFR level (A1–C2), and all definitions.
- Optionally include *similar* results (any word that contains your search text). Results are capped at 10.
- The search is case-sensitive, so type words in lowercase.
- Every word you look up is counted in your search history.

### 2. Games
Choose a topic first (29 general topics such as *Food & Cooking* or *Science & Space*, or *Select all*), then pick a game:

| Game | How it works |
|------|--------------|
| **Multiple Choice** | 10 questions with 4 options each. Choose the direction: *Word → Definition* or *Definition → Word*. |
| **Multiplayer** | The same quiz, played against three bots (Alex, Sam, Max) on Easy, Medium or Hard. Bots answer with different accuracy and speed, and the fastest correct answer earns a +1 bonus. |
| **Matching Words** | Match 7, 10 or 15 words to their definitions by typing a pair, e.g. `3 b`. |

Each correct answer earns **1 coin**. Every answer updates that word's statistics (correct, incorrect, times seen, last seen, and whether it needs repeating).

### 3. Subject-specific libraries
Flashcard-style study of 15 course vocabularies (about 50–65 words each), including:

- Computer Programming and Physics (free from the start)
- Calculus for Engineers, Linear Algebra, Discrete Mathematics, Probability and Statistics
- Object-Oriented Programming, Data Structures and Algorithm Analysis, Database Systems, SQL and Data Modelling, Software Engineering
- Computer Organization and Architecture, Theory of Automata, Machine Learning and Natural Language Processing, Introduction to Computing, AI and Professional Ethics

For each card you see the word first, press Enter to reveal definitions and examples, then say whether you knew it (`y`/`n`). The other 13 libraries are unlocked with coins: the first costs 10, the next 20, and so on, up to a maximum of 60.

## Getting started

### Requirements
- A C++17 compiler (e.g. `g++`)
- Linux or macOS terminal (the app uses the `clear` command). On Windows, use WSL.

The [nlohmann/json](https://github.com/nlohmann/json) single header (`json.hpp`, v3.12.0) is already included in `src/`, so there is nothing else to install.

### Build and run

```bash
git clone https://github.com/Nurislom255/Vocab-App.git
cd Vocab-App/src
g++ -std=c++17 main.cpp file_ops.cpp games.cpp search.cpp subjects.cpp -o main
./main
```

> **Run the program from inside `src/`.** It loads the dictionary from `../data/all_words.json` and saves progress to `./saved.json`, both relative to the current directory.

## Project structure

```
Vocab-App/
├── data/
│   └── all_words.json     # dictionary: 30,852 word entries
├── src/
│   ├── main.cpp           # entry point and main menu
│   ├── search.cpp/.h      # word search
│   ├── games.cpp/.h       # topic selection and the three games
│   ├── subjects.cpp/.h    # subject libraries, unlocking, flashcards
│   ├── file_ops.cpp/.h    # reading/writing JSON, updating saved statistics
│   ├── types.h            # Question and Bot structs
│   ├── json.hpp           # nlohmann/json (third-party)
│   └── saved.json         # your progress (created and updated by the app)
├── LICENSE
└── README.md
```

## Data format

`data/all_words.json` is one JSON object keyed by a UUID. Each entry looks like this:

```json
{
  "UUID": "29402a6d-c965-5dd0-bb11-822e62215d80",
  "word": "above",
  "pos": "adverb",
  "level": "A1",
  "topic": "Art, Literature & Media",
  "definitions": ["(in writing) at an earlier place", "in or to a place that is higher"],
  "examples": ["See above"],
  "level_source": "Oxford 5000"
}
```

- `pos` is `noun`, `adjective`, `verb` or `adverb`.
- `level` is a CEFR level from A1 to C2. About 5,600 words take their level from the Oxford 5000 list; most of the others have an estimated level, and a few have none (see `level_source`).
- `topic` is either one of the 29 general topics, one of the 15 subject libraries, or `null`. Words with no topic are only used when you pick *Select all*.

## Saved progress

`src/saved.json` stores your coins, unlocked libraries, game history (best score, longest streak, games played), search history, subject history, and per-word statistics. It is written when a game ends, when you leave the search screen, and when you finish a study session. The app needs this file to exist and keep its structure, so don't delete it.

## License

Released under the [MIT License](LICENSE).
