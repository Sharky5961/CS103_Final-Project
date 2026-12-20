#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main() {
    string url = "Audio", filetype = "mp3";

    ifstream inputFile;

    inputFile.open( (url + ".txt").c_str() );

    vector<string> urlObjects;
    string tmpUrl;

    while(!inputFile.fail()) {
        inputFile >> tmpUrl;
        urlObjects.push_back(url + "\\" + tmpUrl + "." + filetype);
    }

    inputFile.close();
    urlObjects.pop_back();

    vector<const char*> urlAssets( urlObjects.size() );

    for (int i = 0; i < urlAssets.size(); i++) {
        urlAssets[i] = urlObjects[i].c_str();
    }

}
