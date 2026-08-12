#include "MainWindow.h"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <windows.h>

constexpr double PI = 3.14159265358979323846;

MainWindow::MainWindow()
    : window_(nullptr), main_box_(nullptr), left_panel_(nullptr), right_panel_(nullptr),
      scrolled_window_(nullptr), drawing_area_(nullptr),
      input_frame_(nullptr), input_grid_(nullptr),
      entry_Ua_(nullptr), entry_Ub_(nullptr), entry_Uc_(nullptr),
      entry_ga_(nullptr), entry_gb_(nullptr), entry_gc_(nullptr),
      label_error_(nullptr),
      settings_frame_(nullptr), settings_grid_(nullptr),
      combo_scheme_(nullptr), combo_ground_(nullptr),
      combo_ratio_(nullptr),
      scheme_image_frame_(nullptr), scheme_image_(nullptr),
      result_frame_(nullptr), result_grid_(nullptr),
      label_Ufk_(nullptr), label_Uif_(nullptr), label_Un_(nullptr), label_Uik_(nullptr),
      pan_offset_x_(0.0), pan_offset_y_(0.0), zoom_(1.0),
      is_panning_(false), pan_start_x_(0.0), pan_start_y_(0.0),
      signal_changed_(0) {
    setupUI();
}

MainWindow::~MainWindow() {
    if (window_) {
        gtk_widget_destroy(window_);
    }
}

void MainWindow::show() {
    gtk_widget_show_all(window_);
}

void MainWindow::setupUI() {
    window_ = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window_), "Векторная диаграмма ТН");
    gtk_window_set_default_size(GTK_WINDOW(window_), 1200, 800);
    gtk_container_set_border_width(GTK_CONTAINER(window_), 10);
    
    g_signal_connect(window_, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    
    // Основной контейнер - горизонтальный
    main_box_ = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_container_add(GTK_CONTAINER(window_), main_box_);
    
    // Левая панель - настройки
    left_panel_ = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_box_set_homogeneous(GTK_BOX(left_panel_), FALSE);
    gtk_container_set_border_width(GTK_CONTAINER(left_panel_), 5);
    gtk_box_pack_start(GTK_BOX(main_box_), left_panel_, FALSE, FALSE, 0);
    
    // Правая панель - диаграмма и результаты
    right_panel_ = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_box_set_homogeneous(GTK_BOX(right_panel_), FALSE);
    gtk_container_set_border_width(GTK_CONTAINER(right_panel_), 5);
    gtk_box_pack_start(GTK_BOX(main_box_), right_panel_, TRUE, TRUE, 0);
    
    createInputPanel();
    createSettingsPanel();
    createSchemeImagePanel();
    createResultPanel();
    createDiagram();
    
    // Начальный расчет
    onCalculate(this);
}

void MainWindow::createInputPanel() {
    input_frame_ = gtk_frame_new("Входные данные");
    gtk_box_pack_start(GTK_BOX(left_panel_), input_frame_, FALSE, FALSE, 0);
    
    input_grid_ = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(input_grid_), 5);
    gtk_grid_set_column_spacing(GTK_GRID(input_grid_), 5);
    gtk_container_set_border_width(GTK_CONTAINER(input_grid_), 10);
    gtk_container_add(GTK_CONTAINER(input_frame_), input_grid_);
    
    // Заголовки
    gtk_grid_attach(GTK_GRID(input_grid_), gtk_label_new("Фаза"), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(input_grid_), gtk_label_new("Напряжение"), 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(input_grid_), gtk_label_new("Угол (°)"), 2, 0, 1, 1);
    
    // Ua
    gtk_grid_attach(GTK_GRID(input_grid_), gtk_label_new("Ua"), 0, 1, 1, 1);
    entry_Ua_ = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry_Ua_), "57");
    gtk_grid_attach(GTK_GRID(input_grid_), entry_Ua_, 1, 1, 1, 1);
    
    entry_ga_ = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry_ga_), "0");
    gtk_grid_attach(GTK_GRID(input_grid_), entry_ga_, 2, 1, 1, 1);
    
    // Ub
    gtk_grid_attach(GTK_GRID(input_grid_), gtk_label_new("Ub"), 0, 2, 1, 1);
    entry_Ub_ = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry_Ub_), "57");
    gtk_grid_attach(GTK_GRID(input_grid_), entry_Ub_, 1, 2, 1, 1);
    
    entry_gb_ = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry_gb_), "240");
    gtk_grid_attach(GTK_GRID(input_grid_), entry_gb_, 2, 2, 1, 1);
    
    // Uc
    gtk_grid_attach(GTK_GRID(input_grid_), gtk_label_new("Uc"), 0, 3, 1, 1);
    entry_Uc_ = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry_Uc_), "57");
    gtk_grid_attach(GTK_GRID(input_grid_), entry_Uc_, 1, 3, 1, 1);
    
    entry_gc_ = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry_gc_), "120");
    gtk_grid_attach(GTK_GRID(input_grid_), entry_gc_, 2, 3, 1, 1);

    // Метка ошибки
    label_error_ = gtk_label_new("");
    gtk_label_set_line_wrap(GTK_LABEL(label_error_), TRUE);
    gtk_widget_set_no_show_all(label_error_, TRUE);  // Скрыта по умолчанию
    
    // Устанавливаем красный цвет для текста ошибки
    GdkRGBA error_color = {1.0, 0.0, 0.0, 1.0};
    gtk_widget_override_color(label_error_, GTK_STATE_FLAG_NORMAL, &error_color);
    PangoFontDescription* font_desc = pango_font_description_from_string("Arial 11");
    gtk_widget_override_font(label_error_, font_desc);
    pango_font_description_free(font_desc);
    
    gtk_grid_attach(GTK_GRID(input_grid_), label_error_, 0, 4, 3, 1);

    // Автоматический перерасчёт при изменении любого поля
    auto auto_calc = G_CALLBACK(+[](GtkWidget*, gpointer data) {
        MainWindow* self = static_cast<MainWindow*>(data);
        self->onCalculate(self);
    });
    g_signal_connect(entry_Ua_, "changed", auto_calc, this);
    g_signal_connect(entry_ga_, "changed", auto_calc, this);
    g_signal_connect(entry_Ub_, "changed", auto_calc, this);
    g_signal_connect(entry_gb_, "changed", auto_calc, this);
    g_signal_connect(entry_Uc_, "changed", auto_calc, this);
    g_signal_connect(entry_gc_, "changed", auto_calc, this);
}

