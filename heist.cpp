// heist.cpp - all the function bodies of the classes in heist.h

#include "heist.h"

// same order as the letter columns in characters.txt and locations.txt
const string PROFILE_ROLES[7] = { "Cook", "Guard", "Servant", "Partner 1", "Partner 2", "PA", "Child" };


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


// ===== operators of Tile and Location (Module 11) =====

// two tiles are same if their letters are same
bool operator==(const Tile& first, const Tile& second)
{
    return first.tileLetter == second.tileLetter;
}

// prints a tile like [A]
ostream& operator<<(ostream& out, const Tile& tile)
{
    out << "[" << tile.tileLetter << "]";
    return out;
}

// reads one letter into the tile
istream& operator>>(istream& in, Tile& tile)
{
    in >> tile.tileLetter;
    tile.filled = true;
    return in;
}

// place name with searched / not searched
ostream& operator<<(ostream& out, const Location& loc)
{
    out << loc.locName << " - ";
    if (loc.locSearchFlag)
        out << "Searched";
    else
        out << "NOT Searched";
    return out;
}

// name, letter and position (name without spaces)
istream& operator>>(istream& in, Location& loc)
{
    in >> loc.locName >> loc.letterClueLoc >> loc.boardPosLoc;
    loc.locRow = WORD_1;
    loc.locSearchFlag = false;
    return in;
}


// ===== TileRack =====

// old version with raw new/delete, kept as comment (Module 8 says don't delete it)
/*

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

TileRack::~TileRack()
{
    delete[] tiles;
    delete[] positions;
}
*/


// new version with DynamicArray (Module 8)

// empty rack with room for cap letters
TileRack::TileRack(int cap) : tiles(cap > 0 ? cap : 1), positions(cap > 0 ? cap : 1)
{
    capacity = tiles.getSize();
    count = 0;

    for (int i = 0; i < capacity; i++)
    {
        tiles[i].tileLetter = ' ';
        tiles[i].filled = false;
        positions[i] = 0;
    }
}

// deep copy, DynamicArray copies its own data
TileRack::TileRack(const TileRack& other) : tiles(other.tiles), positions(other.positions)
{
    capacity = other.capacity;
    count = other.count;
}

// same deep copy for assignment
TileRack& TileRack::operator=(const TileRack& other)
{
    if (this != &other)
    {
        tiles = other.tiles;
        positions = other.positions;
        capacity = other.capacity;
        count = other.count;
    }
    return *this;
}

