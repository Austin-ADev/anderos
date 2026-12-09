#ifndef ANDERX_H
#define ANDERX_H

#ifndef true
#define true 1
#define false 0
#endif 

// Button struct
typedef struct {
    int x, y, w, h;
    const char *text;
    
    // Colors
    unsigned char borderColor, fillColor;
    unsigned char hoverBorderColor, hoverFillColor;
    unsigned char pressBorderColor, pressFillColor;
    unsigned char textColor, textHoverColor, textPressColor;
    
    // Internal State
    int was_clicked;
    int was_left_down; // Used for edge detection
} Button;

Button button_new(int x, int y, int w, int h, const char *text);   
void draw_button(Button *btn);

// Base toggle button type
typedef struct {
    int x, y, w, h;
    const char *text;
    const char *textActive;
    
    // Colors
    unsigned char borderColor, fillColor;
    unsigned char hoverBorderColor, hoverFillColor;
    unsigned char activeBorderColor, activeFillColor;
    unsigned char pressFillColor, pressBorderColor;
    unsigned char textColor, textHoverColor, textPressColor;
    unsigned char textActiveColor;
    
    // Internal State
    int was_clicked;
    int was_left_down; // Used for edge detection
    _Bool isActive;
} ToggleButton;

ToggleButton toggle_button_new(int x, int y, int w, int h, const char *text, const char *textActive);
void draw_toggle_button(ToggleButton *tglbtn);

typedef struct {
int x, y, w, h;

// Icon stuff
int iconW, iconH;       
unsigned char *icon;
unsigned char *iconHover;
unsigned char *iconPress;
unsigned char *iconActive;

// Colors
unsigned char borderColor, fillColor;
unsigned char hoverBorderColor, hoverFillColor;
unsigned char activeBorderColor, activeFillColor;
unsigned char pressFillColor, pressBorderColor;

// Internal State
int was_clicked;
int was_left_down; // Used for edge detection
_Bool isActive;
} ToggleIconButton;

ToggleIconButton toggle_icon_button_new(int x, int y, int w, int h, unsigned char *icon, unsigned char *iconActive, int iconW, int iconH);
void draw_toggle_icon_button(ToggleIconButton *tglicnbtn);

// IconButton struct
typedef struct {
    int x, y, w, h;

    // Icon stuff
    int iconW, iconH;       
    unsigned char *icon;
    unsigned char *iconHover;
    unsigned char *iconPress;

    
    // Colors
    unsigned char borderColor, fillColor;
    unsigned char hoverBorderColor, hoverFillColor;
    unsigned char pressBorderColor, pressFillColor;

    
    // Internal State
    int was_clicked;
    int was_left_down; // Used for edge detection
} IconButton;

IconButton icon_button_new(int x, int y, int w, int h, unsigned char *icon, int iconW, int iconH);
void draw_icon_button(IconButton *icnbtn);

// TextBox struct
typedef struct {
    int x, y, w, h;
    char text[64];
    int text_len;
    int is_focused;
    
    // Colors
    unsigned char borderColor, fillColor;
    unsigned char focusBorderColor, focusFillColor;
    unsigned char textColor;
} TextBox;

TextBox textbox_new(int x, int y, int w, int h, const char *initial_text);
void draw_textbox(TextBox *tb);


// Label struct
typedef struct {
    int x, y;
    const char *text;

    // Colors
    unsigned char textColor;
} Label;

Label label_new(int x, int y, const char *text);
void draw_label(Label *lb);


#endif 