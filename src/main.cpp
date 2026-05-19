#include <gtk/gtk.h>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    gtk_init(&argc, &argv);
    
    MainWindow app;
    app.show();
    
    gtk_main();
    
    return 0;
}
