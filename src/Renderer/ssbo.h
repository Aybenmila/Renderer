#pragma once
#include <glad/glad.h>
#include <vector>

template <typename T>
class SSBO
{
private:
    unsigned int m_RendererID; 
public:
    SSBO(const std::vector<T> &data, const unsigned int &alloc, unsigned int& slot);
    ~SSBO();

    void Update(const std::vector<T>& data) {
        if (data.empty()) return;
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_RendererID);
        glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, data.size() * sizeof(T), data.data());
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    }
};

template<typename T>
SSBO<T>::SSBO(const std::vector<T> &data, const unsigned int &alloc, unsigned int& slot) {
    glGenBuffers(1, &m_RendererID);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_RendererID);
    
    size_t allocSize = data.empty() ? alloc : (data.size() * sizeof(T));

    glBufferData(GL_SHADER_STORAGE_BUFFER, allocSize, data.empty() ? nullptr : data.data(), GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, slot, m_RendererID);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    slot++;
}



template<typename T>
SSBO<T>::~SSBO() {
    glDeleteBuffers(1, &m_RendererID);
}
