#pragma once
#include <fstream>
#include <nlohmann/json.hpp>
#include <string>
#include "FractalType.hpp"
#include "ComputingType.hpp"

class FractalSpec {
  public:
    int max_iter;
    int width;
    int height;
    int threads_num;
    double re_c;
    double im_c;
    double re_p;
    double im_p;
    FractalType fractal_type;
    int high_quality_max_iter;
    ComputingType computing_type;
};

class LoadSpec {
  private:
    std::string config_file_name_;
 
  public:
    LoadSpec(const std::string);
    void load_spec(FractalSpec&);
};