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
#extension GL_ARB_gpu_shader_int64 : require

layout(bindless_sampler) uniform;

struct Material {
    uint64_t diffuse; 
    uint64_t specular;
    float shininess;
};

layout(location = 0) out vec4 color;

in vec2 v_TexCoords;
in vec3 v_Normal;
in vec3 v_FragPos;

uniform int u_LightCount;
uniform vec3 u_LightColor = vec3(1.0, 1.0, 1.0); 
uniform vec3 u_ViewPos;
uniform Material u_Material;

// SSBO Tanımlaması (Binding 0)
layout(std430, binding = 0) buffer u_LightList
{
    float u_LightRaw[];
};

void main()
{
    vec3 texColor;
    vec3 specularMap;

    if (u_Material.specular != 0uL)
    {
        specularMap = texture(sampler2D(u_Material.specular), v_TexCoords).rgb;
    }
    else
    {
        specularMap = vec3(0.0, 0.0, 0.0);
    }

    if (u_Material.diffuse != 0uL)
    {
        texColor = texture(sampler2D(u_Material.diffuse), v_TexCoords).rgb;
    }
    else
    {
        texColor = vec3(1.0, 1.0, 1.0);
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
            vec3 lightDir;
            float distance = 0.0;
            int baseIndex = i * 21;

            vec3 lightPosDic = vec3(u_LightRaw[baseIndex],     u_LightRaw[baseIndex + 1], u_LightRaw[baseIndex + 2]); 
            vec3 lightAmbient   = vec3(u_LightRaw[baseIndex + 3], u_LightRaw[baseIndex + 4], u_LightRaw[baseIndex + 5]);
            vec3 lightDiffuse   = vec3(u_LightRaw[baseIndex + 6], u_LightRaw[baseIndex + 7], u_LightRaw[baseIndex + 8]);
            vec3 lightSpecular  = vec3(u_LightRaw[baseIndex + 9], u_LightRaw[baseIndex + 10], u_LightRaw[baseIndex + 11]);

            float lightType = u_LightRaw[baseIndex + 12];   

            float attenuation = 1;

            float intensity = 1;

            if(lightType <= 0.5) 
            {
                lightDir = normalize(-lightPosDic.xyz);
            }else if(lightType > 0.5)
            {
                float constant = u_LightRaw[baseIndex + 13];
                float linear = u_LightRaw[baseIndex + 14];
                float quadratic = u_LightRaw[baseIndex + 15];


                vec3 spotDir = vec3(u_LightRaw[baseIndex + 16],u_LightRaw[baseIndex + 17],u_LightRaw[baseIndex + 18]);

                float theta = dot(normalize(v_FragPos - lightPosDic.xyz), spotDir);
                
                float cutOff = u_LightRaw[baseIndex + 19];
                float outerCutOff = u_LightRaw[baseIndex + 20];
               
                
                if(lightType > 1.5)
                {
                    float epsilon = cutOff - outerCutOff;
                    intensity = clamp((theta - outerCutOff) / epsilon, 0.0, 1.0);

                }

                if(lightType > 0.5 && lightType <= 1.5)
                {
                    lightDir = normalize(lightPosDic.xyz - v_FragPos);
                    distance = length(lightPosDic.xyz - v_FragPos);
                    attenuation = 1.0 / (constant + linear * distance + quadratic * (distance * distance)); 
                }

                if(theta > cutOff)
                {
                    lightDir = normalize(lightPosDic.xyz - v_FragPos);
                    distance = length(lightPosDic.xyz - v_FragPos); 
                    attenuation = 1.0 / (constant + linear * distance + quadratic * (distance * distance)); 

                }else
                {
                    color = vec4(lightAmbient * texColor.xyz,1.0); 
                }
                
                }


            // AMBIENT
            totalAmbient += (u_LightColor * lightAmbient * texColor) * attenuation;

            // DIFFUSE
            float diff = max(dot(norm, lightDir), 0.0);
            totalDiffuse += (diff * u_LightColor * lightDiffuse * texColor) * attenuation;

            // SPECULAR
            if (diff > 0.0) 
            {
                vec3 reflectDir = reflect(-lightDir, norm);
                float spec = pow(max(dot(viewDir, reflectDir), 0.0), u_Material.shininess);
                totalSpecular += (spec * u_LightColor * lightSpecular * specularMap) * attenuation;
            }
        }
    }
    else
    {
        // Işık yoksa en azından dokunun rengi (texColor) ortam ışığıyla çarpılarak gösterilir
        totalAmbient = u_LightColor * vec3(0.1) * texColor;
    }

    vec3 finalColor = totalAmbient + totalDiffuse + totalSpecular;
    color = vec4(finalColor, 1.0);
}
