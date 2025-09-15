#ifndef TEXT_LOAD_MANAGER_H_
#define TEXT_LOAD_MANAGER_H_

#include<string>
#include<vector>

using Row = std::vector<std::string>;
using Rows = std::vector<Row>;

class TextLoadManager {
public:
    TextLoadManager() = default;
    TextLoadManager(const std::string& path);

    virtual ~TextLoadManager();

public:
    virtual bool Load(Rows& data, const std::string path);
    virtual const char* GetData(const std::string Id)const;

    virtual void Write(Rows& data, const std::string path);
    virtual void Write(const std::string text, const std::string path);

    virtual void Error(std::string errorPath);

    virtual std::string ToString(Rows& data)const;

protected:
    Rows m_Data;

    char m_Sprit{ ',' };
};

#endif
