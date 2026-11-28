// heist.h - declares all the structs, enums and classes of the game
// function bodies are in heist.cpp (only the template is written here)

#ifndef HEIST_H
#define HEIST_H

// without this visual studio won't allow localtime() (used for the date)
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;


// ===== enums (Module 1) =====
// enums give names to fixed values so the code is easier to read

// which row a letter goes in: word 1 is from places, word 2 from people
enum WordRow { WORD_1, WORD_2 };

// where the player is right now
enum GameState { MENU, PLAYING, WON, LOST, EXIT };

// main menu options, starts at 1 like the menu
enum MenuChoice { NEW_GAME = 1, LEADER_BOARD, ABOUT, RULES, EXIT_GAME };


// ===== structs (Module 1) =====
// a struct keeps related data together, and we can use the same struct
// in many classes again and again (code reusability)

// one box of the board or the rack
struct Tile
{
    char tileLetter;
    bool filled;
};

// carries one letter and its position from a place/person to the board
struct Clue
{
    char clueLetter;
    int cluePosition;
    WordRow clueRow;
};

// one place of the cottage and its hidden letter
struct Location
{
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;    // true after it is searched
};


// ===== exceptions (Module 7) =====
// all errors come from GameException, so one catch in main() gets all of them
class GameException
{
protected:
    string message;

public:
    GameException(string msg);
    virtual ~GameException();
    virtual string getMessage() const;
};

// file can't be opened
class FileNotFoundException : public GameException
{
public:
    FileNotFoundException(string fileName);
};

// file has wrong format or values
class FileCorruptException : public GameException
{
public:
    FileCorruptException(string fileName, string reason);
};

// player typed something wrong
class InvalidInputException : public GameException
{
public:
    InvalidInputException(string msg);
};

// position out of range
class InvalidPositionException : public GameException
{
public:
    InvalidPositionException(string msg);
};

// slot of the board already has a letter
class SlotFilledException : public GameException
{
public:
    SlotFilledException(int position);
};

// no space left in the rack
class RackFullException : public GameException
{
public:
    RackFullException();
};

// nothing to remove from the rack
class RackEmptyException : public GameException
{
public:
    RackEmptyException();
};

// row is not full yet
class IncompleteWordException : public GameException
{
public:
    IncompleteWordException();
};

// word is wrong or wrong length
class InvalidWordException : public GameException
{
public:
    InvalidWordException(string word);
};

// move not allowed (low credibility, wrong accusation)
class InvalidMoveException : public GameException
{
public:
    InvalidMoveException(string msg);
};


// ===== helpers for reading the text files =====
string trimText(string text);
int splitLine(string line, string parts[], int maxParts);
bool textToInt(string text, int& number);
bool askYesNo(string question);


// ===== TileRack (Module 5) =====
// detective's rack, keeps collected letters with their positions
class TileRack
{
private:
    Tile* tiles;    // dynamic array of tiles
    int* positions;    // board position of each tile
    int capacity;    // max letters
    int count;    // letters stored so far

public:
    TileRack(int cap = 8);
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    ~TileRack();

    void addTile(char letter, int position);
    char removeLetter();
    void displayRack() const;

    int getCount() const;
    int getCapacity() const;
    bool isFull() const;
    bool isEmpty() const;
    string getLetters() const;
};


// ===== Character hierarchy (Module 3) =====

// abstract base class of every person (Module 9)
// display() is pure virtual so we can't make a plain Character object
class Character
{
protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;
    bool interviewed;    // already talked to or not

public:
    Character();
    Character(string name, string role, string nation);
    virtual ~Character();

    // getters
    string getName() const;
    string getRole() const;
    string getNationality() const;
    bool getIsCulprit() const;

    // setters
    void setName(string name);
    void setRole(string role);
    void setNationality(string nation);
    void setIsCulprit(bool value);

    bool isInterviewed() const;
    void setInterviewed(bool value);

