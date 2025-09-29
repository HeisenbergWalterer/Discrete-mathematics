#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

// 函数声明
bool IsValidExpression(const string& expression);
vector<char> ExtractVariables(const string& expression);
bool IsOperator(char ch);
int GetPrecedence(char op);
bool ApplyOperator(char op, bool a, bool b = false);
string InfixToPostfix(const string& expression);
bool CalculatePostfix(const string& postfix, const vector<bool>& values, const vector<char>& variables);
void OutputTruthTable(const string& expression);
void OutputCanonicalForm(const vector<vector<bool>>& truthTable, const vector<char>& variables);
void OutputMNF(const vector<vector<bool>>& truthTable);
void OutputMDNF(const vector<vector<bool>>& truthTable);

// 检查表达式是否有效
bool IsValidExpression(const string& expression)
{
	int balance = 0;
	char previous = '\0';    // 用于记录前一个字符
	stack<char> parentheses; // 用于检查括号匹配

	for (char ch : expression)
	{
		// 检查是否包含非法字符（只能是字母、运算符和括号）
		if (!(isalpha(ch) || ch == '!' || ch == '&' || ch == '|' || ch == '^' || ch == '~' || ch == '(' || ch == ')')) {
			cout << "命题公式存在非法字符输入，请重新输入！" << endl;
			return false;
		}

		// 检查公式不能以二元运算符开始
		if (previous == '\0' && (ch == '&' || ch == '|' || ch == '~' || ch == '^'))
		{
			cout << "命题公式不能以二元运算符开始，请重新输入！" << endl;
			return false;
		}

		// 检查连续出现多个取非运算符（'!'）
		if (previous == '!' && ch == '!')
		{
			cout << "命题公式存在不合法的连续取非操作，请重新输入！" << endl;
			return false;
		}

		// 检查取非运算符前后是否合法，不能直接跟变量
		if (ch == '!' && isalpha(previous))
		{
			cout << "命题公式中取非运算符前不可连接变量，请重新输入！" << endl;
			return false;
		}

		// 检查括号前后是否连接正确
		if ((isalpha(ch) && previous == ')') || (ch == '(' && isalpha(previous)))
		{
			cout << "命题公式中变量与括号的连接不正确，请重新输入！" << endl;
			return false;
		}

		// 检查括号是否匹配
		if (ch == '(')
		{
			parentheses.push(ch);
			balance++; // 增加括号平衡计数
		}
		else if (ch == ')')
		{
			if (parentheses.empty())
			{
				cout << "命题公式括号不匹配，请重新输入！" << endl;
				return false;
			}
			parentheses.pop();
			balance--; // 减少括号平衡计数
		}

		// 检查二元运算符的前后连接
		if ((ch == '&' || ch == '|' || ch == '~' || ch == '^') &&
			(!isalpha(previous) && previous != ')'))
		{
			cout << "命题公式中每个二元运算符前后必须连接变量，请重新输入！" << endl;
			return false;
		}

		// 检查连续的变量（只支持单字符变量）
		if (isalpha(ch) && isalpha(previous))
		{
			cout << "命题公式仅适用于单字符变量，不适用于多字符变量，请重新输入！" << endl;
			return false;
		}

		previous = ch; // 更新前一个字符
	}

	// 检查公式是否以运算符结束
	if (previous == '&' || previous == '|' || previous == '~' || previous == '^' || previous == '!') {
		cout << "命题公式不能以运算符结尾，请重新输入！" << endl;
		return false;
	}

	// 检查括号是否匹配
	if (balance != 0)
	{
		cout << "命题公式括号不匹配，请重新输入！" << endl;
		return false;
	}

	return true; // 所有检查通过，返回有效
}

// 提取表达式中的变量
vector<char> ExtractVariables(const string& expression)
{
	vector<char> variables;
	for (char ch : expression)
	{
		if (isalpha(ch))
		{
			if (find(variables.begin(), variables.end(), ch) == variables.end()) // 判断ch是否已经存在与variables（后续可以考虑使用set优化
			{
				variables.push_back(ch);
			}
		}
	}
	return variables;
}

// 判断字符是否为运算符
bool IsOperator(char ch)
{
	return ch == '!' || ch == '&' || ch == '|' || ch == '^' || ch == '~';
}

