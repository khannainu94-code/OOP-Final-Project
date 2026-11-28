# The Locker Heist

A single-player, console-based detective mystery game in C++, built with Object-Oriented Programming
for the CL1004 Object Oriented Programming semester project (BS-SE 3A, Fall 2026, FAST-NUCES Faisalabad-Chiniot Campus).

## Team Members

| Name | Roll Number |
|---|---|
| Mirza Asad Ali | 25F-3085 |
| Zain | 25F-XXXX |

## Files

| File | Purpose |
|---|---|
| `heist.h` | Declares all structs, enums, exception classes, the `DynamicArray<T>` template and all classes |
| `heist.cpp` | Defines all functions declared in `heist.h` |
| `main.cpp` | Driver file: gets the single `GameEngine`, connects the `ScoreBoard`, runs the game, catches all exceptions |
| `characters.txt` | Victim and 7 suspects with their Word 2 letter for every culprit profile |
| `locations.txt` | 7 locations with their Word 1 letter for every culprit profile |
| `clue.txt` | Word 1 and Word 2 of every culprit role |
| `rules.txt` | Max turns, starting credibility, penalties, win/lose conditions |
| `scoreBoard.txt` | Leader/Score Board, a new line is appended after every game |
| `about.txt` | Development team and game details |

## Build and Run (Visual Studio Community 2026)

1. Install the **Desktop development with C++** workload in the Visual Studio Installer.
2. Create a new **Empty Project (C++)**.
3. Copy all `.h`, `.cpp` and `.txt` files into the project folder (the folder that has the `.vcxproj` file).
4. In Solution Explorer add `heist.h` to **Header Files** and `heist.cpp`, `main.cpp` to **Source Files**.
5. Press **Ctrl + F5** to build and run.

The `.txt` files must stay in the same folder as the `.cpp` files, because Visual Studio runs the program from there.

## How to Play

1. Select **[1] New Game** and enter a name without spaces (use `_` or `.`).
2. Each turn choose from the Game Menu:
   - **[1] Visit a Location**: gives one letter and position of Word 1 (7 letters).
   - **[2] Interview a Person**: gives one letter and position of Word 2 (8 letters).
     Victim needs credibility 80+, Child 75+, Partners 50+, PA 35+, House Help any time.
   - **[3] View Scrabble Board**: free, does not use a turn.
   - **[4] Form a Word**: type a word once its row is full. Wrong word = -10 credibility.
   - **[5] Accuse a Suspect**: accusing the correct culprit wins the game.
   - **[6] Quit**
3. The game is lost when credibility becomes 0 or all 25 turns are used.

## OOP Concepts Used

- 3-file structure, structs, enums
- Inheritance (single, multiple, multi-level) and virtual inheritance for the PA diamond problem
- Abstract class `Character` with pure virtual `display()` and runtime polymorphism
- Dynamic memory, deep copy (copy constructor and assignment operator), virtual destructors
- Generic template `DynamicArray<T>` (old raw DMA logic is kept as comments)
- File handling for all text files
- Custom exception hierarchy derived from `GameException`, caught in `main()`
- Operator overloading (`==`, `+`, `<<`, `>>`), friend functions and friend class
- Composition, aggregation, association
- Singleton `GameEngine`

## Deviations from the Manual (with justification)

1. **characters.txt has 8 lines** (Victim + 7 suspects) instead of 7, because the Victim also gives a Word 2 letter. This matches the sample text file given with the manual. The culprit is still selected only from the 7 suspects.
2. **Clue struct member is named `clueRow`** (Module 1 name). Module 5 calls it `row`; one name was needed for both.
3. **`bool interviewed` was added to `Character`**, because Module 13 needs to show the interview status of each person (same idea as `locSearchFlag` in `Location`).
4. **Wrong steps (-5 credibility)** are: a wrong or non-number choice in the game menus, interviewing a person whose credibility condition is not met, trying to form a word before a row is full, and accusing the wrong suspect. A wrong accusation does not end the game, because the manual's lose condition is only zero credibility or exhausted turns.
5. **Re-entering a wrong word** uses a new turn each time, so the detective re-enters "till turns/credibility ends" as the manual says.
6. **Quitting** a running game is saved as LOSE in the score board.
7. **Score board file is named `scoreBoard.txt`**, because a file name cannot contain `/` (`leader/scoreBoard.txt`).
8. **Menus use plain `=` and `-` lines** instead of box characters, because box characters do not display correctly in every Windows console.
9. **Owner's Child age is set to 17** (inside the required 15-19 range), as the text files do not have an age column.
10. **`#define _CRT_SECURE_NO_WARNINGS`** is used in `heist.h`, because Visual Studio does not allow `localtime()` (needed for the date in the score board) without it.
11. **Cottage and Location**: Module 4 says Cottage deletes its locations, and Module 10 calls this relation aggregation. The code follows Module 4 (Cottage holds the array) and the class diagram shows aggregation as Module 10 asks.

## Known Limitations

1. The game runs only in the console; screen clearing uses the Windows `cls` command.
2. Detective, character and location names cannot contain spaces.
3. Once a row is full, the letters already appear in the correct order on the board, so forming the word is easy.
4. A game cannot be saved and continued later; only finished results are stored.
5. Characters, locations and words can only be changed by editing the text files.
