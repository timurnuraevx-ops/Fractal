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

uniform float re_root1_hi;
uniform float re_root1_lo;
uniform float im_root1_hi;
uniform float im_root1_lo;

uniform float re_root2_hi;
uniform float re_root2_lo;
uniform float im_root2_hi;
uniform float im_root2_lo;

uniform float re_root3_hi;
uniform float re_root3_lo;
uniform float im_root3_hi;
uniform float im_root3_lo;

out vec4 frag_color;

dvec2 cdiv(dvec2 a, dvec2 b) {
    double re_a = a.x;
    double re_b = b.x;
    double im_a = a.y;
    double im_b = b.y;
    double mod = im_b * im_b + re_b * re_b;
    double re_div = re_a * re_b + im_a * im_b;
    re_div /= mod;
    double im_div = im_a * re_b - im_b * re_a;
    im_div /= mod;
    return dvec2(re_div, im_div);
}

dvec2 cdot(dvec2 a, dvec2 b) {
    double re_a = a.x;
    double re_b = b.x;
    double im_a = a.y;
    double im_b = b.y;
    double re_dot = re_a * re_b - im_a * im_b;
    double im_dot = re_a * im_b + re_b * im_a;
    return dvec2(re_dot, im_dot);
}

double norm(dvec2 a) {
    return (a.x * a.x, a.y * a.y);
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

    double re_root1 = 
        double(re_root1_hi) +
        double(re_root1_lo);
    
    double re_root2 = 
        double(re_root2_hi) +
        double(re_root2_lo);
    
    double re_root3 = 
        double(re_root3_hi) +
        double(re_root3_lo);
    double im_root1 = 
        double(im_root1_hi) + 
        double(im_root1_lo);
    double im_root2 = 
        double(im_root2_hi) + 
        double(im_root2_lo);
    double im_root3 = 
        double(im_root3_hi) + 
        double(im_root3_lo);

    dvec2 root1 = dvec2(re_root1, im_root1);
    dvec2 root3 = dvec2(re_root3, im_root3);
    dvec2 root2 = dvec2(re_root2, im_root2);

    double im = y_center + (double(pixel.y) - double(window.y) / 2) * scale;
    double re = x_center + (double(pixel.x) - double(window.x) / 2) * scale;

    double eps = 1e-6;
    int cnt = 0;
    double re_z = re;
    double im_z = im;
    double re_prev = 0.0;
    double im_prev = 0.0;
    
    dvec2 alpha = dvec2(re_p, im_p);
    bvec3 attracting;
    dvec2 derivative1 =
            dvec2(1.0, 0.0) - alpha / 3.0 - 2.0 * cdiv(alpha, (3.0 * cdot(cdot(root1, root1), root1)));
    attracting[0] = norm(derivative1) < 1.0;
    dvec2 derivative2 =
            dvec2(1.0, 0.0) - alpha / 3.0 - 2.0 * cdiv(alpha, (3.0 * cdot(cdot(root2, root2), root2)));
    attracting[1] = norm(derivative2) < 1;
    dvec2 derivative3 =
            dvec2(1.0, 0.0) - alpha / 3.0 - 2.0 * cdiv(alpha, (3.0 * cdot(cdot(root3, root3), root3)));
    attracting[2] = norm(derivative3) < 1;

    int pool_id = -1;

    while (cnt < max_iter && pool_id == -1 ) {
        double next_im = 0.0;
        double next_re = 0.0;
        cnt += 1;
        if (im_z * im_z + re_z * re_z < 1e-14) {
            pool_id = -1;
            break;
        }

        double re_quadratic_part = re_p * (re_z * re_z - im_z * im_z) 
            + 2 * re_z * im_z * im_p;

        re_quadratic_part /= 3 * (im_z * im_z + re_z * re_z) * (im_z * im_z + re_z * re_z);

        double im_quadratic_part = im_p * (re_z * re_z - im_z * im_z) 
            - 2 * re_z * im_z * re_p;

        im_quadratic_part /= 3 * (im_z * im_z + re_z * re_z) * (im_z * im_z + re_z * re_z);
        re_quadratic_part;
        next_re = (1 - re_p / 3) * re_z + im_p / 3 * im_z + re_c + re_quadratic_part;
        next_im = (1 - re_p / 3) * im_z - im_p / 3 * re_z + im_c + im_quadratic_part;
        re_z = next_re;
        im_z = next_im;

        dvec2 z = dvec2(re_z, im_z);
        double d1 = norm(z - root1);
        double d2 = norm(z - root2);
        double d3 = norm(z - root3);
        if (attracting[0] && d1 < eps * eps) {
            pool_id = 0;
            break;
        } else if (attracting[1] && d2 < eps * eps) {
            pool_id = 1;
            break;
        } else if (attracting[2] && d3 < eps * eps) {
            pool_id = 2;
            break;
        } 
    }

    float t = float(cnt) / float(max_iter);
    float brightness = 0.35 + 0.65 * exp(-3.0 * t);
    float R = 0;
    float G = 0;
    float B = 0;
    if (pool_id == 0) {
        R = 195 * brightness / 255;
        G = 119 * brightness / 255;
        B = 117 * brightness / 255;
    } else if (pool_id == 1) {
        R = 131 * brightness / 255;
        G = 168 * brightness / 255;
        B = 139 * brightness / 255;
    } else if (pool_id == 2) {
        R = 120 * brightness / 255;
        G = 142 * brightness / 255;
        B = 195 * brightness / 255;
    }
    frag_color = vec4(R, G, B, 1.0);
}
