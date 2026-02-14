#version 450

layout (location = 0) in vec3 fragColor;
layout (location = 1) in vec3 fragPosWorld;
layout (location = 2) in vec3 fragNormalWorld;
layout (location = 3) in vec2 fragTextureCoord;

//layout (set = 0, binding = 2, rgba8) uniform image2D otlImage;
layout (set = 1, binding = 1) uniform sampler2D texSampler;

layout (location = 0) out vec4 outColor;

struct PointLight {
    vec4 position; // ignore w
    vec4 color; // w is intensity
};

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projection;
    mat4 view;
    mat4 invView;
    vec4 srnSize;
    vec4 ambientLightColor; // w is intensity
    PointLight pointLights[10];
    int numLights;
} ubo;

layout(set = 1, binding = 0) uniform ObjectUbo {
  mat4 modelMatrix;
  mat4 normalMatrix;
  vec4 ids; // w is intensity
  vec4 selection;
} objubo;

layout(push_constant) uniform Push {
    mat4 modelMatrix;
    mat4 normalMatrix;
} push;

layout(std430, binding = 1) buffer PixelBuffer{
    vec2 pix;
    vec2 depth;
    vec2 cord;
} pixCoord;

void main() {
    
    //pixCoord.pix[2] = 9997.0;
    //pixCoord.pix[3] = 9998.0;
    
    if (pixCoord.pix.y != 0.) {
        if(abs(pixCoord.pix.y-gl_FragCoord.y) < 0.6 && abs(pixCoord.pix.x-gl_FragCoord.x) < 0.6) {
            if(pixCoord.depth.x != 0.0){
                if (gl_FragCoord.z < pixCoord.depth.x){
                    pixCoord.depth.x = gl_FragCoord.z;
                    pixCoord.depth.y = objubo.ids.y;
                    pixCoord.cord.x = objubo.ids.z;
                    pixCoord.cord.y = objubo.ids.w;
                    
                }
            } else{
                pixCoord.depth.x = gl_FragCoord.z;
                pixCoord.depth.y = objubo.ids.y;
                pixCoord.cord.x = objubo.ids.z;
                pixCoord.cord.y = objubo.ids.w;
            }
        }
    }
    
    vec3 diffuseLight = ubo.ambientLightColor.xyz * ubo.ambientLightColor.w;
    vec3 specularLight = vec3(0.0);
    vec3 surfaceNormal = normalize(fragNormalWorld);
    
    vec3 cameraPosWorld = ubo.invView[3].xyz;
    vec3 viewDirection = normalize(cameraPosWorld - fragPosWorld);
    
    for (int i = 0; i < ubo.numLights; i++) {
        PointLight light = ubo.pointLights[i];
        vec3 directionToLight = light.position.xyz - fragPosWorld;
        float attenuation = 1.0 / dot(directionToLight, directionToLight); // distance squared
        directionToLight = normalize(directionToLight);
        
        float cosAngIncidence = max(dot(surfaceNormal, directionToLight), 0);
        vec3 intensity = light.color.xyz * light.color.w * attenuation;
        
        diffuseLight += intensity * cosAngIncidence;
        
        // specular lighting
        vec3 halfAngle = normalize(directionToLight + viewDirection);
        float blinnTerm = dot(surfaceNormal, halfAngle);
        blinnTerm = clamp(blinnTerm, 0, 1);
        blinnTerm = pow(blinnTerm, 512.0); // higher values -> sharper highlight
        specularLight += intensity * blinnTerm;
    }
    
    if (objubo.selection[3] > 0.5) {
        //imageStore(otlImage, ivec2(gl_FragCoord.xy), objubo.ids / 1000);
    }
    outColor = vec4(diffuseLight * fragColor + specularLight * fragColor, 1.0) * texture(texSampler, fragTextureCoord);
}