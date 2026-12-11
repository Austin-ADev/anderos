// Copyright (C) 2026 Austin ADev
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.   

#ifndef ANDERX_H
#define ANDERX_H

#ifndef true
#define true 1
#define false 0
#endif 

#define ICON_COLOR 0 // Allows true color without any gimmicks
#define ICON_THEMED 1 // This type gets reversed for light and dark theme

// Button struct
typedef struct {
    int x, y, w, h;
    const char *text;
    
    // Colors
    unsigned int borderColor, fillColor;
    unsigned int hoverBorderColor, hoverFillColor;
    unsigned int pressBorderColor, pressFillColor;
    unsigned int textColor, textHoverColor, textPressColor;
    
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
    unsigned int borderColor, fillColor;
    unsigned int hoverBorderColor, hoverFillColor;
    unsigned int activeBorderColor, activeFillColor;
    unsigned int pressFillColor, pressBorderColor;
    unsigned int textColor, textHoverColor, textPressColor;
    unsigned int textActiveColor;
    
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
void *icon;
void *iconHover;
void *iconPress;
void *iconActive;
int format;

// Colors
unsigned int borderColor, fillColor;
unsigned int hoverBorderColor, hoverFillColor;
unsigned int activeBorderColor, activeFillColor;
unsigned int pressFillColor, pressBorderColor;

// Internal State
int was_clicked;
int was_left_down; // Used for edge detection
_Bool isActive;
} ToggleIconButton;

ToggleIconButton toggle_icon_button_new(int x, int y, int w, int h, unsigned int *icon, unsigned int *iconActive, int iconW, int iconH);
void draw_toggle_icon_button(ToggleIconButton *tglicnbtn);

// IconButton struct
typedef struct {
    int x, y, w, h;

    // Icon stuff
    int iconW, iconH;       
    void *icon;
    void *iconHover;
    void *iconPress;
    int format;

    
    // Colors
    unsigned int borderColor, fillColor;
    unsigned int hoverBorderColor, hoverFillColor;
    unsigned int pressBorderColor, pressFillColor;

    
    // Internal State
    int was_clicked;
    int was_left_down; // Used for edge detection
} IconButton;

IconButton icon_button_new(int x, int y, int w, int h, unsigned int *icon, unsigned int *iconHover, unsigned int *iconPress, int iconW, int iconH);
void draw_icon_button(IconButton *icnbtn);

// TextBox struct
typedef struct {
    int x, y, w, h;
    char text[64];
    int text_len;
    int is_focused;
    
    // Colors
    unsigned int borderColor, fillColor;
    unsigned int focusBorderColor, focusFillColor;
    unsigned int textColor;
} TextBox;

TextBox textbox_new(int x, int y, int w, int h, const char *initial_text);
void draw_textbox(TextBox *tb);


// Label struct
typedef struct {
    int x, y;
    const char *text;

    // Colors
    unsigned int textColor;
} Label;

Label label_new(int x, int y, const char *text);
void draw_label(Label *lb);


#endif 