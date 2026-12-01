#version 330 core

flat in vec3 FragColor;
in vec2 TexCoord;
out vec4 OutColor;

uniform sampler2D u_Texture;
uniform float u_TextureMix;

void main()
{
    vec4 texColor = texture(u_Texture, TexCoord);
    vec3 finalRgb = mix(FragColor, texColor.rgb, u_TextureMix);
    OutColor = vec4(finalRgb, 1.0);
}