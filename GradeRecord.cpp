#include "GradeRecord.h"
using namespace std;

GradeRecord::GradeRecord(const string& sid, int term, const string& mod, int mark)
    : studentID(sid), term(term), moduleCode(mod), mark(mark) {}

string GradeRecord::getStudentID() const { return studentID; }
int GradeRecord::getTerm() const { return term; }
string GradeRecord::getModuleCode() const { return moduleCode; }
int GradeRecord::getMark() const { return mark; }