void MainWindow::createSettingsPanel() {
    settings_frame_ = gtk_frame_new("Настройки ТН");
    gtk_box_pack_start(GTK_BOX(left_panel_), settings_frame_, FALSE, FALSE, 0);
    
    settings_grid_ = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(settings_grid_), 5);
    gtk_grid_set_column_spacing(GTK_GRID(settings_grid_), 5);
    gtk_container_set_border_width(GTK_CONTAINER(settings_grid_), 10);
    gtk_container_add(GTK_CONTAINER(settings_frame_), settings_grid_);
    
    // Схема
    gtk_grid_attach(GTK_GRID(settings_grid_), gtk_label_new("Схема"), 0, 0, 1, 1);
    combo_scheme_ = gtk_combo_box_text_new();
    for (int i = 1; i <= 12; i++) {
        gchar* text = g_strdup_printf("Схема %d", i);
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_scheme_), text);
        g_free(text);
    }
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_scheme_), 0);
    g_signal_connect(combo_scheme_, "changed", G_CALLBACK(+[](GtkWidget*, gpointer data) {
        MainWindow* self = static_cast<MainWindow*>(data);
        self->updateSchemeImage();
        self->onCalculate(self);
    }), this);
    gtk_grid_attach(GTK_GRID(settings_grid_), combo_scheme_, 1, 0, 1, 1);

    // Заземленная фаза
    gtk_grid_attach(GTK_GRID(settings_grid_), gtk_label_new("Заземление"), 0, 1, 1, 1);
    combo_ground_ = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_ground_), "A");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_ground_), "B");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_ground_), "C");
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_ground_), 1);
    g_signal_connect(combo_ground_, "changed", G_CALLBACK(+[](GtkWidget*, gpointer data) {
        MainWindow* self = static_cast<MainWindow*>(data);
        self->onCalculate(self);
    }), this);
    gtk_grid_attach(GTK_GRID(settings_grid_), combo_ground_, 1, 1, 1, 1);

    // Коэффициент трансформации
    gtk_grid_attach(GTK_GRID(settings_grid_), gtk_label_new("Коэффициент"), 0, 3, 1, 1);
    combo_ratio_ = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_ratio_), "1/√3");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_ratio_), "1");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_ratio_), "√3");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_ratio_), "5");
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_ratio_), 1);
    g_signal_connect(combo_ratio_, "changed", G_CALLBACK(+[](GtkWidget*, gpointer data) {
        MainWindow* self = static_cast<MainWindow*>(data);
        self->onCalculate(self);
    }), this);
    gtk_grid_attach(GTK_GRID(settings_grid_), combo_ratio_, 1, 3, 1, 1);
}

void MainWindow::createSchemeImagePanel() {
    scheme_image_frame_ = gtk_frame_new("Схема подключения");
    gtk_box_pack_start(GTK_BOX(left_panel_), scheme_image_frame_, FALSE, FALSE, 0);

    scheme_image_ = gtk_image_new();
    gtk_container_set_border_width(GTK_CONTAINER(scheme_image_frame_), 5);
    gtk_container_add(GTK_CONTAINER(scheme_image_frame_), scheme_image_);

    // Фиксированный размер виджета
    gtk_widget_set_size_request(scheme_image_frame_, 350, 450);

    updateSchemeImage();
}

