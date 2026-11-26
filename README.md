# The Locker Heist - Modules for GitHub

Every folder is a complete copy of the project at that step. Each module adds something new to the module before it, and every module compiles and runs. Module 12 is the finished project.

| # | Folder | Pushed by |
|---|---|---|
| 1 | Module_01_Structs_and_Enums | Mirza Asad Ali |
| 2 | Module_02_Exceptions_and_Helpers | Mirza Asad Ali |
| 3 | Module_03_TileRack | Mirza Asad Ali |
| 4 | Module_04_Character_Hierarchy | Mirza Asad Ali |
| 5 | Module_05_Cottage_and_Scrabble | Zain ul Abideen |
| 6 | Module_06_GameEngine_Startup | Zain ul Abideen |
| 7 | Module_07_File_Handling_and_ScoreBoard | Zain ul Abideen |
| 8 | Module_08_DynamicArray_Template | Mirza Asad Ali |
| 9 | Module_09_Polymorphism_and_Relationships | Zain ul Abideen |
| 10 | Module_10_Operator_Overloading_and_Friends | Mirza Asad Ali |
| 11 | Module_11_Singleton_GameEngine | Zain ul Abideen |
| 12 | Module_12_Game_Menu_and_Win_Lose | Zain ul Abideen |

---

## Module 1 - Structs and Enums
Sets up the three-file structure (heist.h, heist.cpp, main.cpp). Adds the enums WordRow, GameState and MenuChoice, and the structs Tile, Clue and Location that every class uses later. main() only prints the game title for now.

Commit message: `Module 1: three-file structure, enums and structs`

## Module 2 - Exceptions and Helpers
Adds the GameException base class and its child exceptions (FileNotFound, FileCorrupt, InvalidInput, InvalidPosition, SlotFilled, RackFull, RackEmpty, IncompleteWord, InvalidWord, InvalidMove). Also adds small helper functions to trim text, split a line at '|', change text to a number and ask a Y/N question.

Commit message: `Module 2: custom exception classes and text helper functions`

## Module 3 - TileRack
Adds the TileRack class that stores the collected letters and their board positions in dynamic arrays made with new/delete. It has a copy constructor, an assignment operator and a destructor for deep copy, and throws RackFull and RackEmpty errors.

Commit message: `Module 3: TileRack with dynamic memory and deep copy`

## Module 4 - Character Hierarchy
Adds the abstract Character class with Victim, Detective and Suspect, the three suspect groups and the seven roles (Cook, Guard, Servant, Child, Partner, PA). PA inherits from two classes, so virtual inheritance is used to solve the diamond problem. Each person has its own credibility limit and a letter clue for Word 2.

Commit message: `Module 4: Character hierarchy, virtual inheritance and credibility limits`

## Module 5 - Cottage and Scrabble Board
Adds the Cottage class with its 7 locations and the jagged Scrabble board (one row of 7 tiles and one of 8), both made with new/delete and deep copy. The board can place, reveal and show letters and throws errors for a wrong position or a filled slot.

Commit message: `Module 5: Cottage and jagged Scrabble board with dynamic memory`

## Module 6 - GameEngine Startup
Adds the GameEngine that reads characters.txt, locations.txt, clue.txt, rules.txt and about.txt, and picks a random culprit. The title screen, main menu, detective name check and new game setup now work. Wrong menu input is thrown and caught in main().

Commit message: `Module 6: GameEngine startup, file reading, random culprit and main menu`

## Module 7 - File Handling and Leader/Score Board
Adds the ScoreBoard class that saves a game result in scoreBoard.txt and shows all old results in a table. Every text file now gives a File Error when it is missing or broken, and rules.txt falls back to the default rules.

Commit message: `Module 7: Leader/Score Board and file error handling`

## Module 8 - DynamicArray Template
Adds the DynamicArray<T> template, which does new/delete, deep copy and a range check by itself. TileRack, Cottage and Scrabble now use it, and their old raw new/delete code is kept as comments, as the manual asks.

Commit message: `Module 8: DynamicArray<T> template, old DMA code commented out`

## Module 9 - Polymorphism and Relationships
Uses the virtual display() through Character pointers to show every person (polymorphism). Adds the merged clue rack to the GameEngine and comments that explain composition (GameEngine and its objects), association (GameEngine and ScoreBoard) and aggregation (Cottage and Location).

Commit message: `Module 9: polymorphic display and class relationships`

## Module 10 - Operator Overloading and Friends
Adds operator== to compare tiles, operator+ to merge two racks with a space, and friend << and >> operators for Tile, Location, Character and Scrabble. GameEngine becomes a friend class of Character, and checkWord() compares a typed word letter by letter.

Commit message: `Module 10: operator overloading, friend functions and friend class`

## Module 11 - Singleton GameEngine
Makes the GameEngine a singleton: its constructor is private, copying is blocked, and the only engine is reached through getInstance(). main() now gets the engine this way and frees it with destroyInstance() at the end.

Commit message: `Module 11: GameEngine as a singleton`

## Module 12 - Game Menu, Word Forming and Win/Lose
Adds the game menu with turns: visit a location, interview a person, view the board, form a word and accuse a suspect, with -5 for a wrong step and -10 for a wrong word. The game ends with WIN or LOSE, saves the result in the score board and clears the screen. This is the complete project.

Commit message: `Module 12: game menu, word forming, win/lose conditions and README`

---

## How to push the modules to GitHub

1. One member creates the repo on GitHub named `OOP_Project_BSE_A_G#_25F-3085_25F-3038` (put your group number) and adds the other member as a collaborator (Settings > Collaborators).
2. Both members clone the same repo on their own computer and sign in with their own GitHub account.
3. For each module, in order (1 to 12), the member written in the table above:
   - pulls the latest code first: `git pull`
   - deletes the old files in the repo folder (not the hidden .git folder) and copies in all files of that module's folder
   - commits and pushes:
     ```
     git add -A
     git commit -m "Module 1: three-file structure, enums and structs"
     git push
     ```
4. After Module 12 the repo has the finished project and each member has 6 commits from their own account (the manual needs at least 4-5 each).
