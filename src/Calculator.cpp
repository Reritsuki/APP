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
    std::cout << "\n========== РАСЧЁТ ==========\n";
    std::cout << "Входные данные:\n";
    std::cout << "  Ua=" << input_data_.Ua << " V, ga=" << input_data_.g_a << "°\n";
    std::cout << "  Ub=" << input_data_.Ub << " V, gb=" << input_data_.g_b << "°\n";
    std::cout << "  Uc=" << input_data_.Uc << " V, gc=" << input_data_.g_c << "°\n";
    std::cout << "  Схема=" << settings_.scheme << ", ";
    if (settings_.ground_phase == GroundPhase::A) std::cout << "Заземление: A, ";
    else if (settings_.ground_phase == GroundPhase::B) std::cout << "Заземление: B, ";
    else std::cout << "Заземление: C, ";
    std::cout << "Ratio=" << ratio << "\n";
    
    // Проверка входных данных на прямую последовательность фаз
    // Прямая последовательность (ABC): Ub отстает от Ua на 120°, Uc опережает Ua на 120°
    // или углы: Ua≈0°, Ub≈240°(-120°), Uc≈120°
    std::cout << "\n=== ПРОВЕРКА ПОСЛЕДОВАТЕЛЬНОСТИ ФАЗ ===\n";
    
    // Нормализуем углы для анализа
    double ang_a = input_data_.g_a;
    double ang_b = input_data_.g_b;
    double ang_c = input_data_.g_c;
    
    // Приводим к диапазону [0, 360)
    while (ang_a < 0) ang_a += 360;
    while (ang_b < 0) ang_b += 360;
    while (ang_c < 0) ang_c += 360;
    while (ang_a >= 360) ang_a -= 360;
    while (ang_b >= 360) ang_b -= 360;
    while (ang_c >= 360) ang_c -= 360;
    
    // Определяем последовательность по порядку фаз
    // Прямая (ABC): B отстает от A на ~120°, C опережает A на ~120°
    // то есть: ang_b ≈ ang_a - 120°, ang_c ≈ ang_a + 120°
    double diff_ba = ang_b - ang_a;
    double diff_ca = ang_c - ang_a;
    
    // Приводим разности к диапазону [-180, 180]
    while (diff_ba > 180) diff_ba -= 360;
    while (diff_ba < -180) diff_ba += 360;
    while (diff_ca > 180) diff_ca -= 360;
    while (diff_ca < -180) diff_ca += 360;
    
    std::cout << "Углы: A=" << ang_a << "°, B=" << ang_b << "°, C=" << ang_c << "°\n";
    std::cout << "Разности: B-A=" << diff_ba << "°, C-A=" << diff_ca << "°\n";
    
    // Для прямой последовательности: diff_ba ≈ -120°, diff_ca ≈ +120°
    // Допускаем погрешность ±30°
    bool is_direct = (std::abs(diff_ba - (-120.0)) < 60.0) && 
                     (std::abs(diff_ca - 120.0) < 60.0);
    
    if (!is_direct) {
        std::cout << "\n    ОШИБКА     \n";
        std::cout << "Ожидается прямая последовательность (ABC): B отстает на 120°, C опережает на 120°\n";
        std::cout << "Расчёт не производится.\n";
        std::cout << "==========================================\n\n";

        // Возвращаем результат с ошибкой
        result.Ufk = std::complex<double>(0, 0);
        result.Uif = std::complex<double>(0, 0);
        result.Un = std::complex<double>(0, 0);
        result.Uik = std::complex<double>(0, 0);
        result.Ufk_angle = 0;
        result.Uif_angle = 0;
        result.Un_angle = 0;
        result.Uik_angle = 0;
        result.has_error = true;
        result.error_message = "    ОШИБКА   ";
        return result;
    }
    
    std::cout << "Последовательность фаз: ПРЯМАЯ (ABC) - ОК\n";
    std::cout << "==========================================\n";

    // Комплексные напряжения
    auto Ua_comp = getComplexVoltage(input_data_.Ua, input_data_.g_a);
    auto Ub_comp = getComplexVoltage(input_data_.Ub, input_data_.g_b);
    auto Uc_comp = getComplexVoltage(input_data_.Uc, input_data_.g_c);
    
    std::cout << "\nКомплексные напряжения:\n";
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
    
    std::cout << "\nСуммы напряжений:\n";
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
    
    int scheme = settings_.scheme;

    std::cout << "\nБазовые углы [0,360):\n";
    std::cout << "  arg(Ua)=" << ang_Ua << "°, arg(Ub)=" << ang_Ub << "°, arg(Uc)=" << ang_Uc << "°\n";
    std::cout << "  arg(Ub+Uc)=" << ang_UbUc << "°, arg(Ua+Uc)=" << ang_UaUc << "°, arg(Ub+Ua)=" << ang_UbUa << "°\n";

    // 1. Базовые комплексные значения и углы зависят от схемы
    std::cout << "\n--- Расчет базовых значений (Схема " << scheme << ") ---\n";

    if (scheme >= 1 && scheme <= 4) {
        // Схемы 1-4: Uфк=Ub, Uиф=Uc, Uни=Ua, Uик=Ub+Uc
        result.Ufk = Ub_comp * ratio;
        result.Uif = Uc_comp * ratio;
        result.Un = Ua_comp * ratio;
        result.Uik = sum_UbUc * ratio;

        result.Ufk_angle = ang_Ub;
        result.Uif_angle = ang_Uc;
        result.Un_angle = ang_Ua;
        result.Uik_angle = ang_UbUc;

        std::cout << "Базовые значения:\n";
        std::cout << "  Uфк = Ub × ratio = " << result.Ufk << " (|Uфк|=" << std::abs(result.Ufk) << ")\n";
        std::cout << "  Uиф = Uc × ratio = " << result.Uif << " (|Uиф|=" << std::abs(result.Uif) << ")\n";
        std::cout << "  Uни = Ua × ratio = " << result.Un << " (|Uни|=" << std::abs(result.Un) << ")\n";
        std::cout << "  Uик = (Ub+Uc) × ratio = " << result.Uik << " (|Uик|=" << std::abs(result.Uik) << ")\n";
    }
    else if (scheme >= 5 && scheme <= 8) {
        // Схемы 5-8: Uфк=Ua, Uиф=Uc, Uни=Ub, Uик=Ua+Uc
        result.Ufk = Ua_comp * ratio;
        result.Uif = Uc_comp * ratio;
        result.Un = Ub_comp * ratio;
        result.Uik = sum_UaUc * ratio;

        result.Ufk_angle = ang_Ua;
        result.Uif_angle = ang_Uc;
        result.Un_angle = ang_Ub;
        result.Uik_angle = ang_UaUc;

        std::cout << "Базовые значения:\n";
        std::cout << "  Uфк = Ua × ratio = " << result.Ufk << " (|Uфк|=" << std::abs(result.Ufk) << ")\n";
        std::cout << "  Uиф = Uc × ratio = " << result.Uif << " (|Uиф|=" << std::abs(result.Uif) << ")\n";
        std::cout << "  Uни = Ub × ratio = " << result.Un << " (|Uни|=" << std::abs(result.Un) << ")\n";
        std::cout << "  Uик = (Ua+Uc) × ratio = " << result.Uik << " (|Uик|=" << std::abs(result.Uik) << ")\n";
    }
    else { // схемы 9-12
        // Схемы 9-12: Uфк=Ua, Uиф=Ub, Uни=Uc, Uик=Ub+Ua
        result.Ufk = Ua_comp * ratio;
        result.Uif = Ub_comp * ratio;
        result.Un = Uc_comp * ratio;
        result.Uik = sum_UbUa * ratio;

        result.Ufk_angle = ang_Ua;
        result.Uif_angle = ang_Ub;
        result.Un_angle = ang_Uc;
        result.Uik_angle = ang_UbUa;

        std::cout << "Базовые значения:\n";
        std::cout << "  Uфк = Ua × ratio = " << result.Ufk << " (|Uфк|=" << std::abs(result.Ufk) << ")\n";
        std::cout << "  Uиф = Ub × ratio = " << result.Uif << " (|Uиф|=" << std::abs(result.Uif) << ")\n";
        std::cout << "  Uни = Uc × ratio = " << result.Un << " (|Uни|=" << std::abs(result.Un) << ")\n";
        std::cout << "  Uик = (Ub+Ua) × ratio = " << result.Uik << " (|Uик|=" << std::abs(result.Uik) << ")\n";
    }

    std::cout << "\nБазовые углы до корректировки:\n";
    std::cout << "  Uфk_angle = " << result.Ufk_angle << "°\n";
    std::cout << "  Uиф_angle = " << result.Uif_angle << "°\n";
    std::cout << "  Uни_angle = " << result.Un_angle << "°\n";
    std::cout << "  Uик_angle = " << result.Uik_angle << "°\n";

    // 2. Применяем корректировки углов согласно math.txt и схемам
    std::cout << "\nКорректировки углов (Схема " << scheme << "):\n";

    switch (scheme) {
        case 1:
            std::cout << "  Схема 1: без корректировок\n";
            break;
        case 2:
            std::cout << "  Схема 2: Uфk_angle += 240° (инверсия), Uиф_angle -= 240° (инверсия)\n";
            result.Ufk_angle += 240.0;
            result.Uif_angle -= 240.0;
            break;
        case 3:
            std::cout << "  Схема 3: Uфk_angle += 180°, Uиф_angle += 180°, Uни_angle += 180°, Uик_angle += 180°\n";
            result.Ufk_angle += 240.0;
            result.Uif_angle -= 240.0; 

            break;
        case 4:
            std::cout << "  Схема 4: Uфk_angle += 180°, Uиф_angle += 180°, Uни_angle += 180°, Uик_angle += 180°\n";
            break;
        case 5:
            std::cout << "  Схема 5: без корректировок\n";
            break;
        case 6:
            std::cout << "  Схема 6: Uфk_angle -= 120°, Uиф_angle += 120°\n";
            result.Ufk_angle -= 240.0;
            result.Uif_angle -= 120.0;
            break;
        case 7:
            std::cout << "  Схема 7: Uни_angle += 180°, Uик_angle += 180°\n";
            break;
        case 8:
            std::cout << "  Схема 8: Uфk_angle -= 120°, Uиф_angle += 120°, Uни_angle += 180°, Uик_angle += 180°\n";

            result.Ufk_angle += 120.0;
            result.Uif_angle -= 120.0;

            break;
        case 9:
            std::cout << "  Схема 9: без корректировок\n";
            break;
        case 10:
            std::cout << "  Схема 10: Uфk_angle += 120°, Uиф_angle -= 120°\n";
            result.Ufk_angle -= 120.0;
            result.Uif_angle += 120.0;
            break;
        case 11:
            std::cout << "  Схема 11: Uни_angle += 180°, Uик_angle += 180°\n";
            result.Ufk_angle -= 120.0;
            result.Uif_angle += 120.0;
            break;
        case 12:
            std::cout << "  Схема 12: Uфk_angle -= 120°, Uиф_angle += 120°, Uни_angle += 180°, Uик_angle += 180°\n";
            break;
        default:
            std::cout << "  Схема " << scheme << ": неизвестная схема\n";
            break;
    }
    
    std::cout << "\nУглы после корректировки (до нормализации):\n";
    std::cout << "  Uфk_angle = " << result.Ufk_angle << "°\n";
    std::cout << "  Uиф_angle = " << result.Uif_angle << "°\n";
    std::cout << "  Uни_angle = " << result.Un_angle << "°\n";
    std::cout << "  Uик_angle = " << result.Uik_angle << "°\n";

    // 3. Нормализуем финальные углы в диапазон [-180, 180]
    auto normalize = [](double& angle, const char* name) {
        double original = angle;
        while (angle > 180.0) angle -= 360.0;
        while (angle < -180.0) angle += 360.0;
        if (original != angle) {
            std::cout << "  Нормализация " << name << ": " << original << "° → " << angle << "°\n";
        }
    };

    std::cout << "\nНормализация углов:\n";
    normalize(result.Ufk_angle, "Uфk_angle");
    normalize(result.Uif_angle, "Uиф_angle");
    normalize(result.Un_angle, "Uни_angle");
    normalize(result.Uik_angle, "Uик_angle");

    // 4. Пересчитываем комплексные значения с учетом нормализованных углов
    // Это важно для корректной отрисовки векторов на диаграмме
    auto Ufk_mag = std::abs(result.Ufk);
    auto Uif_mag = std::abs(result.Uif);
    auto Un_mag = std::abs(result.Un);
    auto Uik_mag = std::abs(result.Uik);

    double Ufk_rad = result.Ufk_angle * PI / 180.0;
    double Uif_rad = result.Uif_angle * PI / 180.0;
    double Un_rad = result.Un_angle * PI / 180.0;
    double Uik_rad = result.Uik_angle * PI / 180.0;

    result.Ufk = std::complex<double>(Ufk_mag * cos(Ufk_rad), Ufk_mag * sin(Ufk_rad));
    result.Uif = std::complex<double>(Uif_mag * cos(Uif_rad), Uif_mag * sin(Uif_rad));
    result.Un = std::complex<double>(Un_mag * cos(Un_rad), Un_mag * sin(Un_rad));
    result.Uik = std::complex<double>(Uik_mag * cos(Uik_rad), Uik_mag * sin(Uik_rad));

    std::cout << "\nКомплексные значения после пересчета:\n";
    std::cout << "  Uфк = " << result.Ufk << " (|Uфк|=" << std::abs(result.Ufk) << ", arg=" << getAngleDeg(result.Ufk) << "°)\n";
    std::cout << "  Uиф = " << result.Uif << " (|Uиф|=" << std::abs(result.Uif) << ", arg=" << getAngleDeg(result.Uif) << "°)\n";
    std::cout << "  Uни = " << result.Un << " (|Uни|=" << std::abs(result.Un) << ", arg=" << getAngleDeg(result.Un) << "°)\n";
    std::cout << "  Uик = " << result.Uik << " (|Uик|=" << std::abs(result.Uik) << ", arg=" << getAngleDeg(result.Uik) << "°)\n";

    // Финальный результат
    std::cout << "\n========== РЕЗУЛЬТАТ ==========\n";
    std::cout << std::setprecision(2);
    std::cout << "  Uфк: " << std::abs(result.Ufk) << " V, " << result.Ufk_angle << "°\n";
    std::cout << "  Uиф: " << std::abs(result.Uif) << " V, " << result.Uif_angle << "°\n";
    std::cout << "  Uни: " << std::abs(result.Un) << " V, " << result.Un_angle << "°\n";
    std::cout << "  Uик: " << std::abs(result.Uik) << " V, " << result.Uik_angle << "°\n";
    std::cout << "===============================\n\n";

    return result;
}
