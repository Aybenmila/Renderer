#pragma once

#include <vector>

class VertexBuffer
{
private:
  unsigned int m_RendererId;
public:
  VertexBuffer(const std::vector<float> &data,unsigned int size);
  ~VertexBuffer();

  void bind ()const;
  void unBind ()const;
};
