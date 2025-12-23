#ifndef TRANSCRIPTSYSTEM_H
#define TRANSCRIPTSYSTEM_H

#include <map>
#include <vector>
#include <string>
using namespace std;

#include "Module.h"
#include "GradeRecord.h"

class TranscriptSystem {
private:
    map<string, Module> modules;
    vector<GradeRecord> grades;

public:
    void loadModules(const string& filename);
    void loadGrades(const string& filename);
    void processRequests(const string& filename);

private:
    void printFullTranscript(const string& studentID);
    void printTermTranscript(const string& studentID, int term);
    double computeTermAverage(const vector<GradeRecord>& recs);
};

#endif
