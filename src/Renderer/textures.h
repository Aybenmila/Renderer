#pragma once

#include "renderer.h"
#include "../vendor/stb/stb_image.h"

#include <string>

class Texture
{
private:
    unsigned int m_RendererId;
    std::string m_FilePath;
    unsigned char* m_LocalBuffer;
    int m_Width , m_Height , m_BPP;
    unsigned int m_TextureRenderType;

public:
    std::string name;
    uint64_t handler;
    Texture(const std::string &name,const std::string& path,unsigned int renderType);
    ~Texture();



    inline int getWidth();
    inline int getHeight();
};
