# Wi-Fi RGB LED Remote (ESP32 + RemoteXY)

This project turns an **ESP32** into a **Wi-Fi RGB LED controller** using the [RemoteXY](https://remotexy.com/) mobile app.  
It provides an interactive interface to adjust **Red, Green, and Blue** LED brightness levels in real time over Wi-Fi.

## Features
-  Creates a Wi-Fi access point (`SSID: RGB_remote`)  
-  3 Sliders for **Red, Green, Blue intensity control**  
-  Toggle switch for ON/OFF control  
-  Outputs **PWM signals** to control RGB LED brightness  
-  Works seamlessly with the **RemoteXY mobile app**  

## Hardware Required
- ESP32 board  
- Common cathode RGB LED (or 3 separate LEDs)  
- 3 × Current-limiting resistors (220–330Ω recommended)  
- Breadboard & jumper wires  

## Setup Instructions
1. Install the [Arduino IDE](https://www.arduino.cc/en/software).  
2. Install the **ESP32 board package** via Boards Manager.  
3. Install the **RemoteXY** library from Arduino Library Manager.  
4. Open `wifi_rgb_remote.ino` in Arduino IDE.  
5. Upload the code to your ESP32 board.  
6. Connect your phone to the ESP32 Wi-Fi hotspot (`RGB_remote`).  
7. Open the **RemoteXY app** and import the project configuration.  

## RemoteXY UI
The app interface includes:
- **ON/OFF switch** → powers the RGB LED  
- **3 Sliders** → adjust Red, Green, and Blue values (0–100)  
- **Live LED preview** in the app  

## Pin Mapping (example)
| Color | ESP32 Pin |
|-------|-----------|
| Red   | GPIO 25   |
| Green | GPIO 26   |
| Blue  | GPIO 27   |

*(You can change the pins in the code to match your wiring.)*

## Example Applications
- Smart RGB lighting control  
- Mood lamp  
- IoT home automation projects  
- Wi-Fi controlled decorative LEDs  

## License
This project is released under the MIT License. Feel free to use and modify.
