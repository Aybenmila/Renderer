#shader vertex
#version 460 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec3 inputColor;
layout(location = 2) in vec2 texCoords;

out vec2 v_TexCoords;
out vec4 v_color;

uniform mat4 u_MVP;

void main()
{
    gl_Position = u_MVP * position;
    v_TexCoords = texCoords;
    v_color = vec4(inputColor.rgb,1.0);
}


#shader fragment
#version 460 core

layout(location = 0) out vec4 color;

in vec2 v_TexCoords;
in vec4 v_color;

uniform sampler2D u_Texture;

void main()
{
    color = texture(u_Texture, v_TexCoords) * v_color;
}
