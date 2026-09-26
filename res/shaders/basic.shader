#shader vertex
#version 460 core

layout(location = 0) in vec3 a_Pos;
layout(location = 1) in vec3 a_Normal;
layout(location = 2) in vec2 a_TexCoord;

out vec2 v_TexCoords;
out vec3 v_Normal;
out vec3 v_FragPos;

uniform mat4 u_Proj;
uniform mat4 u_View;
uniform mat4 u_Model;

void main()
{
    v_TexCoords = a_TexCoord;
    v_Normal = mat3(transpose(inverse(u_Model))) * a_Normal;
    v_FragPos = vec3(u_Model * vec4(a_Pos, 1.0));

    gl_Position = u_Proj * u_View * vec4(v_FragPos, 1.0);
}

#shader fragment
#version 460 core
#extension GL_ARB_bindless_texture : require

// TÜM SAMPLER'LARI BINDLESS YAPAN SATIR (ŞART)
layout(bindless_sampler) uniform;

struct Material {
    sampler2D diffuse; // uint64_t YERİNE sampler2D YAPILDI
    vec3 specular;
    float shininess;
};

layout(location = 0) out vec4 color;

in vec2 v_TexCoords;
in vec3 v_Normal;
in vec3 v_FragPos;

uniform int u_LightCount;
uniform float u_UseTexture;
uniform vec4 u_Color = vec4(1.0, 1.0, 1.0, 1.0); 
uniform vec3 u_ViewPos;
uniform Material u_Material;

// SSBO Tanımlaması (Binding 0)
layout(std430, binding = 0) buffer u_LightList
{
    float u_LightRaw[];
};

void main()
{
    vec4 baseColor = u_Color;
    
    // Doğrudan Material.diffuse Sampler'ı Okunuyor
    vec3 texColor = texture(u_Material.diffuse, v_TexCoords).rgb;

    if (u_UseTexture > 0.5)
    {
        baseColor = vec4(texColor, 1.0) * u_Color;
    }

    vec3 totalAmbient  = vec3(0.0);
    vec3 totalDiffuse  = vec3(0.0);
    vec3 totalSpecular = vec3(0.0);
    
    vec3 norm = normalize(v_Normal);
    vec3 viewDir = normalize(u_ViewPos - v_FragPos);

    if (u_LightCount > 0)
    {
        for (int i = 0; i < u_LightCount; i++)
        {
            int baseIndex = i * 12;

            vec3 lightPos      = vec3(u_LightRaw[baseIndex],     u_LightRaw[baseIndex + 1],  u_LightRaw[baseIndex + 2]); 
            vec3 lightAmbient  = vec3(u_LightRaw[baseIndex + 3], u_LightRaw[baseIndex + 4],  u_LightRaw[baseIndex + 5]);
            vec3 lightDiffuse  = vec3(u_LightRaw[baseIndex + 6], u_LightRaw[baseIndex + 7],  u_LightRaw[baseIndex + 8]);
            vec3 lightSpecular = vec3(u_LightRaw[baseIndex + 9], u_LightRaw[baseIndex + 10], u_LightRaw[baseIndex + 11]);

            vec3 lightDir = normalize(lightPos - v_FragPos);
            
            // Ambient
            totalAmbient += lightAmbient * texColor;

            // Diffuse
            float diff = max(dot(norm, lightDir), 0.0);
            totalDiffuse += diff * lightDiffuse * texColor;

            // Specular
            if (diff > 0.0) 
            {
                vec3 reflectDir = reflect(-lightDir, norm);
                float spec = pow(max(dot(viewDir, reflectDir), 0.0), u_Material.shininess);
                totalSpecular += spec * lightSpecular * u_Material.specular;
            }
        }
    }
    else
    {
        totalAmbient = vec3(0.1) * texColor;
    }

    vec3 resultLighting = totalAmbient + totalDiffuse;
    color = vec4(baseColor.rgb * resultLighting + totalSpecular, baseColor.a);
}