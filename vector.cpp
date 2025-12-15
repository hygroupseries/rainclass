#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class Student
{
public:
    string m_strNO;
    string m_strName;
    string m_strSex;
    string m_strDate;

public:
    Student(string strNO, string strName, string strSex, string strDate)
        : m_strNO(strNO), m_strName(strName), m_strSex(strSex), m_strDate(strDate) {}
    void Display() const
    {
        cout << m_strNO << " | " << m_strName << " | " << m_strSex << " | " << m_strDate << endl;
    }
};

class StuCollect
{
    vector<Student> m_vStud;

public:
    void Add(const Student &s)
    {
        m_vStud.push_back(s);
    }
    Student *Find(const string &strNO)
    {
        auto it = std::find_if(m_vStud.begin(), m_vStud.end(),
                               [&strNO](const Student &s)
                               {
                                   return s.m_strNO == strNO;
                               });

        if (it != m_vStud.end())
        {
            return &(*it); // 返回找到的元素的地址
        }
        else
        {
            return nullptr; // 没找到返回空指针 (nullptr 优于 NULL)
        }
    }

    void ShowAll() const
    {
        for (const auto &s : m_vStud)
        {
            s.Display();
        }
    }
};

class Book
{
public: // 暴露成员方便 Writer 访问
    string m_strBookNO;
    string m_strBookName;
    string m_strPublic;

public:
    Book(string strNO, string strName, string strPublic)
        : m_strBookNO(strNO), m_strBookName(strName), m_strPublic(strPublic) {}
    void Display() const
    {
        cout << "  - ISBN: " << m_strBookNO << ", Name: " << m_strBookName << ", Publisher: " << m_strPublic << endl;
    }
};

class Writer
{
    string m_strWriterNO;
    string m_strWriterName;
    vector<Book> m_vecBook;

public:
    Writer(string strNO, string strName)
        : m_strWriterNO(strNO), m_strWriterName(strName) {}
    void AddBook(const Book &book)
    {
        m_vecBook.push_back(book);
    }
    void Display() const
    {
        cout << "Writer NO: " << m_strWriterNO << ", Name: " << m_strWriterName << endl;
        if (!m_vecBook.empty())
        {
            cout << "  Books Written:" << endl;
            for (const auto &book : m_vecBook)
            {
                book.Display();
            }
        }
        else
        {
            cout << "  (No books recorded)" << endl;
        }
    }
};

class WriterCollect
{
    vector<Writer> m_vecWriter;

public:
    void AddWriter(const Writer &writer)
    {
        m_vecWriter.push_back(writer);
    }
    void ShowAll() const
    {
        cout << "\n--- All Writers and their Books ---" << endl;
        for (const auto &writer : m_vecWriter)
        {
            writer.Display();
        }
    }
};

int main()
{
    cout << "--- 学生管理测试 ---" << endl;
    Student s1("1001", "qiaohaoyu", "boy", "2005-10-10");
    Student s2("1002", "java", "boy", "1995-6-10");
    Student s3("1003", "leehui", "boy", "1977-11-15");

    StuCollect s;
    s.Add(s1);
    s.Add(s2);
    s.Add(s3);
    cout << "所有学生：" << endl;
    s.ShowAll();
    cout << "\n查找学生 1002：" << endl;
    Student *ps = s.Find("1002");
    if (ps)
    {
        ps->Display();
    }
    else
    {
        cout << "未找到学生 1002" << endl;
    }
    cout << "\n--- 图书/作者管理测试 ---" << endl;

    Writer w1("1001", "qiaohaoyu");
    Book b1("b001", "aaa", "Public Publisher A");
    Book b2("b002", "bbb", "Public Publisher B");
    w1.AddBook(b1);
    w1.AddBook(b2);

    Writer w2("1002", "java");
    Book b3("b003", "ccc", "Public Publisher C");
    w2.AddBook(b3);

    WriterCollect collect;
    collect.AddWriter(w1);
    collect.AddWriter(w2);

    collect.ShowAll();

    return 0;
}
