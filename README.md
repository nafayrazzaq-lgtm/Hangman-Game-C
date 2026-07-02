# Hangman Game (C Language)

A terminal-based **Hangman** game written in C as a 2nd semester engineering
course project. The word-guessing logic is intentionally kept simple (arrays,
loops, string checks) but the terminal interface is dressed up with colours,
boxed menus and an ASCII-art gallows so it feels like a complete, polished
program rather than a bare-bones exercise.

---

## Table of Contents
- [Features](#features)
- [How the Game Works](#how-the-game-works)
- [Requirements](#requirements)
- [How to Compile and Run](#how-to-compile-and-run)
  - [Linux / macOS](#linux--macos)
  - [Windows](#windows)
- [How to Play](#how-to-play)
- [Project Structure](#project-structure)
- [Code Overview](#code-overview)
- [Known Limitations](#known-limitations)
- [Possible Future Improvements](#possible-future-improvements)
- [Author](#author)

---

## Features

- 🎨 **Colourful terminal UI** using ANSI escape codes (works on Linux, macOS,
  and Windows 10+ terminals)
- 🪢 **Step-by-step ASCII hangman drawing** that updates with every wrong guess
- 📊 **Three difficulty levels** — Easy, Medium, Hard — each with its own word list
- ✅ **Input validation** — the game will not crash or misbehave if you type
  something invalid (numbers instead of letters, multiple characters, repeated
  guesses, etc.)
- 🔁 **Replay support** with a running scoreboard (wins / losses / rounds played)
  for the current session
- 🧠 **Simple, readable logic** — no files, no dynamic memory, no external
  libraries — just arrays, loops and string functions, fully commented

---

## How the Game Works

1. The program secretly picks a random word from the difficulty level you chose.
2. The word is shown to you as a row of underscores (`_ _ _ _`), one per letter.
3. You guess one letter at a time.
   - If the letter **is** in the word, it is revealed in its correct position(s).
   - If the letter **is not** in the word, you lose one attempt and one more
     part of the hangman gets drawn.
4. You have **6 wrong guesses** allowed before the game ends.
5. **You win** if you reveal every letter of the word before running out of guesses.
6. **You lose** if the hangman drawing is completed (6 wrong guesses).
7. After each round you can choose to play again — your wins/losses are tracked
   for the whole session.

---

## Requirements

- A C compiler, e.g. **GCC** (MinGW on Windows, or build-essential on Linux, or
  Xcode command line tools on macOS)
- A terminal that supports ANSI colour codes (any modern terminal does —
  Windows Terminal, PowerShell, cmd on Windows 10+, or any Linux/macOS terminal)

No external libraries are required — only the standard C library.

---

## How to Compile and Run

### Linux / macOS

Open a terminal in the project folder and run:

```bash
gcc hangman.c -o hangman
./hangman
```

### Windows

**Option A — using MinGW / GCC from Command Prompt or PowerShell:**

```bat
gcc hangman.c -o hangman.exe
hangman.exe
```

**Option B — using an IDE such as Code::Blocks, Dev-C++, or CLion:**

1. Create a new empty C project.
2. Add `hangman.c` to the project.
3. Build and run (F9 / the green "Run" button, depending on your IDE).

> **Note:** The game automatically enables ANSI colour support on Windows,
> so colours should work out of the box on Windows 10 and above.

---

## How to Play

1. Run the program.
2. Press **ENTER** at the welcome screen to start.
3. Choose a difficulty level by typing `1`, `2`, or `3` and pressing **ENTER**:
   - `1` → Easy
   - `2` → Medium
   - `3` → Hard
4. Type a single letter and press **ENTER** to make a guess.
5. Keep guessing until you either reveal the whole word or the hangman is
   fully drawn.
6. When the round ends, you'll be asked if you want to play again (`y`/`n`).
7. When you're done playing, answer `n` to see your final scoreboard and exit.

---

## Project Structure

```
hangman/
│
├── hangman.c     # Full source code of the game
└── README.md     # This file - user manual & documentation
```

Everything is contained in a single `.c` file to keep the project simple and
easy to compile for a semester submission.

---

## Code Overview

For anyone reading through `hangman.c`, here's a quick map of what each part does:

| Function                    | Purpose                                                             |
|------------------------------|----------------------------------------------------------------------|
| `main()`                    | Runs the overall program flow: banner → play rounds → exit summary   |
| `printBanner()`              | Displays the title screen                                            |
| `printMenu()`                | Displays the difficulty selection menu                               |
| `chooseDifficulty()`         | Reads and validates the player's difficulty choice                   |
| `getWordList()`              | Returns the correct word array for the chosen difficulty             |
| `pickRandomWord()`           | Picks a random word from a word list                                 |
| `printHangmanStage()`        | Prints the ASCII hangman drawing that matches the current wrong-guess count |
| `getValidatedLetterGuess()`  | Reads a letter guess and validates it (single letter, not repeated)  |
| `playRound()`                | Runs one full round of the game from start to finish                 |
| `askYesNo()`                 | Generic helper for yes/no questions (used for "play again?")         |
| `printScoreboard()`          | Prints the wins/losses/rounds summary                                |

The word bank is just three plain `const char *` arrays (`easyWords`,
`mediumWords`, `hardWords`) — no structs or files needed to keep things beginner-friendly.

---

## Known Limitations

- The scoreboard resets every time the program is closed (no file saving).
- The word lists are fixed inside the code; adding new words means editing
  the source and recompiling.
- ANSI colours may not render correctly in very old Windows terminals
  (Windows 7/8 cmd.exe without an updated console host).

---

## Possible Future Improvements

- Save high scores to a text file so they persist between runs
- Load word lists from an external file instead of hardcoding them
- Add a hint system (reveal one free letter per round)
- Add a timer / speed-mode challenge

---

## Author

Created as a semester project for a 2nd semester C Programming course.
Feel free to fork, modify, and use this project for learning purposes.