// DynamicArray frees the memory by itself
TileRack::~TileRack()
{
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


// joins two racks into one with a space in the middle (Module 11)
// e.g. LOOTERS + HERITAGE -> LOOTERS HERITAGE
TileRack TileRack::operator+(const TileRack& other) const
{
    TileRack merged(count + 1 + other.count);

    for (int i = 0; i < count; i++)
        merged.addTile(tiles[i].tileLetter, positions[i]);

    merged.addTile(' ', 0);    // the space

    for (int i = 0; i < other.count; i++)
        merged.addTile(other.tiles[i].tileLetter, other.positions[i]);

    return merged;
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


// calls display() of the real object, this is the polymorphism part (Module 9)
ostream& operator<<(ostream& out, const Character& person)
{
    person.display();
    return out;
}

// reads name and nationality
istream& operator>>(istream& in, Character& person)
{
    in >> person.characterName >> person.nationality;
    return in;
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

// old version with an array of pointers (before Module 8)
/*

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

Cottage::~Cottage()
{
    for (int i = 0; i < locationCount; i++)
        delete locations[i];
    delete[] locations;
}
*/


// new version with DynamicArray<Location>

// 7 empty places, real data comes from locations.txt
Cottage::Cottage() : locations(TOTAL_LOCATIONS)
{
    locationCount = TOTAL_LOCATIONS;

    for (int i = 0; i < locationCount; i++)
    {
        locations[i].locName = "";
        locations[i].letterClueLoc = ' ';
        locations[i].boardPosLoc = 0;
        locations[i].locRow = WORD_1;
        locations[i].locSearchFlag = false;
    }
}

// deep copy through DynamicArray
Cottage::Cottage(const Cottage& other) : locations(other.locations)
{
    locationCount = other.locationCount;
}

// assignment, also a deep copy
Cottage& Cottage::operator=(const Cottage& other)
{
    if (this != &other)
    {
        locations = other.locations;
        locationCount = other.locationCount;
    }
    return *this;
}

// nothing to free by hand now
Cottage::~Cottage()
{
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
    locations[index].locName = name;
    locations[index].letterClueLoc = letter;
    locations[index].boardPosLoc = position;
    locations[index].locRow = WORD_1;
    locations[index].locSearchFlag = false;
}

// asks Y/N first. returns NEW_CLUE on the first search,
// OLD_CLUE if searched again and GO_BACK if the player says no
int Cottage::searchLocation(int index, Clue& foundClue)
{
    checkIndex(index);
    Location& place = locations[index];

    if (place.locSearchFlag)
    {
        cout << "You have already Searched the " << place.locName << "." << endl;
        if (!askYesNo("Do you want to search it again? (Y/N): "))
            return GO_BACK;

        cout << "Letter " << place.letterClueLoc << " was found here at position "
            << place.boardPosLoc << " of Word 1." << endl;
        return OLD_CLUE;
    }

    cout << "You have NOT Searched the " << place.locName << " yet." << endl;
    if (!askYesNo("Search? (Y/N): "))
        return GO_BACK;

    place.locSearchFlag = true;
    foundClue.clueLetter = place.letterClueLoc;
    foundClue.cluePosition = place.boardPosLoc;
    foundClue.clueRow = place.locRow;
    return NEW_CLUE;
}

// list of places with their status
void Cottage::displayLocations() const
{
    for (int i = 0; i < locationCount; i++)
    {
        cout << "[" << i + 1 << "] " << locations[i] << endl;
    }
}

int Cottage::getLocationCount() const
{
    return locationCount;
}

bool Cottage::isSearched(int index) const
{
    checkIndex(index);
    return locations[index].locSearchFlag;
}


// ===== Scrabble board =====

// old jagged array with new/delete (before Module 8)
/*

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
*/


// new version with DynamicArray, row 1 = 7 tiles, row 2 = 8 tiles
void Scrabble::makeEmptyBoard()
{
    board = DynamicArray< DynamicArray<Tile> >(TOTAL_ROWS);
    board[WORD_1] = DynamicArray<Tile>(WORD1_SIZE);
    board[WORD_2] = DynamicArray<Tile>(WORD2_SIZE);

    for (int r = 0; r < TOTAL_ROWS; r++)
    {
        for (int c = 0; c < board[r].getSize(); c++)
        {
            board[r][c].tileLetter = ' ';
            board[r][c].filled = false;
        }
    }
}

Scrabble::Scrabble()
{
    targetWord1 = "";
    targetWord2 = "";
    makeEmptyBoard();
}

// deep copy of both rows
Scrabble::Scrabble(const Scrabble& other) : board(other.board)
{
    targetWord1 = other.targetWord1;
    targetWord2 = other.targetWord2;
}

Scrabble& Scrabble::operator=(const Scrabble& other)
{
    if (this != &other)
    {
        board = other.board;
        targetWord1 = other.targetWord1;
        targetWord2 = other.targetWord2;
    }
    return *this;
}

// DynamicArray cleans up
Scrabble::~Scrabble()
{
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
        cout << board[row][c] << " ";

    if (isRowComplete(row))
        cout << " COMPLETE";
}

void Scrabble::displayBoard() const
{
    cout << *this;
}

// checks the typed word letter by letter using Tile ==
// small letters are changed to capital first
bool Scrabble::checkWord(WordRow row, string typedWord) const
{
    if (!isRowComplete(row))
        throw IncompleteWordException();

    string target = getTargetWord(row);
    if (typedWord.length() != target.length())
        return false;

    for (int i = 0; i < (int)target.length(); i++)
    {
        Tile typedTile;
        Tile targetTile;
        typedTile.tileLetter = typedWord[i];
        if (typedTile.tileLetter >= 'a' && typedTile.tileLetter <= 'z')
            typedTile.tileLetter = typedTile.tileLetter - 'a' + 'A';
        typedTile.filled = true;
        targetTile.tileLetter = target[i];
        targetTile.filled = true;

        if (!(typedTile == targetTile))
            return false;
    }
    return true;
}

// prints both rows of the board
ostream& operator<<(ostream& out, const Scrabble& board)
{
    out << "Scrabble:" << endl;
    for (int r = 0; r < Scrabble::TOTAL_ROWS; r++)
    {
        out << " Word " << r + 1 << ": ";
        for (int c = 0; c < board.board[r].getSize(); c++)
            out << board.board[r][c] << " ";

        if (board.isRowComplete((WordRow)r))
            out << " COMPLETE";
        out << endl;
    }
    return out;
}

// reads the two target words
istream& operator>>(istream& in, Scrabble& board)
{
    string word1, word2;
    in >> word1 >> word2;
    board.setTargetWords(word1, word2);
    return in;
}


// ===== Leader/Score Board (Module 6) =====
ScoreBoard::ScoreBoard(string file)
{
    fileName = file;
}

// adds spaces after the text so the columns line up
void ScoreBoard::printField(string text, int width) const
{
    cout << text;
    for (int i = (int)text.length(); i < width; i++)
        cout << " ";
}

// date like 22-11-26
string ScoreBoard::getTodayDate() const
{
    time_t now = time(0);
    tm* today = localtime(&now);

    int day = today->tm_mday;
    int month = today->tm_mon + 1;
    int year = today->tm_year % 100;

    string date = "";
    date += (char)('0' + day / 10);
    date += (char)('0' + day % 10);
    date += '-';
    date += (char)('0' + month / 10);
    date += (char)('0' + month % 10);
    date += '-';
    date += (char)('0' + year / 10);
    date += (char)('0' + year % 10);
    return date;
}

// adds one line at the end, writes the heading too if the file is new
void ScoreBoard::addScore(string detectiveName, string result, int credibility,
    int turnsLeft, string culprit)
{
    bool fileExists = false;
    ifstream check(fileName.c_str());
    if (check)
        fileExists = true;
    check.close();

    ofstream file(fileName.c_str(), ios::app);
    if (!file)
        throw FileNotFoundException(fileName);

    if (!fileExists)
        file << "Detective|Result|Credibility|Turns_Left|Culprit|Date" << endl;

    file << detectiveName << "|" << result << "|" << credibility << "|";
    if (turnsLeft < 10)
        file << "0";    // so 5 becomes 05
    file << turnsLeft << "|" << culprit << "|" << getTodayDate() << endl;
    file.close();
}

// all old games in a table
void ScoreBoard::displayScores() const
{
    ifstream file(fileName.c_str());
    if (!file)
        throw FileNotFoundException(fileName);

    string line;
    getline(file, line);    // skip the heading

    cout << "------------------------ LEADER/SCORE BOARD ------------------------" << endl;
    printField("Detective", 18);
    printField("Result", 8);
    printField("Credibility", 13);
    printField("Turns_Left", 12);
    printField("Culprit", 12);
    cout << "Date" << endl;
    cout << "--------------------------------------------------------------------" << endl;

    int games = 0;
    while (getline(file, line))
    {
        if (trimText(line).length() == 0)
            continue;

        string parts[6];
        if (splitLine(line, parts, 6) != 6)
        {
            file.close();
            throw FileCorruptException(fileName, "each line needs 6 columns");
        }

        printField(parts[0], 18);
        printField(parts[1], 8);
        printField(parts[2], 13);
        printField(parts[3], 12);
        printField(parts[4], 12);
        cout << parts[5] << endl;
        games++;
    }
    file.close();

    if (games == 0)
        cout << "No games have been played yet." << endl;
    cout << "--------------------------------------------------------------------" << endl;
}


// ===== GameEngine =====

// singleton (Module 12), no engine at the start
GameEngine* GameEngine::instance = NULL;

// engine is made only the first time
GameEngine* GameEngine::getInstance()
{
    if (instance == NULL)
        instance = new GameEngine();
    return instance;
}

// called at the end of main
void GameEngine::destroyInstance()
{
    delete instance;
    instance = NULL;
}

// clueRack gets its real size when the racks are merged
GameEngine::GameEngine() : clueRack(1)
{
    people = NULL;
    peopleCount = 0;
    state = MENU;
    culpritColumn = 0;
    culpritRole = "";
    scoreBoard = NULL;
    setDefaultRules();
}

// association, the engine only keeps the pointer
void GameEngine::setScoreBoard(ScoreBoard* board)
{
    scoreBoard = board;
}

GameEngine::~GameEngine()
{
    deletePeople();
}

// deletes every person and then the array
void GameEngine::deletePeople()
{
    if (people != NULL)
    {
        for (int i = 0; i < peopleCount; i++)
            delete people[i];
        delete[] people;
    }
    people = NULL;
    peopleCount = 0;
}


// title and short story at startup
void GameEngine::showTitle() const
{
    cout << "==================================================" << endl;
    cout << "                 THE LOCKER HEIST" << endl;
    cout << "==================================================" << endl;
    cout << "A locker hidden behind a bookshelf in the Study Room" << endl;
    cout << "of a wealthy business owner's cottage was robbed" << endl;
    cout << "during a party. Eight people were present and one" << endl;
    cout << "of the seven suspects is the culprit. You are the" << endl;
    cout << "detective hired by the PA to find out who did it." << endl;
    cout << "==================================================" << endl << endl;
}

// prints about.txt
void GameEngine::showAbout() const
{
    ifstream file("about.txt");
    if (!file)
        throw FileNotFoundException("about.txt");

    string line;
    while (getline(file, line))
        cout << line << endl;
    file.close();
}

// rules that were loaded from rules.txt
void GameEngine::showRules() const
{
    cout << "------------------ RULES ------------------" << endl;
    cout << "Max Turns            : " << maxTurns << endl;
    cout << "Starting Credibility : " << startingCredibility << endl;
    cout << "Every Wrong Turn     : -" << wrongTurnPenalty << endl;
    cout << "Every Wrong Word     : -" << wrongWordPenalty << endl;
    cout << "Win Condition        : " << winCondition << endl;
    cout << "Lose Condition       : " << loseCondition << endl;
    cout << "-------------------------------------------" << endl;
}

// used when rules.txt is missing or broken
void GameEngine::setDefaultRules()
{
    maxTurns = DEFAULT_MAX_TURNS;
    startingCredibility = DEFAULT_CREDIBILITY;
    wrongTurnPenalty = DEFAULT_WRONG_TURN;
    wrongWordPenalty = DEFAULT_WRONG_WORD;
    winCondition = "Accuse_Correct_Culprit";
    loseCondition = "Credibility_Zero_Or_Turns_Exhausted";
}

// reads Key=Value lines, throws if anything is wrong
void GameEngine::readRulesFile()
{
    ifstream file("rules.txt");
    if (!file)
        throw FileNotFoundException("rules.txt");

    int foundKeys = 0;
    bool corrupt = false;
    string line;

    while (getline(file, line))
    {
        line = trimText(line);
        if (line.length() == 0)
            continue;

        // break the line into key and value at '='
        string key = "", value = "";
        bool afterEqual = false;
        for (int i = 0; i < (int)line.length(); i++)
        {
            if (line[i] == '=' && !afterEqual)
                afterEqual = true;
            else if (afterEqual)
                value += line[i];
            else
                key += line[i];
        }
        key = trimText(key);
        value = trimText(value);

        if (!afterEqual)
        {
            corrupt = true;
            break;
        }

        int number = 0;
        if (key == "Max_Turns")
        {
            if (!textToInt(value, number) || number <= 0) { corrupt = true; break; }
            maxTurns = number;
            foundKeys++;
        }
        else if (key == "Starting_Credibility")
        {
            if (!textToInt(value, number) || number <= 0) { corrupt = true; break; }
            startingCredibility = number;
            foundKeys++;
        }
        else if (key == "Every_Wrong_Turn")
        {
            if (!textToInt(value, number)) { corrupt = true; break; }
            wrongTurnPenalty = (number < 0) ? -number : number;
            foundKeys++;
        }
        else if (key == "Every_Wrong_Word")
        {
            if (!textToInt(value, number)) { corrupt = true; break; }
            wrongWordPenalty = (number < 0) ? -number : number;
            foundKeys++;
        }
        else if (key == "Win_Condition")
        {
            winCondition = value;
            foundKeys++;
        }
        else if (key == "Lose_Condition")
        {
            loseCondition = value;
            foundKeys++;
        }
    }
    file.close();

    if (corrupt || foundKeys < 6)
        throw FileCorruptException("rules.txt", "all 6 rules with correct values are needed");
}

// Module 2 wants default rules if the file has a problem, so we catch it here
void GameEngine::loadRules()
{
    try
    {
        readRulesFile();
    }
    catch (GameException& e)
    {
        cout << e.getMessage() << endl;
        cout << "Default rules are used." << endl;
        setDefaultRules();
    }
}


// random culprit out of the 7 profiles
void GameEngine::pickCulprit()
{
    culpritColumn = rand() % TOTAL_PROFILES;
    culpritRole = PROFILE_ROLES[culpritColumn];
}

// makes the right object from the role name
Character* GameEngine::createCharacter(string name, string role, string nation)
{
    if (role == "Victim")
        return new Victim(name, nation);
    if (role == "Cook")
        return new Cook(name, nation);
    if (role == "Guard")
        return new Guard(name, nation);
    if (role == "Servant")
        return new Servant(name, nation);
    if (role == "Partner 1" || role == "Partner 2")
        return new Partner(name, role, nation);
    if (role == "PA")
        return new PA(name, nation);
    if (role == "Child")
        return new Child(name, nation, 17);

    throw FileCorruptException("characters.txt", "unknown role " + role);
}

// reads characters.txt, each person gets the letter from the culprit's column
void GameEngine::loadCharacters()
{
    ifstream file("characters.txt");
    if (!file)
        throw FileNotFoundException("characters.txt");

    deletePeople();
    people = new Character * [TOTAL_PEOPLE];
    for (int i = 0; i < TOTAL_PEOPLE; i++)
        people[i] = NULL;

    string line;
    getline(file, line);    // skip the heading

    bool culpritFound = false;
    while (getline(file, line))
    {
        if (trimText(line).length() == 0)
            continue;

        if (peopleCount == TOTAL_PEOPLE)
        {
            file.close();
            throw FileCorruptException("characters.txt", "more than 8 people");
        }

        string parts[12];
        int position = 0;
        if (splitLine(line, parts, 12) != 12 || !textToInt(parts[3], position)
            || position < 1 || position > Scrabble::WORD2_SIZE
            || parts[4 + culpritColumn].length() != 1)
        {
            file.close();
            throw FileCorruptException("characters.txt", "wrong line format");
        }

        people[peopleCount] = createCharacter(parts[0], parts[1], parts[2]);
        people[peopleCount]->setClue(parts[4 + culpritColumn][0], position);

        // isCulprit is 0 in the file, we set it here
        if (parts[1] == culpritRole)
        {
            people[peopleCount]->isCulprit = true;    // friend class access
            culpritFound = true;
        }
        peopleCount++;
    }
    file.close();

    if (peopleCount != TOTAL_PEOPLE || !culpritFound)
        throw FileCorruptException("characters.txt", "8 people with all roles are needed");
}

// same idea for locations.txt
void GameEngine::loadLocations()
{
    ifstream file("locations.txt");
    if (!file)
        throw FileNotFoundException("locations.txt");

    string line;
    getline(file, line);    // skip the heading

    int index = 0;
    while (getline(file, line))
    {
        if (trimText(line).length() == 0)
            continue;

        if (index == Cottage::TOTAL_LOCATIONS)
        {
            file.close();
            throw FileCorruptException("locations.txt", "more than 7 locations");
        }

        string parts[9];
        int position = 0;
        if (splitLine(line, parts, 9) != 9 || !textToInt(parts[1], position)
            || position < 1 || position > Scrabble::WORD1_SIZE
            || parts[2 + culpritColumn].length() != 1)
        {
            file.close();
            throw FileCorruptException("locations.txt", "wrong line format");
        }

        cottage.setLocation(index, parts[0], parts[2 + culpritColumn][0], position);
        index++;
    }
    file.close();

    if (index != Cottage::TOTAL_LOCATIONS)
        throw FileCorruptException("locations.txt", "exactly 7 locations are needed");
}

// finds the culprit's line in clue.txt
void GameEngine::loadClueWords()
{
    ifstream file("clue.txt");
    if (!file)
        throw FileNotFoundException("clue.txt");

    string line;
    getline(file, line);    // skip the heading

    bool found = false;
    while (getline(file, line))
    {
        string parts[3];
        if (trimText(line).length() == 0)
            continue;

        if (splitLine(line, parts, 3) != 3)
        {
            file.close();
            throw FileCorruptException("clue.txt", "wrong line format");
        }

        if (parts[0] == culpritRole)
        {
            if ((int)parts[1].length() != Scrabble::WORD1_SIZE || (int)parts[2].length() != Scrabble::WORD2_SIZE)
            {
                file.close();
                throw FileCorruptException("clue.txt", "Word_1 needs 7 letters and Word_2 needs 8 letters");
            }
            scrabble.setTargetWords(parts[1], parts[2]);
            found = true;
            break;
        }
    }
    file.close();

    if (!found)
        throw FileCorruptException("clue.txt", "no words for the role " + culpritRole);
}

// pick the culprit, then load everything for it
void GameEngine::setupGameData()
{
    pickCulprit();
    loadCharacters();
    loadLocations();
    loadClueWords();
}


// no empty name and no spaces
string GameEngine::askDetectiveName()
{
    string name;
    while (true)
    {
        cout << "Enter detective name (use _ or . instead of space): ";
        if (!getline(cin, name))
            throw InvalidInputException("input has ended.");

        if (name.length() == 0)
        {
            cout << "Name cannot be empty." << endl;
            continue;
        }

        bool hasSpace = false;
        for (int i = 0; i < (int)name.length(); i++)
        {
            if (name[i] == ' ')
                hasSpace = true;
        }

        if (hasSpace)
        {
            cout << "Name cannot have spaces. Use _ or . instead, like Agent_007." << endl;
            continue;
        }
        return name;
    }
}

// fresh detective, cottage, board and culprit
void GameEngine::startNewGame()
{
    cout << endl << "============== THE LOCKER HEIST - NEW GAME ==============" << endl;
    string name = askDetectiveName();

    loadRules();
    showRules();

    detective = Detective(name, startingCredibility);
    cottage = Cottage();
    scrabble = Scrabble();
    clueRack = TileRack(1);
    setupGameData();

    cout << "A culprit has been secretly chosen. The game begins!" << endl;
    cout << "=========================================================" << endl;
    showGameStatus();

    // the game menu (visit, interview, accuse ...) is added in a later module
    cout << endl << "(Game menu is not added yet, going back to the main menu.)" << endl << endl;
}

void GameEngine::showGameStatus() const
{
    cout << "Credibility: " << detective.getCredibility()
        << " | Turns used: " << detective.getTurns() << " / " << maxTurns << endl;
    detective.displayRacks();
    scrabble.displayBoard();
}

// display() of each real class runs here (polymorphism)
void GameEngine::displayPeople() const
{
    for (int i = 0; i < peopleCount; i++)
        cout << "[" << i + 1 << "] " << *people[i] << endl;
}

// operator+ on both racks
void GameEngine::mergeRacks()
{
    clueRack = detective.getRack(WORD_1) + detective.getRack(WORD_2);
}

// wrong input throws, main() catches it
MenuChoice GameEngine::showMainMenu()
{
    int choice = 0;

    cout << "------------- THE LOCKER HEIST - MAIN MENU -------------" << endl;
    cout << "  [1] New Game" << endl;
    cout << "  [2] View Leader/Score Board" << endl;
    cout << "  [3] About" << endl;
    cout << "  [4] Rules" << endl;
    cout << "  [5] Exit" << endl;
    cout << "--------------------------------------------------------" << endl;
    cout << "Choice: ";
    cin >> choice;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        throw InvalidInputException("please enter a number, not a letter.");
    }
    cin.ignore(1000, '\n');

    if (choice < NEW_GAME || choice > EXIT_GAME)
        throw InvalidInputException("please enter a number from 1 to 5.");

    return (MenuChoice)choice;
}

// runs once when the program starts
void GameEngine::startUp()
{
    showTitle();
    loadRules();
    setupGameData();
    state = MENU;
}


// main loop of the main menu
// if something throws, main() catches it and calls run() again
void GameEngine::run()
{
    while (state != EXIT)
    {
        MenuChoice choice = showMainMenu();

        switch (choice)
        {
        case NEW_GAME:
            startNewGame();
            break;
        case LEADER_BOARD:
            if (scoreBoard == NULL)
                throw GameException("Score board is not connected to the game engine.");
            scoreBoard->displayScores();
            cout << endl;
            break;
        case ABOUT:
            showAbout();
            cout << endl;
            break;
        case RULES:
            showRules();
            cout << endl;
            break;
        case EXIT_GAME:
            cout << "Goodbye, Detective!" << endl;
            state = EXIT;
            break;
        }
    }
}