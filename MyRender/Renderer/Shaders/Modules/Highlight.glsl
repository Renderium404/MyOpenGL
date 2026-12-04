void apply_Highlight(inout vec4 color)
{
    color.rgb = mix(color.rgb, vec3(1.0, 0.8, 0.0), 0.45);
}