void MainWindow::updateSchemeImage() {
    int scheme = gtk_combo_box_get_active(GTK_COMBO_BOX(combo_scheme_)) + 1;

    // Получаем путь к исполняемому файлу
    wchar_t exe_path[MAX_PATH];
    GetModuleFileNameW(NULL, exe_path, MAX_PATH);
    char* utf8_path = g_utf16_to_utf8((const gunichar2*)exe_path, -1, NULL, NULL, NULL);
    std::string dir(utf8_path);
    size_t pos = dir.find_last_of("\\/");
    if (pos != std::string::npos) dir = dir.substr(0, pos);
    g_free(utf8_path);

    // Путь к папке Исходники
    std::string sources_path = dir + "\\Исходники";
    if (!g_file_test(sources_path.c_str(), G_FILE_TEST_IS_DIR)) {
        sources_path = dir + "\\..\\Исходники";
    }

    // Формируем имя файла: схема 1 → 1.png
    std::string filename = std::to_string(scheme) + ".png";
    std::string filepath = sources_path + "\\" + filename;

    GError* error = NULL;
    GdkPixbuf* pixbuf = gdk_pixbuf_new_from_file(filepath.c_str(), &error);

    if (error) {
        g_error_free(error);
        return;
    }

    if (pixbuf) {
        int img_w = gdk_pixbuf_get_width(pixbuf);
        int img_h = gdk_pixbuf_get_height(pixbuf);

        // Масштабируем чтобы вписать в виджет с сохранением пропорций
        int max_w = 340;
        int max_h = 440;
        double scale_w = (double)max_w / img_w;
        double scale_h = (double)max_h / img_h;
        double scale = std::min(scale_w, scale_h);

        int new_w = std::max(1, (int)(img_w * scale));
        int new_h = std::max(1, (int)(img_h * scale));

        GdkPixbuf* scaled = gdk_pixbuf_scale_simple(pixbuf, new_w, new_h, GDK_INTERP_BILINEAR);
        if (scaled) {
            gtk_image_set_from_pixbuf(GTK_IMAGE(scheme_image_), scaled);
            g_object_unref(scaled);
        }
        g_object_unref(pixbuf);
    }
}

void MainWindow::createResultPanel() {
    result_frame_ = gtk_frame_new("Результаты расчета");
    gtk_box_pack_start(GTK_BOX(right_panel_), result_frame_, FALSE, FALSE, 0);

    result_grid_ = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(result_grid_), 5);
    gtk_grid_set_column_spacing(GTK_GRID(result_grid_), 5);
    gtk_container_set_border_width(GTK_CONTAINER(result_grid_), 10);
    gtk_container_add(GTK_CONTAINER(result_frame_), result_grid_);

    label_Ufk_ = gtk_label_new("Uфк: -");
    label_Uif_ = gtk_label_new("Uиф: -");
    label_Un_ = gtk_label_new("Uни: -");
    label_Uik_ = gtk_label_new("Uик: -");

    gtk_grid_attach(GTK_GRID(result_grid_), label_Ufk_, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(result_grid_), label_Uif_, 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(result_grid_), label_Un_, 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(result_grid_), label_Uik_, 0, 3, 1, 1);
}

void MainWindow::createDiagram() {
    scrolled_window_ = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled_window_),
                                    GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(right_panel_), scrolled_window_, TRUE, TRUE, 0);
    
    drawing_area_ = gtk_drawing_area_new();
    gtk_widget_set_size_request(drawing_area_, 800, 600);
    gtk_container_add(GTK_CONTAINER(scrolled_window_), drawing_area_);
    
    // События для перетаскивания
    gtk_widget_add_events(drawing_area_, GDK_BUTTON_PRESS_MASK | GDK_BUTTON_RELEASE_MASK | 
                          GDK_POINTER_MOTION_MASK | GDK_SCROLL_MASK);
    
    g_signal_connect(drawing_area_, "draw", G_CALLBACK(onDraw), this);
    g_signal_connect(drawing_area_, "button-press-event", G_CALLBACK(onButtonPress), this);
    g_signal_connect(drawing_area_, "button-release-event", G_CALLBACK(onButtonRelease), this);
    g_signal_connect(drawing_area_, "motion-notify-event", G_CALLBACK(onMotionNotify), this);
    g_signal_connect(drawing_area_, "scroll-event", G_CALLBACK(onScrollEvent), this);
}

void MainWindow::onCalculate(MainWindow* self) {
    // Читаем входные данные
    InputData data;
    data.Ua = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(self->entry_Ua_)), NULL);
    data.Ub = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(self->entry_Ub_)), NULL);
    data.Uc = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(self->entry_Uc_)), NULL);
    data.g_a = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(self->entry_ga_)), NULL);
    data.g_b = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(self->entry_gb_)), NULL);
    data.g_c = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(self->entry_gc_)), NULL);
    
    // Настройки ТН
    TransformerSettings settings;
    settings.scheme = gtk_combo_box_get_active(GTK_COMBO_BOX(self->combo_scheme_)) + 1;
    
    int ground_idx = gtk_combo_box_get_active(GTK_COMBO_BOX(self->combo_ground_));
    if (ground_idx == 0) settings.ground_phase = GroundPhase::A;
    else if (ground_idx == 1) settings.ground_phase = GroundPhase::B;
    else settings.ground_phase = GroundPhase::C;

    int ratio_idx = gtk_combo_box_get_active(GTK_COMBO_BOX(self->combo_ratio_));
    switch (ratio_idx) {
        case 0: settings.ratio = 1.0 / sqrt(3.0); break;
        case 1: settings.ratio = 1.0; break;
        case 2: settings.ratio = sqrt(3.0); break;
        case 3: settings.ratio = 5.0; break;
    }
    
    self->calculator_.setInputData(data);
    self->calculator_.setTransformerSettings(settings);
    
    self->updateResults();
    gtk_widget_queue_draw(self->drawing_area_);
}

