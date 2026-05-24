#pragma once
#include <iostream>
#include <string>
using namespace std;

class User {
    int Id;
    string Name;
    string Email;
    string  Password;
public:

    User(int Id1, const string& N, const string& Em, string& Pas);

    int getusrId()const;
    string getName()const;
    string getEmail()const;
    string getPassword()const;

};
