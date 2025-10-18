// Project-2-.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include <cstdlib>

using namespace std;

enum enQuestionLevel{Easy=1,Med=2,Hard=3,Mix=4};

enum enOperationType{Add=1,Sub=2,Mul=3,Div=4,MixOp=5};

struct stQuestion
{
    int Number1 = 0;
    int Number2 = 0;
    enQuestionLevel QuestionLevel;
    enOperationType OperationType;
    int TheRightAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult = false;
};

struct stQuizze
{

    stQuestion QuestionListe[100] ;
    short NumberOfQuestions = 0 ;
    enQuestionLevel QuestionLevel ;
    enOperationType OperationType ;
    short NumberOfRightAnswer=0 ;
    short NumberOfWrongAnswer=0 ;
    bool IsPass = false;


};

int RandomNumber(int From, int To)
{
    //Function to generate a random number
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}

short ReadNumberOfQuestions()
{
    short NumQuestion;
    do
    {
        cout << "\n How Many Questions Do you want to answer ? : " ;
        cin >> NumQuestion;

    } while (NumQuestion < 1 || NumQuestion > 10); 

    return NumQuestion;
}

enQuestionLevel ReadQuestionLevel()
{

    short QuestionLevel=0;

    do {

        cout << "\n Enter Question Level {Easy=1,Med=2,Hard=3,Mix=4}: ";
        cin >> QuestionLevel;

    } while (QuestionLevel < 1 || QuestionLevel>4);

    return (enQuestionLevel) QuestionLevel;
}

enOperationType ReadOperationType()
{

    short OperationType = 0;

    do {
        cout << "\n Enter an Operation Type {Add=1,Sub=2,Mul=3,Div=4,MixOp=5}: ";
        cin >> OperationType ;

    } while (OperationType < 1 || OperationType > 5);

    return (enOperationType) OperationType ;
}

 enQuestionLevel GetRandomQuestionLevel()
{
     return (enQuestionLevel) RandomNumber(1, 3) ;
}

 enOperationType GetRandomOpType()
 {
     return (enOperationType) RandomNumber (1, 4) ;
 }

 int simpleCalculateur(int Number1, int Number2, enOperationType OperationType)
 {
     switch (OperationType)
     {

     case enOperationType::Add:
     {
         return Number1 + Number2;
     }

     case enOperationType::Sub:
     {
         return Number1 - Number2;
     }

     case enOperationType::Mul:
     {
         return Number1 * Number2;

     case enOperationType::Div:
     {
         return Number1 / Number2;
     }
     default:
     {
         return Number1 + Number2;
     }

     }
     }
 }

 stQuestion  GenerateQuestion (enQuestionLevel QuestionLevel, enOperationType OperationType)
 {
     stQuestion Question;

     if (QuestionLevel == enQuestionLevel::Mix)
     {
         QuestionLevel = GetRandomQuestionLevel() ;
     }

     if (OperationType == enOperationType::MixOp)
     {
         OperationType = GetRandomOpType() ;
     }

     Question.OperationType = OperationType;

     switch (QuestionLevel)
     {

     case enQuestionLevel::Easy:
     {
         Question.Number1 = RandomNumber(1, 10);
         Question.Number2 = RandomNumber(1, 10);

         Question.TheRightAnswer = simpleCalculateur(Question.Number1 , Question.Number2 , Question.OperationType);
         Question.QuestionLevel = QuestionLevel;

         return  Question;
     }

     case enQuestionLevel::Med:
     {
         Question.Number1 = RandomNumber(1, 50);
         Question.Number2 = RandomNumber(1, 50);

         Question.TheRightAnswer = simpleCalculateur(Question.Number1, Question.Number2, Question.OperationType);
         Question.QuestionLevel = QuestionLevel;

         return  Question;
     }

     case enQuestionLevel::Hard:
     {
         Question.Number1 = RandomNumber(50, 100) ;
         Question.Number2 = RandomNumber(50, 100) ;

         Question.TheRightAnswer = simpleCalculateur(Question.Number1, Question.Number2, Question.OperationType) ;
         Question.QuestionLevel = QuestionLevel ;

         return  Question ;
     }
     }
     return Question ;
}

 string  GetOpTypeSymbole(enOperationType OpType)
 {
     string OperationTypeSymbole [4] = { "+","-","*","/" };
     return OperationTypeSymbole [OpType - 1];
 }

 void PrintTheQuestion (short QuestionNumber, stQuizze& Quizz)
 {
     cout << "\n\n ------------------------------------------------------------------\n" ;
     cout << " The Question " << "["<<  QuestionNumber + 1 << "/" << Quizz.NumberOfQuestions << "]" << ":" << endl << endl;
     cout << " "<<  Quizz.QuestionListe[QuestionNumber].Number1 << endl;
     cout << " " << Quizz.QuestionListe[QuestionNumber].Number2 << GetOpTypeSymbole(Quizz.QuestionListe[QuestionNumber].OperationType)<<  endl ;
     cout << " ---------------\n" ;
 }

 int  ReadPlayerAnswer()
 {
     int answer;
     cin >> answer;
     return answer;
 }

 void GetScreenColor(stQuizze Quizz,short QuestionNumber )
 {
     if (Quizz.QuestionListe[QuestionNumber].AnswerResult==true )
     {
         system("color 2F") ;
     }
       
     else
     {
         system("color 4F");
         cout << "\a" ;
     }
 }

 void CorrectTheQuestion(short QuestionNumber, stQuizze& Quizz)
 {

     if (Quizz.QuestionListe[QuestionNumber].PlayerAnswer == Quizz.QuestionListe[QuestionNumber].TheRightAnswer)
     {
         cout << "Right Answer" << endl ;
         Quizz.NumberOfRightAnswer++;
         Quizz.QuestionListe[QuestionNumber].AnswerResult = true;
     }

     else
     {
         cout << " Wrong  Answer" << endl << endl;
         cout << " The Right Answer is :" << Quizz.QuestionListe[QuestionNumber].TheRightAnswer ;
         cout << endl;
         Quizz.QuestionListe[QuestionNumber].AnswerResult = false ;
         Quizz.NumberOfWrongAnswer++;
     }

     GetScreenColor(Quizz, QuestionNumber);
 }

 void  AskAndCorrectQuestionListAnswers(stQuizze& Quizz)

 {

     for (short QuestionNumber = 0 ; QuestionNumber < Quizz.NumberOfQuestions ; QuestionNumber++)
     {
         PrintTheQuestion( QuestionNumber , Quizz ) ;
         Quizz.QuestionListe[QuestionNumber].PlayerAnswer = ReadPlayerAnswer() ;
         CorrectTheQuestion(QuestionNumber, Quizz) ;
     }

     Quizz.IsPass = ( Quizz.NumberOfRightAnswer > Quizz.NumberOfWrongAnswer ) ;
 }

