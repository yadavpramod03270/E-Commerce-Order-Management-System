#include "User.h"
User::User(int Id1, const string& N, const string& Em, string& Pas) :Id(Id1), Name(N), Email(Em), Password(Pas) {}

    int User:: getusrId()const { return Id; }
    string User:: getName()const { return Name; }
    string User:: getEmail()const { return Email; }
    string User:: getPassword()const { return Password; }

