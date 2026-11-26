// heist.h - declares all the structs, enums and classes of the game
// function bodies are in heist.cpp (only the template is written here)

#ifndef HEIST_H
#define HEIST_H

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


#endif
