// FORGE Editor - Simple Fragment Shader
#version 330

in vec3 fragPosition;
in vec3 fragNormal;
in vec2 fragTexCoord;

uniform vec4 color;
uniform sampler2D texture0;
uniform bool useTexture;

out vec4 finalColor;

void main() {
    vec3 normal = normalize(fragNormal);
    vec3 lightDir = normalize(vec3(10.0, 10.0, 10.0));
    
    // Ambient
    float ambientStrength = 0.3;
    vec3 ambient = ambientStrength * vec3(1.0);
    
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = diff * vec3(1.0);
    
    // Combine
    vec3 result = (ambient + diffuse) * color.rgb;
    
    // Apply texture if enabled
    if (useTexture) {
        vec4 texColor = texture(texture0, fragTexCoord);
        result *= texColor.rgb;
    }
    
    finalColor = vec4(result, color.a);
}
