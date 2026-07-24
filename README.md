# Arduino Pro-Micro 8-Key Macro Pad

A custom DIY macro pad built with an Arduino Leonardo (ATmega32U4). This project maps 8 physical buttons to various productivity shortcuts, media controls, and navigation keys. 

It features true hardware debouncing to prevent accidental double-clicks and a custom software-level "hold-to-repeat" function that perfectly mimics the continuous scrolling behavior of a standard laptop keyboard.

## ✨ Features
* **Native USB HID:** Acts exactly like a standard USB keyboard and media controller—no drivers required.
* **Bulletproof Debouncing:** Uses the `Bounce2` library to completely eliminate switch bounce and accidental double-clicks without relying on blocking `delay()` functions.
* **Custom Auto-Repeat Logic:** The Down Arrow key features custom hold-to-scroll logic with adjustable initial delay and repeat rates, bypassing OS-level quirks.
* **Media Controls:** Fully supports OS-level media commands (Play/Pause) alongside standard keystrokes.

## 🛠️ Hardware Requirements
* **Arduino Leonardo** (or any ATmega32U4-based board like the Pro Micro)
* 8x Push buttons or mechanical keyboard switches
* Jumper wires
* *Note: No external resistors are needed. The code utilizes the Arduino's internal pull-up resistors (`INPUT_PULLUP`).*

## 🔌 Wiring & Pin Mapping

Wire one side of each button to its assigned digital pin, and the other side directly to **Ground (GND)**.

| Digital Pin | Action | Keystroke / Macro |
| :---: | :--- | :--- |
| **2** | Enter | `Return` |
| **3** | Copy | `Ctrl` + `C` |
| **4** | Paste | `Ctrl` + `V` |
| **5** | Clipboard History | `Windows` + `V` |
| **6** | Select All | `Ctrl` + `A` |
| **7** | Paste as Plain Text | `Ctrl` + `Shift` + `V` |
| **8** | Down Arrow (Hold to scroll) | `Down Arrow` |
| **9** | Play / Pause | `Media Play/Pause` |

## 🚀 Installation & Setup

1. **Install the Arduino IDE.**
2. **Install Required Libraries:** 
   Open the Arduino IDE, go to `Sketch` -> `Include Library` -> `Manage Libraries`, and install the following:
   * `HID-Project` by NicoHood (Required for Media keys and advanced keyboard functions)
   * `Bounce2` by Thomas O Fredericks (Required for switch debouncing)
3. **Upload the Code:**
   * Open the `.ino` sketch file.
   * Go to `Tools` -> `Board` and select **Arduino Leonardo**.
   * Select the correct `Port`.
   * Click **Upload**.

## ⚙️ Customization

### Changing the Scroll Speed
If the Down Arrow scrolls too fast or too slow when held down, adjust these two variables at the top of the sketch:

```cpp
const int REPEAT_DELAY = 500; // Milliseconds before scrolling starts (default: 500ms)
const int REPEAT_RATE = 75;   // Milliseconds between scroll steps (lower = faster)
