#include <iostream>
#include <iomanip>
#include <list>
#include <string>
#include <algorithm>

using namespace std;

class Student
{
private:
    string m_strNO;
    string m_strName;
    string m_strUniversity;
    int m_nTotal;

public:
    Student(string strNO, string strName, string strUniversity, int nTotal) : m_strNO(strNO), m_strName(strName), m_strUniversity(strUniversity), m_nTotal(nTotal) {}

    bool operator<(const Student &s) const
    {
        return m_strNO < s.GetNO();
    }
    bool operator==(const Student &s) const
    {
        return m_strNO == s.GetNO();
    }

    string GetNO() const { return m_strNO; }
    string GetName() const { return m_strName; }
    string GetUniversity() const { return m_strUniversity; }
    int GetTotal() const { return m_nTotal; }
};

ostream &operator<<(ostream &os, const Student &s)
{
    os << s.GetNO() << "\t" << s.GetName() << "\t" << s.GetUniversity() << "\t" << s.GetTotal();
    return os;
}

typedef list<Student> LIStSTUD;
class StudManage
{
private:
    LIStSTUD m_stlList;

public:
    bool Add(const Student &s)
    {
        m_stlList.push_back(s);
        return true;
    }

    bool Merge(StudManage &stud)
    {
        m_stlList.sort();
        stud.m_stlList.sort();
        m_stlList.merge(stud.m_stlList);

        m_stlList.unique();
        return true;
    }

    void Show() const
    {
        cout << "--- List Content (Sorted & Unique) ---" << endl;
        for (LIStSTUD::const_iterator it = m_stlList.begin(); it != m_stlList.end(); ++it)
        {
            cout << *it << endl;
        }
    }
};

int main()
{
    StudManage sm1;
    StudManage sm2;

    Student s1("10001", "zhanzhao", "tsinghua", 670);
    Student s2("10002", "zhongnanshang", "peking", 660);
    Student s3("10003", "wangyuan", "shanxi", 650);
    Student s4("10004", "dingzheng", "blackhorse", 640);
    Student s5("10005", "caixukun", "shandon", 630);

    sm1.Add(s1); // 10001
    sm1.Add(s5); // 10005
    sm2.Add(s2); // 10002
    sm2.Add(s5); // 10005 (重复)
    sm2.Add(s4); // 10004
    sm2.Add(s3); // 10003
    sm2.Add(s1); // 10001 (重复)

    sm1.Merge(sm2);

    sm1.Show(); // 10001, 10002, 10003, 10004, 10005

    return 0;
}
