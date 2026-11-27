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


// ===== Character =====

// default constructor
Character::Character()
{
    characterName = "";
    characterRole = "";
    nationality = "";
    isCulprit = false;
    interviewed = false;
}

// culprit is decided later by the engine
Character::Character(string name, string role, string nation)
{
    characterName = name;
    characterRole = role;
    nationality = nation;
    isCulprit = false;
    interviewed = false;
}

// virtual, so the child class destructor also runs
Character::~Character()
{
}

// getters and setters
string Character::getName() const { return characterName; }
string Character::getRole() const { return characterRole; }
string Character::getNationality() const { return nationality; }
bool Character::getIsCulprit() const { return isCulprit; }

void Character::setName(string name) { characterName = name; }
void Character::setRole(string role) { characterRole = role; }
void Character::setNationality(string nation) { nationality = nation; }
void Character::setIsCulprit(bool value) { isCulprit = value; }

bool Character::isInterviewed() const { return interviewed; }
void Character::setInterviewed(bool value) { interviewed = value; }

// victim and detective can't be accused
bool Character::isSuspect() const
{
    return false;
}

// anyone can talk unless the child class has a limit
bool Character::canBeInterviewed(int credibility) const
{
    return true;
}

// detective has no clue to give, so these two do nothing
void Character::setClue(char letter, int position)
{
}

Clue Character::getClue() const
{
    Clue empty;
    empty.clueLetter = ' ';
    empty.cluePosition = 0;
    empty.clueRow = WORD_2;
    return empty;
}


// ===== Victim (business owner) =====
Victim::Victim(string name, string nation) : Character(name, "Victim", nation)
{
    clueRowChar = WORD_2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

Victim::~Victim()
{
}

// how the owner shows in the lists
void Victim::display() const
{
    cout << characterName << " (Business Owner - Victim), " << nationality;
}

// owner talks only at credibility 80 or more
bool Victim::canBeInterviewed(int credibility) const
{
    return credibility >= MIN_CREDIBILITY;
}

// letter and position for word 2
void Victim::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

// puts the letter in a Clue so it can go to the board
Clue Victim::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}


// ===== Detective (the player) =====

// racks get size 7 and 8 here
Detective::Detective() : Character("", "Detective", ""),
word1Rack(Scrabble::WORD1_SIZE), word2Rack(Scrabble::WORD2_SIZE)
{
    credibility = 0;
    turns = 0;
}

Detective::Detective(string name, int startCredibility) : Character(name, "Detective", ""),
word1Rack(Scrabble::WORD1_SIZE), word2Rack(Scrabble::WORD2_SIZE)
{
    credibility = startCredibility;
    turns = 0;
}

Detective::~Detective()
{
}

// getters
int Detective::getCredibility() const { return credibility; }
int Detective::getTurns() const { return turns; }

// credibility can't go below 0
void Detective::setCredibility(int value)
{
    if (value < 0)
        value = 0;
    credibility = value;
}

// engine counts the turns, detective just keeps the number
void Detective::setTurns(int value)
{
    turns = value;
}

// used for penalties
void Detective::reduceCredibility(int amount)
{
    setCredibility(credibility - amount);
}

// word 1 letters go in rack 1, word 2 letters in rack 2
void Detective::storeClue(const Clue& clue)
{
    if (clue.clueRow == WORD_1)
        word1Rack.addTile(clue.clueLetter, clue.cluePosition);
    else
        word2Rack.addTile(clue.clueLetter, clue.cluePosition);
}

string Detective::getRackLetters(WordRow row) const
{
    if (row == WORD_1)
        return word1Rack.getLetters();
    return word2Rack.getLetters();
}

// needed when we merge both racks
const TileRack& Detective::getRack(WordRow row) const
{
    if (row == WORD_1)
        return word1Rack;
    return word2Rack;
}

void Detective::displayRacks() const
{
    cout << "Rack (Word 1): ";
    word1Rack.displayRack();
    cout << endl;
    cout << "Rack (Word 2): ";
    word2Rack.displayRack();
    cout << endl;
}

