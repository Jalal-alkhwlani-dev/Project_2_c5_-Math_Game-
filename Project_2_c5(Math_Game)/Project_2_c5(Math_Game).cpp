#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <cmath>

using namespace std;

enum en_questions_level
{
    easy = 1,
    med = 2,
    hard = 3,
    mix_l = 4
};

enum en_operator_type
{
    add = 1,
    sub = 2,
    mul = 3,
    div_op = 4,
    mix_t = 5
};

enum en_select_quest
{
    right = 1,
    wrong = 2
};

struct st_roundinfo
{
    short number_quest = 0;
    en_questions_level en_ques_level_choice;
    en_operator_type en_opera_type_choice;
    int variabel_1 = 0;
    int variabel_2 = 0;
    string level_quest = "";
    string opera_type = "";
};

struct st_question_results
{
    st_roundinfo link;
    int right_results = 0;
    int user_answer = 0;
    short right_number = 0;
    short wrong_number = 0;
    short Results = 0;
    string opera_type_st = "";
    en_select_quest en_answer;
};

int randomnumber(int from, int to)
{
    return rand() % (to - from + 1) + from;
}

int question_level_mix()
{
    return randomnumber(1, 3);
}

short operation_type_mix()
{
    return (short)randomnumber(1, 4);
}

string operation_type_signal(en_operator_type type)
{
    string arr_opera_type[5] = { "+", "-", "*", "/", "mix" };

    return arr_opera_type[type - 1];
}

string question_level(en_questions_level level)
{
    string arr_quse_level[4] = { "easy", "med", "hard", "mix" };

    return arr_quse_level[level - 1];
}

short readhowmanyround()
{
    short choice = 1;

    do
    {
        cout << "how many round do : you want to answer ?";
        cin >> choice;

    } while (choice < 1);

    return choice;
}

en_operator_type read_operat_type()
{
    short choice = 1;

    do
    {
        cout << "enter operation type : [1]add ,[2]sub ,[3]mul , [4]div , [5]mix ? ";
        cin >> choice;

    } while (choice < 1 || choice > 5);

    return (en_operator_type)choice;
}

en_questions_level read_quest_level()
{
    short choice = 1;

    do
    {
        cout << "\n enter  questions level   : [1]easy, [2]med, [3]hard, [4]mix ?";
        cin >> choice;

    } while (choice < 1 || choice > 4);

    return (en_questions_level)choice;
}

int get_computer_quest_variable(en_questions_level level)
{
    if (level == en_questions_level::easy)
        return randomnumber(1, 15);

    else if (level == en_questions_level::med)
        return randomnumber(10, 50);

    else if (level == en_questions_level::hard)
        return randomnumber(50, 150);

    return 0;
}

en_questions_level get_actual_level(en_questions_level chosen_level)
{
    if (chosen_level == en_questions_level::mix_l)
        return (en_questions_level)question_level_mix();

    return chosen_level;
}

en_operator_type get_actual_operator(en_operator_type chosen_operator)
{
    if (chosen_operator == en_operator_type::mix_t)
        return (en_operator_type)operation_type_mix();

    return chosen_operator;
}

int calculate_right_results(int var1, int var2, en_operator_type op_type)
{
    switch (op_type)
    {
    case en_operator_type::add:
        return var1 + var2;

    case en_operator_type::sub:
        return var1 - var2;

    case en_operator_type::mul:
        return var1 * var2;

    case en_operator_type::div_op:
        if (var2 == 0)
            return 0;

        return var1 / var2;

    default:
        return 0;
    }
}

en_select_quest check_winner(int right_answer, int user_answer)
{
    if (right_answer == user_answer)
    {
        return en_select_quest::right;
    }
    else
    {
        return en_select_quest::wrong;
    }
}

void setwinnerscreencolor(int right_answer, int user_answer)
{
    if (right_answer == user_answer)
    {
        system("color 2F");
        cout << "right answer :-)\n";
    }
    else
    {
        system("color 4F");
        cout << "wrong  answer :-(\n";
        cout << "\a";
        cout << " the right answer is :" << right_answer << "\n";
    }
}

