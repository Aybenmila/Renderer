#shader vertex
#version 460 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec3 normals;     
layout(location = 2) in vec2 texCoords;

out vec2 v_TexCoords;
out vec3 v_Normal;
out vec3 v_FragPos;

uniform mat4 u_Proj;
uniform mat4 u_View;
uniform mat4 u_Model;

void main()
{
    gl_Position = u_Proj * u_View * u_Model * position;
    v_TexCoords = texCoords;
    
    v_Normal =  mat3(transpose(inverse(u_Model))) * normals;
    
    v_FragPos = vec3(u_Model * position); 
}



#shader fragment
#version 460 core

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

layout(location = 0) out vec4 color;

const int MAX_LIGHTS = 80;

in vec2 v_TexCoords;
in vec3 v_Normal;
in vec3 v_FragPos;

uniform float u_LightList[MAX_LIGHTS * 12]; 
uniform int u_LightCount;

uniform sampler2D u_TextureSlot; 
uniform float u_UseTexture;
uniform vec4 u_Color = vec4(1.0, 1.0, 1.0, 1.0); 
uniform vec3 u_ViewPos;

// Dışarıdan (C++ tarafından) yüklenecek Material uniform'u
uniform Material u_Material;

void main()
{
    // 1. Temel Dokusal Renk
    vec4 baseColor = u_Color;
    if (u_UseTexture > 0.5)
    {
        baseColor = texture(u_TextureSlot, v_TexCoords) * u_Color;
    }

    vec3 totalAmbient  = vec3(0.0);
    vec3 totalDiffuse  = vec3(0.0);
    vec3 totalSpecular = vec3(0.0);
    
    vec3 norm = normalize(v_Normal);
    vec3 viewDir = normalize(u_ViewPos - v_FragPos);

    // 2. Çoklu Işık Döngüsü
    if (u_LightCount > 0)
    {
        for (int i = 0; i < u_LightCount; i++)
        {
            int baseIndex = i * 12;

            // Dizi Elemanlarını Çekme:
            // [0..2]: Position | [3..5]: Ambient | [6..8]: Diffuse | [9..11]: Specular
            vec3 lightPos      = vec3(u_LightList[baseIndex],     u_LightList[baseIndex + 1],  u_LightList[baseIndex + 2]); 
            vec3 lightAmbient  = vec3(u_LightList[baseIndex + 3], u_LightList[baseIndex + 4],  u_LightList[baseIndex + 5]);
            vec3 lightDiffuse  = vec3(u_LightList[baseIndex + 6], u_LightList[baseIndex + 7],  u_LightList[baseIndex + 8]);
            vec3 lightSpecular = vec3(u_LightList[baseIndex + 9], u_LightList[baseIndex + 10], u_LightList[baseIndex + 11]);

            vec3 lightDir = normalize(lightPos - v_FragPos);
            
            // A) Ambient (Ortam Işığı Hesabı)
            totalAmbient += lightAmbient * u_Material.ambient;

            // B) Diffuse (Yaylan Işık Hesabı)
            float diff = max(dot(norm, lightDir), 0.0);
            totalDiffuse += diff * lightDiffuse * u_Material.diffuse;

            // C) Specular (Parlama Işığı Hesabı)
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
        // Hiç ışık yoksa varsayılan materyal ortam ışığı
        totalAmbient = u_Material.ambient;
    }

    // 3. Renklerin Birleştirilmesi
    vec3 resultLighting = totalAmbient + totalDiffuse;
    
    // Parlama ışığını (Specular) nesne renginden bağımsız olarak üstüne ekliyoruz
    color = vec4(baseColor.rgb * resultLighting + totalSpecular, baseColor.a);
}