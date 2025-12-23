#include "TranscriptSystem.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>


using namespace std;

void TranscriptSystem::loadModules(const string& filename) {
    ifstream fin(filename);
    string code, name;
    int credit;

    while (fin >> code >> credit >> name) {
        modules[code] = Module(code, credit, name);
    }
}

void TranscriptSystem::loadGrades(const string& filename) {
    ifstream fin(filename);
    string sid, mod;
    int term, mark;

    while (fin >> sid >> term >> mod >> mark) {
        grades.push_back(GradeRecord(sid, term, mod, mark));
    }
}

double TranscriptSystem::computeTermAverage(const vector<GradeRecord>& recs) {
    double totalWeighted = 0;
    double totalCredits = 0;

    for (const auto& r : recs) {
        int credit = modules[r.getModuleCode()].getCredit();
        totalWeighted += r.getMark() * credit;
        totalCredits += credit;
    }

    if (totalCredits == 0) return 0.0;
    return totalWeighted / totalCredits;
}

void TranscriptSystem::printTermTranscript(const string& sid, int term) {
    cout << "Student ID: " << sid << "\n";
    cout << "  Term " << term << ":\n";

    vector<GradeRecord> recs;

    for (const auto& r : grades) {
        if (r.getStudentID() == sid && r.getTerm() == term) {
            recs.push_back(r);
        }
    }

    for (const auto& r : recs) {
        const Module& m = modules[r.getModuleCode()];
        cout << "    " << m.getCode() << " " << m.getName() 
             << " (" << m.getCredit() << " credits): "
             << r.getMark() << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "  Term Average: " << computeTermAverage(recs) << "\n";
}

void TranscriptSystem::printFullTranscript(const string& sid) {
    cout << "Student ID: " << sid << "\n";

    map<int, vector<GradeRecord>> termRecords;

    for (const auto& r : grades) {
        if (r.getStudentID() == sid) {
            termRecords[r.getTerm()].push_back(r);
        }
    }

    double totalWeighted = 0, totalCredits = 0;

    for (auto& p : termRecords) {
        int term = p.first;
        auto& recs = p.second;

        cout << "  Term " << term << ":\n";
        for (const auto& r : recs) {
            const Module& m = modules[r.getModuleCode()];
            cout << "    " << m.getCode() << " " << m.getName()
                 << " (" << m.getCredit() << " credits): "
                 << r.getMark() << "\n";

            totalWeighted += r.getMark() * m.getCredit();
            totalCredits += m.getCredit();
        }

        cout << fixed << setprecision(2);
        cout << "  Term Average: " << computeTermAverage(recs) << "\n";
    }

    if (totalCredits > 0) {
        cout << "  Overall Average: " << fixed << setprecision(2)
             << totalWeighted / totalCredits << "\n";
    }
}

void TranscriptSystem::processRequests(const string& filename) {
    ifstream fin(filename);
    string line;

    while (getline(fin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string sid;
        int term;

        ss >> sid;

        if (ss >> term) {
            // term exists → print term transcript only
            printTermTranscript(sid, term);
        } else {
            // no term → print full transcript
            printFullTranscript(sid);
        }

        cout << "\n";
    }
}
