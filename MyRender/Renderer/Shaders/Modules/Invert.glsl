void apply_Invert(inout vec4 color)
{
    color.rgb = vec3(1.0) - color.rgb;
}
