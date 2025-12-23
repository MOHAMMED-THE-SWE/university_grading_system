#include "Module.h"
using namespace std;

Module::Module(const string& code, int credit, const string& name)
    : code(code), credit(credit), name(name) {}

string Module::getCode() const { return code; }
int Module::getCredit() const { return credit; }
string Module::getName() const { return name; }
