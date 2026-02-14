#version 450

layout (location = 0) in vec2 outUV;

layout (location = 0) out vec4 outColor;

layout (set = 0, binding = 0, rgba8) uniform image2D otlImage;

layout(std430, binding = 1) buffer PixelBuffer{
    vec2 pix;
    vec2 depth;
    vec2 cord;
} pixCoord;

void main() 
{	
	vec2 uvCord = gl_FragCoord.xy;// - 0.5;
	//vec4 selColor = vec4(0.92, 0.58, 0.18, 1.);
	
	outColor = imageLoad(otlImage, ivec2(uvCord));
}