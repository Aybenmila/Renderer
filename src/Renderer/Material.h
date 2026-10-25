#pragma once 

#include <string>
#include <unordered_map>
#include <vector>
#include <glm/glm.hpp>

#include "textures.h"

inline Texture* compileTexture(const std::string &name,const std::string &texturePath,std::unordered_map<std::string, Texture*> &textureList)
{
    Texture* texture = new Texture(name,texturePath,GL_REPEAT);
    textureList[name] = texture;

    return texture;
}

inline Texture* pureWhite = nullptr;
inline Texture* pureBlack = nullptr;

inline void initpureWhite(std::string path,std::unordered_map<std::string, Texture*> &textureList){
    pureWhite = compileTexture("pureWhite",path,textureList);
}

inline void initpureBlack(std::string path,std::unordered_map<std::string, Texture*> &textureList){
    pureBlack = compileTexture("pureBlack",path,textureList);
}

struct Material 
{
    std::string name = "";
    glm::vec3 Kd = glm::vec3(1.0,1.0,1.0);
    glm::vec3 Ks = glm::vec3(0.0,0.0,0.0);
    float Ns = 255;
    uint64_t map_Kd =pureWhite->handler;
    uint64_t map_Ks =pureWhite->handler;
    uint64_t map_Nr =pureWhite->handler;
};

struct MaterialList
{   
    std::vector<Material> materialList; 

};

class MaterialClass
{

};
