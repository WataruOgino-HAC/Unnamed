#include "IAsyncScene.h"

#include<sstream>
#include<GSeffect.h>

#include"GameManager.h"

float IAsyncScene::totalCount = 0;
float IAsyncScene::nowLoadCount = 0;
std::list<std::function<GSboolean()>> IAsyncScene::m_LoadList{};
std::list<std::function<void()>> IAsyncScene::m_DeleteList{};

bool IAsyncScene::end_update(float delta_time)
{
    return false;
}

bool IAsyncScene::is_end() const
{
    return m_IsEnd;
}

std::string IAsyncScene::next() const
{
    return  GameManager::GetInstance()->GetNextScene();
}

void IAsyncScene::SceneEnd()
{
    m_IsEnd = true;
}

void IAsyncScene::LoadList()
{
    for (auto& load_ : m_LoadList) {
        if (!load_())throw "Not Find File Path";
        nowLoadCount++;
    }
    m_LoadList.clear();
}

void IAsyncScene::DeleteList()
{
    for (auto& delete_ : m_DeleteList) {
        delete_();
    }
    m_DeleteList.clear();
}

void IAsyncScene::SetLoadEx(std::function<GSboolean()> _function)
{
    m_LoadList.push_back(_function);
    totalCount++;
}

void IAsyncScene::SetLoad(std::function<void()> _function)
{
    m_LoadList.push_back([=] {_function(); return true; });
    totalCount++;
}

void IAsyncScene::SetDelete(std::function<void()> _function)
{
    m_DeleteList.push_back(_function);
}

void IAsyncScene::LoadMesh(GSuint _id, const std::string& _path)
{
    SetLoadEx([=] {return gsLoadMesh(_id, _path.c_str()); });
}

void IAsyncScene::LoadSkinMesh(GSuint _id, const std::string& _path)
{
    SetLoadEx([=] {return gsLoadSkinMesh(_id, _path.c_str()); });
}

void IAsyncScene::LoadShader(GSuint _id, const std::string& _path)
{
    LoadShader(_id, _path + ".vert", _path + ".frag");
}

void IAsyncScene::LoadShader(GSuint _id, const std::string& _pathVert, const std::string& _pathFlag)
{
    SetLoadEx([=] {return gsLoadShader(_id, _pathVert.c_str(), _pathFlag.c_str()); });
}

void IAsyncScene::LoadOctree(GSuint _id, const std::string& _path)
{
    SetLoadEx([=] {return gsLoadOctree(_id, _path.c_str()); });
}

void IAsyncScene::LoadTexture(GSuint _id, const std::string& _path)
{
    SetLoadEx([=] {return gsLoadTexture(_id, _path.c_str()); });
}

void IAsyncScene::LoadEffect(GSuint _id, const std::string& _path)
{
    SetLoadEx([=] {return gsLoadEffect(_id, _path.c_str()); });
}

void IAsyncScene::LoadSE(GSuint _id, const std::string& _path, int cnt, GWAVEFLAG _flag)
{
    SetLoadEx([=] {return gsLoadSE(_id, _path.c_str(), cnt, _flag); });
}

void IAsyncScene::LoadBGM(GSuint _id, const std::string& _path, bool _loop)
{
    SetLoadEx([=] {return gsLoadBGM(_id, _path.c_str(), _loop); });
}

void IAsyncScene::ExLoadMesh(GSuint _id, const std::string& _path)
{
    LoadMesh(_id, _path);
    SetDelete([=] { gsDeleteMesh(_id); });
}

void IAsyncScene::ExLoadSkinMesh(GSuint _id, const std::string& _path)
{
    LoadSkinMesh(_id, _path);
    SetDelete([=] {gsDeleteSkinMesh(_id); });
}

void IAsyncScene::ExLoadShader(GSuint _id, const std::string& _path)
{
    LoadShader(_id, _path);
    SetDelete([=] {gsDeleteShader(_id); });
}

void IAsyncScene::ExLoadShader(GSuint _id, const std::string& _pathVert, const std::string& _pathFlag)
{
    LoadShader(_id, _pathVert, _pathFlag);
    SetDelete([=] {gsDeleteShader(_id); });
}

void IAsyncScene::ExLoadOctree(GSuint _id, const std::string& _path)
{
    LoadOctree(_id, _path);
    SetDelete([=] {gsDeleteOctree(_id); });
}

void IAsyncScene::ExLoadTexture(GSuint _id, const std::string& _path)
{
    LoadTexture(_id, _path);
    SetDelete([=] {gsDeleteTexture(_id); });
}

void IAsyncScene::ExLoadEffect(GSuint _id, const std::string& _path)
{
    LoadEffect(_id, _path);
    SetDelete([=] {gsDeleteEffect(_id); });
}

void IAsyncScene::ExLoadSE(GSuint _id, const std::string& _path, int cnt, GWAVEFLAG _flag)
{
    LoadSE(_id, _path, cnt, _flag);
    SetDelete([=] {gsDeleteSE(_id); });
}

void IAsyncScene::ExLoadBGM(GSuint _id, const std::string& _path, bool _loop)
{
    LoadBGM(_id, _path, _loop);
    SetDelete([=] {gsDeleteBGM(_id); });
}