// 获取运算符优先级
int GetPrecedence(char op)
{
	switch (op)
	{
	case '!': return 3;  // 非运算符
	case '&': return 2;  // 与运算符
	case '|': return 2;  // 或运算符
	case '^': return 1;  // 蕴含运算符
	case '~': return 1;  // 等值运算符
	default: return 0;
	}
}

// 布尔运算函数
bool ApplyOperator(char op, bool a, bool b)
{
	switch (op)
	{
	case '!': return !a;      // 非运算
	case '&': return a && b;  // 与运算
	case '|': return a || b;  // 或运算
	case '^': return !a || b; // 蕴含运算
	case '~': return a == b;  // 等值运算
	default: return false;
	}
}

// 将中缀表达式转换为后缀表达式
string InfixToPostfix(const string& expression)
{
	string postfix;
	vector<char> ops;

	for (char ch : expression)
	{
		if (isalpha(ch))
		{
			postfix += ch;  // 如果是字母，直接加入后缀表达式
		}
		else if (ch == '(')
		{
			ops.push_back(ch);  // 左括号入栈
		}
		else if (ch == ')')
		{
			while (!ops.empty() && ops.back() != '(')
			{
				postfix += ops.back();  // 弹出栈顶运算符
				ops.pop_back();
			}
			ops.pop_back();  // 弹出左括号
		}
		else if (IsOperator(ch))
		{
			while (!ops.empty() && GetPrecedence(ops.back()) >= GetPrecedence(ch))
			{
				postfix += ops.back();  // 弹出优先级较高的运算符
				ops.pop_back();
			}
			ops.push_back(ch);  // 当前运算符入栈
		}
	}

	while (!ops.empty())
	{
		postfix += ops.back();  // 将栈中剩余的运算符加入后缀表达式
		ops.pop_back();
	}

	return postfix;
}

// 计算后缀表达式的布尔值
bool CalculatePostfix(const string& postfix, const vector<bool>& values, const vector<char>& variables)
{
	vector<bool> stack;

	for (char ch : postfix)
	{
		if (isalpha(ch))
		{
			int index = find(variables.begin(), variables.end(), ch) - variables.begin();
			stack.push_back(values[index]);  // 将对应的布尔值压栈
		}
		else
		{
			if (ch == '!')
			{
				bool a = stack.back();
				stack.pop_back();
				stack.push_back(!a);  // 非运算（一元运算）
			}
			else {
				bool b = stack.back();
				stack.pop_back();
				bool a = stack.back();
				stack.pop_back();
				stack.push_back(ApplyOperator(ch, a, b));  // 二元运算
			}
		}
	}

	return stack.back();  // 返回栈顶结果
}

// 输出真值表
void OutputTruthTable(const string& expression)
{
	if (!IsValidExpression(expression))
	{
		return;
	}

	// 提取公式中的变量
	vector<char> variables = ExtractVariables(expression);
	int numVariables = variables.size();

	cout << "真值表如下：" << endl;
	// 输出表头
	for (char var : variables)
	{
		cout << var << " | ";
	}
	cout << "结果  " << endl;

	// 存储真值表数据
	vector<vector<bool>> truthTable;

	// 生成并输出每种布尔值组合的结果
	for (int i = 0; i < pow(2, numVariables); i++) // n个变量，即有2^n种布尔值组合
	{
		vector<bool> values(numVariables);
		for (int j = 0; j < numVariables; j++)  // 遍历所有遍历，按i的二进制表示为变量赋值
		{
			values[j] = ((i >> (numVariables - 1 - j)) & 1) == 1;  // 构造布尔值
			cout << values[j] << " | ";
		}

		string postfix = InfixToPostfix(expression);                 // 转换为后缀表达式
		bool result = CalculatePostfix(postfix, values, variables);  // 计算结果
		cout << result << "  " << endl;

		// 将每一行的布尔值结果和表达式结果存入真值表
		values.push_back(result);
		truthTable.push_back(values);
	}

	// 输出
	OutputCanonicalForm(truthTable, variables);
	OutputMNF(truthTable);  // 输出主合取范式
	OutputMDNF(truthTable); // 输出主析取范式
}

