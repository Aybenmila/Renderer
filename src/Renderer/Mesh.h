#pragma ONCE

#include <vector>


#include "vertexArray.h"
#include "vertexBuffer.h"
#include "vertexBufferLayout.h"
#include "indexBuffer.h"
#include "renderer.h"


class Mesh 
{
public:
    std::string useMaterial;
    VertexArray va;
    VertexBufferLayout layout;
    std::vector<float> vertex;
    std::vector<unsigned int> indices;

    Shader mainShader;
    Renderer mainRenderer;

    VertexBuffer vb;
    IndexBuffer ib;    

    Mesh(const std::vector<float> &vertex,const std::vector<unsigned int> &indices,const Shader& shader , const Renderer &mainRenderer)
    :vertex(vertex),indices(indices), mainShader(shader), mainRenderer(mainRenderer) ,vb(vertex,vertex.size()*sizeof(float)),ib(indices,static_cast<unsigned int>(indices.size()))
    {
        layout.push<float>(3);
        layout.push<float>(3);
        layout.push<float>(2);
        va.addBuffer(vb, layout);
    }

    ~Mesh(){}
    
    void draw()
    {
        mainRenderer.draw(va, ib, mainShader); 


    }

    
};
