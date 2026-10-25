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
        std::unordered_map<std::string, unsigned int> uniqueVertices;
        std::string useMaterial = "default";

        // Mesh'i kaydedip sonraki obje için temizleyen fonksiyon
        auto pushCurrentMesh = [&]() {
            if (indices.empty()) return;

            vertexList.push_back(new Mesh(packed, indices, shader, renderer));
            vertexList.back()->useMaterial = useMaterial;

            packed.clear();
            indices.clear();
            uniqueVertices.clear();
        };

        // ----------------- OBJ DOSYASI OKUMA -----------------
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
                    // Aynı vertex/uv/normal kombinasyonu daha önce eklendiyse tekrar ekleme (Index re-use)
                    if (uniqueVertices.find(token) != uniqueVertices.end())
                    {
                        faceIndices.push_back(uniqueVertices[token]);
                    }
                    else
                    {
                        unsigned int v_idx = 0, vt_idx = 0, vn_idx = 0;
                        int matches = sscanf(token.c_str(), "%u/%u/%u", &v_idx, &vt_idx, &vn_idx);

                        if (matches >= 1) v_idx--;
                        if (matches >= 2) vt_idx--;
                        if (matches >= 3) vn_idx--;

                        // Pozisyon
                        float vx = vertex[v_idx * 3];
                        float vy = vertex[v_idx * 3 + 1];
                        float vz = vertex[v_idx * 3 + 2];

                        // Normal (Birebir eşleşen vn)
                        float nx = (matches >= 3 && vn_idx * 3 + 2 < normals.size()) ? normals[vn_idx * 3]     : 0.0f;
                        float ny = (matches >= 3 && vn_idx * 3 + 2 < normals.size()) ? normals[vn_idx * 3 + 1] : 1.0f;
                        float nz = (matches >= 3 && vn_idx * 3 + 2 < normals.size()) ? normals[vn_idx * 3 + 2] : 0.0f;

                        // Doku (Birebir eşleşen vt)
                        float tu = (matches >= 2 && vt_idx * 2 + 1 < texCoords.size()) ? texCoords[vt_idx * 2]     : 0.0f;
                        float tv = (matches >= 2 && vt_idx * 2 + 1 < texCoords.size()) ? texCoords[vt_idx * 2 + 1] : 0.0f;

                        packed.insert(packed.end(), { vx, vy, vz, nx, ny, nz, tu, tv });

                        unsigned int newIndex = (packed.size() / 8) - 1;
                        uniqueVertices[token] = newIndex;
                        faceIndices.push_back(newIndex);
                    }
                }

                // Çokgenleri (N-gon) üçgenlere böl:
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
                pushCurrentMesh();
            }
        }
        m_MeshFile.close();

        // Son kalan parçayı da ekle
        pushCurrentMesh();

        // ----------------- MTL DOSYASI OKUMA -----------------
        size_t lastSlash = m_MeshPath.find_last_of("/\\");
        std::string baseDir = (lastSlash != std::string::npos) ? m_MeshPath.substr(0, lastSlash + 1) : "";
        std::string fullMtlPath = baseDir + m_MaterialPath;

        m_MaterialFile.open(fullMtlPath);
        if (!m_MaterialFile.is_open())
        {
            fullMtlPath = "../res/materials/" + m_MaterialPath;
            m_MaterialFile.open(fullMtlPath);
        }

        Material* currentMat = nullptr;

        while (std::getline(m_MaterialFile, line))
        {
            if (!line.empty() && line.back() == '\r') line.pop_back();

            if (line.rfind("newmtl ", 0) == 0)
            {
                currentMat = new Material();
                currentMat->name = line.substr(7);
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
            else if (line.rfind("map_Kd ", 0) == 0)
            {
                size_t spot = line.rfind("/");
                std::string texName = (spot != std::string::npos) ? line.substr(spot + 1) : line.substr(7);
                if(textureList.find(texName) != textureList.end()){currentMat->map_Kd = textureList[texName]->handler;}
                else
            {       
                    Texture* texture =  compileTexture(texName, "../res/textures/" + texName, textureList);
                    textureList[texName] = texture;
                    currentMat->map_Kd = texture->handler;
                }
            }
        }
        m_MaterialFile.close();
    }

    ~Loader() {}
};
