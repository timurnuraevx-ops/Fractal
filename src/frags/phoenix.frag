#version 410

uniform int max_iter;
uniform float scale_hi;
uniform float scale_lo;
uniform vec2 window;
uniform float x_center_lo;
uniform float x_center_hi;
uniform float y_center_lo;
uniform float y_center_hi;
uniform float re_c_hi;
uniform float re_c_lo;
uniform float im_c_hi;
uniform float im_c_lo;
uniform float re_p_hi;
uniform float re_p_lo;
uniform float im_p_hi;
uniform float im_p_lo;

out vec4 frag_color;

vec3 pallet(float t) {
     vec3 colors[7] = vec3[7](
        vec3(0.06, 0.11, 0.44),
        vec3(0.14, 0.34, 0.73),
        vec3(0.52, 0.83, 0.95),
        vec3(1.00, 0.96, 0.79),
        vec3(0.96, 0.70, 0.16),
        vec3(0.64, 0.29, 0.08),
        vec3(0.06, 0.11, 0.44)
    );

    float x = fract(t) * 6;
    int i = min(int(floor(x)), 5);
    float f = smoothstep(0.0, 1.0, fract(x));

    return mix(colors[i], colors[i + 1], f);
}

void main() {
    vec2 pixel = gl_FragCoord.xy;
    double scale = 
        double(scale_hi) + 
        double(scale_lo);
    double x_center = 
        double(x_center_hi) + 
        double(x_center_lo);
    double y_center = 
        double(y_center_hi) + 
        double(y_center_lo);
    double re_c =
        double(re_c_lo) +
        double(re_c_hi);
    double im_c =
        double(im_c_lo) +
        double(im_c_hi);
    double re_p =
        double(re_p_lo) +
        double(re_p_hi);
    double im_p =
        double(im_p_lo) +
        double(im_p_hi);
    double im = y_center + (double(pixel.y) - double(window.y) / 2) * scale;
    double re = x_center + (double(pixel.x) - double(window.x) / 2) * scale;

    int cnt = 0;
    double re_z = re;
    double im_z = im;
    double re_prev = 0.0;
    double im_prev = 0.0;
    double mod = re_z * re_z + im_z * im_z;
    while (cnt < max_iter && mod < 4.0) {
        double next_im = 0.0;
        double next_re = 0.0;
        cnt++;
        next_re = re_z * re_z - im_z * im_z + re_c + re_p * re_prev - im_p * im_prev;
        next_im = 2 * re_z * im_z + im_p * re_prev + im_c + im_prev * re_p;
        re_prev = re_z;
        im_prev = im_z;
        re_z = next_re;
        im_z = next_im;
        mod = re_z * re_z + im_z * im_z;
    }

    if (mod <= 4) {
        frag_color = vec4(0, 0, 0, 1.0);
        return;
    }
    float nu = float(cnt) + 1 - log2(log2(float(mod)) / 2.0);
    frag_color = vec4(pallet(nu), 1.0);
}