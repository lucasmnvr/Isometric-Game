#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTex;

out vec2 texCoord;

uniform vec2 uOffset;
uniform vec2 uScale;

void main()
{
    vec3 pos = aPos;
    pos.x = pos.x * uScale.x + uOffset.x;
    pos.y = pos.y * uScale.y + uOffset.y;

    gl_Position = vec4(pos.x,pos.y,0.0,1.0);
    texCoord = aTex;
}