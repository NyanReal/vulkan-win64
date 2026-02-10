#version 450

layout(binding = 0) uniform UniformBufferObject {
    mat4 model;
    mat4 view;
    mat4 proj;
    vec3 lightDir;
    float _pad0;
    vec3 viewPos;
    float _pad1;
} ubo;

layout(location = 0) in vec3 fragNormal;
layout(location = 1) in vec3 fragPos;
layout(location = 2) in vec2 fragTexCoord;

layout(location = 0) out vec4 outColor;

void main() {
    vec3 baseColor = vec3(0.7, 0.7, 0.75);

    // Ambient
    vec3 ambient = 0.15 * baseColor;

    // Diffuse
    vec3 normal = normalize(fragNormal);
    vec3 lightDir = normalize(ubo.lightDir);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = diff * baseColor;

    // Specular (Blinn-Phong)
    vec3 viewDir = normalize(ubo.viewPos - fragPos);
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfDir), 0.0), 32.0);
    vec3 specular = vec3(0.3) * spec;

    // Rim light for style
    float rim = 1.0 - max(dot(viewDir, normal), 0.0);
    vec3 rimColor = vec3(0.1, 0.12, 0.15) * pow(rim, 3.0);

    outColor = vec4(ambient + diffuse + specular + rimColor, 1.0);
}
