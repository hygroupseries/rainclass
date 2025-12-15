#include <iostream>
#include <string>
#include <vector>
#include <deque>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>
#include <iomanip>

using namespace std;

template <class T>
class MyQueue
{
	deque<T> d;

public:
	void push(const T &t)
	{
		d.push_back(t);
	}
	void pop()
	{
		d.pop_front();
	}
	int size()
	{
		return d.size();
	}
	bool empty()
	{
		return d.empty();
	}
	T &front()
	{
		return *d.begin();
	}
	T &back()
	{
		return *(--d.end());
	}
	void display()
	{
		for (int i = 0; i < d.size(); ++i)
		{
			cout << d.at(i) << "\t";
		}
	}
};
class Player
{
public:
	string m_name;
	double m_score;
	Player(string name) : m_name(name), m_score(0.0) {}
	static bool comparePlayers(const Player &a, const Player &b)
	{
		return a.m_score > b.m_score; // 从大到小
	}
};
class CompetitionManager
{
private:
	deque<Player> m_players;
	const int JUDGE_COUNT = 10;
	const int PLAYER_COUNT = 3;

public:
	CompetitionManager()
	{
		srand(time(0));
		m_players.push_back(Player("选手A"));
		m_players.push_back(Player("选手B"));
		m_players.push_back(Player("选手C"));
	}
	void judgeScores()
	{
		cout << "--- 评委打分过程 ---" << endl;
		for (Player &player : m_players)
		{
			deque<int> scores;
			for (int i = 0; i < JUDGE_COUNT; ++i)
			{
				int score = 60 + rand() % 41;
				scores.push_back(score);
			}

			cout << player.m_name << " 原始分数: ";
			for (int score : scores)
			{
				cout << score << " ";
			}
			cout << endl;
			std::sort(scores.begin(), scores.end());

			scores.pop_front();
			scores.pop_back();

			cout << player.m_name << " 移除最高分和最低分后分数: ";
			for (int score : scores)
			{
				cout << score << " ";
			}
			cout << endl;
			double sum = std::accumulate(scores.begin(), scores.end(), 0.0);
			player.m_score = sum / (JUDGE_COUNT - 2);

			cout << player.m_name << " 最终平均分: " << player.m_score << endl;
			cout << "---" << endl;
		}
	}
	void rankAndShow()
	{
		std::sort(m_players.begin(), m_players.end(), Player::comparePlayers);

		cout << "\n--- 最终比赛排名 ---" << endl;
		cout << "排名\t选手姓名\t平均得分" << endl;
		for (size_t i = 0; i < m_players.size(); ++i)
		{
			cout << i + 1 << "\t"
				 << m_players[i].m_name << "\t\t"
				 << fixed << setprecision(2) << m_players[i].m_score << endl;
		}
	}

	void run()
	{
		judgeScores();
		rankAndShow();
	}
};
int main()
{
	MyQueue<int> myqueue;
	for (int i = 1; i <= 5; ++i)
	{
		myqueue.push(i);
	}
	cout << "原队列";
	myqueue.display();
	cout << endl;
	myqueue.pop();
	cout << "删除队头元素后";
	myqueue.display();
	cout << endl;
	myqueue.push(6);
	cout << "插入队尾元素6后";
	myqueue.display();
	cout << endl;
	cout << "当前队头元素";
	cout << myqueue.front() << endl;
	cout << "当前队尾元素";
	cout << myqueue.back() << endl;
	// 比赛管理
	CompetitionManager manager;
	manager.run();
	return 0;
}