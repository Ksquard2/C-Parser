#include "Parser.h"
#include <iostream>
#include <fstream>
using namespace std;

int main(){

    ifstream in("input.txt");
    string content;
    while(getline(in,content))
    {
        parser p(content);
        p.parse();
    }
}
