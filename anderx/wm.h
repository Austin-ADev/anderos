#ifndef WM_H
#define WM_H

#include "anderx.h"

typedef struct Window Window; 
typedef void (*WindowDrawFunc)(Window *win);

struct Window {
    int x, y, w, h;
    const char *title;
    
    // Dragging state
    int is_dragging;
    int drag_offset_x;
    int drag_offset_y;
    
    // UI Elements managed by WM
    IconButton close_btn;
    Label title_label;
    
    // The App's draw function!
    WindowDrawFunc draw_func; 
};

void wm_init();
Window* wm_create_window(int x, int y, int w, int h, const char *title, WindowDrawFunc draw_func);
void wm_update_and_draw_all();

#endif