void MainWindow::updateResults() {
    last_result_ = calculator_.calculate();

    // Проверяем наличие ошибки
    if (last_result_.has_error) {
        // Отображаем ошибку
        gtk_label_set_text(GTK_LABEL(label_error_), last_result_.error_message.c_str());
        gtk_widget_show(label_error_);
        
        // Очищаем результаты
        gtk_label_set_text(GTK_LABEL(label_Ufk_), "Uфк: -");
        gtk_label_set_text(GTK_LABEL(label_Uif_), "Uиф: -");
        gtk_label_set_text(GTK_LABEL(label_Un_), "Uни: -");
        gtk_label_set_text(GTK_LABEL(label_Uik_), "Uик: -");
        return;
    }

    // Скрываем ошибку, если всё OK
    gtk_widget_hide(label_error_);

    std::ostringstream oss;
    oss << "Uфк: " << std::fixed << std::setprecision(2) << std::abs(last_result_.Ufk)
        << " V, " << std::setprecision(1) << last_result_.Ufk_angle << "°";
    gtk_label_set_text(GTK_LABEL(label_Ufk_), oss.str().c_str());

    oss.str("");
    oss << "Uиф: " << std::fixed << std::setprecision(2) << std::abs(last_result_.Uif)
        << " V, " << std::setprecision(1) << last_result_.Uif_angle << "°";
    gtk_label_set_text(GTK_LABEL(label_Uif_), oss.str().c_str());

    oss.str("");
    oss << "Uни: " << std::fixed << std::setprecision(2) << std::abs(last_result_.Un)
        << " V, " << std::setprecision(1) << last_result_.Un_angle << "°";
    gtk_label_set_text(GTK_LABEL(label_Un_), oss.str().c_str());

    oss.str("");
    oss << "Uик: " << std::fixed << std::setprecision(2) << std::abs(last_result_.Uik)
        << " V, " << std::setprecision(1) << last_result_.Uik_angle << "°";
    gtk_label_set_text(GTK_LABEL(label_Uik_), oss.str().c_str());
}

gboolean MainWindow::onDraw(GtkWidget* widget, cairo_t* cr, gpointer user_data) {
    MainWindow* self = static_cast<MainWindow*>(user_data);
    self->drawDiagram(cr);
    return FALSE;
}

gboolean MainWindow::onButtonPress(GtkWidget* widget, GdkEventButton* event, gpointer user_data) {
    MainWindow* self = static_cast<MainWindow*>(user_data);
    if (event->button == 1) {
        self->is_panning_ = true;
        self->pan_start_x_ = event->x;
        self->pan_start_y_ = event->y;
        gtk_widget_grab_focus(widget);
    }
    return TRUE;
}

gboolean MainWindow::onButtonRelease(GtkWidget* widget, GdkEventButton* event, gpointer user_data) {
    MainWindow* self = static_cast<MainWindow*>(user_data);
    if (event->button == 1) {
        self->is_panning_ = false;
    }
    return TRUE;
}

gboolean MainWindow::onMotionNotify(GtkWidget* widget, GdkEventMotion* event, gpointer user_data) {
    MainWindow* self = static_cast<MainWindow*>(user_data);
    if (self->is_panning_) {
        double dx = event->x - self->pan_start_x_;
        double dy = event->y - self->pan_start_y_;
        self->pan_offset_x_ += dx;
        self->pan_offset_y_ += dy;
        self->pan_start_x_ = event->x;
        self->pan_start_y_ = event->y;
        gtk_widget_queue_draw(widget);
    }
    return TRUE;
}

gboolean MainWindow::onScrollEvent(GtkWidget* widget, GdkEventScroll* event, gpointer user_data) {
    MainWindow* self = static_cast<MainWindow*>(user_data);
    if (event->direction == GDK_SCROLL_UP) {
        self->zoom_ *= 1.1;
    } else if (event->direction == GDK_SCROLL_DOWN) {
        self->zoom_ /= 1.1;
    }
    gtk_widget_queue_draw(widget);
    return TRUE;
}

void MainWindow::drawDiagram(cairo_t* cr) {
    int width = gtk_widget_get_allocated_width(drawing_area_);
    int height = gtk_widget_get_allocated_height(drawing_area_);
    if (width == 0 || height == 0) {
        gtk_widget_get_size_request(drawing_area_, &width, &height);
    }
    
    // Белый фон
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_paint(cr);
    
    drawAxes(cr, width, height);
    drawStar(cr);
    drawTriangle(cr);
}

