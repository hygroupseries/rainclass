#include <iostream>
#include <string>
#include <set>
#include <sstream>
#include <vector>
#include <map>

using namespace std;

class CEmployee
{
private:
    string name;
    string departname;

public:
    CEmployee(string name, string departname) : name(name), departname(departname)
    {
    }
    bool operator<(const CEmployee &e) const
    {
        int depart_compare = departname.compare(e.departname);

        if (depart_compare != 0)
        {
            return depart_compare < 0;
        }
        else
        {
            return name.compare(e.name) < 0;
        }
    }

    string GetName() const { return name; }
    string GetDepart() const { return departname; }
};
class CManage
{
    multiset<CEmployee> myset;

public:
    bool Add(const CEmployee &e)
    {
        myset.insert(e);
        return true;
    }

    void Show()
    {
        multiset<CEmployee>::iterator te = myset.begin();
        while (te != myset.end())
        {
            const CEmployee &obj = *te;
            cout << obj.GetDepart() << "\t" << obj.GetName() << endl;
            te++;
        }
    }
};
class CWord
{
private:
    string mainword;
    vector<string> vecword;

public:
    CWord(string strline)
    {
        istringstream in(strline);
        in >> mainword;
        string mid = "";
        while (!in.eof())
        {
            in >> mid;
            vecword.push_back(mid);
        }
    }
    string GetMainWord() { return mainword; }
    void Show()
    {
        cout << endl;
        cout << "单词是" << "\t" << mainword << endl;
        cout << "同义词是：" << "\t";
        for (int i = 0; i < vecword.size(); ++i)
        {
            cout << vecword[i] << "\t";
        }
        cout << endl;
    }
};
class CWordManage
{
    multimap<string, CWord> mymap;

public:
    bool Add(string strLine)
    {
        CWord word(strLine);
        pair<string, CWord> p(word.GetMainWord(), word);
        mymap.insert(p);
        return true;
    }
    void Show(string strFind)
    {
        multimap<string, CWord>::iterator itfind = mymap.find(strFind);
        if (itfind != mymap.end())
        {
            CWord &obj = (*itfind).second;
            obj.Show();
        }
        else
        {
            cout << strFind << "字典里没有记录同义词" << endl;
        }
    }
    void Show()
    {
        multimap<string, CWord>::iterator te = mymap.begin();
        while (te != mymap.end())
        {
            CWord &obj = (*te).second;
            obj.Show();
            te++;
        }
    }
};
int main()
{
    // 初始化员工对象
    CEmployee e1("qiaohaoyu", "人力部");
    CEmployee e2("shiyudong", "装配部");
    CEmployee e3("renyanyu", "制造部");
    CEmployee e4("weitao", "制造部");
    CEmployee e5("shibohua", "装配部");
    CEmployee e6("wangyongjing", "制造部");

    // 创建管理对象并添加员工
    CManage manage;
    manage.Add(e1);
    manage.Add(e2);
    manage.Add(e3);
    manage.Add(e4);
    manage.Add(e5);
    manage.Add(e6);

    // 显示排序后的员工列表
    cout << "--- 员工列表 (按部门和姓名排序) ---" << endl;
    manage.Show();
    // 词典
    string s[5] = {string("one single unique"), string("correct true right"),
                   string("near close"), string("happy please"), string("strong powerful")};
    CWordManage wmanage;
    for (int i = 0; i < 5; ++i)
    {
        wmanage.Add(s[i]);
    }
    wmanage.Show();
    wmanage.Show("near");
    wmanage.Show("good");
    return 0;
}