void Detective::display() const
{
    cout << "Detective " << characterName << " | Credibility: " << credibility
        << " | Turns used: " << turns;
}


// ===== Suspect and its 3 groups =====
Suspect::Suspect(string name, string role, string nation) : Character(name, role, nation)
{
}

Suspect::~Suspect()
{
}

// all 7 suspects can be accused
bool Suspect::isSuspect() const
{
    return true;
}

// these three only pass the data up to Suspect
BusinessRelations::BusinessRelations(string name, string role, string nation)
    : Suspect(name, role, nation)
{
}

BusinessRelations::~BusinessRelations()
{
}

HouseHelp::HouseHelp(string name, string role, string nation)
    : Suspect(name, role, nation)
{
}

HouseHelp::~HouseHelp()
{
}

CloseRelations::CloseRelations(string name, string role, string nation)
    : Suspect(name, role, nation)
{
}

CloseRelations::~CloseRelations()
{
}


// ===== Partner (used for both partners) =====

// Suspect is a virtual base, so we call its constructor here
Partner::Partner(string name, string role, string nation)
    : Suspect(name, role, nation), BusinessRelations(name, role, nation)
{
    clueRowChar = WORD_2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

Partner::~Partner()
{
}

void Partner::display() const
{
    cout << characterName << " (" << characterRole << " - Business Relation), " << nationality;
}

// partners need 50 or more
bool Partner::canBeInterviewed(int credibility) const
{
    return credibility >= MIN_CREDIBILITY;
}

void Partner::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

Clue Partner::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}


// ===== PA (diamond problem) =====

// because of virtual inheritance only one Suspect part is made
PA::PA(string name, string nation)
    : Suspect(name, "PA", nation),
    BusinessRelations(name, "PA", nation),
    CloseRelations(name, "PA", nation)
{
    clueRowChar = WORD_2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

PA::~PA()
{
}

void PA::display() const
{
    cout << characterName << " (PA - Business and Close Relation), " << nationality;
}

// PA talks at 35 or more
bool PA::canBeInterviewed(int credibility) const
{
    return credibility >= MIN_CREDIBILITY;
}

void PA::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

Clue PA::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}


// ===== Cook =====
// house help can be interviewed anytime, so no credibility check
Cook::Cook(string name, string nation) : HouseHelp(name, "Cook", nation)
{
    clueRowChar = WORD_2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

Cook::~Cook()
{
}

void Cook::display() const
{
    cout << characterName << " (Cook - House Help), " << nationality;
}

void Cook::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

Clue Cook::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}


// ===== Guard =====
Guard::Guard(string name, string nation) : HouseHelp(name, "Guard", nation)
{
    clueRowChar = WORD_2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

Guard::~Guard()
{
}

void Guard::display() const
{
    cout << characterName << " (Guard - House Help), " << nationality;
}

void Guard::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

Clue Guard::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}


// ===== Servant =====
Servant::Servant(string name, string nation) : HouseHelp(name, "Servant", nation)
{
    clueRowChar = WORD_2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

Servant::~Servant()
{
}

void Servant::display() const
{
    cout << characterName << " (Servant - House Help), " << nationality;
}

void Servant::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

Clue Servant::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}


// ===== Child =====

// age goes through setAge so it stays valid
Child::Child(string name, string nation, int childAge)
    : Suspect(name, "Child", nation), CloseRelations(name, "Child", nation)
{
    clueRowChar = WORD_2;
    letterClueChar = ' ';
    boardPosChar = 0;
    age = MIN_AGE;
    setAge(childAge);
}

Child::~Child()
{
}

int Child::getAge() const
{
    return age;
}

// only 15 to 19 is allowed
void Child::setAge(int childAge)
{
    if (childAge >= MIN_AGE && childAge <= MAX_AGE)
        age = childAge;
}

void Child::display() const
{
    cout << characterName << " (Owner's Child - Close Relation, age " << age << ", panicked), "
        << nationality;
}

// child is scared, needs 75 or more
bool Child::canBeInterviewed(int credibility) const
{
    return credibility >= MIN_CREDIBILITY;
}

void Child::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

