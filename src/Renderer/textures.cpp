#include "textures.h"


Texture::Texture(const std::string &name,const std::string& path, unsigned int renderType)
: m_RendererId(0) , m_FilePath(path) , m_LocalBuffer(nullptr) , m_Width(0) , m_Height(0), m_BPP(0) , m_TextureRenderType(renderType),name(name)
{
    stbi_set_flip_vertically_on_load(1);
    m_LocalBuffer = stbi_load(path.c_str(),&m_Width,&m_Height,&m_BPP,4);

    GlCall(glGenTextures(1,&m_RendererId));
    GlCall(glBindTexture(GL_TEXTURE_2D,m_RendererId));

    GlCall(glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR));
    GlCall(glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR));
    GlCall(glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,m_TextureRenderType));
    GlCall(glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,m_TextureRenderType));

    GlCall(glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,m_Width,m_Height,0,GL_RGBA,GL_UNSIGNED_BYTE,m_LocalBuffer));
    GlCall(glBindTexture(GL_TEXTURE_2D,0))

    handler = glGetTextureHandleARB(m_RendererId);

    GlCall(glMakeTextureHandleResidentARB(handler));

    if(handler != 0)
    {
        glMakeTextureHandleResidentARB(handler); 
    }
    if(m_LocalBuffer)
    {
        stbi_image_free(m_LocalBuffer);
    }

}
Texture::~Texture()
{
    glMakeImageHandleNonResidentARB(handler);
    GlCall(glDeleteTextures(1,&m_RendererId));
};

