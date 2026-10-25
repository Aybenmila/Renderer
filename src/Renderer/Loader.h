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
    std::unordered_map<std::string, Material*> materialList;

    Loader(const std::string &meshPath, const Shader &shader, const Renderer &renderer, std::unordered_map<std::string, Texture*> &textureList)
        : m_MeshPath(meshPath)
    {
        std::vector<float> packed;
        std::vector<float> vertex;
        std::vector<float> normals;
        std::vector<float> texCoords;
        std::vector<unsigned int> indices;
        std::string useMaterial = "default";

        // Mesh paketleme ve oluşturma fonksiyonu (Kod tekrarını önlemek için)
        auto pushCurrentMesh = [&]() {
            if (vertex.empty() || indices.empty()) return;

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
            packed.clear();
        };

        m_MeshFile.open(m_MeshPath);
        while (std::getline(m_MeshFile, line))
        {
            if (!line.empty() && line.back() == '\r') line.pop_back();

            if (line.rfind("mtllib ", 0) == 0)
            {
                m_MaterialPath = line.substr(7);
            }
            else if (line.rfind("v ", 0) == 0)
            {
                float x, y, z;
                sscanf(line.c_str() + 2, "%f %f %f", &x, &y, &z);
                vertex.insert(vertex.end(), { x, y, z });
            }
            else if (line.rfind("vn ", 0) == 0)
            {
                float x, y, z;
                sscanf(line.c_str() + 3, "%f %f %f", &x, &y, &z);
                normals.insert(normals.end(), { x, y, z });
            }
            else if (line.rfind("vt ", 0) == 0)
            {
                float u, v;
                sscanf(line.c_str() + 3, "%f %f", &u, &v);
                texCoords.insert(texCoords.end(), { u, v });
            }
            else if (line.rfind("usemtl ", 0) == 0)
            {
                useMaterial = line.substr(7);
            }
            else if (line.rfind("f ", 0) == 0)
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
            else if (line.rfind("o ", 0) == 0)
            {
                // Eğer önceki bir obje varsa onu listeye ekle
                pushCurrentMesh();
            }
        }
        m_MeshFile.close();

        // 1. DÜZELTME: Dosya bittiğinde kalan (veya tek) objeyi mutlaka listeye ekle!
        pushCurrentMesh();

        // ----------------- MATERYAL OKUMA -----------------
        m_MaterialPath = "../res/materials/" + m_MaterialPath;
        m_MaterialFile.open(m_MaterialPath);

        Material* currentMat = nullptr;

        while (std::getline(m_MaterialFile, line))
        {
            if (!line.empty() && line.back() == '\r') line.pop_back();

            if (line.rfind("newmtl ", 0) == 0)
            {
                currentMat = new Material();
                currentMat->name = line.substr(7);
                currentMat->Kd = glm::vec3(1.0f);
                currentMat->Ks = glm::vec3(0.5f);
                currentMat->Ns = 32.0f;
                currentMat->map_Kd = 0;
                currentMat->map_Ks = 0;
                currentMat->map_Nr = 0;

                // 2. DÜZELTME: Doğrudan doğru nesneyi map'e koyuyoruz (nullptr değil!)
                materialList[currentMat->name] = currentMat;
            }
            
            if (!currentMat) continue;

            if (line.rfind("Kd ", 0) == 0)
            {
                sscanf(line.c_str() + 3, "%f %f %f", &currentMat->Kd.r, &currentMat->Kd.g, &currentMat->Kd.b);
            }
            else if (line.rfind("Ks ", 0) == 0)
            {
                sscanf(line.c_str() + 3, "%f %f %f", &currentMat->Ks.r, &currentMat->Ks.g, &currentMat->Ks.b);
            }
            else if (line.rfind("Ns ", 0) == 0)
            {
                sscanf(line.c_str() + 3, "%f", &currentMat->Ns);
            }
            // 3. DÜZELTME: Dokuyu yükleyip materyale atıyoruz!
            else if (line.rfind("map_Kd ", 0) == 0)
            {
                size_t spot = line.rfind("/");
                std::string texName = (spot != std::string::npos) ? line.substr(spot + 1) : line.substr(7);
                Texture* texture = compileTexture(texName, "../res/textures/" + texName, textureList);
                if (texture)
                {
                    currentMat->map_Kd = texture->handler;
                }
            }
        }
        m_MaterialFile.close();
    }

    ~Loader() {}
};