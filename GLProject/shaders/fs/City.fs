#version 330 core
// based on L5-Multi.fs (lights) and L6.fs (material)
out vec4 FragColor;

struct DirLight {
    vec3 direction;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3 position;

    float constant;
    float linear;
    float quadratic;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct SpotLight {
    vec3 position;
    vec3 direction;
    float cutOff;
    float outerCutOff;

    float constant;
    float linear;
    float quadratic;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

#define MAX_POINT_LIGHTS 8

in vec3 fragPos;
in vec3 fragNormal;
in vec2 texCoord;

uniform vec4 objectColor;
uniform sampler2D textureSample;
uniform vec3 viewPos;
uniform Material material;
uniform DirLight dirLight;
uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform int pointLightCount;
uniform SpotLight spotLight;

// additions to the lecture shader: glowing objects and water fog
uniform float emissive;
uniform vec3 deepColor;
uniform vec3 shallowColor;
uniform float fogDensity;

// function prototypes
vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir, vec3 color);
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 color);
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 color);

void main()
{
    vec3 viewDir = normalize(viewPos - fragPos);
    vec3 norm = normalize(fragNormal);
    if (dot(norm, viewDir) < 0.0) norm = -norm;      // two sided surfaces
    vec3 color = texture(textureSample, texCoord).rgb * objectColor.rgb;

    // phase 1: directional lighting
    vec3 result = CalcDirLight(dirLight, norm, viewDir, color);
    // phase 2: point lights
    for (int i = 0; i < pointLightCount; i++)
        result += CalcPointLight(pointLights[i], norm, fragPos, viewDir, color);
    // phase 3: spot light
    result += CalcSpotLight(spotLight, norm, fragPos, viewDir, color);

    result = mix(result, color, emissive);

    // water: fog by distance, colour by height
    float dist = length(viewPos - fragPos);
    float fog = 1.0 - exp(-pow(dist * fogDensity, 2.0));
    vec3 water = mix(deepColor, shallowColor, smoothstep(-15.0, 12.0, fragPos.y));
    FragColor = vec4(mix(result, water, fog), objectColor.a);
}

// fix: the lecture used no pow() or a fixed 32, here material.shininess is used
float CalcSpecular(vec3 lightDir, vec3 normal, vec3 viewDir)
{
    if (dot(normal, lightDir) <= 0.0) return 0.0;
    vec3 halfwayDir = normalize(lightDir + viewDir);
    return pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
}

// calculates the color when using a directional light.
vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir, vec3 color)
{
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(normal, lightDir), 0.0);
    float spec = CalcSpecular(lightDir, normal, viewDir);
    vec3 ambient = light.ambient * material.ambient * color;
    vec3 diffuse = light.diffuse * diff * material.diffuse * color;
    vec3 specular = light.specular * spec * material.specular;
    return (ambient + diffuse + specular);
}

// calculates the color when using a point light.
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 color)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    float spec = CalcSpecular(lightDir, normal, viewDir);
    // attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    vec3 ambient = light.ambient * material.ambient * color;
    vec3 diffuse = light.diffuse * diff * material.diffuse * color;
    vec3 specular = light.specular * spec * material.specular;
    return (ambient + diffuse + specular) * attenuation;
}

// calculates the color when using a spot light.
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 color)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    float spec = CalcSpecular(lightDir, normal, viewDir);
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    // spotlight intensity
    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
    vec3 ambient = light.ambient * material.ambient * color;
    vec3 diffuse = light.diffuse * diff * material.diffuse * color;
    vec3 specular = light.specular * spec * material.specular;
    return (ambient + diffuse + specular) * attenuation * intensity;
}
