#version 410 core

in vec3 fPosition;
in vec3 fNormal;
in vec2 fTexCoords;
in vec4 fragPosLightSpace;
in vec4 fPosEye;

out vec4 fColor;

//matrice
uniform mat4 model;
uniform mat4 view;
uniform mat3 normalMatrix;

//lumini
uniform vec3 lightDir;
uniform vec3 lightColor;

uniform vec3 pointLightPos;
uniform vec3 pointLightColor;
uniform vec3 pointLightPos1;
uniform vec3 pointLightColor1;
uniform vec3 pointLightPos2;
uniform vec3 pointLightColor2;
uniform vec3 pointLightPos3;
uniform vec3 pointLightColor3;

uniform vec3 jeepSpotPos1;
uniform vec3 jeepSpotPos2;
uniform vec3 jeepSpotDir1;
uniform vec3 jeepSpotDir2;
uniform vec3 jeepSpotColor;
uniform bool isHeadlight;
uniform vec3 emissiveColor;

//texturi
uniform sampler2D diffuseTexture;
uniform sampler2D specularTexture;

//fog si shadow
uniform vec3 fogColor = vec3(0.5, 0.5, 0.5);
uniform float fogDensity;
uniform int isNight;
uniform sampler2D shadowMap;

//parametri shader
uniform float alpha;

vec3 ambient;
float ambientStrength = 0.2f;
vec3 diffuse;
vec3 specular;
float specularStrength = 0.5f;

//poin light
void computePointLight(vec3 pointLightPos, vec3 pointLightColor) {
    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;

    vec3 normalEye = normalize(normalMatrix * fNormal);
    vec3 lightDir2 = pointLightPos - fPosition;
    float distance2 = max(length(lightDir2), 0.001f);
    lightDir2 = normalize(lightDir2);

    float attenuation2 = 1.0 / (constant + linear * distance2 + quadratic * (distance2 * distance2));
    vec3 viewDir = normalize(-fPosEye.xyz);
    vec3 halfVector = normalize(lightDir2 + viewDir);

    ambient += ambientStrength * pointLightColor * attenuation2;
    diffuse += max(dot(normalEye, lightDir2), 0.0f) * pointLightColor * attenuation2;
    float specCoeff = pow(max(dot(normalEye, halfVector), 0.0f), 64.0f);
    specular += specularStrength * specCoeff * pointLightColor * attenuation2;
}

//spot light
void computeSpotLight(vec3 spotPos, vec3 spotDir, vec3 spotColor) {
    vec3 lightDirToFrag = normalize(spotPos - fPosition);
    vec3 spotDirNorm = normalize(spotDir);
    float theta = dot(lightDirToFrag, -spotDirNorm);
    float innerCutOff = cos(radians(20.0));
    float outerCutOff = cos(radians(35.0));

    if(theta > outerCutOff) {
        float epsilon = innerCutOff - outerCutOff;
        float intensity = clamp((theta - outerCutOff) / epsilon, 0.0, 1.0);
        float dist = length(spotPos - fPosition);
        float attenuation = 1.0 / (1.0 + 0.01 * dist + 0.003 * dist * dist);

        vec3 normalEye = normalize(normalMatrix * fNormal);
        float diff = max(dot(normalEye, lightDirToFrag), 0.0);
        vec3 viewDir = normalize(-fPosEye.xyz);
        vec3 halfVector = normalize(lightDirToFrag + viewDir);
        float specCoeff = pow(max(dot(normalEye, halfVector), 0.0), 32.0);
        float strength = 25.0;

        diffuse += diff * spotColor * intensity * attenuation * strength;
        specular += specularStrength * specCoeff * spotColor * intensity * attenuation * strength * 0.5;
        ambient += spotColor * intensity * attenuation * 0.3;
    }
}

//shadow mapping
float computeShadow() {
    vec3 normalizedCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    normalizedCoords = normalizedCoords * 0.5 + 0.5;

    if (normalizedCoords.z > 1.0f) 
        return 0.0f;

    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);

    vec3 normalEye = normalize(normalMatrix * fNormal);
    vec3 lightDirN = normalize(lightDir);
    float bias = max(0.005 * (1.0 - dot(normalEye, lightDirN)), 0.001);

    for(int x = -1; x <= 1; x++) {
        for(int y = -1; y <= 1; y++) {
            float pcfDepth = texture(shadowMap, normalizedCoords.xy + vec2(x, y) * texelSize).r;
            shadow += normalizedCoords.z - bias > pcfDepth ? 1.0 : 0.0;
        }
    }

    shadow /= 9.0;

    return shadow;
}

//directional light
void computeDirLight() {
    vec3 normalEye = normalize(normalMatrix * fNormal);
    vec3 lightDirN = normalize(lightDir);
    vec3 viewDir = normalize(-fPosEye.xyz);
    vec3 halfVector = normalize(lightDirN + viewDir);

    ambient = ambientStrength * lightColor;
    ambient *= texture(diffuseTexture, fTexCoords).rgb;

    diffuse = max(dot(normalEye, lightDirN), 0.0f) * lightColor;
    diffuse *= texture(diffuseTexture, fTexCoords).rgb;

    float specCoeff = pow(max(dot(normalEye, halfVector), 0.0f), 64.0f);
    specular = specularStrength * specCoeff * lightColor;
    specular *= texture(specularTexture, fTexCoords).rgb;
}

//fog
float computeFog() {
    float fragDist = length(fPosEye.xyz);
    float safeFogDensity = max(fogDensity, 0.0f);
    float factor = exp(-pow(fragDist * safeFogDensity, 2.0f));
    return clamp(factor, 0.0f, 1.0f);
}

void main() {
    ambient = vec3(0.0f);
    diffuse = vec3(0.0f);
    specular = vec3(0.0f);
    float shadow = 0.0f;

       if (isHeadlight) {
        fColor = vec4(emissiveColor * 2.5, 1.0);
        return;
    }

    
    if(isNight == 0) {
        computeDirLight();
        shadow = computeShadow();
    }

       computePointLight(pointLightPos, pointLightColor);
    computePointLight(pointLightPos1, pointLightColor1);
    computePointLight(pointLightPos2, pointLightColor2);
    computePointLight(pointLightPos3, pointLightColor3);

    
    computeSpotLight(jeepSpotPos1, jeepSpotDir1, jeepSpotColor);
    computeSpotLight(jeepSpotPos2, jeepSpotDir2, jeepSpotColor);

    
    float fog = computeFog();
    vec4 finalFogColor = vec4(fogColor, 1.0f);

    vec4 textureColor = texture(diffuseTexture, fTexCoords);
    if(length(textureColor.rgb) < 0.01) textureColor = vec4(0.0,0.0,0.0,1.0);
    if(textureColor.a < 0.1) discard;

    vec3 color = min(
        (ambient + (1.0 - shadow) * diffuse) * textureColor.rgb +
        (1.0 - shadow) * specular * texture(specularTexture, fTexCoords).rgb,
        1.0f
    );

    fColor = mix(finalFogColor, vec4(color, 1.0f), fog);
}