    // false here, Suspect returns true
    virtual bool isSuspect() const;

    // every child class must write its own
    virtual void display() const = 0;

    // each class can have its own credibility limit
    virtual bool canBeInterviewed(int credibility) const;

    // word 2 clue, detective has none
    virtual void setClue(char letter, int position);
    virtual Clue getClue() const;
};


// business owner, can be interviewed but is not a suspect
class Victim : public Character
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    static const int MIN_CREDIBILITY = 80;

    Victim(string name, string nation);
    ~Victim();

    void display() const;
    bool canBeInterviewed(int credibility) const;
    void setClue(char letter, int position);
    Clue getClue() const;
};


// the player, keeps credibility, turns and two racks
class Detective : public Character
{
private:
    int credibility;
    int turns;    // engine increases it
    TileRack word1Rack;    // 7 letters from places
    TileRack word2Rack;    // 8 letters from people

public:
    Detective();
    Detective(string name, int startCredibility);
    ~Detective();

    int getCredibility() const;
    int getTurns() const;
    void setCredibility(int value);
    void setTurns(int value);
    void reduceCredibility(int amount);

    void storeClue(const Clue& clue);
    string getRackLetters(WordRow row) const;
    const TileRack& getRack(WordRow row) const;
    void displayRacks() const;
    void display() const;
};


// parent of all 7 suspects, still abstract
class Suspect : public Character
{
public:
    Suspect(string name, string role, string nation);
    virtual ~Suspect();

    bool isSuspect() const;
};


// ----- 3 suspect groups -----
// virtual inheritance here, so PA gets only one Suspect part (diamond problem)

class BusinessRelations : virtual public Suspect
{
public:
    BusinessRelations(string name, string role, string nation);
    virtual ~BusinessRelations();
};

class HouseHelp : public Suspect
{
public:
    HouseHelp(string name, string role, string nation);
    virtual ~HouseHelp();
};

class CloseRelations : virtual public Suspect
{
public:
    CloseRelations(string name, string role, string nation);
    virtual ~CloseRelations();
};


// ----- business relations -----

// one class for both partners
class Partner : public BusinessRelations
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    static const int MIN_CREDIBILITY = 50;

    Partner(string name, string role, string nation);
    ~Partner();

    void display() const;
    bool canBeInterviewed(int credibility) const;
    void setClue(char letter, int position);
    Clue getClue() const;
};

// PA comes from both groups, this is the diamond
class PA : public BusinessRelations, public CloseRelations
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    static const int MIN_CREDIBILITY = 35;

    PA(string name, string nation);
    ~PA();

    void display() const;
    bool canBeInterviewed(int credibility) const;
    void setClue(char letter, int position);
    Clue getClue() const;
};


// ----- house help, no credibility limit -----

class Cook : public HouseHelp
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Cook(string name, string nation);
    ~Cook();

    void display() const;
    void setClue(char letter, int position);
    Clue getClue() const;
};

class Guard : public HouseHelp
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Guard(string name, string nation);
    ~Guard();

    void display() const;
    void setClue(char letter, int position);
    Clue getClue() const;
};

class Servant : public HouseHelp
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Servant(string name, string nation);
    ~Servant();

    void display() const;
    void setClue(char letter, int position);
    Clue getClue() const;
};


// ----- close relations -----

// owner's child, age 15 to 19
class Child : public CloseRelations
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;
    int age;

public:
    static const int MIN_CREDIBILITY = 75;
    static const int MIN_AGE = 15;
    static const int MAX_AGE = 19;

    Child(string name, string nation, int childAge);
    ~Child();

    int getAge() const;
    void setAge(int childAge);

    void display() const;
    bool canBeInterviewed(int credibility) const;
    void setClue(char letter, int position);
    Clue getClue() const;
};


// ===== Cottage (Module 4) =====
// holds the 7 places of the cottage
class Cottage
{
private:
    Location** locations;    // array of pointers, each one points to a new Location
    int locationCount;

