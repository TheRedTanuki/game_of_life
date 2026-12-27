#version 430

in vec2 fragTexCoord;
out vec4 finalColor;

uniform uint width;
uniform uint height;

layout(std430, binding = 1) readonly restrict buffer gridSource {
    uint gridSourceBuffer[];
};

int intMod(int x, int n) {
    return x - n * ((x - (n - 1) * int(x < 0)) / n);
}

uint fetchPixel(int x, int y) {
    x = intMod(x, int(width));
    y = intMod(y, int(height));
    if(x < 0 || y < 0 || x >= int(width) || y >= int(height)) return 0;
    return gridSourceBuffer[x + width*y];
}

void main() {
    int x = int(fragTexCoord.x*width);
    int y = int(fragTexCoord.y*height);
    float c = fetchPixel(x, y);
    //float c = fetchPixel(x, y) == 0 ? 1. : 0.;
    finalColor = vec4(c, c, c, 1.);
}