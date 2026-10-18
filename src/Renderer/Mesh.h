#pragma ONCE

#include <vector>

#include "vertexArray.h"
#include "vertexBuffer.h"
#include "vertexBufferLayout.h"
#include "indexBuffer.h"

class MESH 
{
public:

    VertexArray va;
    VertexBufferLayout layout;
    std::vector<float> vertex;
    std::vector<unsigned int> indices;
    std::vector<std::string> textures;

    VertexBuffer vb;
    IndexBuffer ib;    

    MESH(std::vector<float> &vertex, std::vector<unsigned int> indices,std::vector<std::string> textures)
    :vertex(vertex),indices(indices),textures(textures),vb(vertex,vertex.size()*sizeof(float)),ib(indices,static_cast<unsigned int>(indices.size()))
    {
        layout.push<float>(3);
        layout.push<float>(3);
        layout.push<float>(2);
        va.addBuffer(vb, layout);
    }
    ~MESH(){}

    
};
