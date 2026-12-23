#include "persistence.h"
#include <fstream>
using namespace std;

bool appendLog(const string &command){
    ofstream file("data/database.aof", ios::app);

    if(!file.is_open()) return false;

    file << command << "\n";

    file.close();

    return !file.fail();
}