#include <HID-Project.h>
#include <Bounce2.h> // Include the new debouncing library

// Define your pin mapping
const int PIN_ENTER       = 2;
const int PIN_COPY        = 3;
const int PIN_PASTE       = 4;
const int PIN_CLIPBOARD   = 5;
const int PIN_SELECT_ALL  = 6;
const int PIN_SHIFT_PASTE = 7;
const int PIN_DOWN_ARROW  = 8;
const int PIN_PLAY_PAUSE  = 9;

const int numButtons = 8;
const int buttonPins[numButtons] = {
  PIN_ENTER, PIN_COPY, PIN_PASTE, PIN_CLIPBOARD, 
  PIN_SELECT_ALL, PIN_SHIFT_PASTE, PIN_DOWN_ARROW, PIN_PLAY_PAUSE
};

// Create an array of Bounce objects for each button
Bounce2::Button buttons[numButtons] = {Bounce2::Button()};

void setup() {
  for (int i = 0; i < numButtons; i++) {
    // Attach the pin, set it to use the internal pull-up resistor
    buttons[i].attach(buttonPins[i], INPUT_PULLUP);
    
    // Set the debounce interval in milliseconds. 
    // 25ms is perfect for most mechanical switches. Increase to 50 if you still get double-clicks.
    buttons[i].interval(25); 
    
    // Tell the library that LOW means the button is pressed
    buttons[i].setPressedState(LOW); 
  }
  
  // Initialize Keyboard and Media controllers
  Keyboard.begin();
  Consumer.begin();
}

void loop() {
  for (int i = 0; i < numButtons; i++) {
    // Update the state of each button
    buttons[i].update();
    
    // Check if the button transitioned from released to pressed in this loop
    if (buttons[i].pressed()) {
      executeMacro(buttonPins[i]);
    }
  }
}

void executeMacro(int pin) {
  switch (pin) {
    case PIN_ENTER:
      Keyboard.write(KEY_RETURN);
      break;

    case PIN_COPY: // Ctrl + C
      Keyboard.press(KEY_LEFT_CTRL);
      Keyboard.press('c');
      Keyboard.releaseAll();
      break;

    case PIN_SELECT_ALL: // Ctrl + A
      Keyboard.press(KEY_LEFT_CTRL);
      Keyboard.press('a');
      Keyboard.releaseAll();
      break;

    case PIN_PASTE: // Ctrl + V
      Keyboard.press(KEY_LEFT_CTRL);
      Keyboard.press('v');
      Keyboard.releaseAll();
      break;

    case PIN_SHIFT_PASTE: // Ctrl + Shift + V 
      Keyboard.press(KEY_LEFT_CTRL);
      Keyboard.press(KEY_LEFT_SHIFT);
      Keyboard.press('v');
      Keyboard.releaseAll();
      break;

    case PIN_CLIPBOARD: // Windows + V 
      Keyboard.press(KEY_LEFT_GUI); 
      Keyboard.press('v');
      Keyboard.releaseAll();
      break;

    case PIN_DOWN_ARROW:
      Keyboard.write(KEY_DOWN_ARROW);
      break;

    case PIN_PLAY_PAUSE: // Media Play/Pause
      Consumer.write(MEDIA_PLAY_PAUSE);
      break;
  }
