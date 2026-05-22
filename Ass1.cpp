#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

class Stack
{
public:
    string arr[200];
    int top;

    Stack()
    {
        top = -1;
    }

    void push(string x)
    {
        if (top >= 199)
        {
            cerr << "Syntax error" << endl;
            exit(1);
        }
        arr[++top] = x;
    }

    string pop()
    {
        if (top == -1)
        {
            cerr << "Logical error" << endl;
            exit(3);
        }
        return arr[top--];
    }

    string peek()
    {
        if (top == -1)
        {
            return "";
        }
        return arr[top];
    }

    bool empty()
    {
        return top == -1;
    }

    int size()
    {
        return top + 1;
    }
};

int precedence(string op)
{
    if (op == "*" || op == "/")
    {
        return 2;
    }
    if (op == "+" || op == "-")
    {
        return 1;
    }
    return 0;
}

bool isdigit2(char ch)
{
    return ch >= '0' && ch <= '9';
}

bool isletter(char ch)
{
    return (ch >= 'a' && ch <= 'z') ||
           (ch >= 'A' && ch <= 'Z') ||
           ch == '_';
}

bool isnamechar(char ch)
{
    return isletter(ch) || isdigit2(ch);
}

bool isopen(char ch)
{
    return ch == '(' || ch == '[' || ch == '{';
}

bool isclose(char ch)
{
    return ch == ')' || ch == ']' || ch == '}';
}

bool matched(char open, char close)
{
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

int findvar(string names[], int count, string name)
{
    for (int i = 0; i < count; i++)
    {
        if (names[i] == name)
        {
            return i;
        }
    }
    return -1;
}

int main()
{
    string exp;
    getline(cin, exp);

    Stack ops;
    Stack postfix;

    string names[100];
    int values[100];
    int varcount = 0;

    int expect = 0;

    for (int i = 0; i < exp.length(); i++)
    {
        if (exp[i] == ' ')
        {
            continue;
        }

        if (isdigit2(exp[i]))
        {
            if (expect == 1)
            {
                cerr << "Syntax error" << endl;
                return 1;
            }

            string num = "";
            while (i < exp.length() && isdigit2(exp[i]))
            {
                num += exp[i];
                i++;
            }
            i--;

            postfix.push(num);
            expect = 1;
        }
        else if (isletter(exp[i]))
        {
            if (expect == 1)
            {
                cerr << "Syntax error" << endl;
                return 1;
            }

            string name = "";
            while (i < exp.length() && isnamechar(exp[i]))
            {
                name += exp[i];
                i++;
            }
            i--;

            postfix.push(name);

            if (findvar(names, varcount, name) == -1)
            {
                names[varcount] = name;
                varcount++;
            }

            expect = 1;
        }
        else if (isopen(exp[i]))
        {
            if (expect == 1)
            {
                cerr << "Syntax error" << endl;
                return 1;
            }

            string temp = "";
            temp += exp[i];
            ops.push(temp);
            expect = 0;
        }
        else if (isclose(exp[i]))
        {
            if (expect == 0)
            {
                cerr << "Syntax error" << endl;
                return 1;
            }

            bool found = false;

            while (!ops.empty())
            {
                string top = ops.peek();

                if (isopen(top[0]))
                {
                    if (!matched(top[0], exp[i]))
                    {
                        cerr << "Syntax error" << endl;
                        return 1;
                    }
                    ops.pop();
                    found = true;
                    break;
                }
                else
                {
                    postfix.push(ops.pop());
                }
            }

            if (!found)
            {
                cerr << "Syntax error" << endl;
                return 1;
            }

            expect = 1;
        }
        else if (exp[i] == '+' || exp[i] == '-' || exp[i] == '*' || exp[i] == '/')
        {
            if (expect == 0)
            {
                cerr << "Syntax error" << endl;
                return 1;
            }

            string op = "";
            op += exp[i];

            while (!ops.empty() && !isopen(ops.peek()[0]) &&
                   precedence(ops.peek()) >= precedence(op))
            {
                postfix.push(ops.pop());
            }

            ops.push(op);
            expect = 0;
        }
        else
        {
            cerr << "Syntax error" << endl;
            return 1;
        }
    }

    if (expect == 0)
    {
        cerr << "Syntax error" << endl;
        return 1;
    }

    while (!ops.empty())
    {
        if (isopen(ops.peek()[0]))
        {
            cerr << "Syntax error" << endl;
            return 1;
        }
        postfix.push(ops.pop());
    }

    string post[200];
    int postcount = postfix.size();

    for (int i = postcount - 1; i >= 0; i--)
        {
            post[i] = postfix.pop();
        }

    for (int i = 0; i < postcount; i++)
    {
        if (i != 0)
        {
            cout << " ";
        }
        cout << post[i];
    }
    cout << endl;

    for (int i = 0; i < varcount; i++)
    {
        cerr << "Enter value for " << names[i] << ": ";
        cin >> values[i];
    }

    Stack eval;

    for (int i = 0; i < postcount; i++)
    {
        string t = post[i];

        if (isdigit2(t[0]))
        {
            eval.push(t);
        }
        else if (isletter(t[0]))
        {
            int index = findvar(names, varcount, t);
            eval.push(to_string(values[index]));
        }
        else
        {
            if (eval.size() < 2)
            {
                cerr << "Logical error" << endl;
                return 3;
            }

            int b = stoi(eval.pop());
            int a = stoi(eval.pop());
            int ans = 0;

            if (t == "+")
            {
                ans = a + b;
            }
            else if (t == "-")
            {
                ans = a - b;
            }
            else if (t == "*")
            {
                ans = a * b;
            }
            else if (t == "/")
            {
                if (b == 0)
                {
                    cerr << "Runtime error" << endl;
                    return 2;
                }
                ans = a / b;
            }

            eval.push(to_string(ans));
        }
    }

    if (eval.size() != 1)
    {
        cerr << "Logical error" << endl;
        return 3;
    }

    cout << eval.pop() << endl;

    return 0;
}
