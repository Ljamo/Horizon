#type vertex
#version 460 core

layout(location = 0) in vec2 a_Position;
out vec2 v_TexCoord;

void main()
{
    gl_Position = vec4(a_Position, 0.0, 1.0);
    v_TexCoord = (a_Position + 1.0) * 0.5; // 0..1 texcoords
}


#type fragment
#version 460 core

in vec2 v_TexCoord;
out vec4 FragColor;

// float uBlendFactor = 0.051;
uniform sampler2D u_Crnt;
// uniform sampler2D u_Prev;

void main() {
    vec3 curr = texture(u_Crnt, v_TexCoord).rgb;
    // vec3 prev = texture(u_Prev, v_TexCoord).rgb;
    //FragColor = texture(u_Crnt, v_TexCoord);
    FragColor = vec4(curr, 1.0);
    // FragColor = vec4(v_TexCoord.x, v_TexCoord.y, 0, 1.0);
}