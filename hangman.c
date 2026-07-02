/* ======================================================================
   HANGMAN GAME
   ----------------------------------------------------------------------
   Semester Project - C Programming Course (2nd Semester)

   What this program does:
   A classic hangman game that runs in the terminal. The computer
   secretly picks a word, the player picks a difficulty level, and then
   guesses letters one at a time. Every wrong guess draws one more part
   of the hangman on the screen. The game ends when the player either
   guesses the full word (win) or runs out of attempts (lose).

   Why it looks "advanced" even though the logic is simple:
   The core idea is just a loop that checks letters against a word.
   To make it feel like a proper application, the interface uses:
     - ANSI colour codes for a coloured terminal UI
     - Boxed banners / menus made from characters like '=' and '|'
     - A step-by-step ASCII drawing of the hangman
     - Basic input validation so the program does not crash on bad input
     - A running scoreboard so the player can play multiple rounds

   How to compile (Linux / macOS / Windows with gcc):
       gcc hangman.c -o hangman
       ./hangman        (Linux/macOS)
       hangman.exe      (Windows)

   Author: <your name here>
   ====================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* ----------------------------------------------------------------------
   On Windows, the classic terminal (cmd.exe) does not understand ANSI
   colour codes by default. Calling system("") once at program start is
   a well known trick that switches on "virtual terminal processing" so
   that colours work on Windows 10 and above too. On Linux/macOS this
   line is simply skipped.
   ---------------------------------------------------------------------- */
#ifdef _WIN32
    #include <windows.h>
    #define CLEAR_SCREEN "cls"
#else
    #define CLEAR_SCREEN "clear"
#endif