Clue Child::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}


// ===== Cottage =====

// 7 empty places, each one made with new
Cottage::Cottage()
{
    locationCount = TOTAL_LOCATIONS;
    locations = new Location*[locationCount];

    for (int i = 0; i < locationCount; i++)
    {
        locations[i] = new Location;
        locations[i]->locName = "";
        locations[i]->letterClueLoc = ' ';
        locations[i]->boardPosLoc = 0;
        locations[i]->locRow = WORD_1;
        locations[i]->locSearchFlag = false;
    }
}

// deep copy, a new Location is made for every place
Cottage::Cottage(const Cottage& other)
{
    locationCount = other.locationCount;
    locations = new Location*[locationCount];

    for (int i = 0; i < locationCount; i++)
    {
        locations[i] = new Location;
        *locations[i] = *other.locations[i];
    }
}

// delete the old places first, then deep copy
Cottage& Cottage::operator=(const Cottage& other)
{
    if (this != &other)
    {
        for (int i = 0; i < locationCount; i++)
            delete locations[i];
        delete[] locations;

        locationCount = other.locationCount;
        locations = new Location*[locationCount];

        for (int i = 0; i < locationCount; i++)
        {
            locations[i] = new Location;
            *locations[i] = *other.locations[i];
        }
    }
    return *this;
}

// deletes each location and then the array
Cottage::~Cottage()
{
    for (int i = 0; i < locationCount; i++)
        delete locations[i];
    delete[] locations;
}

// stops wrong location numbers
void Cottage::checkIndex(int index) const
{
    if (index < 0 || index >= locationCount)
        throw InvalidInputException("Location number must be from 1 to 7.");
}

// fills one place with data from the file
void Cottage::setLocation(int index, string name, char letter, int position)
{
    checkIndex(index);
    locations[index]->locName = name;
    locations[index]->letterClueLoc = letter;
    locations[index]->boardPosLoc = position;
    locations[index]->locRow = WORD_1;
    locations[index]->locSearchFlag = false;
}

// asks Y/N first. returns NEW_CLUE on the first search,
// OLD_CLUE if searched again and GO_BACK if the player says no
int Cottage::searchLocation(int index, Clue& foundClue)
{
    checkIndex(index);
    Location* place = locations[index];

    if (place->locSearchFlag)
    {
        cout << "You have already Searched the " << place->locName << "." << endl;
        if (!askYesNo("Do you want to search it again? (Y/N): "))
            return GO_BACK;

        cout << "Letter " << place->letterClueLoc << " was found here at position "
            << place->boardPosLoc << " of Word 1." << endl;
        return OLD_CLUE;
    }

    cout << "You have NOT Searched the " << place->locName << " yet." << endl;
    if (!askYesNo("Search? (Y/N): "))
        return GO_BACK;

    place->locSearchFlag = true;
    foundClue.clueLetter = place->letterClueLoc;
    foundClue.cluePosition = place->boardPosLoc;
    foundClue.clueRow = place->locRow;
    return NEW_CLUE;
}

// list of places with their status
void Cottage::displayLocations() const
{
    for (int i = 0; i < locationCount; i++)
    {
        cout << "[" << i + 1 << "] " << locations[i]->locName << " - ";
        if (locations[i]->locSearchFlag)
            cout << "Searched" << endl;
        else
            cout << "NOT Searched" << endl;
    }
}

int Cottage::getLocationCount() const
{
    return locationCount;
}

bool Cottage::isSearched(int index) const
{
    checkIndex(index);
    return locations[index]->locSearchFlag;
}


// ===== Scrabble board =====

// jagged board: row 1 gets 7 tiles, row 2 gets 8 tiles
void Scrabble::allocateBoard()
{
    board = new Tile*[TOTAL_ROWS];
    board[0] = new Tile[WORD1_SIZE];
    board[1] = new Tile[WORD2_SIZE];

    for (int r = 0; r < TOTAL_ROWS; r++)
    {
        int size = getRowSize((WordRow)r);
        for (int c = 0; c < size; c++)
        {
            board[r][c].tileLetter = ' ';
            board[r][c].filled = false;
        }
    }
}

