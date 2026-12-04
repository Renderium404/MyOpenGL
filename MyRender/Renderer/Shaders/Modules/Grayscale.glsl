void apply_Grayscale(inout vec4 color)
{
    float gray = dot(color.rgb, vec3(0.2126, 0.7152, 0.0722));
    color.rgb = vec3(gray);
}
