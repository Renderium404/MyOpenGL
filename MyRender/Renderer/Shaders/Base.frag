#version 330 core
out vec4 fragColor;

/* MODULE_DEFINITIONS */

void main()
{
    vec4 color = vec4(0.15, 0.48, 0.85, 1.0);
    /* MODULE_CALLS */
    fragColor = color;
}
