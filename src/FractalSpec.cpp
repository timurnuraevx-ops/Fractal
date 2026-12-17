#include <fstream>
#include <nlohmann/json.hpp>
#include <iostream>
#include <string>
#include "FractalSpec.hpp"
#include "Fractal.hpp"
#include "FractalType.hpp"

LoadSpec::LoadSpec(const std::string config_file_name) : config_file_name_(config_file_name) {
};

void LoadSpec::load_spec(FractalSpec& spec) {
    std::ifstream file(config_file_name_);
    nlohmann::json json;
    file >> json;
    spec.max_iter = json["max iter"].get<int>();
    spec.width = json["width"].get<int>();
    spec.height = json["height"].get<int>();
    spec.threads_num = json["threads num"].get<int>();
    spec.re_c = json["re c"].get<double>();
    spec.im_c = json["im c"].get<double>();
    spec.re_p = json["re p"].get<double>();
    spec.im_p = json["im p"].get<double>();
    std::string fractal_name = json["Fractal type"].get<std::string>();
    if (fractal_name == "Julia") {
        spec.fractal_type = FractalType::Julia;
    } else if (fractal_name == "Mandelbrot") {
        spec.fractal_type = FractalType::Mandelbrot;
    } else if (fractal_name == "BurnShip") {
        spec.fractal_type = FractalType::BurnShip;
    } else if (fractal_name == "Tricorn") {
        spec.fractal_type = FractalType::Tricorn;
    } else if (fractal_name == "Phoenix") {
        spec.fractal_type = FractalType::Phoenix;
    } else if (fractal_name == "Nova") {
        spec.fractal_type = FractalType::Nova;
    }
    else {
        std::cerr << "Incorrect type of fractal";
    }
    std::string computing_name = json["Computing"].get<std::string>();
    if (computing_name == "CPU") {
        spec.computing_type = ComputingType::CPU;
    } else if (computing_name == "GPU") {
        spec.computing_type = ComputingType::GPU;
    } else {
        std::cerr << "Incorrect type of computing";
    }
    spec.high_quality_max_iter = json["high quality max iter"].get<int>();
}