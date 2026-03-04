// FORGE Editor - PBR Vertex Shader
#version 330

// Input vertex attributes
in vec3 vertexPosition;
in vec3 vertexNormal;
in vec2 vertexTexCoord;
in vec3 vertexTangent;
in vec3 vertexBitangent;

// Input uniform variables
uniform mat4 mvp;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

// Output vertex attributes
out vec3 fragPosition;
out vec3 fragNormal;
out vec2 fragTexCoord;
out vec3 fragTangent;
out vec3 fragBitangent;

void main() {
    // Calculate vertex position in clip space
    gl_Position = mvp * vec4(vertexPosition, 1.0);
    
    // Pass position in world space
    fragPosition = vec3(model * vec4(vertexPosition, 1.0));
    
    // Pass normal in world space
    fragNormal = normalize(mat3(model) * vertexNormal);
    
    // Pass texture coordinates
    fragTexCoord = vertexTexCoord;
    
    // Pass tangent and bitangent
    fragTangent = normalize(mat3(model) * vertexTangent);
    fragBitangent = normalize(mat3(model) * vertexBitangent);
}
