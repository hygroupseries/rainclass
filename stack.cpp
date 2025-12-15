#include <iostream>
#include <iomanip>
#include <string>
#include <stack>
#include <map>
#include <vector>

using namespace std;

bool isBracketMatching(const string &s)
{
    stack<char> bracketStack;
    map<char, char> matchingMap = {
        {')', '('},
        {']', '['},
        {'}', '{'}};
    for (char c : s)
    {
        if (c == '(' || c == '[' || c == '{')
        {
            bracketStack.push(c);
        }
        else if (c == ')' || c == ']' || c == '}')
        {
            if (bracketStack.empty())
            {
                return false;
            }
            char topBracket = bracketStack.top();
            bracketStack.pop();
            if (topBracket != matchingMap[c])
            {
                return false;
            }
        }
    }

    return bracketStack.empty();
}

int main()
{
    string s1 = "{[()]}{}}";
    string s2 = "([{}])()))";
    string s3 = "([)]{}[])";
    string s4 = "{[}{}}";
    string s5 = "{[()]}";
    string s6 = "){}()";
    string s7 = "";

    cout << "字符串: " << s1 << " -> " << (isBracketMatching(s1) ? "匹配成功" : "匹配失败") << endl;
    cout << "字符串: " << s2 << " -> " << (isBracketMatching(s2) ? "匹配成功" : "匹配失败") << endl;
    cout << "字符串: " << s3 << " -> " << (isBracketMatching(s3) ? "匹配成功" : "匹配失败") << endl;
    cout << "字符串: " << s4 << " -> " << (isBracketMatching(s4) ? "匹配成功" : "匹配失败") << endl;
    cout << "字符串: " << s5 << " -> " << (isBracketMatching(s5) ? "匹配成功" : "匹配失败") << endl;
    cout << "字符串: " << s6 << " -> " << (isBracketMatching(s6) ? "匹配成功" : "匹配失败") << endl;
    cout << "字符串: " << s7 << " -> " << (isBracketMatching(s7) ? "匹配成功" : "匹配失败") << endl;
    return 0;
}