    void checkIndex(int index) const;

public:
    static const int TOTAL_LOCATIONS = 7;

    // what searchLocation() returns
    static const int NEW_CLUE = 1;
    static const int OLD_CLUE = 0;
    static const int GO_BACK = -1;

    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    void setLocation(int index, string name, char letter, int position);
    int searchLocation(int index, Clue& foundClue);
    void displayLocations() const;
    int getLocationCount() const;
    bool isSearched(int index) const;
};


// ===== Scrabble (Module 4) =====
// jagged board, row 1 has 7 tiles and row 2 has 8
class Scrabble
{
private:
    Tile** board;    // board[0] = word 1 row, board[1] = word 2 row
    string targetWord1;    // from clue.txt
    string targetWord2;

    void allocateBoard();
    void freeBoard();

public:
    static const int TOTAL_ROWS = 2;
    static const int WORD1_SIZE = 7;
    static const int WORD2_SIZE = 8;

    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    ~Scrabble();

    int getRowSize(WordRow row) const;
    void setTargetWords(string word1, string word2);
    string getTargetWord(WordRow row) const;

    void placeLetter(const Clue& clue);
    char revealLetter(WordRow row, int position) const;
    bool isRowComplete(WordRow row) const;
    string getFormedWord(WordRow row) const;

    void displayWord(WordRow row) const;
    void displayBoard() const;
};


<<<<<<< HEAD
=======
// ===== Leader/Score Board (Module 6) =====
// saves each game in scoreBoard.txt and shows the old ones
// line format: Detective|Result|Credibility|Turns_Left|Culprit|Date
class ScoreBoard
{
private:
    string fileName;

    void printField(string text, int width) const;

public:
    ScoreBoard(string file = "scoreBoard.txt");

    void addScore(string detectiveName, string result, int credibility,
        int turnsLeft, string culprit);
    void displayScores() const;
    string getTodayDate() const;
};


>>>>>>> 11e3be0 (Module 7 :update heist.cpp ,heist.h,main.cpp)
// ===== GameEngine (Module 2) =====
// runs the whole game
class GameEngine
{
private:
    Detective detective;
    Cottage cottage;
    Scrabble scrabble;

<<<<<<< HEAD
=======
    ScoreBoard* scoreBoard;    // made in main()

>>>>>>> 11e3be0 (Module 7 :update heist.cpp ,heist.h,main.cpp)
    Character** people;    // victim + 7 suspects
    int peopleCount;

    // rules from rules.txt
    int maxTurns;
    int startingCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;
    string winCondition;
    string loseCondition;

    GameState state;
    int culpritColumn;    // 0 to 6, column of the culprit in the files
    string culpritRole;

    // defaults if rules.txt has a problem
    static const int TOTAL_PEOPLE = 8;
    static const int TOTAL_PROFILES = 7;
    static const int DEFAULT_MAX_TURNS = 25;
    static const int DEFAULT_CREDIBILITY = 100;
    static const int DEFAULT_WRONG_TURN = 5;
    static const int DEFAULT_WRONG_WORD = 10;

    // startup and loading files
    void showTitle() const;
    void showAbout() const;
    void showRules() const;
    void setDefaultRules();
    void readRulesFile();
    void loadRules();
    void pickCulprit();
    Character* createCharacter(string name, string role, string nation);
    void loadCharacters();
    void loadLocations();
    void loadClueWords();
    void setupGameData();
    void deletePeople();

    // new game
    string askDetectiveName();
    void startNewGame();
    void showGameStatus() const;
    MenuChoice showMainMenu();


public:
    GameEngine();
    ~GameEngine();

<<<<<<< HEAD
=======
    void setScoreBoard(ScoreBoard* board);
>>>>>>> 11e3be0 (Module 7 :update heist.cpp ,heist.h,main.cpp)
    void startUp();
    void run();
};

#endif