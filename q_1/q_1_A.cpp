#include <iostream> 

using namespace std;

char getInput(const char* prompt);         // 获取有效输入 ('1' 或 '0')
void performLogicOperations(int P, int Q); // 执行逻辑运算并输出结果
bool continueOperation();                  // 判断是否继续运算

int main()
{
    // 欢迎界面
    cout << "***************************************" << endl;
    cout << "**                                   **" << endl;
    cout << "**                                   **" << endl;
    cout << "**        欢迎进入逻辑运算程序       **" << endl;
    cout << "**                                   **" << endl;
    cout << "**                                   **" << endl;
    cout << "***************************************\n" << endl;

    while (true)
    {
        // 获取 p 和 q 的输入
        char p = getInput("请输入 p 的值 (1或0), 以回车结束: ");
        char q = getInput("请输入 q 的值 (1或0), 以回车结束: ");

        // 将字符 '1' 和 '0' 转换为整数 1 和 0
        int P = p - '0';
        int Q = q - '0';

        // 执行逻辑运算
        performLogicOperations(P, Q);

        // 判断是否继续
        if (!continueOperation())
        {
            cout << "程序结束，感谢使用！" << endl;
            break;
        }
    }
    return 0;
}

// 获取有效输入函数
char getInput(const char* prompt)
{
    char input;
    do
    {
        cout << prompt; // 输出提示语
        cin >> input;
        if (input != '1' && input != '0')
        {
            cout << "输入无效，请输入 1 或 0！" << endl;
        }
    } while (input != '1' && input != '0');

    return input;
}

// 执行逻辑运算函数
void performLogicOperations(int P, int Q)
{
    cout << "\n逻辑运算结果：  " << endl;
    cout << "合取 (p /\\ q):   " << (P && Q) << endl;
    cout << "析取 (p \\/ q):   " << (P || Q) << endl;
    cout << "条件 (p -> q):    " << ((!P) || Q) << endl;
    cout << "双条件 (p <-> q): " << (P == Q) << endl;
}

// 判断是否继续运算函数
bool continueOperation()
{
    char choice;
    do
    {
        cout << "\n是否继续运算？(y/n): ";
        cin >> choice;
        if (choice == 'y')
        {
            return true; // 继续运算
        }
        else if (choice == 'n')
        {
            return false; // 停止运算
        }
        else
        {
            cout << "输入无效，请输入 y 或 n！" << endl;
        }
    } while (true);
}
