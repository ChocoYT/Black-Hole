#version 460 core

in vec2 texCoord;

out vec4 FragColor;

uniform sampler2D computedTex;

void main()
{
    FragColor = texture(computedTex, texCoord);
}
