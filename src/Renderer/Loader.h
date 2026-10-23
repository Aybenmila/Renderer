#pragma once 

#include <sstream>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

#include "textures.h"
#include "Mesh.h"
#include "Material.h"
#include "shader.h"
#include "renderer.h"

Texture* compileTexture(const std::string &texturePath)
{
    return new Texture(texturePath,GL_CLAMP_TO_EDGE);
}



class Loader
{
private: 
    std::string m_MeshPath;
    std::string m_MaterialPath;
    std::string line;
    std::ifstream m_MaterialFile;
    std::ifstream m_MeshFile;
public:
    std::vector<Mesh*> vertexList;
    std::unordered_map<std::string,Material*> materialList;
    std::unordered_map<std::string,Texture*> textureList;
    Loader(const std::string &meshPath , const std::string &materialPath , const Shader &shader, const Renderer &renderer):m_MeshPath(meshPath)
    {
        bool first = true;
        std::vector<float> packed;
        std::vector<float> vertex;
        std::vector<float> normals;
        std::vector<float> texCoords;
        std::vector<unsigned int> indices;
        std::string useMaterial;

        m_MeshFile.open(m_MeshPath);
        while(std::getline(m_MeshFile,line))
        {
            if(line.rfind("mtllib")!= std::string::npos){line.erase(0,7);m_MaterialPath = line;}
            if(line.rfind("v ")!= std::string::npos)
            {
                line.erase(0,2);
                std::stringstream ss(line);
                float x,y,z;
                ss >> x >> y >> z;
                vertex.insert(vertex.end(),{x,y,z});
            }
            if(line.rfind("vn ")!= std::string::npos)
            {
                line.erase(0,3);
                std::stringstream ss(line);
                float x,y,z;
                ss >> x >> y >> z;
                normals.insert(normals.end(),{x,y,z});
            }
            if(line.rfind("vt ")!= std::string::npos)
            {
                line.erase(0,3);
                std::stringstream ss(line);
                float x,y;
                ss >> x >> y;
                texCoords.insert(texCoords.end(),{x,y});
            }
            if(line.rfind("usemtl")!= std::string::npos){line.erase(0,7); useMaterial = line;}
            
            if (line.rfind("f ", 0) == 0)
                {
                    std::stringstream ss(line.substr(2));
                    std::string token;
                    std::vector<unsigned int> faceIndices;

                    while (ss >> token)
                    {
                        faceIndices.push_back(std::stoul(token) - 1);
                    }

                    if (faceIndices.size() >= 3)
                    {
                        for (size_t i = 1; i + 1 < faceIndices.size(); ++i)
                        {
                            indices.insert(indices.end(), { faceIndices[0], faceIndices[i], faceIndices[i + 1] });
                        }
                    }
                }
            if(line.rfind("o") != std::string::npos)
            {
                if(first){first = !first;}
                else
                {
                for (size_t i = 0; i < vertex.size() / 3; i++)
                {
                    float vx = vertex[i * 3];
                    float vy = vertex[i * 3 + 1];
                    float vz = vertex[i * 3 + 2];

                    float nx = (i * 3 + 2 < normals.size()) ? normals[i * 3]     : 0.0f;
                    float ny = (i * 3 + 2 < normals.size()) ? normals[i * 3 + 1] : 1.0f;
                    float nz = (i * 3 + 2 < normals.size()) ? normals[i * 3 + 2] : 0.0f;

                    float tu = (i * 2 + 1 < texCoords.size()) ? texCoords[i * 2]     : 0.0f;
                    float tv = (i * 2 + 1 < texCoords.size()) ? texCoords[i * 2 + 1] : 0.0f;

                    packed.insert(packed.end(), { vx, vy, vz, nx, ny, nz, tu, tv });
                }
                vertexList.push_back(new Mesh(packed, indices, shader, renderer));
                vertexList.back()->useMaterial = useMaterial;

                }
                
            }
        }
        m_MaterialPath = "../../res/materials/" +m_MaterialPath;
        m_MaterialFile.open(materialPath);
        std::getline(m_MaterialFile,line);
       
        std::string materialName;
        
        Material* material = nullptr;
        
        while(std::getline(m_MaterialFile,line))
        {
            if(line.rfind("newmtl ") != std::string::npos)
            {
                material = {};
                std::cout << materialName << " " << materialName.size() << "\n";
                if(materialName.size() > 0)
                {   
                    materialList[materialName] = material; 
                }
                material = new Material();
                size_t spot = line.rfind("newmtl ");
                materialName = line.substr(spot + 7);
            } 
            if(line.rfind("map")!= std::string::npos)
            {
                size_t spot = line.rfind("/");
                Texture* texture  = compileTexture("../res/textures/"+line.substr(spot+1));
                textureList[line.substr(spot+1)] = texture; 
            }
            //if()
            {

            } 

        }
        materialList[materialName] = material; 
        std::cout << materialList.at(("Material.004"))->name << "\n"; 
    }
    ~Loader(){}

};
