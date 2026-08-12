#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <gtk/gtk.h>
#include <complex>
#include "Calculator.h"

class MainWindow {
public:
    MainWindow();
    ~MainWindow();
    
    void show();
    
private:
    GtkWidget* window_;
    GtkWidget* main_box_;
    GtkWidget* left_panel_;
    GtkWidget* right_panel_;
    GtkWidget* scrolled_window_;
    GtkWidget* drawing_area_;
    
    // Панель ввода
    GtkWidget* input_frame_;
    GtkWidget* input_grid_;
    GtkWidget* entry_Ua_;
    GtkWidget* entry_Ub_;
    GtkWidget* entry_Uc_;
    GtkWidget* entry_ga_;
    GtkWidget* entry_gb_;
    GtkWidget* entry_gc_;
    GtkWidget* label_error_;
    
    // Панель настроек ТН
    GtkWidget* settings_frame_;
    GtkWidget* settings_grid_;
    GtkWidget* combo_scheme_;
    GtkWidget* combo_ground_;
    GtkWidget* combo_ratio_;

    // Панель изображения схемы
    GtkWidget* scheme_image_frame_;
    GtkWidget* scheme_image_;

    // Панель результатов
    GtkWidget* result_frame_;
    GtkWidget* result_grid_;
    GtkWidget* label_Ufk_;
    GtkWidget* label_Uif_;
    GtkWidget* label_Un_;
    GtkWidget* label_Uik_;
    
    // Калькулятор
    Calculator calculator_;
    CalculationResult last_result_;
    
    // Для перетаскивания
    double pan_offset_x_;
    double pan_offset_y_;
    double zoom_;
    bool is_panning_;
    double pan_start_x_;
    double pan_start_y_;
    
    // Сигналы
    gulong signal_changed_;
    
    void setupUI();
    void createInputPanel();
    void createSettingsPanel();
    void createSchemeImagePanel();
    void createResultPanel();
    void createDiagram();

    // Callbacks
    static void onCalculate(MainWindow* self);
    static gboolean onDraw(GtkWidget* widget, cairo_t* cr, gpointer user_data);
    static gboolean onButtonPress(GtkWidget* widget, GdkEventButton* event, gpointer user_data);
    static gboolean onButtonRelease(GtkWidget* widget, GdkEventButton* event, gpointer user_data);
    static gboolean onMotionNotify(GtkWidget* widget, GdkEventMotion* event, gpointer user_data);
    static gboolean onScrollEvent(GtkWidget* widget, GdkEventScroll* event, gpointer user_data);
    
    void updateResults();
    void updateSchemeImage();
    void drawDiagram(cairo_t* cr);
    void drawAxes(cairo_t* cr, int width, int height);
    void drawStar(cairo_t* cr);
    void drawTriangle(cairo_t* cr);
    void drawVector(cairo_t* cr, std::complex<double> v, const char* label, GdkRGBA color);
    void drawPoint(cairo_t* cr, double x, double y, double radius, GdkRGBA color);
    void drawArrow(cairo_t* cr, double x, double y, double angle);
    void drawVectorLabel(cairo_t* cr, double end_x, double end_y, double angle_rad, const char* label);
    void drawLabel(cairo_t* cr, double mx, double my, double angle, const char* label);
};

#endif // MAINWINDOW_H