void printroundresults(st_roundinfo roundinfo, st_question_results& quest_results)
{
    int user_answer;

    quest_results.right_results = calculate_right_results(
        roundinfo.variabel_1,
        roundinfo.variabel_2,
        roundinfo.en_opera_type_choice
    );

    cout << "\n" << roundinfo.variabel_1 << " "
        << roundinfo.opera_type << " "
        << roundinfo.variabel_2 << " = ? ";

    cin >> user_answer;

    quest_results.user_answer = user_answer;

    quest_results.en_answer = check_winner(
        quest_results.right_results,
        user_answer
    );

    if (quest_results.en_answer == en_select_quest::right)
    {
        quest_results.right_number++;
    }
    else
    {
        quest_results.wrong_number++;
    }

    setwinnerscreencolor(quest_results.right_results, user_answer);
}

st_question_results question(short HowManyRounds, st_question_results roundinfo)
{
    st_question_results current_results = roundinfo;

    for (short gameround = 1; gameround <= HowManyRounds; gameround++)
    {
        cout << "\n round [" << gameround << "/" << HowManyRounds << "] begins :\n ";

        current_results.link.number_quest = gameround;

        en_questions_level actual_level = get_actual_level(
            roundinfo.link.en_ques_level_choice
        );

        en_operator_type actual_operator = get_actual_operator(
            roundinfo.link.en_opera_type_choice
        );

        current_results.link.en_ques_level_choice = actual_level;
        current_results.link.en_opera_type_choice = actual_operator;

        current_results.link.opera_type = operation_type_signal(actual_operator);
        current_results.link.level_quest = question_level(actual_level);

        current_results.link.variabel_1 = get_computer_quest_variable(actual_level);
        current_results.link.variabel_2 = get_computer_quest_variable(actual_level);

        if (actual_operator == en_operator_type::div_op)
        {
            while (current_results.link.variabel_2 == 0)
            {
                current_results.link.variabel_2 = get_computer_quest_variable(actual_level);
            }

            current_results.link.variabel_1 =
                current_results.link.variabel_1 * current_results.link.variabel_2;
        }

        printroundresults(current_results.link, current_results);
    }

    return current_results;
}

st_question_results Results_round()
{
    st_question_results initial_choice;
    short number;

    number = readhowmanyround();

    initial_choice.link.en_ques_level_choice = read_quest_level();

    initial_choice.link.level_quest = question_level(
        initial_choice.link.en_ques_level_choice
    );

    initial_choice.link.en_opera_type_choice = read_operat_type();

    initial_choice.link.opera_type = operation_type_signal(
        initial_choice.link.en_opera_type_choice
    );

    initial_choice.opera_type_st = initial_choice.link.opera_type;

    st_question_results final_results = question(number, initial_choice);

    return final_results;
}

string tabs(short numberoftabs)
{
    string t = "";

    for (int i = 1; i <= numberoftabs; i++)
    {
        t = t + "\t";
    }

    return t;
}

void showfailoverscreen()
{
    cout << tabs(2) << "_________________\n\n";
    cout << tabs(2) << "final results is fail :-(\n ";
    cout << tabs(2) << "_________________\n\n";
}

void showpassoverscreen()
{
    cout << tabs(2) << "_________________\n\n";
    cout << tabs(2) << "final results is pass :-)\n ";
    cout << tabs(2) << "_________________\n\n";
}

void check_pass_or_fail(int right, int wrong)
{
    if (wrong <= right)
    {
        system("color 2F");
        showpassoverscreen();
    }
    else
    {
        system("color 4F");
        showfailoverscreen();

        cout << "\a";
    }
}

void showfinalgameresults(st_question_results questresults)
{
    cout << tabs(2) << "number of question  : "
        << questresults.link.number_quest << endl;

    cout << tabs(2) << "question level : "
        << questresults.link.level_quest << endl;

    cout << tabs(2) << "operator type  : "
        << questresults.opera_type_st << endl;

    cout << tabs(2) << " number of right answers : "
        << questresults.right_number << endl;

    cout << tabs(2) << "number of wrong answers   : "
        << questresults.wrong_number << endl;

    cout << tabs(2) << "____________________________________________________\n\n ";

    check_pass_or_fail(
        questresults.right_number,
        questresults.wrong_number
    );
}

void resetscreen()
{
    system("cls");
    system("color 0F");
}

void startgame()
{
    char ques_again = 'Y';
    st_question_results final_results;

    do
    {
        resetscreen();

        final_results = Results_round();

        showfinalgameresults(final_results);

        cout << "\n do you want to : question  again ? (y/n) :/";
        cin >> ques_again;

    } while (ques_again == 'Y' || ques_again == 'y');
}

int main()
{
    srand((unsigned)time(NULL));

    startgame();

    return 0;
}