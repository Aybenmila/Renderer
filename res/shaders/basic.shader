#shader vertex
#version 460 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoords;

out vec2 v_TexCoords;

uniform mat4 u_Proj;
uniform mat4 u_View;
uniform mat4 u_Model;


void main()
{
    gl_Position = u_Proj  * u_View * u_Model * position;
    v_TexCoords = texCoords;
}


#shader fragment
#version 460 core

layout(location = 0) out vec4 color;

in vec2 v_TexCoords;

uniform sampler2D u_TextureSlot;
uniform float u_UseTexture;
uniform vec4 u_Color = vec4(1.0,1.0,1.0,1.0);

void main()
{
    if (u_UseTexture>0.5){
    color = texture(u_TextureSlot, v_TexCoords) * u_Color;
    }
    else
    {
        color = u_Color;
    }
}