void MainWindow::drawAxes(cairo_t* cr, int width, int height) {
    double cx = width / 2.0 + pan_offset_x_;
    double cy = height / 2.0 + pan_offset_y_;
    double max_radius = std::min(width, height) * 0.45 * zoom_;

    // Полярная сетка - концентрические круги
    cairo_set_source_rgb(cr, 0.7, 0.7, 0.7);
    cairo_set_line_width(cr, 1.0);

    // 5 концентрических кругов
    for (int i = 1; i <= 5; i++) {
        double radius = max_radius * i / 5.0;
        cairo_arc(cr, cx, cy, radius, 0, 2 * PI);
    }
    cairo_stroke(cr);

    // Радиальные линии через 45°
    cairo_set_source_rgb(cr, 0.75, 0.75, 0.75);
    // Углы в системе: 0° сверху, +90° слева, -90° справа, 180° снизу
    // Для отрисовки линий используем стандартную систему Cairo (0° справа, против ч.с.)
    // Конвертация: cairo_angle = 90° - user_angle
    const int line_angles[] = {0, 45, 90, 135, 180, -135, -90, -45};
    for (int i = 0; i < 8; i++) {
        double user_angle = line_angles[i];
        double rad = (90.0 - user_angle) * PI / 180.0;
        double x = cx + max_radius * cos(rad);
        double y = cy + max_radius * sin(rad);
        cairo_move_to(cr, cx, cy);
        cairo_line_to(cr, x, y);
    }
    cairo_stroke(cr);

    // Метки углов на внешнем круге
    cairo_set_source_rgb(cr, 0.3, 0.3, 0.3);
    cairo_select_font_face(cr, "Arial", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, 11);

    // Углы: 0° сверху, +90° слева, -90° справа, 180°/-180° снизу
    // Порядок: сверху, затем против ч.с. (влево-вниз-вправо)
    const int angles[] = {0, -, 90, 135, 180, -135, -90, -45};
    const char* angle_labels[] = {"180°/-180°°", "1°", "2°", "3°", "0°", "4°", "5°", "6°"};

    for (int i = 0; i < 8; i++) {
        double angle_deg = angles[i];
        // Конвертация в систему Cairo (0° справа, против ч.с.)
        double rad = (90.0 - angle_deg) * PI / 180.0;
        // Метки чуть за пределами круга
        double label_radius = max_radius + 20;
        double x = cx + label_radius * cos(rad);
        double y = cy + label_radius * sin(rad);

        cairo_move_to(cr, x, y);
        cairo_show_text(cr, angle_labels[i]);
    }

    // Оси координат (более тонкие)
    cairo_set_source_rgb(cr, 0.6, 0.6, 0.6);
    cairo_set_line_width(cr, 0.5);

    // Горизонтальная ось
    cairo_move_to(cr, cx - max_radius, cy);
    cairo_line_to(cr, cx + max_radius, cy);
    cairo_stroke(cr);

    // Вертикальная ось
    cairo_move_to(cr, cx, cy - max_radius);
    cairo_line_to(cr, cx, cy + max_radius);
    cairo_stroke(cr);
}

void MainWindow::drawStar(cairo_t* cr) {
    int width = gtk_widget_get_allocated_width(drawing_area_);
    int height = gtk_widget_get_allocated_height(drawing_area_);

    double cx = width / 2.0 + pan_offset_x_;
    double cy = height / 2.0 + pan_offset_y_;
    double max_radius = std::min(width, height) * 0.40 * zoom_;

    // Читаем входные данные
    InputData data;
    data.Ua = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_Ua_)), NULL);
    data.Ub = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_Ub_)), NULL);
    data.Uc = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_Uc_)), NULL);
    data.g_a = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_ga_)), NULL);
    data.g_b = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_gb_)), NULL);
    data.g_c = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_gc_)), NULL);

    // Находим максимальное напряжение для масштабирования
    double max_v = std::max({data.Ua, data.Ub, data.Uc});
    double scale = 1.0;
    if (max_v > 0) {
        scale = (max_radius * 0.85) / max_v;  // Оставляем 15% запаса для меток
    }

    // Рисуем векторы звезды
    auto v_a = calculator_.getComplexVoltage(data.Ua, data.g_a);
    auto v_b = calculator_.getComplexVoltage(data.Ub, data.g_b);
    auto v_c = calculator_.getComplexVoltage(data.Uc, data.g_c);

    cairo_set_line_width(cr, 2.0);
    cairo_select_font_face(cr, "Arial", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 14);

    // Вектор Ua - жёлтый
    double ax = cx - v_a.imag() * scale;
    double ay = cy - v_a.real() * scale;
    cairo_set_source_rgb(cr, 1.0, 0.9, 0.0);  // Жёлтый
    cairo_move_to(cr, cx, cy);
    cairo_line_to(cr, ax, ay);
    cairo_stroke(cr);
    // Стрелка на конце Ua
    drawArrow(cr, ax, ay, std::arg(v_a) + PI/2.0);
    // Метка Ua
    drawVectorLabel(cr, ax, ay, std::arg(v_a) + PI/2.0, "Ua");

    // Вектор Ub - зелёный
    double bx = cx - v_b.imag() * scale;
    double by = cy - v_b.real() * scale;
    cairo_set_source_rgb(cr, 0.0, 0.75, 0.0);  // Зелёный
    cairo_move_to(cr, cx, cy);
    cairo_line_to(cr, bx, by);
    cairo_stroke(cr);
    // Стрелка на конце Ub
    drawArrow(cr, bx, by, std::arg(v_b) + PI/2.0);
    // Метка Ub
    drawVectorLabel(cr, bx, by, std::arg(v_b) + PI/2.0, "Ub");

    // Вектор Uc - красный
    double cx_vec = cx - v_c.imag() * scale;
    double cy_vec = cy - v_c.real() * scale;
    cairo_set_source_rgb(cr, 1.0, 0.0, 0.0);  // Красный
    cairo_move_to(cr, cx, cy);
    cairo_line_to(cr, cx_vec, cy_vec);
    cairo_stroke(cr);
    // Стрелка на конце Uc
    drawArrow(cr, cx_vec, cy_vec, std::arg(v_c) + PI/2.0);
    // Метка Uc
    drawVectorLabel(cr, cx_vec, cy_vec, std::arg(v_c) + PI/2.0, "Uc");

    // Центральная точка
    drawPoint(cr, cx, cy, 4, GdkRGBA{0.0, 0.0, 0.0, 1.0});
}

