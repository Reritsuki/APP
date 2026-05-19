#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <complex>
#include <string>
#include <vector>

struct InputData {
    double Ua = 57.0;
    double Ub = 57.0;
    double Uc = 57.0;
    double g_a = 0.0;
    double g_b = 240.0;
    double g_c = 120.0;
};

enum class GroundPhase { A, B, C };
enum class Direction { SAME, OPPOSITE };

struct TransformerSettings {
    int scheme = 1;
    GroundPhase ground_phase = GroundPhase::A;
    Direction direction = Direction::SAME;
    double ratio = 1.0;
};

struct CalculationResult {
    std::complex<double> Ufk;
    std::complex<double> Uif;
    std::complex<double> Un;
    std::complex<double> Uik;
    double Ufk_angle;
    double Uif_angle;
    double Un_angle;
    double Uik_angle;
};

class Calculator {
public:
    Calculator();
    
    void setInputData(const InputData& data);
    void setTransformerSettings(const TransformerSettings& settings);
    
    CalculationResult calculate();
    
    std::complex<double> getComplexVoltage(double magnitude, double angle_deg);
    double getAngleDeg(const std::complex<double>& v);
    
private:
    InputData input_data_;
    TransformerSettings settings_;
};

#endif // CALCULATOR_H
