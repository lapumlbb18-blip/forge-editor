// FORGE Editor - PBR Fragment Shader
#version 330

// Input fragment attributes
in vec3 fragPosition;
in vec3 fragNormal;
in vec2 fragTexCoord;
in vec3 fragTangent;
in vec3 fragBitangent;

// Output fragment color
out vec4 finalColor;

// Input uniform variables
uniform vec3 albedo;
uniform float metallic;
uniform float roughness;
uniform float ao;

uniform vec3 viewPos;
uniform vec3 lightPos;
uniform vec3 lightColor;
uniform float lightIntensity;

// Constants for PBR
const float PI = 3.14159265359;

// Function to calculate Cook-Torrance BRDF
vec3 getNormalFromMap() {
    return normalize(fragNormal);
}

float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;

    float nom = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;

    return nom / denom;
}

float GeometrySchlickGGX(float NdotV, float roughness) {
    float r = (roughness + 1.0);
    float k = (r * r) / 8.0;

    float nom = NdotV;
    float denom = NdotV * (1.0 - k) + k;

    return nom / denom;
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);

    return ggx1 * ggx2;
}

vec3 FresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

void main() {
    // Get normal from normal map (or use default)
    vec3 N = getNormalFromMap();
    
    // View direction
    vec3 V = normalize(viewPos - fragPosition);
    
    // Light direction
    vec3 L = normalize(lightPos - fragPosition);
    
    // Half vector
    vec3 H = normalize(V + L);
    
    // Calculate reflectance at normal incidence (F0)
    vec3 F0 = vec3(0.04);
    F0 = mix(F0, albedo, metallic);
    
    // Cook-Torrance BRDF
    float NDF = DistributionGGX(N, H, roughness);
    float G = GeometrySmith(N, V, L, roughness);
    vec3 F = FresnelSchlick(max(dot(H, V), 0.0), F0);
    
    vec3 nominator = NDF * G * F;
    float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = nominator / denominator;
    
    // Diffuse (Kd = 1 - Ks)
    vec3 kS = F;
    vec3 kD = vec3(1.0) - kS;
    kD *= 1.0 - metallic;
    
    vec3 Lo = L; // Single light direction
    float NdotL = max(dot(N, L), 0.0);
    
    vec3 radiance = lightColor * lightIntensity;
    
    vec3 diffuse = kD * albedo / PI;
    vec3 color = (diffuse + specular) * radiance * NdotL;
    
    // Ambient occlusion
    color *= ao;
    
    // HDR tonemapping (ACES)
    vec3 a = 2.51;
    vec3 b = 0.03;
    vec3 c = 2.43;
    vec3 d = 0.59;
    vec3 e = 0.14;
    color = clamp((color * (a * color + b)) / (color * (c * color + d) + e), 0.0, 1.0);
    
    // Gamma correction
    color = pow(color, vec3(1.0 / 2.2));
    
    finalColor = vec4(color, 1.0);
}
