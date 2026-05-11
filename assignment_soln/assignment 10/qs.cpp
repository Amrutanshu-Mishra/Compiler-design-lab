#include <bits/stdc++.h>
using namespace std;

int precedence(char op) {
    if (op == '=') return 1;
    if (op == '+' || op == '-') return 2;
    if (op == '*' || op == '/' || op == '%') return 3;
    return 0;
}

string toPostfix(string infix) {
    stack<char> st;
    string postfix = "";

    for (char c : infix) {
        if (isalnum(c)) {
            postfix += c;
        }
        else if (c == '(') {
            st.push(c);
        }
        else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                postfix += st.top();
                st.pop();
            }
            st.pop();
        }
        else {
            while (!st.empty() && precedence(st.top()) >= precedence(c)) {
                postfix += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    while (!st.empty()) {
        postfix += st.top();
        st.pop();
    }

    return postfix;
}

void generate3AC(string postfix) {
    stack<string> st;
    int tempCount = 1;

    for (char c : postfix) {
        if (isalnum(c)) {
            st.push(string(1, c));
        }
        else {
            string op2 = st.top(); st.pop();
            string op1 = st.top(); st.pop();

            string temp = "t" + to_string(tempCount++);
            cout << temp << " = " << op1 << " " << c << " " << op2 << endl;

            st.push(temp);
        }
    }
}

int main() {
    string expr;
    cout << "Enter expression: ";
    cin >> expr;

    string postfix = toPostfix(expr);
    generate3AC(postfix);

    return 0;
}