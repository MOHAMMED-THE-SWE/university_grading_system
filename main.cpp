#include "TranscriptSystem.h"
using namespace std;

int main() {
    TranscriptSystem system;

    system.loadModules("modules.txt");
    system.loadGrades("grades.txt");
    system.processRequests("requests.txt");

    return 0;
}
