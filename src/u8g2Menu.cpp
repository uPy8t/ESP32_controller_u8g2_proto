#include "u8g2Menu.h"

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

void (*activeViewer)() = nullptr;

MenuSystem::MenuSystem(MenuItem* rootMenu) {
    currentMenu = rootMenu;
    stackLevel = 0;
    selectedIndex=0;
    scrollOffset = 0;
}

void MenuSystem::up(){
    if (selectedIndex > 0) selectedIndex--;
    if (selectedIndex < scrollOffset) scrollOffset=selectedIndex;
}

void MenuSystem::down() {
    uint8_t maxIndex = currentMenu->submenu.itemCount -1;
    if (selectedIndex < maxIndex) selectedIndex++;
    if (selectedIndex >= scrollOffset + itemsPerPage) scrollOffset = selectedIndex - itemsPerPage+1;
}

void MenuSystem::select() {
    MenuItem* selected = &currentMenu->submenu.items[selectedIndex];

    if (selected->type == MENU_ITEM_SUBMENU){
        menuStack[stackLevel++] = currentMenu;
        currentMenu = selected;
        selectedIndex = 0;
        scrollOffset = 0;
    }
    else if (selected->type == MENU_ITEM_ACTION){
        if (selected->action != nullptr) selected->action();
    }
    else if (selected->type == MENU_ITEM_VIEWER) {
        if (selected->viewer != nullptr) {
            screenType = SCREEN_VIEWER;
            activeViewer = selected->viewer;
        }
    }
}

void MenuSystem::exitViewer() {
    screenType = SCREEN_MENU;
    activeViewer = nullptr;
}

void MenuSystem::back() {
    if (stackLevel >0){
        currentMenu = menuStack[--stackLevel];
        selectedIndex = 0;
        scrollOffset = 0;
    }
}

void MenuSystem::home() {
    if (screenType = SCREEN_VIEWER) exitViewer();
    currentMenu = menuStack[0];
    stackLevel = 0;
    selectedIndex = 0;
    scrollOffset = 0;
}

void MenuSystem::draw() {
    u8g2.clearBuffer();

    u8g2.setFont(u8g2_font_6x10_tf);
    u8g2.drawStr(0,10, currentMenu->title);
    u8g2.drawHLine(0,12,128);

    uint8_t y = 24;
    uint8_t itemCntSubmenu = currentMenu->submenu.itemCount;
    uint8_t lastItemOnPage = scrollOffset + itemsPerPage;
    uint8_t endIndex = std::min(lastItemOnPage, itemCntSubmenu);

    for (uint8_t i = scrollOffset; i < endIndex; i++) {

        MenuItem* item = &currentMenu->submenu.items[i];

        if (i == selectedIndex) {
            u8g2.drawBox (0,y-9,128,11);
            u8g2.setDrawColor(0);    
        }

        u8g2.drawStr(2, y, item->title);

        if (item->type == MENU_ITEM_SUBMENU) {
            u8g2.drawStr(120,y,">");
        }

        u8g2.setDrawColor(1);

        y+=lineHeight;
    }

    if (currentMenu->submenu.itemCount > itemsPerPage) {
        uint8_t scrollBarHeight = 40;
        uint8_t scrollBarY = 14 + (scrollOffset * scrollBarHeight / currentMenu->submenu.itemCount);
        u8g2.drawFrame(126,14,2, scrollBarHeight);
        u8g2.drawBox(126, scrollBarY, 2,8);
    }

    u8g2.sendBuffer();
}


// MAIN MENU : VIEWER, CONNECTION, SETTINGS, INFOS

    // VIEWER : JOYSTICK (A), VALUE (A)

    // SETTINGS : PROTOCOL, JOYSTICKS

        // PROTOCOL : WIN (A), ANDROID (A), PS (A)
        // JOYSTICKS : DEADZONE (A), MULTISAMPLING (A), DEBOUNCE (A), SWIPE (A)
    
    // INFOS (A)

void viewerInfos() {
    for (int i{0};i<16;++i) {
    if (Buttons[i].released()) {
      u8g2.clearBuffer();
      char buffer[20];
      sprintf(buffer, "Button : %d", i);
      u8g2.drawStr(0, 10, buffer);
      u8g2.sendBuffer();
    } 
  }
};
void actionSwipe() {};
void actionDebounce() {};
void actionMultisampling() {};
void actionDeadzone() {};
void actionPS () {};
void actionAndroid() {};
void actionWin() {};
void viewerValue() {};