void MainWindow::drawTriangle(cairo_t* cr) {
    if (last_result_.has_error) return;  // Не рисуем при ошибке
    
    int width = gtk_widget_get_allocated_width(drawing_area_);
    int height = gtk_widget_get_allocated_height(drawing_area_);

    double cx = width / 2.0 + pan_offset_x_;
    double cy = height / 2.0 + pan_offset_y_;
    double scale = std::min(width, height) * 0.40 * zoom_;

    // Читаем входные данные для определения масштаба
    InputData data;
    data.Ua = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_Ua_)), NULL);
    data.Ub = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_Ub_)), NULL);
    data.Uc = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_Uc_)), NULL);
    data.g_a = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_ga_)), NULL);
    data.g_b = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_gb_)), NULL);
    data.g_c = g_ascii_strtod(gtk_entry_get_text(GTK_ENTRY(entry_gc_)), NULL);

    double max_input = std::max({data.Ua, data.Ub, data.Uc});
    if (max_input > 0) scale = (scale * 0.85) / max_input;  // 15% запас для меток

    // Определяем начальную точку треугольника (конец заземлённой фазы)
    int ground_idx = gtk_combo_box_get_active(GTK_COMBO_BOX(combo_ground_));
    double start_x = cx, start_y = cy;

    if (ground_idx == 0) { // Фаза A
        auto v = calculator_.getComplexVoltage(data.Ua, data.g_a);
        start_x = cx - v.imag() * scale;
        start_y = cy - v.real() * scale;
    } else if (ground_idx == 1) { // Фаза B
        auto v = calculator_.getComplexVoltage(data.Ub, data.g_b);
        start_x = cx - v.imag() * scale;
        start_y = cy - v.real() * scale;
    } else { // Фаза C
        auto v = calculator_.getComplexVoltage(data.Uc, data.g_c);
        start_x = cx - v.imag() * scale;
        start_y = cy - v.real() * scale;
    }

    CalculationResult res = last_result_;
    int scheme = gtk_combo_box_get_active(GTK_COMBO_BOX(combo_scheme_)) + 1;

    double curr_x = start_x;
    double curr_y = start_y;
    double un_end_x = start_x, un_end_y = start_y;

    cairo_set_line_width(cr, 2.5);
    cairo_select_font_face(cr, "Arial", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 14);

    // Для схем 3, 4, 7, 8, 11, 12: Uни -> Uиф -> Uфк, затем Uик от конца Uни
    if (scheme == 3 || scheme == 4 || scheme == 7 || scheme == 8 || scheme == 11 || scheme == 12) {
        // Рисуем Uни (синий)
        auto v0 = res.Un;
        double next_x = curr_x - v0.imag() * scale;
        double next_y = curr_y - v0.real() * scale;
        cairo_set_source_rgb(cr, 0.1, 0.1, 0.9);
        cairo_move_to(cr, curr_x, curr_y);
        cairo_line_to(cr, next_x, next_y);
        cairo_stroke(cr);
        drawArrow(cr, next_x, next_y, std::arg(v0) + PI/2.0);
        drawVectorLabel(cr, next_x, next_y, std::arg(v0) + PI/2.0, "Uни");
        drawPoint(cr, curr_x, curr_y, 5.0, GdkRGBA{0.1, 0.1, 0.9, 1.0});
        un_end_x = next_x; un_end_y = next_y;
        curr_x = next_x; curr_y = next_y;

        // Рисуем Uиф (зелёный) от конца Uни
        auto v1 = res.Uif;
        next_x = curr_x - v1.imag() * scale;
        next_y = curr_y - v1.real() * scale;
        cairo_set_source_rgb(cr, 0.0, 0.75, 0.0);
        cairo_move_to(cr, curr_x, curr_y);
        cairo_line_to(cr, next_x, next_y);
        cairo_stroke(cr);
        drawArrow(cr, next_x, next_y, std::arg(v1) + PI/2.0);
        drawVectorLabel(cr, next_x, next_y, std::arg(v1) + PI/2.0, "Uиф");
        drawPoint(cr, curr_x, curr_y, 5.0, GdkRGBA{0.0, 0.75, 0.0, 1.0});
        curr_x = next_x; curr_y = next_y;

        // Рисуем Uфк (красный) от конца Uиф
        auto v2 = res.Ufk;
        next_x = curr_x - v2.imag() * scale;
        next_y = curr_y - v2.real() * scale;
        cairo_set_source_rgb(cr, 1.0, 0.0, 0.0);
        cairo_move_to(cr, curr_x, curr_y);
        cairo_line_to(cr, next_x, next_y);
        cairo_stroke(cr);
        drawArrow(cr, next_x, next_y, std::arg(v2) + PI/2.0);
        drawVectorLabel(cr, next_x, next_y, std::arg(v2) + PI/2.0, "Uфк");
        drawPoint(cr, curr_x, curr_y, 5.0, GdkRGBA{1.0, 0.0, 0.0, 1.0});

        // Рисуем Uик (жёлтый) от конца Uни
        auto v3 = res.Uik;
        double uik_end_x = un_end_x - v3.imag() * scale;
        double uik_end_y = un_end_y - v3.real() * scale;
        cairo_set_source_rgb(cr, 1.0, 0.9, 0.0);
        cairo_move_to(cr, un_end_x, un_end_y);
        cairo_line_to(cr, uik_end_x, uik_end_y);
        cairo_stroke(cr);
        drawArrow(cr, uik_end_x, uik_end_y, std::arg(v3) + PI/2.0);
        drawVectorLabel(cr, uik_end_x, uik_end_y, std::arg(v3) + PI/2.0, "Uик");
        drawPoint(cr, un_end_x, un_end_y, 5.0, GdkRGBA{1.0, 0.9, 0.0, 1.0});
        drawPoint(cr, uik_end_x, uik_end_y, 5.0, GdkRGBA{1.0, 0.9, 0.0, 1.0});

        // Замыкающая пунктирная линия
        cairo_set_source_rgb(cr, 0.5, 0.5, 0.5);
        cairo_set_line_width(cr, 1.0);
        double dashes[] = {5.0, 5.0};
        cairo_set_dash(cr, dashes, 2, 0);
        cairo_move_to(cr, curr_x, curr_y);
        cairo_line_to(cr, start_x, start_y);
        cairo_stroke(cr);
        cairo_set_dash(cr, nullptr, 0, 0);
    } else {
        // Стандартный порядок: Uфк -> Uиф -> Uни, затем Uик от начала Uфк
        // Рисуем Uфк (красный)
        auto v0 = res.Ufk;
        double next_x = curr_x - v0.imag() * scale;
        double next_y = curr_y - v0.real() * scale;
        cairo_set_source_rgb(cr, 1.0, 0.0, 0.0);
        cairo_move_to(cr, curr_x, curr_y);
        cairo_line_to(cr, next_x, next_y);
        cairo_stroke(cr);
        drawArrow(cr, next_x, next_y, std::arg(v0) + PI/2.0);
        drawVectorLabel(cr, next_x, next_y, std::arg(v0) + PI/2.0, "Uфк");
        drawPoint(cr, curr_x, curr_y, 5.0, GdkRGBA{1.0, 0.0, 0.0, 1.0});
        double ufk_start_x = curr_x, ufk_start_y = curr_y;
        curr_x = next_x; curr_y = next_y;

        // Рисуем Uиф (зелёный) от конца Uфк
        auto v1 = res.Uif;
        next_x = curr_x - v1.imag() * scale;
        next_y = curr_y - v1.real() * scale;
        cairo_set_source_rgb(cr, 0.0, 0.75, 0.0);
        cairo_move_to(cr, curr_x, curr_y);
        cairo_line_to(cr, next_x, next_y);
        cairo_stroke(cr);
        drawArrow(cr, next_x, next_y, std::arg(v1) + PI/2.0);
        drawVectorLabel(cr, next_x, next_y, std::arg(v1) + PI/2.0, "Uиф");
        drawPoint(cr, curr_x, curr_y, 5.0, GdkRGBA{0.0, 0.75, 0.0, 1.0});
        curr_x = next_x; curr_y = next_y;

        // Рисуем Uни (синий) от конца Uиф
        auto v2 = res.Un;
        next_x = curr_x - v2.imag() * scale;
        next_y = curr_y - v2.real() * scale;
        cairo_set_source_rgb(cr, 0.1, 0.1, 0.9);
        cairo_move_to(cr, curr_x, curr_y);
        cairo_line_to(cr, next_x, next_y);
        cairo_stroke(cr);
        drawArrow(cr, next_x, next_y, std::arg(v2) + PI/2.0);
        drawVectorLabel(cr, next_x, next_y, std::arg(v2) + PI/2.0, "Uни");
        drawPoint(cr, curr_x, curr_y, 5.0, GdkRGBA{0.1, 0.1, 0.9, 1.0});

        // Рисуем Uик (жёлтый) от начала Uфк
        auto v3 = res.Uik;
        double uik_end_x = ufk_start_x - v3.imag() * scale;
        double uik_end_y = ufk_start_y - v3.real() * scale;
        cairo_set_source_rgb(cr, 1.0, 0.9, 0.0);
        cairo_move_to(cr, ufk_start_x, ufk_start_y);
        cairo_line_to(cr, uik_end_x, uik_end_y);
        cairo_stroke(cr);
        drawArrow(cr, uik_end_x, uik_end_y, std::arg(v3) + PI/2.0);
        drawVectorLabel(cr, uik_end_x, uik_end_y, std::arg(v3) + PI/2.0, "Uик");
        drawPoint(cr, ufk_start_x, ufk_start_y, 5.0, GdkRGBA{1.0, 0.9, 0.0, 1.0});
        drawPoint(cr, uik_end_x, uik_end_y, 5.0, GdkRGBA{1.0, 0.9, 0.0, 1.0});

        // Замыкающая пунктирная линия
        cairo_set_source_rgb(cr, 0.5, 0.5, 0.5);
        cairo_set_line_width(cr, 1.0);
        double dashes[] = {5.0, 5.0};
        cairo_set_dash(cr, dashes, 2, 0);
        cairo_move_to(cr, curr_x, curr_y);
        cairo_line_to(cr, start_x, start_y);
        cairo_stroke(cr);
        cairo_set_dash(cr, nullptr, 0, 0);
    }
}

