#include "vertexBuffer.h"
#include "Renderer.h"

VertexBuffer::VertexBuffer(const std::vector<float>& data, unsigned int size)
{
  GlCall(glGenBuffers(1,&m_RendererId));
  GlCall(glBindBuffer(GL_ARRAY_BUFFER,m_RendererId));
  GlCall(glBufferData(GL_ARRAY_BUFFER,size,data.data(),GL_STATIC_DRAW));
}

VertexBuffer::~VertexBuffer()
{
  GlCall(glDeleteBuffers(1,&m_RendererId));
}


void VertexBuffer::bind()const
{
  GlCall(glBindBuffer(GL_ARRAY_BUFFER,m_RendererId));
}

void VertexBuffer::unBind()const
{
  GlCall(glBindBuffer(GL_ARRAY_BUFFER,0));
}
