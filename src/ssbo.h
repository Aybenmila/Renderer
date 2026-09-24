#pragma once
#include <glad/glad.h>
#include <vector>

template <typename T>
class SSBO
{
private:
    unsigned int m_RendererID; 
public:
    SSBO(const std::vector<T> &data, unsigned int& slot);
    ~SSBO();

    // UPDATE FONKSİYONUNU SINIF İÇİNE DOĞRU ŞEKİLDE EKLİYORUZ
    void Update(const std::vector<T>& data) {
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_RendererID);
        glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, data.size() * sizeof(T), data.data());
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    }
};

template<typename T>
SSBO<T>::SSBO(const std::vector<T> &data, unsigned int& slot) {
    glGenBuffers(1, &m_RendererID);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_RendererID);
    glBufferData(GL_SHADER_STORAGE_BUFFER, data.size() * sizeof(T), data.data(), GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, slot, m_RendererID);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    slot++;
}

template<typename T>
SSBO<T>::~SSBO() {
    glDeleteBuffers(1, &m_RendererID);
}