void MainWindow::drawVector(cairo_t* cr, std::complex<double> v, const char* label, GdkRGBA color) {
    int width = gtk_widget_get_allocated_width(drawing_area_);
    int height = gtk_widget_get_allocated_height(drawing_area_);

    double cx = width / 2.0 + pan_offset_x_;
    double cy = height / 2.0 + pan_offset_y_;

    // Поворот на 90°: 0° теперь вертикально вверх
    double x = cx - v.imag();
    double y = cy - v.real();

    // Линия вектора
    cairo_set_source_rgb(cr, color.red, color.green, color.blue);
    cairo_set_line_width(cr, 2.0);
    cairo_move_to(cr, cx, cy);
    cairo_line_to(cr, x, y);
    cairo_stroke(cr);

    // Стрелка (угол поворота + 90°)
    double angle = std::arg(v) + PI / 2.0;
    double arrow_len = 10.0;
    double arrow_angle = PI / 6.0;

    cairo_move_to(cr, x, y);
    cairo_line_to(cr, x - arrow_len * cos(angle - arrow_angle),
                       y + arrow_len * sin(angle - arrow_angle));
    cairo_move_to(cr, x, y);
    cairo_line_to(cr, x - arrow_len * cos(angle + arrow_angle),
                       y + arrow_len * sin(angle + arrow_angle));
    cairo_stroke(cr);

    // Подпись
    cairo_set_source_rgb(cr, 0.0, 0.0, 0.0);
    cairo_select_font_face(cr, "Arial", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 14);

    double mid_x = (cx + x) / 2;
    double mid_y = (cy + y) / 2;

    // Смещаем текст перпендикулярно вектору
    double perp_x = -sin(angle) * 15;
    double perp_y = cos(angle) * 15;

    cairo_move_to(cr, mid_x + perp_x, mid_y + perp_y);
    cairo_show_text(cr, label);
}

