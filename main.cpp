// main.cpp - starting point of the game
#include "heist.h"

int main()
{
    // so a different culprit gets picked every time we run
    srand((unsigned int)time(0));

    ScoreBoard scoreBoard("scoreBoard.txt");

    // singleton, we can only get the engine through getInstance()
    GameEngine* game = GameEngine::getInstance();
    game->setScoreBoard(&scoreBoard);

    // load all the text files before showing the menu
    try
    {
        game->startUp();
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
            game->run();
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

    // free the engine memory before closing
    GameEngine::destroyInstance();
    return 0;
}