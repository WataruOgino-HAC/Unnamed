#include "TextLoadManager.h"

#include<fstream>
#include<sstream>

using namespace std;

TextLoadManager::TextLoadManager(const std::string& path)
{
    Load(m_Data, path);
}

TextLoadManager::~TextLoadManager()
{
    m_Data.clear();
}

bool TextLoadManager::Load(Rows& data, const std::string path)
{
    ifstream file{ path };
    if (!file) {
        Error(path);
        return false;
    }

    data.clear();
    string line;

    while (getline(file, line)) {
        stringstream ss{ line };
        string value;
        Row row;

        while (getline(ss, value, m_Sprit)) {
            row.push_back(value);
        }
        data.push_back(row);
    }

    return true;
}

const char* TextLoadManager::GetData(const std::string Id) const
{
    for (int i = 0; i < m_Data.size(); ++i) {
        if (Id == m_Data[i][0])
            return m_Data[i][1].c_str();
    }

    throw runtime_error("Not find Id");
}

void TextLoadManager::Write(Rows& data, const std::string path)
{
    string text{ ToString(data) };

    Write(text, path);
}

void TextLoadManager::Write(const std::string text, const std::string path)
{
    ofstream file{ path,ios::out };

    file << text << endl;
    file.close();
}

void TextLoadManager::Error(std::string errorPath)
{
    Rows errorLog{
        Row{"\"" + errorPath,"\"","is not find"},
        Row{"Please Redownload"},
    };

    Write(errorLog, "ErrorLog.txt");

    throw runtime_error("Not find File");
}

std::string TextLoadManager::ToString(Rows& data) const
{
    string text{ "" };
    for (Row ts : data) {
        for (string t : ts) {
            text += t + " ";
        }
        text += "\n";
    }

    return text;
}