// 输出主合取范式（MNF）
void OutputMNF(const vector<vector<bool>>& truthTable)
{
	cout << "主合取范式 (MNF):  ";
	bool first = true;
	for (size_t i = 0; i < truthTable.size(); ++i)
	{
		if (!truthTable[i].back())  // 结果为假
		{
			// 指向倒数第二个元素
			auto it = truthTable[i].rbegin();
			advance(it, 1);
			int decimal = 0;

			for (int base = 1; it != truthTable[i].rend(); it++, base *= 2)
			{
				int value = static_cast<int>(*it);
				decimal += value * base;
			}

			if (!first) cout << " ∨ ";  // 使用析取符号
			first = false;
			cout << "M(" << decimal << ")";  // 输出行号
		}
	}
	cout << endl;
}

// 输出主析取范式（MDNF）
void OutputMDNF(const vector<vector<bool>>& truthTable)
{
	cout << "主析取范式 (MDNF): ";
	bool first = true;
	for (size_t i = 0; i < truthTable.size(); ++i)
	{
		if (truthTable[i].back())  // 结果为真
		{
			// 指向倒数第二个元素
			auto it = truthTable[i].rbegin();
			advance(it, 1);
			int decimal = 0;

			for (int base = 1; it != truthTable[i].rend(); it++, base *= 2)
			{
				int value = static_cast<int>(*it);
				decimal += value * base;
			}

			if (!first) cout << " ∧ ";  // 使用合取符号
			first = false;
			cout << "m(" << decimal << ")";  // 输出行号
		}
	}
	cout << endl;
}

void OutputCanonicalForm(const vector<vector<bool>>& truthTable, const vector<char>& variables)
{
	cout << "合取范式: ";

	// 遍历真值表
	bool first = true;
	for (const auto& row : truthTable)
	{
		// 如果结果为真，生成合取范式（row中的最后一个元素即该行的结果）
		if (row.back())
		{
			if (!first) cout << " & "; // 如果不是第一个，输出 & 
			first = false;

			cout << "(";
			for (size_t j = 0; j < row.size() - 1; ++j)
			{
				if (row[j])
				{
					cout << variables[j]; // 变量为真
				}
				else
				{
					cout << "!" << variables[j]; // 变量为假
				}
				if (j != row.size() - 2) cout << " & "; // 不是最后一个变量时输出 & 
			}
			cout << ")";
		}
	}

	cout << endl;

	cout << "析取范式: ";

	first = true;
	// 遍历真值表
	for (const auto& row : truthTable)
	{
		// 如果结果为假，生成析取范式
		if (!row.back())
		{
			if (!first) cout << " | "; // 如果不是第一个，输出 |
			first = false;

			cout << "(";
			for (size_t j = 0; j < row.size() - 1; ++j)
			{
				if (!row[j])
				{
					cout << variables[j]; // 变量为假
				}
				else
				{
					cout << "!" << variables[j]; // 变量为真
				}
				if (j != row.size() - 2) cout << " | "; // 不是最后一个变量时输出 | 
			}
			cout << ")";
		}
	}

	cout << endl;
}

int main()
{
	cout << "***************************************\n";
	cout << "**                                   **\n";
	cout << "**         欢迎进入逻辑运算软件      **\n";
	cout << "**   (可运算真值表,主范式,支持括号)  **\n";
	cout << "**                                   **\n";
	cout << "**              用!表示非            **\n";
	cout << "**              用&表示与            **\n";
	cout << "**              用|表示或            **\n";
	cout << "**             用^表示蕴含           **\n";
	cout << "**             用~表示等值           **\n";
	cout << "**                                   **\n";
	cout << "***************************************\n\n";
	cout << "Please enter a legitimate proposition formula: " << endl;

	string expression;

	// 输入命题公式，直到公式有效为止
	while (true)
	{
		cout << "请输入命题公式: " << endl;
		cin >> expression;
		cout << endl;
		if (IsValidExpression(expression)) break;
	}
	vector<char> variables = ExtractVariables(expression);
	cout << "命题公式: " << expression << endl;
	cout << "变量个数为：" << variables.size() << endl;
	// 输出真值表和合取范式、析取范式
	OutputTruthTable(expression);

	// 是否退出程序
	char choice;
	do {
		cout << "是否退出程序 [y/n]: ";
		cin >> choice;
		choice = tolower(choice);  // 将输入转换为小写
	} while (choice != 'y' && choice != 'n');  // 限制输入只能是'y'或'n'

	if (choice == 'y')
	{
		cout << "程序结束，感谢使用！" << endl;
	}
	else {
		cout << "程序重新开始..." << endl;
		main();  // 如果用户选择不退出，递归调用main()重新开始
	}

	return 0;
}