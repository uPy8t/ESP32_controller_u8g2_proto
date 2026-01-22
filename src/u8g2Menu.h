#ifndef U8G2MENU_H
#define U8G2MENU_H

#include <cstdint>
#include <U8g2lib.h>
#include <algorithm>
#include <vector>
#include <joystickCode.h>
#include <buttonCode.h>
#include <Wire.h>

extern U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2;


std::pair<int16_t,int16_t> getCord (int16_t x,int16_t y);

enum MenuItemType : uint8_t {
    MENU_ITEM_SUBMENU,
    MENU_ITEM_ACTION,
    MENU_ITEM_VIEWER,
};

enum MenuScreenType {
    SCREEN_MENU,
    SCREEN_VIEWER,
};

extern void (*activeViewer)();

typedef void (*ActionFunction) ();
typedef void (*ViewerFunction) ();

struct MenuItem {
    const char *title;
    MenuItemType type;

    union  {
        struct {
            MenuItem* items;
            uint8_t itemCount;
        } submenu;
        
        ActionFunction action;
        ViewerFunction viewer;
    };
};

class MenuSystem {
private :
    MenuItem* currentMenu;
    MenuItem* menuStack[10];
    uint8_t stackLevel;
    uint8_t selectedIndex;
    uint8_t scrollOffset;
    const uint8_t itemsPerPage = 5;
    const uint8_t lineHeight = 12;
public :
    MenuSystem(MenuItem* rootMenu);

    MenuScreenType screenType{ SCREEN_MENU };

    void up();
    void down();
    void select();
    void exitViewer();
    void back();
    void home();
    void draw();
};

void viewerInfos();
void actionSwipe();
void actionDebounce();
void actionMultisampling();
void actionDeadzone();
void actionPS ();
void actionAndroid();
void actionWin();
void viewerValue();
void viewerJoystick();

extern MenuItem joystickMenu_items[];
extern MenuItem protocolMenu_items[];
extern MenuItem settingsMenu_items[];
extern MenuItem viewerMenu_items[];
extern MenuItem mainMenu_items[];
extern MenuItem mainMenu;
extern MenuSystem Menu;

#endif