#pragma once

#include "renderer.h"
#include "vendor/stb/stb_image.h"

class Texture
{
private:
    unsigned int m_RendererId;
    std::string m_FilePath;
    unsigned char* m_LocalBuffer;
    int m_Width , m_Height , m_BPP;
    unsigned int m_TextureRenderType;

public:
    Texture(const std::string& path,unsigned int renderType);
    ~Texture();

    void bind(unsigned int slot = 0)const;
    void unBind()const;


    inline int getWidth();
    inline int getHeight();
};