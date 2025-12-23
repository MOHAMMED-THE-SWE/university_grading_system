#ifndef MODULE_H
#define MODULE_H

#include <string>
using namespace std;

class Module {
private:
    string code;
    int credit;
    string name;

public:
    Module() {}
    Module(const string& code, int credit, const string& name);

    string getCode() const;
    int getCredit() const;
    string getName() const;
};

#endif
