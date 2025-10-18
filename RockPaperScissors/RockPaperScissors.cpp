
#include <iostream>
#include <cstdlib>

using namespace std;

enum enGameChoice {Stone=1,Paper=2,Scissor=3};

enum enWinner {Player=1,Computer=2,Draw=3};

struct stRoundInfo {
    enGameChoice PlayerChoice;
    enGameChoice ComputerChoice;
    enWinner RoundWinner;
    string RoundWinnerName;
};

struct stGameResult
{
    short GameRounds=0;
    short PlayerWonTime=0;
    short ComputerWonTime=0;
    short DrawTime=0;
    enWinner FinalWinner;
    string  FinalWinnerName;

};

short ReadHowManyRounds()
{
    short HowManyRounds;
    cout << "How Many Round 1 to 10 :";
    cin >> HowManyRounds;
    cout << "\n\n";

    return HowManyRounds;
}

void  ShowStartGame(short GameRound) {

    cout << " Round[" << GameRound << "] begains :" << endl;
    cout << "Your Choice : [1]:Stone,[2]:Paper,[3]:Scissor :" ;
}

enGameChoice ReadPlayerChoice()
{
    short PlayerChoice;

    do {
       
        cin >> PlayerChoice;

    } while (PlayerChoice < 1 || PlayerChoice>3);

    return (enGameChoice) PlayerChoice;
}

int RandomNumber(int From, int To)
{
    //Function to generate a random number
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}

enWinner WhoWineTheGame(stRoundInfo RoundInfo)
{
    if (RoundInfo.ComputerChoice == RoundInfo.PlayerChoice){
    
        return  enWinner::Draw;
    }
       
    switch (RoundInfo.ComputerChoice)
    {
    case enGameChoice::Stone:
        if (RoundInfo.PlayerChoice == enGameChoice::Scissor)
            return enWinner::Computer;


    case enGameChoice::Paper:
        if (RoundInfo.PlayerChoice == enGameChoice::Stone)
            return enWinner::Computer;


    case enGameChoice::Scissor:
        if (RoundInfo.PlayerChoice == enGameChoice::Paper)
            return enWinner::Computer;
    }

    return enWinner::Player;
}

string WinnerName(enWinner Winner)
{
    string ArrayWinnerName[3] = { "Player","Computer","Draw" };
    return ArrayWinnerName[Winner - 1];
}

string ChoiceName(enGameChoice ChoiceName)
{
    string ArrayChoiceName[3] = { "Stone","Paper","Scissor" };
    return ArrayChoiceName[ChoiceName - 1];
}

void PrintRoundResult(stRoundInfo RoundInfo, short GameRound)
{
    cout << "\n\n___________________Round[" << GameRound << "]_____________________" << endl;
    cout << "Player choice: " << ChoiceName(RoundInfo.PlayerChoice) << endl;
    cout << "Computer Choice :" << ChoiceName(RoundInfo.ComputerChoice) << endl;
    cout << "Round Winner:" << RoundInfo.RoundWinnerName << endl;
    cout << "________________________________________________" << endl << endl << endl;
}

void SoundAndVisualeffects(stRoundInfo RoundInfo)
{
    if (RoundInfo.RoundWinner == enWinner::Player)
    {
        system("COLOR 2F");
    }
    else if (RoundInfo.RoundWinner == enWinner::Computer)
    {
        system("COLOR 4F");
        cout << "\a" ;
    }

    else
        system("COLOR 6F");
}

void SoundAndVisualeffects(stGameResult GameResult)
{
    switch (GameResult.FinalWinner)
    {
    case (enWinner::Player):
        system("COLOR 2F");
        break;

    case (enWinner::Computer):
        system("COLOR 4F");
        break;
    
    default:
        system("COLOR 6F");
    }
}

enWinner WhoWonTheGame(short PlayerWinTimes, short ComputerWinTimes)
{
    if (PlayerWinTimes > ComputerWinTimes)
        return enWinner::Player;
    else if (PlayerWinTimes < ComputerWinTimes)
        return enWinner::Computer;
    else
        return enWinner::Draw;
}
 
stGameResult FillGameResult(short HowManyRounds, short PlayerWinTimes, short ComputerWinTimes, short DrawTimes)
{
    stGameResult GameResult;

    GameResult.GameRounds = HowManyRounds;
    GameResult.PlayerWonTime = PlayerWinTimes;
    GameResult.ComputerWonTime = ComputerWinTimes;
    GameResult.DrawTime = DrawTimes;
    GameResult.FinalWinner = WhoWonTheGame(PlayerWinTimes,ComputerWinTimes);
    GameResult.FinalWinnerName = WinnerName(GameResult.FinalWinner);

    return GameResult;
}

stGameResult PlayGame( int HowManyRounds )

{
    stRoundInfo RoundInfo;

    short PlayerWinTimes=0, ComputerWinTimes=0, DrawTimes=0;

    for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
    {
        ShowStartGame(GameRound);
        RoundInfo.PlayerChoice = ReadPlayerChoice();
        RoundInfo.ComputerChoice = (enGameChoice) RandomNumber(1, 3);
        RoundInfo.RoundWinner = WhoWineTheGame (RoundInfo);
        RoundInfo.RoundWinnerName = WinnerName (RoundInfo.RoundWinner);


        if (RoundInfo.RoundWinner == enWinner::Player)
            PlayerWinTimes++;

        else if (RoundInfo.RoundWinner == enWinner::Computer)
            ComputerWinTimes++;

        else 
            DrawTimes++;
        PrintRoundResult(RoundInfo, GameRound);
        SoundAndVisualeffects(RoundInfo);
    }

    return FillGameResult(HowManyRounds, PlayerWinTimes, ComputerWinTimes, DrawTimes);
}

string  Tabe(short TabeNumber)
{
    string t = "";

    for (int i = 1; i <= TabeNumber; i++)
    {
         t+="\t";
    }

    return t;
}

void  ShowGameOver()
{
    cout << Tabe(2) << "____________________________________________________________" << endl << endl;
    cout << Tabe(4) << " +++ G a m e   O v e r +++" << endl;
    cout << Tabe(2) << "____________________________________________________________" << endl << endl;
}

void PrintGameResult(stGameResult GameResult)
{
    cout << Tabe(2) << "______________________[Game Result]_________________________" << endl;
    cout << Tabe(2) << "Game Rounds        :" << GameResult.GameRounds << endl;
    cout << Tabe(2) << "Player Won Times   :" << GameResult.PlayerWonTime << endl;
    cout << Tabe(2) << "Computer Wom Times :" << GameResult.ComputerWonTime << endl;
    cout << Tabe(2) << "Draw Won Times     :" << GameResult.DrawTime << endl;
    cout << Tabe(2) << "Final Winner       :" << GameResult.FinalWinnerName << endl;
    cout << Tabe(2) << "_____________________________________________________________" << endl << endl;
}

void ResetScreen()
{
    system("CLS");
    system ("COLOR 0F");
}

void startGame()

{
    char PlayAgain = 'Y';

    do {

        ResetScreen();

        stGameResult GameResult = PlayGame(ReadHowManyRounds());
        ShowGameOver();
        PrintGameResult(GameResult);

        SoundAndVisualeffects(GameResult);

        cout << "Do You Want to Play Again ? Y/N ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');

}

int main()
{
    srand((unsigned)time(NULL));

    startGame();


    return 0;

}