/* ----------------------------------------------------------------------
   COLOUR MACROS
   These are just short names for the ANSI escape codes so the rest of
   the code is easier to read. Instead of typing the escape sequence
   everywhere, we just write COLOR_GREEN, COLOR_RED, etc.
   ---------------------------------------------------------------------- */
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[1;31m"
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_YELLOW  "\033[1;33m"
#define COLOR_BLUE    "\033[1;34m"
#define COLOR_MAGENTA "\033[1;35m"
#define COLOR_CYAN    "\033[1;36m"
#define COLOR_BOLD    "\033[1m"

/* Maximum wrong guesses allowed before the player loses.
   This also matches the number of hangman drawing stages below (0..6). */
#define MAX_WRONG_GUESSES 6

/* Maximum length we allow for a word from our word bank. */
#define MAX_WORD_LEN 30

/* ----------------------------------------------------------------------
   WORD BANK
   Kept as simple plain arrays of strings - one array per difficulty.
   Nothing fancy here (no structs, no files) on purpose, because the
   assignment is about practicing loops, arrays and strings, not about
   building a database.
   ---------------------------------------------------------------------- */
const char *easyWords[]   = { "cat", "dog", "book", "pen", "fish", "milk", "tree", "rain" };
const char *mediumWords[] = { "computer", "keyboard", "elephant", "hospital", "notebook", "sunlight", "mountain" };
const char *hardWords[]   = { "programming", "engineering", "university", "microprocessor", "algorithm", "semiconductor" };

/* Small helper struct-like grouping so main() can pick a list easily.
   (An array of pointers + its size, nothing more.) */
typedef struct {
    const char **words;
    int count;
} WordList;

/* ----------------------------------------------------------------------
   SCOREBOARD
   Keeps track of how the player is doing across multiple rounds in the
   same session (resets when the program is closed - no file handling
   needed for this simple version).
   ---------------------------------------------------------------------- */
typedef struct {
    int wins;
    int losses;
    int roundsPlayed;
} Scoreboard;

/* ----------------------------------------------------------------------
   FUNCTION PROTOTYPES
   Declared here so main() can be placed wherever we like and so the
   file reads top-to-bottom like a table of contents.
   ---------------------------------------------------------------------- */
void clearScreen(void);
void printBanner(void);
void printMenu(void);
void printHangmanStage(int wrongGuesses);
void printDivider(char symbol, int length);
int  chooseDifficulty(void);
WordList getWordList(int difficulty);
const char *pickRandomWord(WordList list);
void playRound(Scoreboard *score);
void printScoreboard(const Scoreboard *score);
int  askYesNo(const char *question);
char getValidatedLetterGuess(const char *alreadyGuessed);

/* ======================================================================
   MAIN FUNCTION
   Controls the overall flow: show menu -> play rounds -> ask to replay.
   ====================================================================== */
int main(void) {

    /* Seed the random number generator once, using the current time,
       so we do not get the exact same "random" word every run. */
    srand((unsigned int) time(NULL));

#ifdef _WIN32
    system("");   /* enables ANSI colours on Windows terminals */
#endif

    Scoreboard score = { 0, 0, 0 };
    int playAgain = 1;

    clearScreen();
    printBanner();

    printf(COLOR_YELLOW "\nPress ENTER to start playing..." COLOR_RESET);
    getchar();

    while (playAgain) {
        playRound(&score);
        printScoreboard(&score);
        playAgain = askYesNo("Do you want to play another round?");
    }

    clearScreen();
    printf(COLOR_CYAN "\nThanks for playing HANGMAN! Here is your final scoreboard:\n" COLOR_RESET);
    printScoreboard(&score);
    printf(COLOR_MAGENTA "\nSee you next time. Goodbye!\n\n" COLOR_RESET);

    return 0;
}

/* ======================================================================
   clearScreen()
   Clears the terminal so every new screen looks fresh instead of the
   output just piling up. Uses the correct command depending on OS.
   ====================================================================== */
void clearScreen(void) {
    system(CLEAR_SCREEN);
}

/* ======================================================================
   printDivider()
   Small helper that prints a line made of a repeated character.
   Used a lot to draw boxes/banners without repeating code everywhere.
   ====================================================================== */
void printDivider(char symbol, int length) {
    printf(COLOR_BLUE);
    for (int i = 0; i < length; i++) putchar(symbol);
    printf(COLOR_RESET "\n");
}

/* ======================================================================
   printBanner()
   Prints the big title screen shown once when the program starts.
   ====================================================================== */
void printBanner(void) {
    printDivider('=', 60);
    printf(COLOR_GREEN COLOR_BOLD
        "         H A N G M A N   -   C   T E R M I N A L   E D I T I O N\n"
        COLOR_RESET);
    printDivider('=', 60);
    printf(COLOR_CYAN
        "  Guess the hidden word one letter at a time.\n"
        "  Every wrong letter costs you a body part on the gallows!\n"
        "  Wrong guesses allowed : %d\n" COLOR_RESET, MAX_WRONG_GUESSES);
    printDivider('=', 60);
}

/* ======================================================================
   printMenu()
   Prints the difficulty selection menu.
   ====================================================================== */
void printMenu(void) {
    printf("\n");
    printDivider('-', 40);
    printf(COLOR_YELLOW "        SELECT DIFFICULTY LEVEL\n" COLOR_RESET);
    printDivider('-', 40);
    printf("  1. Easy    (short, common words)\n");
    printf("  2. Medium  (everyday objects)\n");
    printf("  3. Hard    (long, technical words)\n");
    printDivider('-', 40);
    printf(COLOR_CYAN "Enter your choice (1-3): " COLOR_RESET);
}

/* ======================================================================
   chooseDifficulty()
   Asks the player to pick a difficulty and validates the input so the
   program does not misbehave if the user types letters or an out of
   range number.
   Returns 1, 2 or 3.
   ====================================================================== */
int chooseDifficulty(void) {
    int choice;
    int result;

    printMenu();
    result = scanf("%d", &choice);

    /* If scanf failed to read a number, or the number is out of range,
       we keep asking again. This loop is the "input validation" part
       every semester project is expected to have. */
    while (result != 1 || choice < 1 || choice > 3) {
        /* Clear whatever bad input is sitting in the input buffer. */
        while (getchar() != '\n');
        printf(COLOR_RED "Invalid choice! Please enter 1, 2 or 3: " COLOR_RESET);
        result = scanf("%d", &choice);
    }

    /* Consume the leftover newline character left behind by scanf,
       otherwise later getchar() calls would read it instead of the
       letter the user actually wants to type. */
    while (getchar() != '\n');

    return choice;
}

/* ======================================================================
   getWordList()
   Simply returns the correct word array (and its size) based on the
   difficulty number chosen by the player.
   ====================================================================== */
WordList getWordList(int difficulty) {
    WordList list;

    if (difficulty == 1) {
        list.words = easyWords;
        list.count = (int)(sizeof(easyWords) / sizeof(easyWords[0]));
    } else if (difficulty == 2) {
        list.words = mediumWords;
        list.count = (int)(sizeof(mediumWords) / sizeof(mediumWords[0]));
    } else {
        list.words = hardWords;
        list.count = (int)(sizeof(hardWords) / sizeof(hardWords[0]));
    }

    return list;
}

/* ======================================================================
   pickRandomWord()
   Picks one random word out of the given word list using rand().
   ====================================================================== */
const char *pickRandomWord(WordList list) {
    int index = rand() % list.count;
    return list.words[index];
}

/* ======================================================================
   printHangmanStage()
   Prints the ASCII drawing of the hangman that matches how many wrong
   guesses the player has made so far (0 = empty gallows, 6 = fully
   drawn hangman, meaning the player has lost).
   ====================================================================== */
void printHangmanStage(int wrongGuesses) {

    /* Each string in this array is one "frame" of the drawing.
       wrongGuesses is used as the index, so as it grows, the drawing
       becomes more and more complete. */
    static const char *stages[MAX_WRONG_GUESSES + 1] = {
        /* 0 wrong guesses */
        "  +---+\n"
        "  |   |\n"
        "      |\n"
        "      |\n"
        "      |\n"
        "      |\n"
        "=========\n",

        /* 1 wrong guess */
        "  +---+\n"
        "  |   |\n"
        "  O   |\n"
        "      |\n"
        "      |\n"
        "      |\n"
        "=========\n",

        /* 2 wrong guesses */
        "  +---+\n"
        "  |   |\n"
        "  O   |\n"
        "  |   |\n"
        "      |\n"
        "      |\n"
        "=========\n",

        /* 3 wrong guesses */
        "  +---+\n"
        "  |   |\n"
        "  O   |\n"
        " /|   |\n"
        "      |\n"
        "      |\n"
        "=========\n",

        /* 4 wrong guesses */
        "  +---+\n"
        "  |   |\n"
        "  O   |\n"
        " /|\\  |\n"
        "      |\n"
        "      |\n"
        "=========\n",

        /* 5 wrong guesses */
        "  +---+\n"
        "  |   |\n"
        "  O   |\n"
        " /|\\  |\n"
        " /    |\n"
        "      |\n"
        "=========\n",

        /* 6 wrong guesses - game over */
        "  +---+\n"
        "  |   |\n"
        "  O   |\n"
        " /|\\  |\n"
        " / \\  |\n"
        "      |\n"
        "=========\n"
    };

    /* Colour changes depending on how much danger the player is in.
       Green = safe, yellow = getting risky, red = about to lose. */
    if (wrongGuesses <= 1)
        printf(COLOR_GREEN "%s" COLOR_RESET, stages[wrongGuesses]);
    else if (wrongGuesses <= 4)
        printf(COLOR_YELLOW "%s" COLOR_RESET, stages[wrongGuesses]);
    else
        printf(COLOR_RED "%s" COLOR_RESET, stages[wrongGuesses]);
}

/* ======================================================================
   getValidatedLetterGuess()
   Keeps asking the user for a single letter until they give something
   that is:
     - exactly one alphabet character
     - not a letter they have already guessed before
   This is the "input validation" that keeps the game from crashing or
   behaving oddly on bad input.
   ====================================================================== */
char getValidatedLetterGuess(const char *alreadyGuessed) {
    char input[100];
    char letter;

    while (1) {
        printf(COLOR_CYAN "\nEnter a letter to guess: " COLOR_RESET);
        scanf("%99s", input);

        /* A valid guess must be exactly one character long. */
        if (strlen(input) != 1 || !isalpha((unsigned char)input[0])) {
            printf(COLOR_RED "Please enter a single alphabet letter (a-z).\n" COLOR_RESET);
            continue;
        }

        letter = tolower(input[0]);

        /* Check whether this letter was already guessed earlier. */
        if (strchr(alreadyGuessed, letter) != NULL) {
            printf(COLOR_RED "You already guessed '%c'. Try a different letter.\n" COLOR_RESET, letter);
            continue;
        }

        return letter;
    }
}

/* ======================================================================
   askYesNo()
   Small reusable helper for yes/no questions (used for "play again?").
   Accepts y/Y/n/N and keeps asking until it gets a valid answer.
   Returns 1 for yes, 0 for no.
   ====================================================================== */
int askYesNo(const char *question) {
    char answer[10];

    while (1) {
        printf(COLOR_YELLOW "\n%s (y/n): " COLOR_RESET, question);
        scanf("%9s", answer);

        if (tolower(answer[0]) == 'y') return 1;
        if (tolower(answer[0]) == 'n') return 0;

        printf(COLOR_RED "Please answer with 'y' or 'n'.\n" COLOR_RESET);
    }
}

/* ======================================================================
   printScoreboard()
   Prints a small boxed summary of wins/losses so far this session.
   ====================================================================== */
void printScoreboard(const Scoreboard *score) {
    printf("\n");
    printDivider('*', 40);
    printf(COLOR_MAGENTA "  SCOREBOARD\n" COLOR_RESET);
    printf("  Rounds played : %d\n", score->roundsPlayed);
    printf(COLOR_GREEN  "  Wins          : %d\n" COLOR_RESET, score->wins);
    printf(COLOR_RED    "  Losses        : %d\n" COLOR_RESET, score->losses);
    printDivider('*', 40);
}

/* ======================================================================
   playRound()
   This is the heart of the game. It runs ONE full round of hangman:
   picks a word, then loops asking for letters until the player either
   guesses the whole word or runs out of attempts.
   ====================================================================== */
void playRound(Scoreboard *score) {

    clearScreen();

    int difficulty = chooseDifficulty();
    WordList list = getWordList(difficulty);
    const char *secretWord = pickRandomWord(list);
    int wordLength = (int) strlen(secretWord);

    /* "display" holds what the player currently sees, e.g. "_ _ t _ _".
       It starts out as all underscores and we reveal letters as the
       player guesses correctly. */
    char display[MAX_WORD_LEN];
    for (int i = 0; i < wordLength; i++) display[i] = '_';
    display[wordLength] = '\0';

    /* Keeps a record of every letter the player has already tried,
       so we can stop them from guessing the same letter twice. */
    char guessedLetters[27] = "";
    int guessedCount = 0;

    int wrongGuesses = 0;
    int lettersRevealed = 0;

    /* ------------------------------------------------------------
       MAIN GAME LOOP
       Keeps going until the player has either revealed the full
       word (win) or used up all their wrong guesses (lose).
       ------------------------------------------------------------ */
    while (wrongGuesses < MAX_WRONG_GUESSES && lettersRevealed < wordLength) {

        clearScreen();
        printDivider('=', 50);
        printf(COLOR_BOLD "  ROUND IN PROGRESS\n" COLOR_RESET);
        printDivider('=', 50);

        printHangmanStage(wrongGuesses);

        printf("\nWord: " COLOR_BOLD "%s" COLOR_RESET "  (%d letters)\n", display, wordLength);
        printf("Wrong guesses left: %d / %d\n", MAX_WRONG_GUESSES - wrongGuesses, MAX_WRONG_GUESSES);

        if (guessedCount > 0)
            printf("Letters tried so far: %s\n", guessedLetters);

        char guess = getValidatedLetterGuess(guessedLetters);

        /* Record this letter so it cannot be guessed again. */
        guessedLetters[guessedCount++] = guess;
        guessedLetters[guessedCount] = '\0';

        /* Check the guessed letter against every letter of the secret
           word. If it matches, reveal it in the display string. */
        int found = 0;
        for (int i = 0; i < wordLength; i++) {
            if (tolower(secretWord[i]) == guess && display[i] == '_') {
                display[i] = secretWord[i];
                lettersRevealed++;
                found = 1;
            }
        }

        if (found) {
            printf(COLOR_GREEN "\nGood guess! '%c' is in the word.\n" COLOR_RESET, guess);
        } else {
            wrongGuesses++;
            printf(COLOR_RED "\nSorry, '%c' is not in the word.\n" COLOR_RESET, guess);
        }

        printf(COLOR_YELLOW "\nPress ENTER to continue..." COLOR_RESET);
        while (getchar() != '\n');   /* eat leftover newline first */
        getchar();                   /* wait for the actual ENTER press */
    }

    /* ------------------------------------------------------------
       ROUND RESULT
       ------------------------------------------------------------ */
    clearScreen();
    printHangmanStage(wrongGuesses);
    score->roundsPlayed++;

    if (lettersRevealed == wordLength) {
        printf(COLOR_GREEN COLOR_BOLD "\nCONGRATULATIONS! You guessed the word: %s\n" COLOR_RESET, secretWord);
        score->wins++;
    } else {
        printf(COLOR_RED COLOR_BOLD "\nGAME OVER! You ran out of guesses.\n" COLOR_RESET);
        printf(COLOR_RED "The word was: %s\n" COLOR_RESET, secretWord);
        score->losses++;
    }
}
