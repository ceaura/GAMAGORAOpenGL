#version 460

layout(location = 0) in vec3 iPos;
layout(location = 1) in vec3 iNorm;
layout(location = 2) in vec2 iTexcoord;
layout(location = 3) in vec3 iOffset;

uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 position;
out vec3 normal;
out vec2 texcoord;

uniform vec3 offsets[100];

void main() {
    normal = iNorm;
    texcoord = iTexcoord;
    vec4 positionCS = projectionMatrix * viewMatrix * vec4(iPos + iOffset, 1.f);
    gl_Position = positionCS;
}
