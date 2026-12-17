
#version 410

uniform vec2 resolution;

uniform vec2 center_hi;
uniform vec2 center_lo;
uniform float scale_hi;
uniform float scale_lo;

uniform int max_iter;

out vec4 fragColor;

void main() {
    // Восстанавливаем double из двух float
    dvec2 center = dvec2(center_hi) + dvec2(center_lo);
    double scale = double(scale_hi) + double(scale_lo);

    dvec2 pixel = dvec2(gl_FragCoord.xy);

    dvec2 c = center + dvec2(
        (pixel.x - double(resolution.x) * 0.5) * scale,
        (pixel.y - double(resolution.y) * 0.5) * scale
    );

    dvec2 z = dvec2(0.0);
    int iter = 0;

    for (int i = 0; i < max_iter; ++i) {
        double x = z.x * z.x - z.y * z.y + c.x;
        double y = 2.0 * z.x * z.y + c.y;

        z = dvec2(x, y);

        if (dot(z, z) > 4.0)
            break;

        iter++;
    }

    if (iter >= max_iter) {
        fragColor = vec4(0.0, 0.0, 0.0, 1.0);
    } else {
        float t = float(iter) * 0.035;

        vec3 color = 0.5 + 0.5 * cos(
            t + vec3(0.0, 2.0, 4.0)
        );

        fragColor = vec4(color, 1.0);
    }
}
