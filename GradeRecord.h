#ifndef GRADERECORD_H
#define GRADERECORD_H

#include <string>
using namespace std;

class GradeRecord {
private:
    string studentID;
    int term;
    string moduleCode;
    int mark;

public:
    GradeRecord() {}
    GradeRecord(const string& sid, int term, const string& mod, int mark);

    string getStudentID() const;
    int getTerm() const;
    string getModuleCode() const;
    int getMark() const;
};

#endif
