#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cctype>
#include <chrono>

using namespace std;

/* ---------------- BUFFERED FILE READER ---------------- */

class BufferedFileReader {
    ifstream file;
    size_t bufferSize;

public:

    BufferedFileReader(string path, size_t size){
        bufferSize = size * 1024;

        file.open(path);

        if(!file)
            throw runtime_error("File could not be opened");
    }

    bool readChunk(string &chunk){

        vector<char> buffer(bufferSize);

        file.read(buffer.data(), bufferSize);

        streamsize bytes = file.gcount();

        if(bytes <= 0)
            return false;

        chunk = string(buffer.data(), bytes);

        return true;
    }
};

/* ---------------- TOKENIZER ---------------- */

class Tokenizer {

public:

    vector<string> tokenize(const string &text){

        vector<string> words;
        string word;

        for(char c : text){

            if(isalnum(c))
                word += tolower(c);

            else{

                if(!word.empty()){
                    words.push_back(word);
                    word.clear();
                }
            }
        }

        if(!word.empty())
            words.push_back(word);

        return words;
    }
};

/* ---------------- VERSIONED INDEXER ---------------- */

template<typename T>
class VersionedIndexer {

    unordered_map<string, unordered_map<string,T>> versions;

public:

    void addWord(string version, string word){

        versions[version][word]++;
    }

    T getWordCount(string version, string word){

        if(versions[version].find(word)==versions[version].end())
            return 0;

        return versions[version][word];
    }

    unordered_map<string,T>& getIndex(string version){

        return versions[version];
    }
};

/* ---------------- QUERY BASE CLASS ---------------- */

class Query{

public:
    virtual void execute() = 0;
};

/* ---------------- WORD QUERY ---------------- */

class WordQuery : public Query{

    VersionedIndexer<int> &indexer;
    string version;
    string word;

public:

    WordQuery(VersionedIndexer<int> &idx,
              string v,
              string w)
              : indexer(idx), version(v), word(w){}

    void execute(){

        cout<<"Word frequency: "
            <<indexer.getWordCount(version,word)
            <<endl;
    }
};

/* ---------------- TOP K QUERY ---------------- */

class TopKQuery : public Query{

    VersionedIndexer<int> &indexer;
    string version;
    int k;

public:

    TopKQuery(VersionedIndexer<int> &idx,
              string v,
              int top)
              : indexer(idx), version(v), k(top){}

    void execute(){

        auto &map = indexer.getIndex(version);

        vector<pair<string,int>> vec(map.begin(),map.end());

        sort(vec.begin(),vec.end(),
             [](auto &a,auto &b){
                return a.second>b.second;
             });

        cout<<"Top "<<k<<" words\n";

        for(int i=0;i<k && i<vec.size();i++)
            cout<<vec[i].first<<" "<<vec[i].second<<endl;
    }
};

/* ---------------- DIFF QUERY ---------------- */

class DiffQuery : public Query{

    VersionedIndexer<int> &indexer;
    string v1,v2,word;

public:

    DiffQuery(VersionedIndexer<int> &idx,
              string ver1,
              string ver2,
              string w)
              : indexer(idx), v1(ver1), v2(ver2), word(w){}

    void execute(){

        int c1=indexer.getWordCount(v1,word);
        int c2=indexer.getWordCount(v2,word);

        cout<<"Difference: "<<(c2-c1)<<endl;
    }
};

/* ---------------- BUILD INDEX ---------------- */

void buildIndex(string file,
                string version,
                int buffer,
                VersionedIndexer<int> &indexer){

    BufferedFileReader reader(file,buffer);
    Tokenizer tokenizer;

    string chunk;

    while(reader.readChunk(chunk)){

        vector<string> words = tokenizer.tokenize(chunk);

        for(auto &w:words)
            indexer.addWord(version,w);
    }
}

/* ---------------- MAIN ---------------- */

int main(int argc,char* argv[]){

    auto start = chrono::high_resolution_clock::now();

    string file, file1, file2;
    string version, version1, version2;
    string query, word;
    int buffer=512;
    int top=10;

    for(int i=1;i<argc;i++){

        string arg = argv[i];

        if(arg=="--file") file=argv[++i];
        else if(arg=="--file1") file1=argv[++i];
        else if(arg=="--file2") file2=argv[++i];
        else if(arg=="--version") version=argv[++i];
        else if(arg=="--version1") version1=argv[++i];
        else if(arg=="--version2") version2=argv[++i];
        else if(arg=="--query") query=argv[++i];
        else if(arg=="--word") word=argv[++i];
        else if(arg=="--buffer") buffer=stoi(argv[++i]);
        else if(arg=="--top") top=stoi(argv[++i]);
    }

    VersionedIndexer<int> indexer;

    if(query=="word" || query=="top")
        buildIndex(file,version,buffer,indexer);

    else if(query=="diff"){
        buildIndex(file1,version1,buffer,indexer);
        buildIndex(file2,version2,buffer,indexer);
    }

    Query *q;

    if(query=="word")
        q=new WordQuery(indexer,version,word);

    else if(query=="top")
        q=new TopKQuery(indexer,version,top);

    else if(query=="diff")
        q=new DiffQuery(indexer,version1,version2,word);

    q->execute();

    auto end = chrono::high_resolution_clock::now();

    double time =
    chrono::duration<double>(end-start).count();

    cout<<"Buffer: "<<buffer<<" KB\n";
    cout<<"Execution time: "<<time<<" seconds\n";
}