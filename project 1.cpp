#include <iostream>   
#include <cstdlib>    
#include <ctime>      
using namespace std;


enum enGameChoice { Stone = 1, Paper = 2, Scissors = 3 };

enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };

struct stRoundInfo
{
    short RoundNumber = 0;
    enGameChoice Player1Choice;
    enGameChoice ComputerChocice;
    enWinner Winner;
    string WinnerName;
};

struct stGameResults
{
    short GameRounds = 0;
    short Player1WinTimes = 0;
    short ComputerWinTimes = 0;
    short DrawTimes = 0;
    enWinner GameWinner;
    string WinnerName = "";
};

int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}

enGameChoice GetComputerChoice()
{
    return (enGameChoice)RandomNumber(1, 3);
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
    if (RoundInfo.Player1Choice == RoundInfo.ComputerChocice)
        return enWinner::Draw;

    switch (RoundInfo.Player1Choice)
    {

    case enGameChoice::Stone:
        if (RoundInfo.ComputerChocice == enGameChoice::Paper)
        {
            return enWinner::Computer;
        }
        break;

    case enGameChoice::Paper:
        if (RoundInfo.ComputerChocice == enGameChoice::Scissors)
        {
            return enWinner::Computer;
        }
        break;

    case enGameChoice::Scissors:
        if (RoundInfo.ComputerChocice == enGameChoice::Stone)
        {
            return enWinner::Computer;
        }
        break;
    
    }

    return enWinner::Player1;
}

enWinner WhoWonTheGame(short Player1WinTimes, short ComputerWinTime)
{
    if (Player1WinTimes > ComputerWinTime)
        return enWinner::Player1;
    else if (ComputerWinTime > Player1WinTimes)
        return enWinner::Computer;
    else
        return enWinner::Draw;
}

string ChoiceName(enGameChoice Choice)
{
    string arrGameChoices[3] = { "Stone", "Paper", "Scissors" };

    return arrGameChoices[Choice - 1];
}

string WinnerName(enWinner Winner)
{
    string arrWinnerName[3] = { "Player1", "Computer", "No Winner (Draw)" };

    return arrWinnerName[Winner - 1];
}

enGameChoice ReadPlayer1Choice()
{
    short Choice;

    do
    {
        cout << "\nYour choice: [1]:stone, [2]:paper, [3]:scissors ?";
        cin >> Choice;

    } while (Choice < 1 || Choice > 3);

    return (enGameChoice)Choice;
}

short ReadHowManyRounds()
{
    short GameRounds = 1;

    do
    {
        cout << "how many rounds 1 to 10 ? \n";
        cin >> GameRounds;

    } while (GameRounds < 1 || GameRounds > 10);

    return GameRounds;
}

void SetWinnerScreenColor(enWinner Winner)
{
    switch (Winner)
    {
    case enWinner::Player1:
        system("color 2F");
        break;

    case enWinner::Computer:
        system("color 4F");
        cout << "\a";
        break;

    default:
        system("color 6F");
        break;
    }

}

void printRoundResults(stRoundInfo RoundInfo)
{
    cout << "\n_____________ Round [" << RoundInfo.RoundNumber << "]___________\n\n";
    cout << "player1 choice: " << ChoiceName(RoundInfo.Player1Choice) << endl;
    cout << "computer choice: " << ChoiceName(RoundInfo.ComputerChocice) << endl;
    cout << "round winner   : [" << RoundInfo.WinnerName << "]\n";
    cout << "________________________________________________\n" << endl;

    SetWinnerScreenColor(RoundInfo.Winner);
}

stGameResults FillGamesResults(int GameRounds, short player1WinTimes, short ComputerWinTime, short DrawTimes)
{
    stGameResults GameResults;

    GameResults.GameRounds = GameRounds;
    GameResults.Player1WinTimes = player1WinTimes;
    GameResults.ComputerWinTimes = ComputerWinTime;
    GameResults.DrawTimes = DrawTimes;
    GameResults.GameWinner = WhoWonTheGame(player1WinTimes, ComputerWinTime);
    GameResults.WinnerName = WinnerName(GameResults.GameWinner);

    return GameResults;
}

stGameResults PlayGame(short HowManyRounds)
{
    stRoundInfo RoundInfo;
    short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

    for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
    {
        cout << "\nRound [" << GameRound << "] begins:\n";
        RoundInfo.RoundNumber = GameRound;
        RoundInfo.Player1Choice = ReadPlayer1Choice();
        RoundInfo.ComputerChocice = GetComputerChoice();
        RoundInfo.Winner = WhoWonTheRound(RoundInfo);
        RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

        if (RoundInfo.Winner == enWinner::Player1)
            Player1WinTimes++;
        else if (RoundInfo.Winner == enWinner::Computer)
            ComputerWinTimes++;
        else
            DrawTimes++;

        printRoundResults(RoundInfo);
    }

    return FillGamesResults(HowManyRounds, Player1WinTimes, ComputerWinTimes, DrawTimes);
}

string Tabs(short NumberOfTabs)
{
    string t = "";

    for (int i = 1; i < NumberOfTabs; i++)
    {
        t = t + "\t";
        cout << t;
    }

    return t;
}

void ShowGameOverScreen()
{
    cout << Tabs(2) << "_____________________________________________________________\n\n";
    cout << Tabs(2) << "                          +++ G A M E   O V E R +++\N";
    cout << Tabs(2) << "_____________________________________________________________\n\n";
}

void ShowFinalGameResults(stGameResults GameResults)
{
    cout << Tabs(2) << "_________________________[Game Results]______________________\n\n";
    cout << Tabs(2) << "game rounds         :" << GameResults.GameRounds << endl;
    cout << Tabs(2) << "player1 won times   :" << GameResults.Player1WinTimes << endl;
    cout << Tabs(2) << "computer won times  :" << GameResults.ComputerWinTimes << endl;
    cout << Tabs(2) << "draw times          :" << GameResults.DrawTimes << endl;
    cout << Tabs(2) << "final winner        :" << GameResults.WinnerName << endl;
    cout << Tabs(2) << "_____________________________________________________________\n\n";

    SetWinnerScreenColor(GameResults.GameWinner);
}

void ResetScreen()
{
    system("cls");
    system("color 0F");
}

void StartGame()
{
    char PlayAgain = 'Y';

    do
    {
        ResetScreen();
        stGameResults GameResults = PlayGame(ReadHowManyRounds());
        ShowGameOverScreen();
        ShowFinalGameResults(GameResults);

        cout << endl << Tabs(3) << "do you want to play again ? Y/N ?";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');

}

int main()
{
    srand((unsigned)time(NULL));

    StartGame();


    return 0;
}

