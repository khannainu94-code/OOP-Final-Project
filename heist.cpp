// heist.cpp - all the function bodies of the classes in heist.h

#include "heist.h"


// ===== exceptions (Module 7) =====

// base class, it just keeps the message
GameException::GameException(string msg)
{
    message = msg;
}

GameException::~GameException()
{
}

// main() prints this
string GameException::getMessage() const
{
    return message;
}

// each child class makes its own message
FileNotFoundException::FileNotFoundException(string fileName)
    : GameException("File Error: " + fileName + " was not found.")
{
}

FileCorruptException::FileCorruptException(string fileName, string reason)
    : GameException("File Error: " + fileName + " is corrupted (" + reason + ").")
{
}

InvalidInputException::InvalidInputException(string msg)
    : GameException("Invalid Input: " + msg)
{
}

InvalidPositionException::InvalidPositionException(string msg)
    : GameException("Invalid Position: " + msg)
{
}

// '0' + position gives the digit, positions are only 1 to 8
SlotFilledException::SlotFilledException(int position)
    : GameException("Board Error: position " + string(1, (char)('0' + position)) + " is already filled.")
{
}

RackFullException::RackFullException()
    : GameException("Rack Error: tile rack is full, no more letters can be added.")
{
}

RackEmptyException::RackEmptyException()
    : GameException("Rack Error: tile rack is empty, there is no letter to remove.")
{
}

IncompleteWordException::IncompleteWordException()
    : GameException("Word Error: word is not complete yet, collect all its letters first.")
{
}

InvalidWordException::InvalidWordException(string word)
    : GameException("Word Error: \"" + word + "\" is not a valid word.")
{
}

InvalidMoveException::InvalidMoveException(string msg)
    : GameException("Invalid Move: " + msg)
{
}


// ===== small helpers for reading the files =====

// cuts spaces (and the \r of windows files) from both ends
string trimText(string text)
{
    int start = 0;
    int end = (int)text.length() - 1;

    while (start <= end && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r'))
        start++;
    while (end >= start && (text[end] == ' ' || text[end] == '\t' || text[end] == '\r'))
        end--;

    string result = "";
    for (int i = start; i <= end; i++)
        result += text[i];
    return result;
}

// splits a line at every '|', returns how many parts it had
int splitLine(string line, string parts[], int maxParts)
{
    int total = 0;
    string current = "";

    for (int i = 0; i < (int)line.length(); i++)
    {
        if (line[i] == '|')
        {
            if (total < maxParts)
                parts[total] = trimText(current);
            total++;
            current = "";
        }
        else
        {
            current += line[i];
        }
    }

    if (total < maxParts)
        parts[total] = trimText(current);
    total++;

    return total;
}

// our own string to int, false if there is anything other than digits
bool textToInt(string text, int& number)
{
    text = trimText(text);
    if (text.length() == 0)
        return false;

    int i = 0;
    bool negative = false;
    if (text[0] == '-' || text[0] == '+')
    {
        negative = (text[0] == '-');
        i = 1;
        if (text.length() == 1)
            return false;
    }

    int value = 0;
    for (; i < (int)text.length(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
            return false;
        value = value * 10 + (text[i] - '0');
    }

    if (negative)
        value = -value;
    number = value;
    return true;
}


// keeps asking until we get Y or N
bool askYesNo(string question)
{
    string answer;
    while (true)
    {
        cout << question;
        if (!getline(cin, answer))
            throw InvalidInputException("input has ended.");
        answer = trimText(answer);

        if (answer == "Y" || answer == "y")
            return true;
        if (answer == "N" || answer == "n")
            return false;

        cout << "Please type Y or N." << endl;
    }
}


// ===== TileRack =====

// empty rack with room for cap letters
TileRack::TileRack(int cap)
{
    if (cap <= 0)
        cap = 1;
    capacity = cap;
    count = 0;
    tiles = new Tile[capacity];
    positions = new int[capacity];

    for (int i = 0; i < capacity; i++)
    {
        tiles[i].tileLetter = ' ';
        tiles[i].filled = false;
        positions[i] = 0;
    }
}

// deep copy, new arrays are made and every value is copied
TileRack::TileRack(const TileRack& other)
{
    capacity = other.capacity;
    count = other.count;
    tiles = new Tile[capacity];
    positions = new int[capacity];

    for (int i = 0; i < capacity; i++)
    {
        tiles[i] = other.tiles[i];
        positions[i] = other.positions[i];
    }
}

// free the old arrays first, then deep copy
TileRack& TileRack::operator=(const TileRack& other)
{
    if (this != &other)
    {
        delete[] tiles;
        delete[] positions;

        capacity = other.capacity;
        count = other.count;
        tiles = new Tile[capacity];
        positions = new int[capacity];

        for (int i = 0; i < capacity; i++)
        {
            tiles[i] = other.tiles[i];
            positions[i] = other.positions[i];
        }
    }
    return *this;
}

// frees both arrays
TileRack::~TileRack()
{
    delete[] tiles;
    delete[] positions;
}

// adds the letter at the end, error if the rack is full
void TileRack::addTile(char letter, int position)
{
    if (isFull())
        throw RackFullException();

    tiles[count].tileLetter = letter;
    tiles[count].filled = true;
    positions[count] = position;
    count++;
}

// takes out the last letter
char TileRack::removeLetter()
{
    if (isEmpty())
        throw RackEmptyException();

    count--;
    char letter = tiles[count].tileLetter;
    tiles[count].tileLetter = ' ';
    tiles[count].filled = false;
    positions[count] = 0;
    return letter;
}

// shows letters with positions, e.g. A(3)
void TileRack::displayRack() const
{
    if (isEmpty())
    {
        cout << "(empty)";
        return;
    }
    for (int i = 0; i < count; i++)
    {
        if (tiles[i].tileLetter == ' ')
            cout << "  ";    // gap between the two merged racks
        else
            cout << tiles[i].tileLetter << "(" << positions[i] << ") ";
    }
}

// simple getters of the rack
int TileRack::getCount() const
{
    return count;
}

int TileRack::getCapacity() const
{
    return capacity;
}

bool TileRack::isFull() const
{
    return count == capacity;
}

bool TileRack::isEmpty() const
{
    return count == 0;
}

// all letters as one string
string TileRack::getLetters() const
{
    string letters = "";
    for (int i = 0; i < count; i++)
    {
        letters += tiles[i].tileLetter;
    }
    return letters;
}
