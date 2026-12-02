#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

void gotoxy(int x, int y)
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

template <typename T, int Capacity = 100>
class Stack
{
private:
    T values[Capacity];
    int topIndex = -1;

public:
    bool isFull() const
    {
        return topIndex == Capacity - 1;
    }

    bool isEmpty() const
    {
        return topIndex == -1;
    }

    bool push(const T& value)
    {
        if (isFull())
        {
            return false;
        }

        values[++topIndex] = value;
        return true;
    }

    bool pop(T& result)
    {
        if (isEmpty())
        {
            return false;
        }

        result = values[topIndex--];
        return true;
    }

    bool peek(T& result) const
    {
        if (isEmpty())
        {
            return false;
        }

        result = values[topIndex];
        return true;
    }
};

using CharStack = Stack<char>;
using StringStack = Stack<string>;

bool matches(char opening, char closing)
{
    switch (opening)
    {
    case '(':
        return closing == ')';
    case '[':
        return closing == ']';
    case '{':
        return closing == '}';
    default:
        return false;
    }
}

bool isBalanced(string code)
{
    CharStack delimiters;

    for (char character : code)
    {
        switch (character)
        {
        case '(':
        case '[':
        case '{':
            if (!delimiters.push(character))
            {
                return false;
            }
            break;
        case ')':
        case ']':
        case '}':
        {
            char topChar;
            if (!delimiters.peek(topChar))
            {
                return false;
            }
            if (!matches(topChar, character))
            {
                return false;
            }
            delimiters.pop(topChar);
            break;
        }
        default:
            break;
        }
    }

    return delimiters.isEmpty();
}

void checkExpression(int num, string code, int row)
{
    gotoxy(25, row);
    cout << "Expression " << num << ": \"" << code << "\" -> ";

    if (isBalanced(code))
    {
        cout << "BALANCED";
        return;
    }

    CharStack delimiters;
    for (char character : code)
    {
        if (character == '(' || character == '[' || character == '{')
        {
            delimiters.push(character);
        }
        if (character == ')' || character == ']' || character == '}')
        {
            char topChar;
            if (!delimiters.peek(topChar) || !matches(topChar, character))
            {
                cout << "UNBALANCED (Mismatched bracket)";
                return;
            }
            delimiters.pop(topChar);
        }
    }

    cout << "UNBALANCED (Unclosed delimiter)";
}

void mainMenu()
{
    system("cls");
    gotoxy(40, 5);
    cout << "=== MAIN MENU ===";
    gotoxy(40, 7);
    cout << "1. Task A: Delimiter Validator";
    gotoxy(40, 8);
    cout << "2. Task B: Undo Manager";
    gotoxy(40, 9);
    cout << "3. Exit";
    gotoxy(40, 11);
    cout << "Choice: ";
}

void taskBMenu()
{
    system("cls");
    gotoxy(40, 5);
    cout << "=== TASK B: UNDO MANAGER ===";
    gotoxy(40, 7);
    cout << "1. Perform Action";
    gotoxy(40, 8);
    cout << "2. Undo Action";
    gotoxy(40, 9);
    cout << "3. Peek Last Action";
    gotoxy(40, 10);
    cout << "4. Back to Main Menu";
    gotoxy(40, 12);
    cout << "Choice: ";
}

int main()
{
    StringStack actions;
    char mainChoice;
    bool running = true;

    while (running)
    {
        mainMenu();

        if (!(cin >> mainChoice))
        {
            break;
        }
        cin.ignore(1000, '\n');

        switch (mainChoice)
        {
        case '1':
        {
            system("cls");
            gotoxy(35, 5);
            cout << "=== TASK A: DELIMITER VALIDATOR ===";
            checkExpression(1, "if (arr[0] == {1, 2}) { return true; }", 7);
            checkExpression(2, "while (x < 10] { x++; }", 8);
            checkExpression(3, "void func(int a {", 9);

            gotoxy(35, 11);
            system("pause");
            break;
        }
        case '2':
        {
            char taskBChoice;
            bool inTaskB = true;

            while (inTaskB)
            {
                taskBMenu();

                if (!(cin >> taskBChoice))
                {
                    inTaskB = false;
                    break;
                }
                cin.ignore(1000, '\n');

                switch (taskBChoice)
                {
                case '1':
                {
                    system("cls");
                    gotoxy(40, 5);
                    cout << "Enter action: ";
                    string action;
                    getline(cin, action);

                    if (action.empty())
                    {
                        gotoxy(40, 7);
                        cout << "Error: Action cannot be empty.\n";
                        gotoxy(40, 9);
                        system("pause");
                        break;
                    }

                    if (!actions.push(action))
                    {
                        gotoxy(40, 7);
                        cout << "Action history full (Stack Overflow prevented).\n";
                        gotoxy(40, 9);
                        system("pause");
                        break;
                    }

                    gotoxy(40, 7);
                    cout << "Action added.\n";
                    gotoxy(40, 9);
                    system("pause");
                    break;
                }
                case '2':
                {
                    system("cls");
                    string undoneAction;

                    if (!actions.pop(undoneAction))
                    {
                        gotoxy(40, 5);
                        cout << "Nothing to undo (Stack Underflow prevented).\n";
                        gotoxy(40, 7);
                        system("pause");
                        break;
                    }

                    gotoxy(40, 5);
                    cout << "Undid action: " << undoneAction << '\n';
                    gotoxy(40, 7);
                    system("pause");
                    break;
                }
                case '3':
                {
                    system("cls");
                    string topAction;

                    if (!actions.peek(topAction))
                    {
                        gotoxy(40, 5);
                        cout << "No actions to view (Stack is empty).\n";
                        gotoxy(40, 7);
                        system("pause");
                        break;
                    }

                    gotoxy(40, 5);
                    cout << "Most recent action: " << topAction << '\n';
                    gotoxy(40, 7);
                    system("pause");
                    break;
                }
                case '4':
                {
                    inTaskB = false;
                    break;
                }
                default:
                {
                    gotoxy(40, 14);
                    cout << "Invalid choice. Choose 1-4.\n";
                    gotoxy(40, 16);
                    system("pause");
                    break;
                }
                }
            }
            break;
        }
        case '3':
        {
            system("cls");
            gotoxy(40, 5);
            cout << "Exiting program...\n";
            running = false;
            break;
        }
        default:
        {
            gotoxy(40, 13);
            cout << "Invalid choice. Choose 1-3.\n";
            gotoxy(40, 15);
            system("pause");
            break;
        }
        }
    }

    return 0;
}