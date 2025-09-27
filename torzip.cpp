#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <memory>

using namespace std;

// Узел для дерева Хаффмана
struct Node {
    string bits;
    int freq;
    shared_ptr<Node> left;
    shared_ptr<Node> right;
    Node(string b, int f) : bits(b), freq(f), left(nullptr), right(nullptr) {}
};

// Компаратор для очереди с приоритетом
struct Compare {
    bool operator()(shared_ptr<Node> a, shared_ptr<Node> b) {
        return a->freq > b->freq;
    }
};

string bitToStringConversion(ifstream &fileZiping);
template <class T, class F> void printDict(map<T, F> dict);
void buildCodes(shared_ptr<Node> root, string code, map<string, string>& huffmanCodes);
void writeCompressedFile(const string& bitStream, const string& filename);

// ----------------------------- MAIN --------------------------------
int main () {
    cout << "Started...\n"; 
    
    ifstream myFile("my_file.txt", ios::binary);
    if (!myFile){
        cerr << "cannot read file";
        return 1;
    }
    
    string bitSequence = bitToStringConversion(myFile);
    myFile.close();

    int n = 4; // длина блока
    map <string, int> talRepetitions;

    for (int i = 0; i < bitSequence.size(); i += n){
        string block = bitSequence.substr(i, n);
        talRepetitions[block]++;
    }

    cout << "\nFrequency Table:\n";
    printDict(talRepetitions);

    // Построение дерева Хаффмана
    priority_queue<shared_ptr<Node>, vector<shared_ptr<Node>>, Compare> pq;
    for (auto& [bits, freq] : talRepetitions){
        pq.push(make_shared<Node>(bits, freq));
    }

    while (pq.size() > 1) {
        auto left = pq.top(); pq.pop();
        auto right = pq.top(); pq.pop();
        auto merged = make_shared<Node>("", left->freq + right->freq);
        merged->left = left;
        merged->right = right;
        pq.push(merged);
    }

    shared_ptr<Node> root = pq.top();

    // Генерация кодов Хаффмана
    map<string, string> huffmanCodes;
    buildCodes(root, "", huffmanCodes);

    cout << "\nHuffman Codes:\n";
    for (auto& [bits, code] : huffmanCodes){
        cout << bits << " -> " << code << "\n";
    }

    // Замена старых блоков на новые коды
    string encodedBits;
    for (int i = 0; i < bitSequence.size(); i += n){
        string block = bitSequence.substr(i, n);
        encodedBits += huffmanCodes[block];
    }

    // Запись в файл
    writeCompressedFile(encodedBits, "compressed.bin");

    cout << "\nCompression done. File created: compressed.bin\n";

    return 0;
}

// ----------------------------- FUNCTIONS --------------------------------

string bitToStringConversion(ifstream &fileZiping){
    string bitsFileZiping;
    char byte;
    
    while (fileZiping.get(byte))
    {
        unsigned char ubyte = static_cast<unsigned char>(byte);
        for (int i = 7; i >= 0; i--){
            bitsFileZiping.push_back((ubyte & (1 << i)) ? '1' : '0');
        }
    }
    return bitsFileZiping;
}

template <class T, class F> void printDict(map<T, F> dict){
    for (const auto& [key, value] : dict) {
        cout << key << ": " << value << "\n";
    }
}

void buildCodes(shared_ptr<Node> root, string code, map<string, string>& huffmanCodes){
    if (!root) return;
    if (!root->left && !root->right){ // лист
        huffmanCodes[root->bits] = code.empty() ? "0" : code;
    }
    buildCodes(root->left, code + "0", huffmanCodes);
    buildCodes(root->right, code + "1", huffmanCodes);
}

void writeCompressedFile(const string& bitStream, const string& filename){
    ofstream out(filename, ios::binary);
    unsigned char buffer = 0;
    int count = 0;

    for (char bit : bitStream){
        buffer = (buffer << 1) | (bit - '0');
        count++;
        if (count == 8){
            out.put(buffer);
            buffer = 0;
            count = 0;
        }
    }
    if (count > 0){ // остаток битов
        buffer <<= (8 - count);
        out.put(buffer);
    }
    out.close();
}
