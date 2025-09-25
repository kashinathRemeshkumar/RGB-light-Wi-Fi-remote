#define REMOTEXY_MODE__WIFI_POINT

#include <WiFi.h>

// RemoteXY connection settings 
#define REMOTEXY_WIFI_SSID "RGB_remote"
#define REMOTEXY_WIFI_PASSWORD ""
#define REMOTEXY_SERVER_PORT 6377


#include <RemoteXY.h>

// RemoteXY GUI configuration  
#pragma pack(push, 1)  
uint8_t RemoteXY_CONF[] =   // 70 bytes
  { 255,4,0,3,0,63,0,19,0,0,0,82,71,66,0,27,1,106,200,1,
  1,5,0,10,39,129,30,30,48,4,26,31,79,78,0,31,79,70,70,0,
  4,8,49,94,11,128,35,26,4,8,68,93,11,128,135,26,4,8,87,93,
  10,128,190,26,65,45,8,18,18,112 };
  
// this structure defines all the variables and events of your control interface 
struct {

    // input variables
  uint8_t pushSwitch_01; // =1 if state is ON, else =0
  int8_t slider_01; // from 0 to 100
  int8_t slider_02; // from 0 to 100
  int8_t slider_03; // from 0 to 100

    // output variables
  uint8_t led_01_r; // =0..255 LED Red brightness
  uint8_t led_01_g; // =0..255 LED Green brightness
  uint8_t led_01_b; // =0..255 LED Green brightness

    // other variable
  uint8_t connect_flag;  // =1 if wire connected, else =0

} RemoteXY;   
#pragma pack(pop)
 
/////////////////////////////////////////////
//           END RemoteXY include          //
/////////////////////////////////////////////


void setup() 
{
  RemoteXY_Init(); 
  pinMode(19, OUTPUT); // Red
  pinMode(18, OUTPUT); // Green
  pinMode(5, OUTPUT); // Blue
  pinMode(2, OUTPUT); // Connection indicator

  RemoteXY.slider_01 = 0;
  RemoteXY.slider_02 = 0;
  RemoteXY.slider_03 = 0;
  RemoteXY.pushSwitch_01 = 0;
  //analogWriteFreq(600); // Set PWM frequency to 600 Hz
}

void loop() 
{ 
  // Update connection indicator
  digitalWrite(2, RemoteXY.connect_flag ? LOW : HIGH);

  // Handle RemoteXY data
  RemoteXY_Handler();

  // Scale slider values to 0–255
  uint8_t scaled_r = RemoteXY.slider_01 * 2.55;
  uint8_t scaled_g = RemoteXY.slider_02 * 2.55;
  uint8_t scaled_b = RemoteXY.slider_03 * 2.55;

  // Control RGB LEDs only when values change
  static uint8_t prev_r = 0, prev_g = 0, prev_b = 0, prev_state = 0;
  if (RemoteXY.pushSwitch_01 != prev_state || 
      scaled_r != prev_r || 
      scaled_g != prev_g || 
      scaled_b != prev_b) {

      // Set LED brightness
      analogWrite(19, RemoteXY.pushSwitch_01 ? scaled_r : 0);
      analogWrite(18, RemoteXY.pushSwitch_01 ? scaled_g : 0);
      analogWrite(5, RemoteXY.pushSwitch_01 ? scaled_b : 0);

      // Update RemoteXY output variables
      RemoteXY.led_01_r = scaled_r;
      RemoteXY.led_01_g = scaled_g;
      RemoteXY.led_01_b = scaled_b;

      // Save current state
      prev_r = scaled_r;
      prev_g = scaled_g;
      prev_b = scaled_b;
      prev_state = RemoteXY.pushSwitch_01;
  }
}
