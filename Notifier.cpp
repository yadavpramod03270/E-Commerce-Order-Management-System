#include "Notifier.h"


	void subscriber:: notify(const string& str) {
		cout << "Order Status : " << str << endl;
	}



	void Publisher:: addsubscriber(unique_ptr<subscriber>sub) {
		notifythem.push_back(std::move(sub));
	}
	void Publisher:: notifyall(const string& msg) {
		for (const auto& x : notifythem) {
			x->notify(msg);
		}
	}
