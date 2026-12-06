#version 430

in vec2 fragTexCoord;
out vec4 finalColor;

uniform uint width;
uniform uint height;

layout(std430, binding = 1) readonly restrict buffer gridSource {
    uint gridSourceBuffer[];
};

uint fetchPixel(uint x, uint y) {
    if(x < 0 || y < 0 || x >= width || y >= height) return 0;
    return gridSourceBuffer[x + width*y];
}

void main() {
    uint x = uint(fragTexCoord.x*width);
    uint y = uint(fragTexCoord.y*height);
    float c = fetchPixel(x, y) == 0 ? 1. : 0.;
    finalColor = vec4(c, c, c, 1.);
}