#include "Calculator.h"
#include <cmath>
#include <algorithm>
#include <iostream>
#include <iomanip>

constexpr double PI = 3.14159265358979323846;

Calculator::Calculator() {}

void Calculator::setInputData(const InputData& data) {
    input_data_ = data;
}

void Calculator::setTransformerSettings(const TransformerSettings& settings) {
    settings_ = settings;
}

std::complex<double> Calculator::getComplexVoltage(double magnitude, double angle_deg) {
    double rad = angle_deg * PI / 180.0;
    return std::complex<double>(magnitude * cos(rad), magnitude * sin(rad));
}

double Calculator::getAngleDeg(const std::complex<double>& v) {
    double rad = std::arg(v);
    double deg = rad * 180.0 / PI;
    if (deg < 0.0) deg += 360.0;
    return deg;
}

CalculationResult Calculator::calculate() {
    CalculationResult result;
    double ratio = settings_.ratio;
    
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "\n========== CALCULATION ==========\n";
    std::cout << "Input data:\n";
    std::cout << "  Ua=" << input_data_.Ua << " V, ga=" << input_data_.g_a << "°\n";
    std::cout << "  Ub=" << input_data_.Ub << " V, gb=" << input_data_.g_b << "°\n";
    std::cout << "  Uc=" << input_data_.Uc << " V, gc=" << input_data_.g_c << "°\n";
    std::cout << "  Scheme=" << settings_.scheme << ", ";
    if (settings_.ground_phase == GroundPhase::A) std::cout << "Ground: A, ";
    else if (settings_.ground_phase == GroundPhase::B) std::cout << "Ground: B, ";
    else std::cout << "Ground: C, ";
    std::cout << "Ratio=" << ratio << "\n";
    
    // Комплексные напряжения
    auto Ua_comp = getComplexVoltage(input_data_.Ua, input_data_.g_a);
    auto Ub_comp = getComplexVoltage(input_data_.Ub, input_data_.g_b);
    auto Uc_comp = getComplexVoltage(input_data_.Uc, input_data_.g_c);
    
    std::cout << "\nComplex voltages:\n";
    std::cout << "  Ua_comp = " << Ua_comp.real() << " + j" << Ua_comp.imag()
              << " (|Ua|=" << std::abs(Ua_comp) << ", arg=" << getAngleDeg(Ua_comp) << "°)\n";
    std::cout << "  Ub_comp = " << Ub_comp.real() << " + j" << Ub_comp.imag()
              << " (|Ub|=" << std::abs(Ub_comp) << ", arg=" << getAngleDeg(Ub_comp) << "°)\n";
    std::cout << "  Uc_comp = " << Uc_comp.real() << " + j" << Uc_comp.imag()
              << " (|Uc|=" << std::abs(Uc_comp) << ", arg=" << getAngleDeg(Uc_comp) << "°)\n";

    // Суммы
    auto sum_UbUc = Ub_comp + Uc_comp;
    auto sum_UaUc = Ua_comp + Uc_comp;
    auto sum_UbUa = Ub_comp + Ua_comp;

    std::cout << "\nVoltage sums:\n";
    std::cout << "  Ub+Uc = " << sum_UbUc.real() << " + j" << sum_UbUc.imag() 
              << " (arg=" << getAngleDeg(sum_UbUc) << "°)\n";
    std::cout << "  Ua+Uc = " << sum_UaUc.real() << " + j" << sum_UaUc.imag() 
              << " (arg=" << getAngleDeg(sum_UaUc) << "°)\n";
    std::cout << "  Ub+Ua = " << sum_UbUa.real() << " + j" << sum_UbUa.imag() 
              << " (arg=" << getAngleDeg(sum_UbUa) << "°)\n";
    
    // Базовые углы [0, 360)
    double ang_Ua = getAngleDeg(Ua_comp);
    double ang_Ub = getAngleDeg(Ub_comp);
    double ang_Uc = getAngleDeg(Uc_comp);
    double ang_UbUc = getAngleDeg(sum_UbUc);
    double ang_UaUc = getAngleDeg(sum_UaUc);
    double ang_UbUa = getAngleDeg(sum_UbUa);
    
    GroundPhase gp = settings_.ground_phase;
    int scheme = settings_.scheme;
    
    std::cout << "\nBase angles [0,360):\n";
    std::cout << "  arg(Ua)=" << ang_Ua << "°, arg(Ub)=" << ang_Ub << "°, arg(Uc)=" << ang_Uc << "°\n";
    std::cout << "  arg(Ub+Uc)=" << ang_UbUc << "°, arg(Ua+Uc)=" << ang_UaUc << "°, arg(Ub+Ua)=" << ang_UbUa << "°\n";
    
    // 1. Базовые комплексные значения и углы по группам заземления
    if (gp == GroundPhase::A) {
        std::cout << "\n--- Group: Phase A grounded ---\n";
        
        result.Ufk = Ub_comp * ratio;
        result.Uif = Uc_comp * ratio;
        result.Un = Ua_comp * ratio;
        result.Uik = sum_UbUc * ratio;
        
        result.Ufk_angle = ang_Ub;
        result.Uif_angle = ang_Uc;
        result.Un_angle = ang_Ua;
        result.Uik_angle = ang_UbUc;
        
        std::cout << "Base values:\n";
        std::cout << "  Ufk = Ub × ratio = " << result.Ufk << " (|Ufk|=" << std::abs(result.Ufk) << ")\n";
        std::cout << "  Uif = Uc × ratio = " << result.Uif << " (|Uif|=" << std::abs(result.Uif) << ")\n";
        std::cout << "  Un = Ua × ratio = " << result.Un << " (|Un|=" << std::abs(result.Un) << ")\n";
        std::cout << "  Uik = (Ub+Uc) × ratio = " << result.Uik << " (|Uik|=" << std::abs(result.Uik) << ")\n";
    } 
    else if (gp == GroundPhase::B) {
        std::cout << "\n--- Group: Phase B grounded ---\n";
        
        result.Ufk = Ua_comp * ratio;
        result.Uif = Uc_comp * ratio;
        result.Un = Ub_comp * ratio;
        result.Uik = sum_UaUc * ratio;
        
        result.Ufk_angle = ang_Ua;
        result.Uif_angle = ang_Uc;
        result.Un_angle = ang_Ub;
        result.Uik_angle = ang_UaUc;
        
        std::cout << "Base values:\n";
        std::cout << "  Ufk = Ua × ratio = " << result.Ufk << " (|Ufk|=" << std::abs(result.Ufk) << ")\n";
        std::cout << "  Uif = Uc × ratio = " << result.Uif << " (|Uif|=" << std::abs(result.Uif) << ")\n";
        std::cout << "  Un = Ub × ratio = " << result.Un << " (|Un|=" << std::abs(result.Un) << ")\n";
        std::cout << "  Uik = (Ua+Uc) × ratio = " << result.Uik << " (|Uik|=" << std::abs(result.Uik) << ")\n";
    } 
    else { // GroundPhase::C
        std::cout << "\n--- Group: Phase C grounded ---\n";
        
        result.Ufk = Ua_comp * ratio;
        result.Uif = Ub_comp * ratio;
        result.Un = Uc_comp * ratio;
        result.Uik = sum_UbUa * ratio;
        
        result.Ufk_angle = ang_Ua;
        result.Uif_angle = ang_Ub;
        result.Un_angle = ang_Uc;
        result.Uik_angle = ang_UbUa;
        
        std::cout << "Base values:\n";
        std::cout << "  Ufk = Ua × ratio = " << result.Ufk << " (|Ufk|=" << std::abs(result.Ufk) << ")\n";
        std::cout << "  Uif = Ub × ratio = " << result.Uif << " (|Uif|=" << std::abs(result.Uif) << ")\n";
        std::cout << "  Un = Uc × ratio = " << result.Un << " (|Un|=" << std::abs(result.Un) << ")\n";
        std::cout << "  Uik = (Ub+Ua) × ratio = " << result.Uik << " (|Uik|=" << std::abs(result.Uik) << ")\n";
    }
    
    std::cout << "\nBase angles before adjustment:\n";
    std::cout << "  Ufk_angle = " << result.Ufk_angle << "°\n";
    std::cout << "  Uif_angle = " << result.Uif_angle << "°\n";
    std::cout << "  Un_angle = " << result.Un_angle << "°\n";
    std::cout << "  Uik_angle = " << result.Uik_angle << "°\n";
    
    // 2. Применяем корректировки углов согласно math.txt и схемам
    std::cout << "\nAngle adjustments (Scheme " << scheme << "):\n";
    
    switch (gp) {
        case GroundPhase::A:
            switch (scheme) {
                case 1: 
                    std::cout << "  Scheme 1: no adjustments\n";
                    // Ufk = Ub (угол 240° ≡ -120°), Uif = Uc (угол 120°)
                    break;
                case 2:
                    // Схема 2: инверсия направления обмоток меняет фазы
                    // Ufk = Ub с поворотом на +240° (или -120°) → 240° + 240° = 480° ≡ 120°
                    // Uif = Uc с поворотом на -240° (или +120°) → 120° - 240° = -120°
                    std::cout << "  Scheme 2: Ufk_angle += 240° (inversion), Uif_angle -= 240° (inversion)\n";
                    result.Ufk_angle += 240.0;
                    result.Uif_angle -= 240.0;
                    break;
                case 3:
                    std::cout << "  Scheme 3: Ufk_angle += 180°, Uif_angle += 180°, Un_angle += 180°, Uik_angle += 180°\n";
                    result.Ufk_angle -= 180.0;
                    result.Uif_angle -= 180.0;
                    result.Un_angle += 180.0;
                    result.Uik_angle += 180.0;
                    break;
                case 4:
                    std::cout << "  Scheme 4: Ufk_angle += 180°, Uif_angle += 180°, Un_angle += 180°, Uik_angle += 180°\n";
                    result.Ufk_angle += 180.0;
                    result.Uif_angle += 180.0;
                    result.Un_angle += 180.0;
                    result.Uik_angle += 180.0;
                    break;
            }
            break;
            
        case GroundPhase::B:
            switch (scheme) {
                case 5: 
                    std::cout << "  Scheme 5: no adjustments\n";
                    break;
                case 6:
                    // Схема 6: инверсия направления
                    std::cout << "  Scheme 6: Ufk_angle += 120° (inversion), Uif_angle -= 120° (inversion)\n";
                    result.Ufk_angle += 120.0;
                    result.Uif_angle -= 120.0;
                    break;
                case 7:
                    std::cout << "  Scheme 7: Ufk_angle += 180°, Uif_angle += 180°, Un_angle += 180°, Uik_angle += 180°\n";
                    result.Ufk_angle += 180.0;
                    result.Uif_angle += 180.0;
                    result.Un_angle += 180.0;
                    result.Uik_angle += 180.0;
                    break;
                case 8:
                    std::cout << "  Scheme 8: Ufk_angle += 180°, Uif_angle += 180°, Un_angle += 180°, Uik_angle += 180°\n";
                    result.Ufk_angle += 180.0;
                    result.Uif_angle += 180.0;
                    result.Un_angle += 180.0;
                    result.Uik_angle += 180.0;
                    break;
            }
            break;
            
        case GroundPhase::C:
            switch (scheme) {
                case 9: 
                    std::cout << "  Scheme 9: no adjustments\n";
                    break;
                case 10:
                    // Схема 10: инверсия направления
                    std::cout << "  Scheme 10: Ufk_angle -= 120° (inversion), Uif_angle += 120° (inversion)\n";
                    result.Ufk_angle -= 120.0;
                    result.Uif_angle += 120.0;
                    break;
                case 11:
                    std::cout << "  Scheme 11: Ufk_angle += 180°, Uif_angle += 180°, Un_angle += 180°, Uik_angle += 180°\n";
                    result.Ufk_angle += 180.0;
                    result.Uif_angle += 180.0;
                    result.Un_angle += 180.0;
                    result.Uik_angle += 180.0;
                    break;
                case 12:
                    std::cout << "  Scheme 12: Ufk_angle += 180°, Uif_angle += 180°, Un_angle += 180°, Uik_angle += 180°\n";
                    result.Ufk_angle += 180.0;
                    result.Uif_angle += 180.0;
                    result.Un_angle += 180.0;
                    result.Uik_angle += 180.0;
                    break;
            }
            break;
    }
    
    std::cout << "\nAngles after adjustment (before normalization):\n";
    std::cout << "  Ufk_angle = " << result.Ufk_angle << "°\n";
    std::cout << "  Uif_angle = " << result.Uif_angle << "°\n";
    std::cout << "  Un_angle = " << result.Un_angle << "°\n";
    std::cout << "  Uik_angle = " << result.Uik_angle << "°\n";
    
    // 3. Нормализуем финальные углы в диапазон [-180, 180]
    auto normalize = [](double& angle, const char* name) {
        double original = angle;
        while (angle > 180.0) angle -= 360.0;
        while (angle < -180.0) angle += 360.0;
        if (original != angle) {
            std::cout << "  Normalization " << name << ": " << original << "° -> " << angle << "°\n";
        }
    };
    
    std::cout << "\nAngle normalization:\n";
    normalize(result.Ufk_angle, "Ufk_angle");
    normalize(result.Uif_angle, "Uif_angle");
    normalize(result.Un_angle, "Un_angle");
    normalize(result.Uik_angle, "Uik_angle");
    
    // Финальный результат
    std::cout << "\n========== RESULT ==========\n";
    std::cout << std::setprecision(2);
    std::cout << "  Ufk: " << std::abs(result.Ufk) << " V, " << result.Ufk_angle << "°\n";
    std::cout << "  Uif: " << std::abs(result.Uif) << " V, " << result.Uif_angle << "°\n";
    std::cout << "  Un: " << std::abs(result.Un) << " V, " << result.Un_angle << "°\n";
    std::cout << "  Uik: " << std::abs(result.Uik) << " V, " << result.Uik_angle << "°\n";
    std::cout << "===============================\n\n";
    
    return result;
}
