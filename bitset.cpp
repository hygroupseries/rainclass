#include <iostream>
#include <iomanip>
#include <string>
#include <bitset>
#include <vector>
#include <fstream>

using namespace std;

template <size_t N>
class MyAttend
{
    int month;
    bitset<N> b;

public:
    MyAttend(int month, string strAttend) : month(month), b(strAttend)
    {
    }
    int GetMonth() { return month; }
    int GetAttendDays() { return b.count(); }
};
class Student
{
    string name;
    vector<MyAttend<31>> v;

public:
    Student(string name)
    {
        this->name = name;
    }
    void Add(MyAttend<31> &m)
    {
        v.push_back(m);
    }
    void ShowAttendDays()
    {
        cout << "姓名：" << name << endl;
        cout << "月份\t出勤天数" << endl;
        for (int i = 0; i < v.size(); ++i)
        {
            MyAttend<31> &m = v.at(i);
            int month = m.GetMonth();
            int days = m.GetAttendDays();
            cout << month << "\t" << days << endl;
        }
    }
};
template <size_t N>
class MyNum
{
public:
    bitset<N> b;
    void Set(int ary[], int nSize)
    {
        b.reset();
        for (int i = 0; i < nSize; ++i)
        {
            b.set(ary[i] - 1, 1);
        }
    }
};
int main()
{
    // 出勤管理
    Student stud1("qiaohaoyu");
    string s1 = "1111100111110011111001111100111";
    string s2 = "1111100111110011111001111100";
    MyAttend<31> m1(1, s1);
    MyAttend<31> m2(2, s2);
    stud1.Add(m1);
    stud1.Add(m2);
    stud1.ShowAttendDays();
    // 压缩数组
    int a[6][10] = {
        {1, 2, 3, 4, 5, 6, 7, 8, 9, 10},
        {1, 3, 4, 5, 6, 7, 8, 9, 10, 12},
        {2, 4, 6, 8, 10, 13, 15, 18, 19, 20},
        {1, 5, 6, 8, 9, 10, 12, 14, 18, 20},
        {3, 6, 7, 10, 14, 15, 16, 17, 18, 19},
        {1, 6, 8, 9, 10, 12, 15, 17, 18, 19}};
    ofstream out(".\\data.txt");
    MyNum<24> m;
    for (int i = 0; i < 6; i++)
    {
        m.Set(a[i], 10);
        out.write((char *)&m.b, 3);
        cout << i << "\t";
    }
    cout << endl;
    out.close();

    return 0;
}
