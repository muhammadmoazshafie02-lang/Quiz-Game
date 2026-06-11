#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<fstream>
#include<string>
#include<cstdlib>
#include<ctime>
#include<cstring>
#include<windows.h>
using namespace std;

const int max_total_questions = 300;
const int max_play_questions = 10;
const int max_options = 4;
const int max_high_entries = 2000;

string q_text[max_total_questions];
string q_opt1[max_total_questions];
string q_opt2[max_total_questions];
string q_opt3[max_total_questions];
string q_opt4[max_total_questions];

int q_ans[max_total_questions];
int q_lvl[max_total_questions];
int q_count = 0;

int play_idx[max_play_questions];
int play_count = 0;

string hs_name[max_high_entries];
int hs_score[max_high_entries];
string hs_date[max_high_entries];

void set_color(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void print_line()
{
    set_color(11);
    for (int i = 0; i < 80; ++i)
    {
        cout << "=";
    }
    cout << "\n";
    set_color(7);
}

void loading_animation()
{
    set_color(14);
    cout << "\nLoading";
    for (int i = 0; i < 5; ++i)
    {
        cout << ".";
        Sleep(300);
    }
    cout << "\n";
    set_color(7);
}

void show_title()
{
    set_color(14);
    print_line();
    cout << "\n";
    cout << "\t\tQUIZ MANAGEMENT SYSTEM\n";
    cout << "\t\tTest Your Knowledge\n\n";
    print_line();
    set_color(7);
}

void question_box()
{
    set_color(9);
    cout << "\n------------------------------------------------------------\n";
    set_color(7);
}

void run_quiz(bool resume_if_available);
int load_questions(const string& filename);
void shuffle_play_indices(int arr[], int n);
string get_category_file(int cat);
void show_high_scores();
void add_high_score(const string& name, int score);
string get_datetime();
bool file_exists(const string& name);
int load_high_scores(string out_name[], int out_score[], string out_date[], int max_entries);

int main()
{
    srand(time(0));
    system("title QUIZ MANAGEMENT SYSTEM");
    system("mode con cols=100 lines=35");
    while (true)
    {
        system("cls");
        show_title();
        set_color(10);
        cout << "\n\t[1] Start Quiz\n";
        set_color(11);
        cout << "\t[2] Resume Quiz\n";
        set_color(13);
        cout << "\t[3] View High Scores\n";
        set_color(12);
        cout << "\t[4] Exit\n";
        set_color(7);
        print_line();
        int ch;
        cout << "\nEnter Choice : ";
        cin >> ch;
        cin.ignore();
        if (ch == 1)
        {
            run_quiz(false);
        }
        else if (ch == 2)
        {
            run_quiz(true);
        }
        else if (ch == 3)
        {
            show_high_scores();
        }
        else if (ch == 4)
        {
            set_color(12);
            cout << "\nThank You For Playing!\n";
            set_color(7);
            break;
        }
        else
        {
            set_color(12);
            cout << "\nInvalid Choice!\n";
            set_color(7);
            Sleep(1000);
        }
    }
    return 0;
}

void run_quiz(bool resume_if_available)
{
    system("cls");
    loading_animation();
    string player;
    set_color(14);
    cout << "\nEnter Your Name : ";
    set_color(7);
    cin >> player;
    int cat;
    set_color(11);
    cout << "\nChoose Category\n";
    print_line();
    cout << "1) Science\n";
    cout << "2) Computer\n";
    cout << "3) Sports\n";
    cout << "4) History\n";
    cout << "5) IQ / Logic\n";
    print_line();
    set_color(7);
    cout << "Choice : ";
    cin >> cat;
    string category_file = get_category_file(cat);
    int level;
    set_color(13);
    cout << "\nDifficulty Levels\n";
    print_line();
    cout << "1 = Easy\n";
    cout << "2 = Medium\n";
    cout << "3 = Hard\n";
    print_line();
    set_color(7);
    cout << "Choose Difficulty : ";
    cin >> level;
    int total = load_questions(category_file);
    if (total == 0)
    {
        set_color(12);
        cout << "\nNo Questions Found!\n";
        set_color(7);
        return;
    }
    int filtered_idx[max_total_questions];
    int fcnt = 0;
    for (int i = 0; i < q_count; ++i)
    {
        if (q_lvl[i] == level)
        {
            filtered_idx[fcnt++] = i;
        }
    }
    shuffle_play_indices(filtered_idx, fcnt);
    play_count = (fcnt < max_play_questions ? fcnt : max_play_questions);
    for (int i = 0; i < play_count; ++i)
    {
        play_idx[i] = filtered_idx[i];
    }
    int score = 0;
    int correct_count = 0;
    bool used50 = false;
    bool usedskip = false;
    bool usedextra = false;
    system("cls");
    set_color(14);
    print_line();
    cout << "\t\tQUIZ STARTED\n";
    print_line();
    set_color(7);
    for (int i = 0; i < play_count; ++i)
    {
        int qindex = play_idx[i];
        question_box();
        set_color(14);
        cout << "\nQuestion " << (i + 1) << " of " << play_count << "\n\n";
        set_color(11);
        cout << q_text[qindex] << "\n\n";
        set_color(10);
        cout << "[1] " << q_opt1[qindex] << "\n";
        set_color(11);
        cout << "[2] " << q_opt2[qindex] << "\n";
        set_color(13);
        cout << "[3] " << q_opt3[qindex] << "\n";
        set_color(12);
        cout << "[4] " << q_opt4[qindex] << "\n";
        set_color(7);
        cout << "\n=========== LIFELINES ===========\n";
        if (!used50)
        {
            cout << "1) 50/50\n";
        }
        if (!usedskip)
        {
            cout << "2) Skip Question\n";
        }
        if (!usedextra)
        {
            cout << "3) Extra Time\n";
        }
        cout << "0) Continue Normally\n";
        cout << "=================================\n";
        int lifeline;
        cout << "Choose Lifeline : ";
        cin >> lifeline;
        bool fifty = false;
        int allowed_seconds = 20;
        if (lifeline == 1 && !used50)
        {
            used50 = true;
            fifty = true;
            set_color(14);
            cout << "\n50/50 Applied\n";
            set_color(7);
        }
        else if (lifeline == 2 && !usedskip)
        {
            usedskip = true;
            set_color(14);
            cout << "\nQuestion Skipped!\n";
            set_color(7);
            continue;
        }
        else if (lifeline == 3 && !usedextra)
        {
            usedextra = true;
            allowed_seconds += 10;
            set_color(14);
            cout << "\nExtra Time Added!\n";
            set_color(7);
        }
        if (fifty)
        {
            int correct_option = q_ans[qindex];
            cout << "\nRemaining Options:\n\n";
            if (correct_option == 1)
            {
                cout << "1) " << q_opt1[qindex] << "\n";
                cout << "2) " << q_opt2[qindex] << "\n";
            }
            else if (correct_option == 2)
            {
                cout << "2) " << q_opt2[qindex] << "\n";
                cout << "1) " << q_opt1[qindex] << "\n";
            }
            else if (correct_option == 3)
            {
                cout << "3) " << q_opt3[qindex] << "\n";
                cout << "1) " << q_opt1[qindex] << "\n";
            }
            else
            {
                cout << "4) " << q_opt4[qindex] << "\n";
                cout << "1) " << q_opt1[qindex] << "\n";
            }
        }
        time_t start = time(NULL);
        int answer;
        cout << "\nEnter Answer (1-4) : ";
        cin >> answer;
        time_t endt = time(NULL);
        int elapsed = (int)difftime(endt, start);
        if (elapsed > allowed_seconds)
        {
            set_color(12);
            cout << "\nTime Out!\n";
            set_color(7);
            continue;
        }
        if (answer == q_ans[qindex])
        {
            set_color(10);
            cout << "\nCorrect Answer! +10 Score\n";
            set_color(7);
            score += 10;
            correct_count++;
        }
        else
        {
            set_color(12);
            cout << "\nWrong Answer!\n";
            cout << "Correct Option Was : " << q_ans[qindex] << "\n";
            set_color(7);
            score -= 2;
            if (score < 0)
            {
                score = 0;
            }
        }
        set_color(14);
        cout << "\nCurrent Score : " << score << "\n";
        print_line();
        set_color(7);
        Sleep(1200);
    }
    system("cls");
    set_color(14);
    print_line();
    cout << "\t\tQUIZ COMPLETED\n";
    print_line();
    set_color(10);
    cout << "\nFinal Score : " << score << "\n";
    cout << "Correct Answers : " << correct_count << "/" << play_count << "\n";
    if (score >= 80)
    {
        set_color(10);
        cout << "\nExcellent Performance!\n";
    }
    else if (score >= 50)
    {
        set_color(14);
        cout << "\nGood Job!\n";
    }
    else
    {
        set_color(12);
        cout << "\nKeep Practicing!\n";
    }
    print_line();
    set_color(7);
    add_high_score(player, score);
    system("pause");
}

int load_questions(const string& filename)
{
    ifstream f(filename.c_str());

    if (!f.is_open())
    {
        return 0;
    }
    q_count = 0;
    string line;
    while (true)
    {
        if (!getline(f, line))
        {
            break;
        }
        if (line.size() == 0)
        {
            continue;
        }
        q_text[q_count] = line;
        getline(f, q_opt1[q_count]);
        getline(f, q_opt2[q_count]);
        getline(f, q_opt3[q_count]);
        getline(f, q_opt4[q_count]);
        getline(f, line);
        q_ans[q_count] = atoi(line.c_str());
        getline(f, line);
        q_lvl[q_count] = atoi(line.c_str());
        q_count++;
        if (q_count >= max_total_questions)
        {
            break;
        }
    }
    f.close();
    return q_count;
}

void shuffle_play_indices(int arr[], int n)
{
    for (int i = 0; i < n; ++i)
    {
        int r = rand() % n;
        int temp = arr[i];
        arr[i] = arr[r];
        arr[r] = temp;
    }
}

string get_category_file(int cat)
{
    if (cat == 1)
    {
        return "science.txt";
    }
    if (cat == 2)
    {
        return "computer.txt";
    }
    if (cat == 3)
    {
        return "sports.txt";
    }
    if (cat == 4)
    {
        return "history.txt";
    }
    return "iq.txt";
}

string get_datetime()
{
    time_t t = time(NULL);
    char buffer[64];
    strftime(buffer, sizeof(buffer), "%c", localtime(&t));
    return string(buffer);
}

void add_high_score(const string& name, int score)
{
    ofstream f("high_scores.txt", ios::app);
    if (!f.is_open())
    {
        return;
    }
    f << name << " " << score << " " << get_datetime() << "\n";
    f.close();
}

bool file_exists(const string& name)
{
    ifstream f(name.c_str());
    bool ok = f.good();
    f.close();
    return ok;
}

int load_high_scores(string out_name[], int out_score[], string out_date[], int max_entries)
{
    ifstream f("high_scores.txt");
    if (!f.is_open())
    {
        return 0;
    }
    string name;
    int score;
    string rest;
    int count = 0;
    while (f >> name >> score)
    {
        getline(f, rest);
        out_name[count] = name;
        out_score[count] = score;
        out_date[count] = rest;
        count++;
        if (count >= max_entries)
        {
            break;
        }
    }
    f.close();
    return count;
}

void show_high_scores()
{
    system("cls");
    const int topn = 5;
    string names[topn];
    int scores[topn];
    string dates[topn];
    int got = load_high_scores(names, scores, dates, topn);
    if (got == 0)
    {
        set_color(12);
        cout << "\nNo High Scores Yet!\n";
        set_color(7);
        system("pause");
        return;
    }
    set_color(14);
    print_line();
    cout << "\t\tHIGH SCORES\n";
    print_line();
    for (int i = 0; i < got; ++i)
    {
        set_color(10 + (i % 5));
        cout << "\n";
        cout << i + 1 << ") "
            << names[i]
            << "   Score: "
            << scores[i]
            << "   Date: "
            << dates[i]
            << "\n";
    }
    set_color(7);
    cout << "\n";
    system("pause");
}