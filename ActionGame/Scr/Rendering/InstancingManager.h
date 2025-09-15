#ifndef INSTANCING_MANAGER_H_
#define INSTANCING_MANAGER_H_

#include<gslib.h>
#include<vector>
#include<memory>

class InstancingData;
class BufferData;

class InstancingManager {
public:
    class Instancings {
    public:
        Instancings(const GSuint _meshID, int _size, GSuint _shader = -1);
        ~Instancings() = default;

        bool IsSame(GSuint _mesh, GSuint _shdar);

        GSuint meshID;
        int count{ 0 };
        GSuint shader;
        int size = 255;
    };

public:
    InstancingManager();
    ~InstancingManager();

    static InstancingManager* Get();

    /// <summary>
    /// create strage buffer 
    /// </summary>
    /// <param name="_meshID"></param>
    /// <param name="_shader"></param>
    /// <param name="_size"></param>
    /// <returns>buffer ID</returns>
    GSuint CreateStrageBuffer(GSuint _meshID, GSuint _shader, const int _size = 255)const;
    /// <summary>
    /// create strage buffer
    /// </summary>
    /// <param name="_meshID"></param>
    /// <param name="_data"></param>
    /// <param name="_shader"></param>
    /// <param name="_size"></param>
    /// <returns>buffer ID</returns>
    GSuint CreateStrageBuffer(GSuint _meshID, BufferData* _data, GSuint _shader, const int _size = 255)const;

    void UpdateStrageBuffer(GSuint _meshID, const InstancingData* _data)const;
    void UpdateStrageBuffer(GSuint _meshID, BufferData* _data, GSuint _shader)const;

    void Draw()const;
    void DrawShadowMap()const;

    void Clear();

private:
    void AddData(Instancings* _data)const;

private:
   static std::vector<std::unique_ptr<Instancings>>m_Datas;

    static std::unique_ptr<InstancingManager> m_Instance;
};

#endif
