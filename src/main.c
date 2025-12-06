#include "app.h"

int main() {    
    App *app = app_create(1920, 1080, "Embers");
    if(app) {
        app_run(app);
        app_destroy(app);
    }    
    return 0;
}