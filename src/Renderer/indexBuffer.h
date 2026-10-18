#pragma once
#include <vector>

class IndexBuffer
{
private:
  unsigned int m_RendererId;
  unsigned int m_Count;
public:
  IndexBuffer(const std::vector<unsigned int> &data, unsigned int count);
  ~IndexBuffer();

  void bind() const;
  void unBind() const;
  inline unsigned int getCount() const {return m_Count;}
};
