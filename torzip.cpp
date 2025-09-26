#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>


using namespace std;



bool isBitsInDictionery(const string& bits, map<string, int> dict);
void printBitSequence(string dictionery);
string bitToStringConversion(ifstream &fileZiping);
void printDict(map<string, int> dict);



int main () {
    cout << "Started: "<< "\n\n"; 
    
    ifstream myFile("my_file.txt", ios::binary);
    if (!myFile){
        cerr << "not can read file";
        return 1;
    }
    
    string bitSequence = bitToStringConversion(myFile);

    map <string, int> dict;
    int n = 4;

    for (int i = 0; i< bitSequence.size(); i += n){
        if (isBitsInDictionery(bitSequence.substr(i,n), dict) ){
            dict[bitSequence.substr(i,n)] = 1;
        } else
            dict[bitSequence.substr(i,n)]++;
    }

    cout<< dict.size()<<"\n\n\n";    

    cout << bitSequence << "\n";
    cout << "\n\n\n"; 

    

    return 0;
}



string bitToStringConversion(ifstream &fileZiping){
    string bitsFileZiping;
    char byte;
    
    while (fileZiping.get(byte))
    {
        unsigned char ubyte = static_cast<unsigned char>(byte);
        for (int i = 7; i>=0; i--){
            if (ubyte & (1 << i)){
                bitsFileZiping.push_back('1');
            }else
                bitsFileZiping.push_back('0');
        }
    }
    return bitsFileZiping;
}


bool isBitsInDictionery(const string& bits, map<string, int> dict){
    for (const auto& [key, value] : dict) {
        if (key == bits){
            return false;
        }
    }
    return true;
}


void printDict(map<string, int> dict){
    int sum = 0;
    for (const auto& [key, value] : dict) {
        sum += value;
        cout << key << ": " << value << "\n";
    }
    cout << sum;
    
}
