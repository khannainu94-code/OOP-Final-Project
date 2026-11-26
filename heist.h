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


#endif
