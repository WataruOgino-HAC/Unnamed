#include "InstancingManager.h"

#include"InstancingData.h"

std::unique_ptr<InstancingManager> InstancingManager::m_Instance{ new InstancingManager() };
std::vector<std::unique_ptr<InstancingManager::Instancings>> InstancingManager::m_Datas{};

InstancingManager::InstancingManager()
{
    m_Datas.clear();
}

InstancingManager::~InstancingManager()
{
    Clear();
}

InstancingManager* InstancingManager::Get()
{
    return m_Instance.get();
}

GSuint InstancingManager::CreateStrageBuffer(GSuint _meshID, GSuint _shader, const int _size)const
{
    gsCreateStorageBuffer(m_Datas.size(), sizeof(InstancingData) * _size, nullptr);
    AddData(new Instancings{ _meshID,_size,_shader });
    return m_Datas.size()-1;
}

GSuint InstancingManager::CreateStrageBuffer(GSuint _meshID, BufferData* _data, GSuint _shader, const int _size)const
{
    gsCreateStorageBuffer(m_Datas.size(), sizeof(InstancingData) * _size, &_data->data);
    _data->bufferID = m_Datas.size();
    AddData(new Instancings{ _meshID,_size,_shader });
    return m_Datas.size() - 1;
}

void InstancingManager::UpdateStrageBuffer(GSuint _meshID, const InstancingData* _data)const
{
    for (int i = 0; i < m_Datas.size(); ++i) {
        auto& data_{ m_Datas[i] };
        if (data_->meshID == _meshID) {
            gsUpdateStorageBufferEx(i, sizeof(InstancingData), sizeof(InstancingData) * data_->count, _data);
            data_->count++;
            return;
        }
    }
}

void InstancingManager::UpdateStrageBuffer(GSuint _meshID, BufferData* _data, GSuint _shader)const
{
    if (_data == nullptr || _data->isDrawn)return;

    const GSuint bufferID_ = _data->bufferID;
    const auto& data_{ _data->data };
    _data->isDrawn = true;

    if (m_Datas.size() > bufferID_) {
        auto& buffer_{ m_Datas[bufferID_] };

        if (buffer_->IsSame(_meshID, _shader)) {
            if (buffer_->count < buffer_->size) {
                gsUpdateStorageBufferEx(bufferID_, sizeof(InstancingData), sizeof(InstancingData) * buffer_->count, &data_);
                buffer_->count++;
                return;
            }
        }
        for (int i = 0; i < m_Datas.size(); ++i) {
            if (m_Datas[i]->IsSame(_meshID, _shader) && m_Datas[i]->size > m_Datas[i]->count) {
                gsUpdateStorageBufferEx(i, sizeof(InstancingData), sizeof(InstancingData) * buffer_->count, &buffer_);
                _data->bufferID = i;
                m_Datas[i]->count++;
                return;
            }
        }
    }
    CreateStrageBuffer(_meshID, _data, _shader);
}

void InstancingManager::Draw() const
{
    for (int i = 0; i < m_Datas.size(); ++i) {
        if (m_Datas[i]->count <= 0)continue;
        auto& data_{ m_Datas[i] };

        const GSuint defaltShader_{ gsGetBindDefaultSkinMeshShader() };
        if (data_->shader != -1)gsBindDefaultSkinMeshShader(data_->shader);

        gsBindSkeleton(data_->meshID);

        gsBindStorageBuffer(i, 0);
        gsDrawMeshInstanced(data_->meshID, data_->count);

        gsBindDefaultSkinMeshShader(defaltShader_);

        data_->count = 0;
    }
}

void InstancingManager::DrawShadowMap() const
{
    for (int i = 0; i < m_Datas.size(); ++i) {
        if (m_Datas[i]->count <= 0)continue;
        const auto& data_{ m_Datas[i] };

        const GSuint defaltShader_{ gsGetBindDefaultSkinMeshShader() };
        if (data_->shader != -1)gsBindDefaultSkinMeshShader(data_->shader);

        gsBindSkeleton(data_->meshID);

        gsBindStorageBuffer(i, 0);
        gsDrawMeshInstanced(data_->meshID, data_->count);

        gsBindDefaultSkinMeshShader(defaltShader_);
    }
}

void InstancingManager::Clear()
{
    for (int i = 0; i < m_Datas.size(); ++i) {
        gsDeleteStorageBuffer(i);
    }
    m_Datas.clear();
}

void InstancingManager::AddData(Instancings* _data)const
{
    m_Datas.push_back(nullptr);
    m_Datas[m_Datas.size() - 1].reset(_data);
}

InstancingManager::Instancings::Instancings(const GSuint _meshID, int _size, GSuint _shader)
{
    meshID = _meshID;
    count = 0;
    shader = _shader;
    size = _size;
}

bool InstancingManager::Instancings::IsSame(GSuint _mesh, GSuint _shdar)
{
    return meshID == _mesh && shader == _shdar;
}
