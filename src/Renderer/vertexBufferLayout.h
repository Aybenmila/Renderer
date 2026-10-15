#pragma once
#include <vector>
#include "renderer.h"

struct VertexBufferElement
{
    unsigned int count;
    unsigned int type;
    unsigned char normalized;

    static unsigned int getSizeOfType(unsigned int type)
    {
        switch (type)
        {
        case GL_FLOAT:return 4;
        case GL_UNSIGNED_INT:return 4;
        case GL_UNSIGNED_BYTE:return 1;
        }
        ASSERT(false);
        return 0;
    }
};

class VertexBufferLayout
{
private:
    std::vector<VertexBufferElement> m_Elements;
    unsigned int m_stride;

public:
    VertexBufferLayout() : m_stride(0) {}

    template<typename T>
    void push(unsigned int count)
    {
        static_assert(false);
    }
    inline const std::vector<VertexBufferElement> getElements() const {return m_Elements;}
    inline unsigned int getStride() const {return m_stride;}
};


template<>
inline void VertexBufferLayout::push<float>(unsigned int count)
{
    m_Elements.push_back({ (unsigned int)count, GL_FLOAT, GL_FALSE });
    m_stride += count * VertexBufferElement::getSizeOfType(GL_FLOAT);
}

template<>
inline void VertexBufferLayout::push<unsigned int>(unsigned int count)
{
    m_Elements.push_back({ (unsigned int)count, GL_UNSIGNED_INT, GL_FALSE });
    m_stride += count * VertexBufferElement::getSizeOfType(GL_UNSIGNED_INT);
}

template<>
inline void VertexBufferLayout::push<char>(unsigned int count)
{
    m_Elements.push_back({ (unsigned int)count, GL_UNSIGNED_BYTE, GL_TRUE });
    m_stride += count * VertexBufferElement::getSizeOfType(GL_UNSIGNED_BYTE);
}