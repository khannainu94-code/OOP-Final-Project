// main.cpp - starting point of the game
#include "heist.h"

int main()
{
    // so a different culprit gets picked every time we run
    srand((unsigned int)time(0));

    ScoreBoard scoreBoard("scoreBoard.txt");

    GameEngine game;
    game.setScoreBoard(&scoreBoard);

    // load all the text files before showing the menu
    try
    {
        game.startUp();
    }
    catch (GameException& e)
    {
        cout << e.getMessage() << endl << endl;
    }

    // all errors come here, we print them and the game continues
    bool finished = false;
    while (!finished)
    {
        try
        {
            game.run();
            finished = true;    // player chose exit
        }
        catch (GameException& e)
        {
            cout << e.getMessage() << endl << endl;

            // input closed, no point running anymore
            if (cin.eof())
                finished = true;
        }
    }

    return 0;
}