void MainWindow::drawPoint(cairo_t* cr, double x, double y, double radius, GdkRGBA color) {
    cairo_set_source_rgb(cr, color.red, color.green, color.blue);
    cairo_arc(cr, x, y, radius, 0, 2 * PI);
    cairo_fill(cr);
}

void MainWindow::drawArrow(cairo_t* cr, double x, double y, double angle) {
    double al = 10.0, aa = PI/6.0;
    cairo_move_to(cr, x, y);
    cairo_line_to(cr, x - al*cos(angle-aa), y + al*sin(angle-aa));
    cairo_move_to(cr, x, y);
    cairo_line_to(cr, x - al*cos(angle+aa), y + al*sin(angle+aa));
    cairo_stroke(cr);
}

// Размещение метки с учётом направления вектора для избежания наложений
void MainWindow::drawVectorLabel(cairo_t* cr, double end_x, double end_y, double angle_rad, const char* label) {
    // angle_rad - угол вектора в системе Cairo (0° вверх, по часовой)
    // Приводим к диапазону [0, 2*PI)
    double angle = angle_rad;
    while (angle < 0) angle += 2 * PI;
    while (angle >= 2 * PI) angle -= 2 * PI;
    
    // Смещение метки от конца вектора в зависимости от квадранта
    double offset_x = 0, offset_y = 0;
    double gap = 12.0;  // Расстояние от конца вектора
    
    // Разбиваем на 8 секторов по 45° для оптимального размещения
    if (angle >= 0 && angle < PI/4) {  // 0-45°: вправо-вверх
        offset_x = gap; offset_y = -gap;
    } else if (angle >= PI/4 && angle < PI/2) {  // 45-90°: вверх-вправо
        offset_x = gap * 1.5; offset_y = -gap * 0.5;
    } else if (angle >= PI/2 && angle < 3*PI/4) {  // 90-135°: вверх-влево
        offset_x = -gap * 0.5; offset_y = -gap * 1.5;
    } else if (angle >= 3*PI/4 && angle < PI) {  // 135-180°: влево-вверх
        offset_x = -gap * 1.5; offset_y = -gap;
    } else if (angle >= PI && angle < 5*PI/4) {  // 180-225°: влево-вниз
        offset_x = -gap * 1.2; offset_y = gap * 0.8;
    } else if (angle >= 5*PI/4 && angle < 3*PI/2) {  // 225-270°: вниз-влево
        offset_x = -gap; offset_y = gap * 1.2;
    } else if (angle >= 3*PI/2 && angle < 7*PI/4) {  // 270-315°: вниз-вправо
        offset_x = gap; offset_y = gap * 1.2;
    } else {  // 315-360°: вправо-вниз
        offset_x = gap * 1.2; offset_y = gap * 0.8;
    }
    
    cairo_move_to(cr, end_x + offset_x, end_y + offset_y);
    cairo_show_text(cr, label);
}

void MainWindow::drawLabel(cairo_t* cr, double mx, double my, double angle, const char* label) {
    cairo_set_source_rgb(cr, 0.0, 0.0, 0.0);
    double px = -sin(angle)*15;
    double py = cos(angle)*15;
    cairo_move_to(cr, mx + px, my + py);
    cairo_show_text(cr, label);
}
