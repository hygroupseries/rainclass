#include <iostream>
#include <iomanip>
#include <string>
#include <set>
#include <algorithm>

using namespace std;

class Student
{
private:
    string m_strNO;
    string m_strName;

public:
    Student(string no, string name) : m_strNO(no), m_strName(name) {}
    bool operator<(const Student &s) const
    {

        int mark = m_strNO.compare(s.m_strNO);
        return mark < 0;
    }
    string GetNO() const { return m_strNO; }
    string GetName() const { return m_strName; }
};
ostream &operator<<(ostream &os, const Student &s)
{
    os << s.GetNO() << "\t" << s.GetName();
    return os;
}

template <class T, class Pred = less<T>, class A = allocator<T>>
class MySet : public set<T, Pred, A>
{
public:
    MySet(const T *first, const T *last) : set<T, Pred, A>(first, last)
    {
    }
    void add(MySet &second)
    {
        typename MySet::iterator te = second.begin();
        while (te != second.end())
        {
            this->insert(*te);
            te++;
        }
    }

    void Intersection(MySet &second)
    {
        set<T> mid;
        typename MySet::iterator te = this->begin();
        while (te != this->end())
        {
            if (second.find(*te) != second.end())
            {
                mid.insert(*te);
            }
            te++;
        }
        static_cast<set<T> &>(*this).swap(mid);
    }

    void Difference(MySet &second)
    {
        set<T> mid;
        typename MySet::iterator te = this->begin();
        while (te != this->end())
        {
            if (second.find(*te) == second.end())
            {
                mid.insert(*te);
            }
            te++;
        }

        static_cast<set<T> &>(*this).swap(mid);
    }

    void Show()
    {
        typename MySet::iterator te = this->begin();
        while (te != this->end())
        {
            cout << *te << endl;
            te++;
        }
    }
};

int main()
{
    Student s[2] = {
        Student("1001", "java"),
        Student("1002", "python")};
    Student t[3] = {
        Student("1001", "java"),
        Student("1003", "linux"),
        Student("1004", "c++")};

    MySet<Student> m1(s, s + 2);
    MySet<Student> m2(t, t + 3);

    cout << "原始m1集合:" << endl;
    m1.Show();
    cout << "原始m2集合:" << endl;
    m2.Show();

    cout << "\nm1并m2为:" << endl;
    m1.add(m2);
    m1.Show();

    MySet<Student> m3(s, s + 2);
    MySet<Student> m4(t, t + 3);

    cout << "\nm3交m4为:" << endl;
    m3.Intersection(m4);
    m3.Show();

    MySet<Student> m5(s, s + 2);
    MySet<Student> m6(t, t + 3);

    cout << "\nm5差m6为 (m5 - m6):" << endl;
    m5.Difference(m6);
    m5.Show();

    return 0;
}
