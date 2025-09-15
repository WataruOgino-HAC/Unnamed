#ifndef INSTANCING_DATA_H_
#define INSTANCING_DATA_H_

#include<gslib.h>

class InstancingData {
public:
    GSmatrix4 matrices[256];
    GScolor color{ 1.0f,1.0f,1.0f,1.0f };
};

class BufferData {
public:

    GSmatrix4* Matrices() {
        return data.matrices;
    };

    GSuint bufferID{ 0 };
    InstancingData data;
    bool isDrawn{ false };
};

#endif