void GenerateQuizzQuestions (stQuizze &Quizz)
{

    for (int question = 0; question < Quizz.NumberOfQuestions; question++)
    {
        Quizz.QuestionListe[question] = GenerateQuestion ( Quizz.QuestionLevel, Quizz.OperationType );
    }
}

 string  GetFinalResulText (bool IsPass)
{
    if (IsPass)
        return "Pass:-)" ;
    else
        return "Fail:-(" ;
}

 string GetOpTypeText(enOperationType OpType)
 {
     string OpTypeArray[5] = { "Add","Sub","Mul","Div","Mix" };
     return OpTypeArray[OpType - 1];
 }

 string GetQuestionLevelText(enQuestionLevel QuesionLevel )
 {
     string QuestionlevelArray [5] = { "Easy","Med","Hard","Mix"};
     return QuestionlevelArray [QuesionLevel - 1];
 }

void   PrintQuizzResults(stQuizze Quizz)
{
    cout << "\n\n\-------------------------------\n";
    cout << " Game Result is:" << GetFinalResulText(Quizz.IsPass) <<  endl;
    cout << "-------------------------------\n\n";
    cout << " Number Of Questions    :" << Quizz.NumberOfQuestions << endl;
    cout << " Question level         :" << GetQuestionLevelText (Quizz.QuestionLevel) << endl;
    cout << " Operation Type level   :" << GetOpTypeText (Quizz.OperationType) << endl;
    cout << " Number Of Right Answer :" << Quizz.NumberOfRightAnswer << endl;
    cout << " Number of Wrong Answer :" << Quizz.NumberOfWrongAnswer << endl;
}

void RestGame()
{
    system(" cls ");
    system(" color 0F ");
}
void PlayMathGame()
{
    stQuizze Quizze;

    Quizze.NumberOfQuestions = ReadNumberOfQuestions();
    Quizze.QuestionLevel = ReadQuestionLevel();
    Quizze.OperationType = ReadOperationType();

    GenerateQuizzQuestions(Quizze);
    AskAndCorrectQuestionListAnswers(Quizze);
    PrintQuizzResults(Quizze);

}

void startQuizze()
{
    char PlayAgain = 'Y';

    do {
        RestGame();
        PlayMathGame();

        cout << "\n\n Do you want to Play again ?:";
        cin >> PlayAgain;

    } while (PlayAgain == 'y' || PlayAgain =='Y');


}

int main()
{
    srand((unsigned)time(NULL));

    startQuizze() ;

    return 0;

}

