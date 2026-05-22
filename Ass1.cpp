#include <iostream>
#include <string>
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
        arr[++top] = x;
    }

    string pop()
    {
        return arr[top--];
    }

    string peek()
    {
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
        return 2;
    if (op == "+" || op == "-")
        return 1;
    return 0;
}

bool isdigit(char ch)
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
    return isletter(ch) || isdigit(ch);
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
            return i;
    }
    return -1;
}

int main()
{
    string exp;
    getline(cin, exp);

    Stack ops;
    Stack postfix;
    Stack brackets;

    string names[100];
    int values[100];
    int varcount = 0;

    for (int i = 0; i < exp.length(); i++)
    {
        if (exp[i] == ' ')
        {
            continue;
        }

        if (isdigit(exp[i]))
        {
            string num = "";
            while (i < exp.length() && isdigit(exp[i]))
            {
                num += exp[i];
                i++;
            }
            i--;
            postfix.push(num);
        }
        else if (isletter(exp[i]))
        {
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
        }
        else if (isopen(exp[i]))
        {
            string temp = "";
            temp += exp[i];

            ops.push(temp);
            brackets.push(temp);
        }
        else if (isclose(exp[i]))
        {
            if (brackets.empty() || !matched(brackets.peek()[0], exp[i]))
            {
                cerr << "Syntax error" << endl;
                return 1;
            }

            while (!ops.empty() && !isopen(ops.peek()[0]))
            {
                postfix.push(ops.pop());
            }

            ops.pop();
            brackets.pop();
        }
        else if (exp[i] == '+' || exp[i] == '-' || exp[i] == '*' || exp[i] == '/')
        {
            string op = "";
            op += exp[i];

            while (!ops.empty() && !isopen(ops.peek()[0]) &&
                   precedence(ops.peek()) >= precedence(op))
            {
                postfix.push(ops.pop());
            }

            ops.push(op);
        }
        else
        {
            cerr << "Syntax error" << endl;
            return 1;
        }
    }

    if (!brackets.empty())
    {
        cerr << "Syntax error" << endl;
        return 1;
    }

    while (!ops.empty())
    {
        postfix.push(ops.pop());
    }

    string post[200];
    int postcount = postfix.size();

    for (int i = postcount - 1; i >= 0; i--)
    {
        post[i] = postfix.pop();
    }

    for (int i = 0; i < varcount; i++)
    {
        cerr << "Enter value for " << names[i] << ": ";
        cin >> values[i];
    }

    for (int i = 0; i < postcount; i++)
    {
        if (i != 0)
            cerr << " ";
        cerr << post[i];
    }
    cerr << endl;

    Stack eval;

    for (int i = 0; i < postcount; i++)
    {
        string t = post[i];

        if (isdigit(t[0]))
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
                ans = a + b;
            else if (t == "-")
                ans = a - b;
            else if (t == "*")
                ans = a * b;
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