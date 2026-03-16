#include <iostream>
#include <cmath>
#include <string>
#include <cstdlib>

#pragma region Namespaces
using namespace std;
#pragma endregion 

#pragma region Math Game 

enum enQuizLevel { Easy = 1, Med, Hard, Mix  };
enum enOperationType { Add = 1, Mul, Div, Sub, MixOP };

struct  stMathGame
{
    int QuestionNum, RightAnswer, WrongAnswer;
    enQuizLevel level;
    enOperationType OpType;
    char repet;

};

int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}

int NumberOfQuestions()
{
    int number = 0;
    do
    {
        cout << "enter the number of questions : ";
        cin >> number;
        cout << endl;
    } while (number < 0);

    return number;
}

enQuizLevel LevelOfQuestions()
{
    int number;
    do
    {
        cout << "\nEnter Questions Level [1] Easy, [2] Med, [3] Hard, [4] Mix  : ";
        cin >> number;

    } while (number > 4 || number < 1);

    return (enQuizLevel) number;
}

enOperationType OperationType()
{
    int number = 0;
    do
    {
        cout << "\nEnter Operation Type [1] Add, [2] Mul, [3] Div, [4] Sub, [5] Mix  : ";
        cin >> number;
        cout << endl;
    } while (number > 5 || number < 1);

    return (enOperationType)number;
}

int QuestionNumber(enQuizLevel level)
{
    int num = 0;
    if (level == enQuizLevel::Easy)
        num = RandomNumber(1, 10);

    else if (level == enQuizLevel::Med)
        num = RandomNumber(10, 100);

    else if (level == enQuizLevel::Hard)
        num = RandomNumber(100, 1000);

    else if (level == enQuizLevel::Mix)
        num = QuestionNumber((enQuizLevel)RandomNumber(1, 3));

    return num;

}

void ChackAnswer(int Answer, int Result, int& RightAnswer, int& WrongAnswer)
{
    cout << "\n-------------------";
    cout << "\nEnter your Answer : ";
    cin >> Answer;
    if (Answer == Result)
    {
        system("color 2F");
        cout << "\nRight Answer :-) \n";
        RightAnswer++;
    }
    else
    {
        cout << "\a";
        system("color 4F");
        cout << "\nWrong Answer :-( ";
        cout << "\nThe Right Answer is : " << Result << '\n';
        WrongAnswer++;
    }
    cout << endl;
}

void GenerateQuestion(enOperationType OpType, enQuizLevel level, int& RightAnswer, int& WrongAnswer)
{
    int num1 = QuestionNumber(level);
    int num2 = QuestionNumber(level);
    int Answer = 0, Result = 0;
    if (OpType == enOperationType::Add)
    {
        cout << num1 << " + " << num2;
        Result = num1 + num2;
        ChackAnswer(Answer, Result, RightAnswer, WrongAnswer);
    }
    else if (OpType == enOperationType::Mul)
    {
        cout << num1 << " * " << num2;
        Result = num1 * num2;
        ChackAnswer(Answer, Result, RightAnswer, WrongAnswer);
    }
    else if (OpType == enOperationType::Div)
    {
        cout << num1 << " / " << num2;
        Result = num1 / num2;
        ChackAnswer(Answer, Result, RightAnswer, WrongAnswer);
    }
    else if (OpType == enOperationType::Sub)
    {
        cout << num1 << " - " << num2;
        Result = num1 - num2;
        ChackAnswer(Answer, Result, RightAnswer, WrongAnswer);
    }
    else if (OpType == enOperationType::MixOP)
    {
        GenerateQuestion((enOperationType)RandomNumber(1, 4), level , RightAnswer, WrongAnswer);
    }

}

string IsPass(int QuestionsNumber, int RightAnswer, int WrongAnswer)
{
    if (QuestionsNumber == 1)
    {
        if (RightAnswer == 1)
            return "Is Pass :-) ";
        else
            return "Is Fail :-( ";
    }
    else
    {
        int PassLimit = ceil(QuestionsNumber / 2);
        if (RightAnswer >= PassLimit)
            return "Is Pass :-) ";
        else
            return "Is Fail :-( ";
    }
}

string GetOperation(enOperationType OpType)
{
    switch (OpType)
    {
    case Add:
        return "Add";
    case Mul:
        return "Mul";
    case Div:
        return "Div";
    case Sub:
        return "Sub";
    case MixOP:
        return "Mix";
    }
}

string GetLevel(enQuizLevel level)
{
    switch (level)
    {
    case Easy:
        return "Easy";
    case Med:
        return "Med";
    case Hard:
        return "Hard";
    case Mix:
        return "Mix";
    }
}

//void FinalResult(enQuizLevel level, enOperationType OpType, int QuestionsNumber, int RightAnswer, int WrongAnswer)
//{
//    string result = IsPass(QuestionsNumber, RightAnswer, WrongAnswer);
//    string operation = GetOperation(OpType);
//    string QuestionsLevel = GetLevel(level);
//
//    cout << "\n-------------------------------";
//    cout << "\n  Final Result " << result;
//    cout << "\n-------------------------------";
//    cout << "\nNumber of Questions : " << QuestionsNumber;
//    cout << "\nQuestions Level     : " << QuestionsLevel;
//    cout << "\nOperation Type      : " << operation;
//    cout << "\nNumber of Right Answers : " << RightAnswer;
//    cout << "\nNumber of Wrong Answers : " << WrongAnswer;
//    cout << "\n-------------------------------" << endl;
//}

void FinalResult(stMathGame& math)
{
    string result = IsPass(math.QuestionNum, math.RightAnswer, math.WrongAnswer);
    string operation = GetOperation(math.OpType);
    string QuestionsLevel = GetLevel(math.level);

    cout << "\n-------------------------------";
    cout << "\n  Final Result " << result;
    cout << "\n-------------------------------";
    cout << "\nNumber of Questions : " << math.QuestionNum;
    cout << "\nQuestions Level     : " << QuestionsLevel;
    cout << "\nOperation Type      : " << operation;
    cout << "\nNumber of Right Answers : " << math.RightAnswer;
    cout << "\nNumber of Wrong Answers : " << math.WrongAnswer;
    cout << "\n-------------------------------" << endl;
}

void TheMathGame()
{
    stMathGame math;
    math.QuestionNum = NumberOfQuestions();
    math.level = LevelOfQuestions();
    math.OpType = OperationType();
    math.RightAnswer = 0;
    math.WrongAnswer = 0;
    for (int i = 1; i <= math.QuestionNum; i++)
    {
        cout << "Question [" << i << "/" << math.QuestionNum << "]" << endl << endl;
        GenerateQuestion(math.OpType, math.level, math.RightAnswer, math.WrongAnswer);
    }

    FinalResult(math);

    cout << "\nDo you want of play again ? Y/N ";
    cin >> math.repet;
    if (math.repet == 'Y' || math.repet == 'y')
    {
        system("cls");
        system("color 0F");
        TheMathGame();
    }
}

#pragma endregion

#pragma region Main
int main()
{
    srand((unsigned)time(NULL));

    TheMathGame();

    return 0;
}
#pragma endregion 
