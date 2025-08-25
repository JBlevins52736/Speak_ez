#ifndef UI_CONFIG_H
#define UI_CONFIG_H

// Grid layout configuration
#define GRID_COLS 3
#define GRID_ROWS 2
#define BUTTONS_PER_PAGE (GRID_COLS * GRID_ROWS)
#define MAX_BUTTONS BUTTONS_PER_PAGE

// Screen dimensions
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

// Layout dimensions
#define HEADER_HEIGHT 30
#define FOOTER_HEIGHT 50
#define BUTTON_AREA_HEIGHT (SCREEN_HEIGHT - HEADER_HEIGHT - FOOTER_HEIGHT)

// Button spacing and sizing
#define BUTTON_MARGIN 8
#define BUTTON_SPACING 6

// Calculate button dimensions
#define BUTTON_WIDTH ((SCREEN_WIDTH - (BUTTON_MARGIN * 2) - (BUTTON_SPACING * (GRID_COLS - 1))) / GRID_COLS)
#define BUTTON_HEIGHT ((BUTTON_AREA_HEIGHT - (BUTTON_SPACING * (GRID_ROWS - 1))) / GRID_ROWS)

// Starting positions
#define BUTTON_START_X BUTTON_MARGIN
#define BUTTON_START_Y (HEADER_HEIGHT + (BUTTON_SPACING / 2))

// Navigation button dimensions
#define NAV_BUTTON_WIDTH 70
#define NAV_BUTTON_HEIGHT 35
#define PAGE_LABEL_Y_OFFSET 15

// Current page state
extern int currentPage;
extern int totalPages;

// Function declarations for UI management
void ui_calculate_pagination();
void ui_update_page_display();
void ui_create_dynamic_buttons();
void ui_destroy_dynamic_buttons();
void ui_update_button_content();

#endif