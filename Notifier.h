#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;
class Notifier {
public:
	virtual void notify(const string& str) = 0;
	virtual ~Notifier() = default;

};
class subscriber :public Notifier {
public:
	void notify(const string& str)override;
};
class Publisher {
	vector<unique_ptr<Notifier>>notifythem;
	string str;
public:

	void addsubscriber(unique_ptr<subscriber>sub);
	void notifyall(const string& msg);
};
