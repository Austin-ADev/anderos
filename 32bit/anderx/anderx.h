#ifndef ANDERX_H
#define ANDERX_H

#ifndef true
#define true 1
#define false 0
#endif 

// int draw_button(int x, int y, int w, int h, const char *str, unsigned char textColor, unsigned char borderColor, unsigned char fillColor, unsigned char hoverBorderColor, unsigned char hoverFillColor, unsigned char pressBorderColor, unsigned char pressFillColor);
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

void draw_button(Button *btn);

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

void draw_textbox(TextBox *tb);


// Label struct
typedef struct {
    int x, y;
    const char *text;

    // Colors
    unsigned char textColor;
} Label;

void draw_label(Label *lb);


#endif 