// deletes both rows and then the row array
void Scrabble::freeBoard()
{
    for (int r = 0; r < TOTAL_ROWS; r++)
        delete[] board[r];
    delete[] board;
}

Scrabble::Scrabble()
{
    targetWord1 = "";
    targetWord2 = "";
    allocateBoard();
}

// deep copy of both rows
Scrabble::Scrabble(const Scrabble& other)
{
    targetWord1 = other.targetWord1;
    targetWord2 = other.targetWord2;
    allocateBoard();

    for (int r = 0; r < TOTAL_ROWS; r++)
    {
        int size = getRowSize((WordRow)r);
        for (int c = 0; c < size; c++)
            board[r][c] = other.board[r][c];
    }
}

// free the old board first, then deep copy
Scrabble& Scrabble::operator=(const Scrabble& other)
{
    if (this != &other)
    {
        freeBoard();
        targetWord1 = other.targetWord1;
        targetWord2 = other.targetWord2;
        allocateBoard();

        for (int r = 0; r < TOTAL_ROWS; r++)
        {
            int size = getRowSize((WordRow)r);
            for (int c = 0; c < size; c++)
                board[r][c] = other.board[r][c];
        }
    }
    return *this;
}

Scrabble::~Scrabble()
{
    freeBoard();
}

int Scrabble::getRowSize(WordRow row) const
{
    if (row == WORD_1)
        return WORD1_SIZE;
    return WORD2_SIZE;
}

// correct words from clue.txt, must be 7 and 8 letters
void Scrabble::setTargetWords(string word1, string word2)
{
    if ((int)word1.length() != WORD1_SIZE)
        throw InvalidWordException(word1);
    if ((int)word2.length() != WORD2_SIZE)
        throw InvalidWordException(word2);

    targetWord1 = word1;
    targetWord2 = word2;
}

string Scrabble::getTargetWord(WordRow row) const
{
    if (row == WORD_1)
        return targetWord1;
    return targetWord2;
}

// position starts from 1, so index = position - 1
void Scrabble::placeLetter(const Clue& clue)
{
    int size = getRowSize(clue.clueRow);
    int index = clue.cluePosition - 1;

    if (index < 0 || index >= size)
        throw InvalidPositionException("letter position must be from 1 to " + string(1, (char)('0' + size)) + ".");

    if (board[clue.clueRow][index].filled)
        throw SlotFilledException(clue.cluePosition);

    board[clue.clueRow][index].tileLetter = clue.clueLetter;
    board[clue.clueRow][index].filled = true;
}

// gives back a letter that is already placed
char Scrabble::revealLetter(WordRow row, int position) const
{
    int index = position - 1;
    if (index < 0 || index >= getRowSize(row))
        throw InvalidPositionException("this position is not on the board.");

    if (!board[row][index].filled)
        throw InvalidPositionException("no letter has been placed at this position yet.");

    return board[row][index].tileLetter;
}

// true when every slot has a letter
bool Scrabble::isRowComplete(WordRow row) const
{
    int size = getRowSize(row);
    for (int c = 0; c < size; c++)
    {
        if (!board[row][c].filled)
            return false;
    }
    return true;
}

// makes the word from a full row
string Scrabble::getFormedWord(WordRow row) const
{
    if (!isRowComplete(row))
        throw IncompleteWordException();

    string word = "";
    int size = getRowSize(row);
    for (int c = 0; c < size; c++)
        word += board[row][c].tileLetter;
    return word;
}

// prints one row
void Scrabble::displayWord(WordRow row) const
{
    int size = getRowSize(row);
    for (int c = 0; c < size; c++)
        cout << "[" << board[row][c].tileLetter << "] ";

    if (isRowComplete(row))
        cout << " COMPLETE";
}

// prints both rows of the board
void Scrabble::displayBoard() const
{
    cout << "Scrabble:" << endl;
    cout << " Word 1: ";
    displayWord(WORD_1);
    cout << endl;
    cout << " Word 2: ";
    displayWord(WORD_2);
    cout << endl;
}
