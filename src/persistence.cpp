#include "persistence.h"
#include <fstream>
using namespace std;

void appendLog(const string &command){
    ofstream file("data/database.aof", ios::app);
    file << command << "\n";
}