void viewerJoystick() {

    byte center_rx = 96;
    byte center_ry = 19;

    byte center_lx = 32;
    byte center_ly = 19;
    
    char bufferRX[20];
    sprintf(bufferRX, "X = %.2f", joyR.getNormalizedX());
    char bufferRY[20];
    sprintf(bufferRY, "Y = %.2f", joyR.getNormalizedY());

    char bufferLX[20];
    sprintf(bufferLX, "X = %.2f", joyL.getNormalizedX());
    char bufferLY[20];
    sprintf(bufferLY, "Y = %.2f", joyL.getNormalizedY());

    u8g2.clearBuffer();
    u8g2.drawStr(64,50,bufferRX);
    u8g2.drawStr(64,60,bufferRY);

    u8g2.drawStr(0,50,bufferLX);
    u8g2.drawStr(0,60,bufferLY);

    u8g2.drawCircle(center_rx,center_ry,15);

    u8g2.drawCircle(center_lx,center_ly,15);


    std::pair<int16_t,int16_t> coord = getCord(joyR.getX(),joyR.getY());
    u8g2.drawDisc(center_rx+coord.first,center_ry+coord.second,5);
    u8g2.drawLine(center_rx,center_ry,center_rx+coord.first,center_ry+coord.second);

    coord = getCord(joyL.getX(),joyL.getY());
    u8g2.drawDisc(center_lx+coord.first,center_ly+coord.second,5);
    u8g2.drawLine(center_lx,center_ly,center_lx+coord.first,center_ly+coord.second);

    u8g2.sendBuffer();
};

MenuItem joystickMenu_items[] = {
    {.title = "Swipe delay", .type = MENU_ITEM_ACTION, .action = actionSwipe},
    {.title = "Debounce" ,.type =  MENU_ITEM_ACTION, .action = actionDebounce},
    {.title = "Multisampling",.type = MENU_ITEM_ACTION, .action = actionMultisampling},
    {.title = "Deadzone",.type = MENU_ITEM_ACTION, .action = actionDeadzone}
};

MenuItem protocolMenu_items[] = {
    {.title = "PlaySation",.type = MENU_ITEM_ACTION, .action = actionPS},
    {.title = "Android",.type = MENU_ITEM_ACTION, .action = actionAndroid},
    {.title = "Windows",.type = MENU_ITEM_ACTION, .action = actionWin}
};

MenuItem settingsMenu_items[] = {
    {.title = "Joystick",.type = MENU_ITEM_SUBMENU, .submenu = {joystickMenu_items,4}},
    {.title = "Protocol",.type = MENU_ITEM_SUBMENU, .submenu = {protocolMenu_items,3}}
};

MenuItem viewerMenu_items[] = {
    {.title = "Joystick",.type = MENU_ITEM_VIEWER, .viewer = viewerJoystick},
    {.title = "Value",.type = MENU_ITEM_VIEWER, .viewer = viewerValue}
};

MenuItem mainMenu_items[] = {
    {.title = "Viewer",.type = MENU_ITEM_SUBMENU, .submenu = {viewerMenu_items,2}},
    {.title = "Settings",.type = MENU_ITEM_SUBMENU, .submenu = {settingsMenu_items,2}},
    {.title = "Infos",.type = MENU_ITEM_VIEWER, .viewer = viewerInfos}
};

MenuItem mainMenu = { .title = "Main menu",.type = MENU_ITEM_SUBMENU, .submenu = {mainMenu_items,3} };

MenuSystem Menu(&mainMenu);

std::pair<int16_t,int16_t> getCord (int16_t x,int16_t y)
{
  std::pair<int16_t,int16_t> pairXY;
  int16_t mid {32767/2};

  if (x==mid) {pairXY.first=0;}

  else {pairXY.first=map(x,0,32767,-10,10);}

  if (y==mid) {pairXY.second=0;}
 
  else {pairXY.second=map(y,0,32767,-10,10);}
  
  return pairXY;
}




