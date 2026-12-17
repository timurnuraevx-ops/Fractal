#pragma once
#include <complex>
#include "FractalSpec.hpp"

struct Cell {
  private:
    FractalSpec spec_;
 
  public:
    double re = 0;
    double im = 0;
    int iter = 0;
    int max_iter = 0;
    double mod_z;
    int pool_id = 0;
    Cell(const FractalSpec&, double, double);
    Cell() = default;
    void MandelbrotBuildCell();
    void BurnShipBuildCell();
    void JuliaBuildCell(double, double);
    void TricornBuildCell();
    void PhoenixBuildCell(double, double, double, double);
    void NovaBuildCell(double, double, double, double, std::vector<std::complex<double>>);
};