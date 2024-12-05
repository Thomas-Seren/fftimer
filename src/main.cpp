/*********
  Rui Santos
  Complete project details at https://randomnerdtutorials.com  
*********/

// Load Libraries
#include <WiFi.h>
#include <Servo.h>
#include <SSD1306Wire.h>
#include <array>
#include <Preferences.h>
#include <qrcode.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_Sensor.h>
#include <LED.h>
#include <Servo_p.h>


Preferences prefs;

// Replace with your network credentials
const char *ssid = "";
const char *password = "";

bool AP = false;




const String owner = "Thomas Seren";
int class_int = 0;
char F1class;
String F1X;
const char F1classes[] = {'Q', 'A'};

int display_status = 0;
int display_status_old = -1;

int counter = 0;
const char *Settings[] = {
    "Normal",
    "Fly-Off",
    "Wind",
    "Exp1",
    "Exp2",
    "Exp3"};
// const int n_settings = 6;
int cur_setting = 0;
int copy_ID = 0;

int setup_menu = 0;
int setup_menu_old = -1;
int n_setup_menus = 3;
int button_step = 0;

int wifi_menu = 0;
int wifi_menus = 3;

int servo_sel = 1;


const int n_servonames = 7;

const char *SETUP_menus[] = {
    "Motor Setup",            //0
    "Basic Servo Setup",      //1
    "Advanced Servo Setup",   //2
    "Flight Phases Setup",    //3
    "Setting Selection",      //4
    "DT Position Setup",      // 5 - DT
    "Initial Position Setup", // 6 - init
    "Hook Setup",             // 7
    "Flight Data",            //8
};

int SETUP_sel[10];

int SETUP_steps; // = sizeof(SETUP_sel) / sizeof(int);

// i=-1;
// i++; SETUP_sel [i]= 0; // Motor
// i++; SETUP_sel [i]= 1; // Basic Servo Setup
// i++; SETUP_sel [i]= 2; // Advanced Servo Setup
// i++; SETUP_sel [i]= 3; // Flight Phases
// i++; SETUP_sel [i]= 4; // Setting Selection
// i++; SETUP_sel [i]= 5; // DT Setup
// i++; SETUP_sel [i]= 6; // Initial Position Setup
// i++; SETUP_sel [i]= 7; // Hook Setup
// i++; SETUP_sel [i]= 8; // Flight Data
// SETUP_steps = i+1;

// const int Servo_setup_steps = 2;
int SETUP_step = 0;

const char *flight_phase_names[] = {
    "Climb",
    "Glide",
    "Tow",
    "Circle",
    "Accelerate"};
const int n_flt_phs_names = 5;

int flight_phase_sel[5];
int flight_phases = 0;
int cur_flight_phase = -1;
int old_flight_phase = -32;
int step_in_flight_phase = -1;
unsigned long t_flight_phase_start = 0;
unsigned long t_status_start = 0;
// int cur_flight_phase = 0;

// Set web server port number to 80
WiFiServer server(80);

// Variable to store the HTTP request
String header;
String get_line;

// Assign output variables to GPIO pins
const byte STATUS_LED_pin = 2;
const byte SIGNAL_LED_pin = 32;
const byte RDT_pin = 33;
const byte INPUT_1 = 27;
const byte INPUT_2 = 5;
const byte Servo_pins[] = {
    4, // ESC/Hook
    15, // Servo 1
    14, // Servo 2
    13, // Servo 3
    12  // Servo 4
};
const int n_servos_max = sizeof(Servo_pins) / sizeof(byte);

const byte SDA_pin = 21;
const byte SCL_pin = 22;

Adafruit_BMP280 bme;

const float Version = 0.1;
const String Version_String = String(Version, 1);

String User_Agent = "";

const float J_g_max = 3.0; //
const int TOM_max = 550;

const long t_long_push = 1000;
const long t_release_min = 100;

const int t_blink = 1000;
const int t_pause = 500;
int display_page = 0;

// std::array<int, 5> dt_vals = {2,3,4,5,10};
const int dt_vals[] = {2, 3, 4, 5, 10};

// Servo ESC_signal;
// Servo Servos [n_servos_max];
// Servo Servo_1;
// Servo Servo_2;
// Servo Servo_3;
// Servo Servo_4;
// int cur_Servo_pos[n_servos_max];

SSD1306Wire display(0x3c, SDA_pin, SCL_pin, GEOMETRY_128_32);

// variable for storing pushbutton status
// int i;
uint flt_time = 0;
bool WiFi_status = false;
int ESC_start = 200;
int ESC_climb = 1000;
// int Servo_1_pos = 0;
// int Servo_1_start = 1000;
// int Servo_1_climb = 800;
// int Servo_1_glide = 500;
// int Servo_1_DT = 0;
// const int Servo_steps_max = 1000;
// const int Servo_steps_min = -1000;
int DT = 183;
int DT_offset = 3;
int TOM = 250;
// float J_g[n_settings];
float J_g;
float delta_val = 0;
int delta_sgn = 1;
float E_max = 0;
float E_used = 0;
float alt_max = 0;
float alt_motor = 0;
float alt_DT = 0;

int n_Servos = 2;
// const int max_steps_factor = 5;
// const int max_steps = 25;
int rem_steps = 0;
int used_steps[n_settings];
// const int n_settings = 4;
// int flight_phases = 2;
const int max_flt_phases = 4;
// int flt_phs_names[max_flt_phases];
int n_steps[n_settings][max_flt_phases];
int t_steps[n_settings][max_steps];
int t_abs[n_settings][max_steps];
int phase_sel[n_settings][max_steps];

// float t_motor_max[n_settings];
int t_motor_max;
int t_motor_max_max = 30;
int t_motor = 0;
int t_DT = 0;
int step = -1;
bool print_servo_pos = false;
String Servo_step;
String timer_status = "startup";
String old_status = "";
// int restart = 0;

unsigned long system_start_time = 0;
unsigned long t_start = 0;

bool startup = true;

int signal_blink = 1;

const int n_flights = 21;
const int n_savevals = 6;
int saved_flights[n_flights][n_savevals];

float save_flight_factors[n_savevals] = {
    100,
    0.1,
    0.01,
    10,
    10,
    10};
float save_flight_displayfactors[n_savevals] = {
    1,
    1000,
    1000,
    1,
    1,
    1};
int save_flight_valid_numbers[n_savevals] = {
    2, 2, 0, 1, 1, 1};
const char *save_flight_names[n_savevals] = {
    "E",
    "t motor",
    "DT",
    "alt motor",
    "alt max",
    "alt DT"};
const char *save_flight_units[n_savevals] = {
    "J",
    "s",
    "m:ss.s",
    "m",
    "m",
    "m"};
const int save_flight_conversion_factors[n_savevals] = {
    200000,
    4000,
    72000,
    60000,
    60000,
    60000,
};
const int save_flight_conversion_delta[n_savevals] = {
    0,
    0,
    0,
    10000,
    10000,
    10000,
};

// Clases

// class LED
// {
// private:
//   byte pin;
//   unsigned long blink_start = 0;
//   boolean blinking = false;

// public:
//   bool status = false;
//   LED(byte p)
//   {
//     pinMode(p, OUTPUT);
//     digitalWrite(p, LOW);
//     pin = p;
//   }
//   void on(void)
//   {
//     status = true;
//   }
//   void off(void)
//   {
//     status = false;
//   }
//   void toggle(void)
//   {
//     status = !status;
//   }
//   void check(void)
//   {
//     digitalWrite(pin, status);
//     status = false;
//   }
//   void blink(float freq)
//   {
//     int ms_tot = (int)(1000 / freq);
//     int ms_bl = (int)(ms_tot / 2);
//     if (millis() % ms_tot < ms_bl)
//     {
//       status = true;
//     }
//     else
//     {
//       status = false;
//     }
//   }
// };

LED STATUS_LED(STATUS_LED_pin);
LED SIGNAL_LED(SIGNAL_LED_pin);
// class Servo_p
// {
// public:
//   int DT_pos[n_settings];
//   // int *DT_pos_ptr;
//   int init_pos[n_settings];
//   // int *init_pos_ptr;
//   int pos[n_settings][max_steps];
//   int cur_pos;
//   int ppm_min = 1000;
//   int ppm_max = 2000;
//   int pin;
//   String name = "Servo";
//   int nameid = 0;
//   // Servo_p(void){
//   //   DT_pos_ptr = &DT_pos[0];
//   //   init_pos_ptr = &init_pos[0];
//   // };
//   void setname(int i)
//   {
//     nameid = i;
//     name = Servonames[i];
//   }
//   void attach(void)
//   {
//     if (name != "Motor")
//     {
//       Servo_control.attach(pin, -1, 0, Servo_steps_max - Servo_steps_min, ppm_min, ppm_max);
//     }
//     else
//     {
//       Servo_control.attach(pin, -1, 0, Servo_steps_max, ppm_min, ppm_max);
//     }
//   }
//   void reattach(void)
//   {
//     Servo_control.detach();
//     attach();
//   }
//   void write(int servopos)
//   {
//     Servo_control.write(servopos);
//     cur_pos = servopos;
//   }
//   void move(void)
//   {
//     Servo_control.write(cur_pos);
//   }
//   void DT(void)
//   {
//     write(DT_pos[cur_setting]);
//   }
//   void init(void)
//   {
//     write(init_pos[cur_setting]);
//   }
//   void gotopos(int i_pos)
//   {
//     write(pos[cur_setting][i_pos]);
//   }
//   void open(void)
//   {
//     init();
//   }
//   void close(void)
//   {
//     DT();
//   }
//   void off(void)
//   {
//     write(0);
//   }
//   void FT(void)
//   {
//     write(pos[cur_setting][1]);
//   }
//   void start(void)
//   {
//     write(pos[cur_setting][0]);
//   }

// private:
//   Servo Servo_control;
// };

// Servo_p Servo_init;
Servo_p Servos[n_servos_max];

class Button_c
{
public:
  Button_c(byte p)
  {
    pinMode(p, INPUT_PULLUP);
    pin = p;
  }

  bool status = false;
  bool short_push = false;
  bool short_release = false;
  bool long_push = false;
  bool long_release = false;

  void check(void)
  {
    if (digitalRead(pin))
    {
      if (!status)
      { // button continuosly released
        long_release = false;
        short_release = false;
      }
      else
      { // button fresh release

        Serial.printf("Button %d released\n", pin);
        status = false;
        release_time = millis();
        long_release = long_push;
        short_release = short_push;
        long_push = false;
        short_push = false;
      }
    }
    else
    {
      if (!status && millis() - release_time >= t_release_min)
      { // button fresh press
        Serial.printf("Button %d pushed\n", pin);
        status = true;
        push_time = millis();
      }
      else
      { // button continuosly pressed
        if (millis() - push_time >= t_long_push)
        {
          long_push = true;
          short_push = false;
          STATUS_LED.toggle();
        }
        else
        {
          long_push = false;
          short_push = true;
        }
      }
    }
  }

private:
  byte pin;
  unsigned long push_time = 0;
  unsigned long release_time = 0;
};

Button_c Button_1(INPUT_1);
Button_c Button_2(INPUT_2);
Button_c RDT(RDT_pin);

// Functions
void jump(int *pointvar, int delta, int minimum, int maximum)
{
  int steps = maximum - minimum + 1;
  *pointvar = (*pointvar + delta + steps - minimum) % steps + minimum;
}
void jump(int *pointvar, int delta, int steps)
{
  *pointvar = (*pointvar + delta + steps) % steps;
}
void jump(Servo_p *pointvar, int delta, int steps)
{
  // int nID = pointvar->nameid;
  jump(&pointvar->nameid, delta, steps);
  pointvar->setname(pointvar->nameid);
}
void lim(int *pointvar, float delta, int min_val, int max_val)
{
  *pointvar += (int)(delta);
  *pointvar = max(min_val, *pointvar);
  *pointvar = min(max_val, *pointvar);
}
void lim(int *pointvar, float delta, int min_val)
{
  *pointvar += (int)(delta);
  *pointvar = max(min_val, *pointvar);
}
void lim(float *pointvar, float delta, float min_val, float max_val)
{
  *pointvar += delta;
  *pointvar = max(min_val, *pointvar);
  *pointvar = min(max_val, *pointvar);
}

void phase_assign(void)
{
  int kk = 0;
  int overall_steps = 0;

  used_steps[cur_setting] = 0;
  int t = 0;
  for (int jj = 0; jj < flight_phases; jj++)
  {
    used_steps[cur_setting] += n_steps[cur_setting][jj];
  }
  for (int ii = 0; ii < used_steps[cur_setting]; ii++)
  {
    if (ii - overall_steps == n_steps[cur_setting][kk])
    {
      overall_steps += n_steps[cur_setting][kk];
      kk++;
      t = 0;
    }
    t += t_steps[cur_setting][ii];
    t_abs[cur_setting][ii] = t;
    phase_sel[cur_setting][ii] = flight_phase_sel[kk];
  }
}

void drawqrcode(void)
{
  QRCode qrcode;
  uint8_t qrcodeData[qrcode_getBufferSize(3)];
  qrcode_initText(&qrcode, qrcodeData, 3, 0, password);
  // display.init();
  // display.invertDisplay();
  display.fillRect(0, 0, 128, 32);
  display.setColor(BLACK);
  int x_offset = (int)(128 - qrcode.size) / 2;
  int y_offset = (int)(32 - qrcode.size) / 2;
  for (uint8_t y = 0; y < qrcode.size; y++)
  {
    for (uint8_t x = 0; x < qrcode.size; x++)
    {
      if (qrcode_getModule(&qrcode, x, y))
      {
        display.setPixel(x + x_offset, y + y_offset);
      }
    }
  }
  display.setColor(WHITE);

  // display.display();
}

void cleardisp(int startx, int starty, int lx, int ly)
{
  display.setColor(BLACK);
  display.fillRect(startx, starty, lx, ly);
  display.setColor(WHITE);
}
void cleardisp(void)
{
  cleardisp(0, 0, 128, 32);
}
void displine(int line, String text, char align = 'l', int size = 10, bool clear_line = false)
{

  int start = 0;
  int cx1 = 0;
  switch (size)
  {
  case 10:
    display.setFont(ArialMT_Plain_10);
    break;
  case 16:
    display.setFont(ArialMT_Plain_16);
    break;
  case 24:
    display.setFont(ArialMT_Plain_24);
    break;
  default:
    break;
  }
  int strwidth = display.getStringWidth(text);
  switch (align)
  {
  case 'l':
    display.setTextAlignment(TEXT_ALIGN_LEFT);
    cx1 = start;
    break;
  case 'c':
    display.setTextAlignment(TEXT_ALIGN_CENTER);
    start = 63;
    cx1 = start - strwidth / 2;
    break;
  case 'r':
    display.setTextAlignment(TEXT_ALIGN_RIGHT);
    start = 127;
    cx1 = start - strwidth;
    break;
  default:
    break;
  }
  if (clear_line)
  {
    cleardisp(0, line * size, 127, size);
  }
  else
  {
    cleardisp(cx1, line * size, strwidth, size);
  }
  display.drawString(start, line * size, text);
}
bool new_status = false;
// void displine(int line, String text){
//   displine(line, text, 'l', 10);
// }
void statuscheck(void)
{
  if (timer_status != old_status)
  {
    t_status_start = millis();
    old_status = timer_status;
    Serial.println(timer_status);
    displine(2, timer_status, 'r', 10);
    new_status = true;
  }
  else
  {
    new_status = false;
  }
  if (display_status != display_status_old)
  {
    display.init();
    display_status_old = display_status;
    Serial.print("Display Status");
    Serial.println(display_status);
  }
  if (setup_menu != setup_menu_old)
  {
    setup_menu_old = setup_menu;
    Serial.print("Setup Menu");
    Serial.println(setup_menu);
  }
  if (cur_flight_phase != old_flight_phase)
  {
    old_flight_phase = cur_flight_phase;
    t_flight_phase_start = millis();
    Serial.println(cur_flight_phase);
  }
}
void Button_Step(void)
{
  if (Button_1.short_release)
  {
    button_step = -1;
  }
  else if (Button_2.short_release)
  {
    button_step = +1;
  }
  else
  {
    button_step = 0;
  }
}
IPAddress IP;
void WiFi_start()
{
  // Connect to Wi-Fi network with SSID and password
  unsigned long WiFi_start = millis();
  int tries = 1;
  display.init();
  displine(0, "Entering Programming Mode");
  if (!WiFi_status)
  {
    if (AP)
    {
      Serial.print("Setting AP (Access Point)…");
      WiFi.softAP(ssid, password);
      IP = WiFi.softAPIP();
      Serial.print("AP IP address: ");
      Serial.println(IP);
      server.begin();
      WiFi_status = true;
    }
    else
    {
      Serial.println("Connecting to ");
      displine(1, "Connecting WiFi");
      Serial.println(ssid);
      WiFi.disconnect();
      WiFi.begin(ssid, password);
      while (WiFi.status() != WL_CONNECTED && tries <= 6)
      {
        Serial.print(".");

        for (int i = 1; i <= tries; i++)
        {

          STATUS_LED.on();
          STATUS_LED.check();
          delay(75);
          STATUS_LED.off();
          STATUS_LED.check();
          delay(25);
        }
        delay(max(100, 500 - 100 * tries));
        if (millis() - WiFi_start >= 2000 * tries)
        {
          WiFi.disconnect();
          WiFi.begin(ssid, password);
          tries++;
          Serial.print(tries);
        }
      }
      if (WiFi.status() == WL_CONNECTED)
      {
        IP = WiFi.localIP();
        Serial.println("");
        Serial.println("WiFi connected.");
        Serial.println("IP address: ");
        Serial.println(IP);
        server.begin();
        display.init();
        displine(0, "Programming Mode");
        // display.drawString(0,10, "WiFi active");
        displine(1, "IP adr. " + IP.toString());
        // display.drawString(0,20, );
        // display.display();
        WiFi_status = true;
      }
      display.display();

      // Print local IP address and start web server
    }

  }
}
void WiFi_end()
{
  // server.close();
  if (AP)
  {
    WiFi.softAPdisconnect(false);
  }
  else
  {
    WiFi.disconnect(true);
  }
  WiFi_status = false;
}
void DT_disp(char align = 'r', int size = 10, bool clear_line = false)
{
  String dtchar = "DT=" + String(DT) + "s";
  // cleardisp(0,20,display.getStringWidth(dtchar),10);
  // displine(2, dtchar, false);
  displine(0, dtchar, align, size, clear_line);
}

String mstomssds(unsigned long ms)
{
  char time_str[8];
  int time_ds = ((int)(ms / 100)) % 10;
  int time_s = ((int)(ms / 1000)) % 60;
  int time_m = (int)(ms / 60000);
  sprintf(time_str, "%d:%02d.%1d", time_m, time_s, time_ds);
  return String(time_str);
}
void DTCheck()
{
  flt_time = millis() - t_start;
  // flt_time *= 5;
  if (cur_flight_phase == 0)
  {
    E_used = ((float)(flt_time + random(10000))) / 15;
  }
  if (flt_time >= DT * 1000)
  {
    timer_status = "DT";
  }
  displine(0, mstomssds(flt_time), 'c', 16);
}

String disp_cur_val(int cur_val, String name, String unit = "")
{
  return name + " = " + String(cur_val) + " " + unit + " \n";
}
String disp_cur_val(float cur_val, String name, String unit = "", float dec = 1)
{
  return name + " = " + String(cur_val, dec) + " " + unit + " \n";
}
String pm_buttons(int delta, String name)
{
  String delta_string = "";
  switch (delta)
  {
  case -2:
    delta_string = "0.01";
    break;
  case -1:
    delta_string = "0.1";
    break;
  case 0:
    delta_string = "1";
    break;
  case 1:
    delta_string = "10";
    break;
  case 2:
    delta_string = "100";
    break;
  default:
    break;
  }
  String str_out =
      " <a href=\"/" + name + "/val_m/" + delta_string + "\"><button class=\"pmbutton\">&#151</button></a> \n" +
      delta_string +
      " <a href=\"/" + name + "/val_p/" + delta_string + "\"><button class=\"pmbutton\">+</button></a> ";
  return str_out;
}
String dirbutton(char dir, String name)
{
  char sgn = 'p';
  switch (dir)
  {
  case 'l':
  case 'd':
    sgn = 'm';
    break;
  }
  return "<a href=\"/" + name + "/val_" + sgn + "/1\"><button class=\"pmbutton\">&" + dir + "arr;</button></a>";
}

String Servopos(Servo_p servo[n_servos_max], String var_name)
{
  String String_out = "\n<hr>";
  for (int i = 1; i <= n_Servos; i++)
  {
    String_out = String_out + "\n<p>" + disp_cur_val(((float)servo[i].cur_pos + servo[i].Servo_steps_min) / 10, servo[i].name + " (" + String(i) + ") pos.", "%");
    String_out = String_out + "\n</p>\n<p>";
    for (int j = 1; j >= -1; j--)
    {
      String_out = String_out + "\n" +
                   pm_buttons(j, "Servo/" + String(i) + "/" + var_name);
    }
    String_out = String_out + "\n</p>\n<hr>";
  }
  return String_out;
}
String ESCpos(Servo_p servo[n_servos_max], String var_name)
{
  int esc_pos = servo[0].cur_pos;
  String String_out = "";
  String_out = String_out + "\n<p>" + disp_cur_val(esc_pos, "ESC " + var_name + " pos.", "");
  String_out = String_out + "\n</p>\n<p>";
  for (int j = 2; j >= 0; j--)
  {
    String_out = String_out + "\n" +
                 pm_buttons(j, "ESC/" + var_name);
  }
  String_out = String_out + "\n</p>\n<hr>";
  return String_out;
}
const char *pref_name = "FFT";

const char *reload_button = "<a href=\"/\"><button class=\"pmbutton\">&#8635</button></a>";
const char *cancel_button = "<a href=\"/cancel\"><button class=\"button\">CANCEL</button></a>";

int putuintout = 4;

const uint64_t global_factor_64 = 7131;
const uint32_t global_factor_32 = 40;

void store_flights(void)
{
  uint64_t saveval1;
  uint64_t factor1;
  uint32_t saveval2;
  uint32_t factor2;
  String name = "fd";
  String name2 = "flight_01_1";
  int char_length = name.length() + 6;
  char save_char[char_length];
  for (int i = 0; i < n_flights; i++)
  {
    saveval1 = 0;
    factor1 = 1;
    for (int j = 0; j < 4; j++)
    {
      saveval1 += (saved_flights[i][j] + save_flight_conversion_delta[j]) * factor1;
      factor1 *= save_flight_conversion_factors[j];
    }
    saveval2 = 0;
    factor2 = 1;
    for (int j = 4; j < n_savevals; j++)
    {
      saveval2 += (saved_flights[i][j] + save_flight_conversion_delta[j]) * factor2;
      factor2 *= save_flight_conversion_factors[j];
    }
    (name + "_0_" + String(i)).toCharArray(save_char, char_length);
    // Serial.println(save_char);
    prefs.putULong64(save_char, saveval1);
    (name + "_1_" + String(i)).toCharArray(save_char, char_length);
    // Serial.println(save_char);
    prefs.putUInt(save_char, saveval2);
  }
}
void load_flights(void)
{
  uint64_t loadval1;
  uint32_t loadval2;
  String name = "fd";
  String name2 = "flight_01_1";
  int char_length = name.length() + 6;
  char save_char[char_length];
  for (int i = 0; i < n_flights; i++)
  {
    (name + "_0_" + String(i)).toCharArray(save_char, char_length);
    // Serial.println(save_char);
    loadval1 = prefs.getULong64(save_char);
    for (int j = 0; j < 4; j++)
    {
      saved_flights[i][j] = loadval1 % save_flight_conversion_factors[j] - save_flight_conversion_delta[j];
      loadval1 = loadval1 / save_flight_conversion_factors[j];
    }
    (name + "_1_" + String(i)).toCharArray(save_char, char_length);
    // Serial.println(save_char);
    loadval2 = prefs.getUInt(save_char);
    for (int j = 4; j < n_savevals; j++)
    {
      saved_flights[i][j] = loadval2 % save_flight_conversion_factors[j] - save_flight_conversion_delta[j];
      loadval2 = loadval2 / save_flight_conversion_factors[j];
    }
  }
}
void save_flight(void)
{
  for (int i = n_flights - 1; i > 0; i--)
  {
    for (int j = 0; j < n_savevals; j++)
    {
      saved_flights[i][j] = saved_flights[i - 1][j];
    }
  }
  int j = -1;
  j++;
  saved_flights[0][j] = (int)(E_used * save_flight_factors[j] + 0.5);
  j++;
  saved_flights[0][j] = (int)(t_motor * save_flight_factors[j] + 0.5);
  j++;
  saved_flights[0][j] = (int)(t_DT * save_flight_factors[j] + 0.5);
  j++;
  saved_flights[0][j] = (int)(alt_motor * save_flight_factors[j] + 0.5);
  j++;
  saved_flights[0][j] = (int)(alt_max * save_flight_factors[j] + 0.5);
  j++;
  saved_flights[0][j] = (int)(alt_DT * save_flight_factors[j] + 0.5);
  prefs.begin(pref_name);
  store_flights();
  prefs.end();
}

void saveppm(void)
{
  uint32_t saveval;
  String name = "ppm0";
  int char_length = name.length() + 1;
  char save_char[char_length];
  for (int i = 0; i < n_servos_max; i++)
  {
    // Serial.println(save_char);
    saveval = 10000 * Servos[i].ppm_min + Servos[i].ppm_max;
    ("ppm" + String(i)).toCharArray(save_char, char_length);
    prefs.putUInt(save_char, saveval);
  }
}
void loadppm(void)
{
  uint32_t loadval;
  String name = "ppm0";
  int char_length = name.length() + 1;
  char save_char[char_length];
  for (int i = 0; i < n_servos_max; i++)
  {
    ("ppm" + String(i)).toCharArray(save_char, char_length);
    // Serial.println(save_char);
    loadval = prefs.getUInt(save_char, 10002000);
    Servos[i].ppm_max = loadval % 10000;
    Servos[i].ppm_min = loadval / 10000;
  }
}

void save_2d_array(int array[n_settings][max_steps], String name)
{
  uint64_t val_out;
  uint64_t factor;
  int char_length = name.length() + 5;
  int k = 0;
  for (int i = 0; i < n_settings; i++)
  {
    for (int j = 0; j < max_steps; j += 5)
    {
      char save_char[char_length];
      char numchar[4];
      sprintf(numchar, "_%02d", k);
      (name + String(numchar)).toCharArray(save_char, char_length);
      val_out = 0;
      factor = 1;
      for (int l = 0; l < 5; l++)
      {
        val_out += (uint64_t)(array[i][j + l]) * factor;
        factor *= global_factor_64;
      }
      // putuintout = prefs.putInt(save_char, array[i][j]);
      prefs.putULong64(save_char, val_out);
      // if (putuintout == 0){
      //   Serial.println(save_char);
      // }
      k++;
    }
  };
}

void save_2d_array(int array[n_settings][max_flt_phases], String name)
{
  uint32_t val_out;
  uint32_t factor;
  int char_length = name.length() + 5;
  char save_char[char_length];
  char numchar[4];
  for (int j = 0; j < max_flt_phases; j++)
  {
    val_out = 0;
    factor = 1;
    sprintf(numchar, "_%02d", j);
    (name + String(numchar)).toCharArray(save_char, char_length);
    for (int i = 0; i < n_settings; i++)
    {
      val_out += (uint32_t)(array[i][j]) * factor;
      factor *= global_factor_32;
    }
    prefs.putUInt(save_char, val_out);
  };
}
void load_2d_array(int *ptr, String name, int steps2)
{
  int char_length = name.length() + 5;
  char save_char[char_length];
  char numchar[4];
  int array[n_settings][steps2];
  int *ptr_int = (int *)array;
  if (steps2 == max_flt_phases)
  {
    uint32_t value_32 = 0;
    for (int j = 0; j < steps2; j++)
    {
      sprintf(numchar, "_%02d", j);
      (name + String(numchar)).toCharArray(save_char, char_length);
      value_32 = prefs.getUInt(save_char);
      for (int i = 0; i < n_settings; i++)
      {
        array[i][j] = (int)(value_32 % global_factor_32);
        value_32 /= global_factor_32;
      }
    }
  }
  else if (steps2 == max_steps)
  {
    uint64_t value_64 = 0;
    int k = 0;
    for (int i = 0; i < n_settings; i++)
    {
      for (int j = 0; j < max_steps; j += 5)
      {
        sprintf(numchar, "_%02d", k);
        (name + String(numchar)).toCharArray(save_char, char_length);
        value_64 = prefs.getULong64(save_char);
        for (int l = 0; l < 5; l++)
        {
          array[i][j + l] = (int)(value_64 % global_factor_64);
          value_64 /= global_factor_64;
        }
        k++;
      }
    }
  }
  for (int k = 0; k < n_settings * steps2; k++)
  {
    *(ptr + k) = *(ptr_int + k);
  }
}
void load_1d_array(String name, int *ptr, int n)
{
  int char_length = name.length() + 4;
  char save_char[char_length];
  for (int k = 0; k < n; k++)
  {
    (name + "_" + String(k)).toCharArray(save_char, char_length);
    // Serial.println(save_char);
    *(ptr + k) = prefs.getInt(save_char);
  }
}
void save_1d_array(String name, int *array_1d, int n)
{
  int char_length = name.length() + 4;
  char save_char[char_length];
  for (int k = 0; k < n; k++)
  {
    (name + "_" + String(k)).toCharArray(save_char, char_length);
    Serial.println(save_char);
    prefs.putInt(save_char, (short)array_1d[k]);
    counter++;
  }
}
void servo_save(int i)
{
  prefs.putUChar("ID_S" + char(i), Servos[i].nameid);
  save_1d_array("DT" + String(i), Servos[i].DT_pos, n_settings);
  save_1d_array("ini" + String(i), Servos[i].init_pos, n_settings);
  save_2d_array(Servos[i].pos, "po" + String(i));
}
void servo_load(int i)
{
  Servos[i].setname(prefs.getUChar("ID_S" + char(i)));
  load_1d_array("DT" + String(i), (int *)Servos[i].DT_pos, n_settings);
  load_1d_array("ini" + String(i), (int *)Servos[i].init_pos, n_settings);
  load_2d_array((int *)Servos[i].pos, "po" + String(i), max_steps);
}
void save_vals(void)
{
  prefs.begin(pref_name);
  prefs.clear();
  prefs.putInt("Set", cur_setting);
  prefs.putInt("DT", DT);
  prefs.putInt("J_g", int(J_g * 100));
  prefs.putInt("TOM", TOM);
  prefs.putInt("t_motor", t_motor_max);
  prefs.putInt("n_Servos", n_Servos);
  save_2d_array(n_steps, "n_steps");
  save_2d_array(t_steps, "t_steps");
  for (int i = 0; i < n_servos_max; i++)
  {
    servo_save(i);
  }
  saveppm();
  store_flights();
  prefs.end();
}

void load_vals(void)
{
  prefs.begin(pref_name, true);
  cur_setting = prefs.getInt("Set");
  DT = prefs.getInt("DT", 183);
  J_g = float(prefs.getInt("J_g", 300)) / 100;
  TOM = prefs.getInt("TOM", 550);
  t_motor_max = float(prefs.getInt("t_motor", 30000));
  n_Servos = prefs.getInt("n_Servos", 2);
  load_2d_array((int *)n_steps, "n_steps", max_flt_phases);
  load_2d_array((int *)t_steps, "t_steps", max_steps);

  for (int i = 0; i < n_servos_max; i++)
  {
    servo_load(i);
  }
  loadppm();
  load_flights();
  prefs.end();
}

unsigned long previousTime = 0;
const long timeoutTime = 2000;

float P0=0;
const int integrate_Pressure = 200;
float alt0 = 0;
float cur_alt = 0;
int i_alt = 0;
float alts[integrate_Pressure];

// float sum(float* array){
//   float total = 0;
//   for (int i=0; i<sizeof(array)/sizeof(float); i++){
//     total += array[i];
//   }
//   return total;
// }


float alt(void){
  i_alt+=1;
  i_alt = i_alt%integrate_Pressure;
  cur_alt -= alts[i_alt];
  alts[i_alt] = (bme.readAltitude(1013.25))/integrate_Pressure;
  cur_alt += alts[i_alt];
  alt_max = max(alt_max, cur_alt-alt0);
  return cur_alt;
}

void setup()
{
  system_start_time = millis();
  Serial.begin(115200);
  bme.begin(0x76);
  for (int i=0; i<integrate_Pressure; i++){
    P0 += bme.readPressure();
    alt0 += bme.readAltitude(1013.25);
    delay(1);
  }
  P0 /= integrate_Pressure;
  alt0 /= integrate_Pressure;
  Serial.println("");
  Serial.print("Pressure at start: ");
  Serial.print(P0);
  Serial.println(" Pa");
  Serial.print("Altitude at start: ");
  Serial.print(alt0);
  Serial.println(" m");
  display.init();
  display.display();
  load_vals();
  F1class = F1classes[class_int];
  F1X = "F1" + String(F1class);
  int i = -1;
  switch (F1class)
  {
  case 'Q':
    i = -1;
    i++;
    flight_phase_sel[i] = 0; // Climb
    i++;
    flight_phase_sel[i] = 1; // Glide
    flight_phases = i + 1;
    Servos[0].name = "Motor";
    i = -1;
    i++;
    SETUP_sel[i] = 0; // Motor
    i++;
    SETUP_sel[i] = 3; // Flight Phases
    i++;
    SETUP_sel[i] = 1; // Basic Servo Setup
    i++;
    SETUP_sel[i] = 2; // Advanced Servo Setup
    i++;
    SETUP_sel[i] = 8; // Flight Data
    i++;
    SETUP_sel[i] = 4; // Setting Selection
    SETUP_steps = i + 1;
    break;
  case 'A':
    Servos[0].name = "Hook";
    i = -1;
    i++;
    flight_phase_sel[i] = 2; // Tow
    i++;
    flight_phase_sel[i] = 3; // Circle
    i++;
    flight_phase_sel[i] = 4; // Release
    i++;
    flight_phase_sel[i] = 1; // Glide
    flight_phases = i + 1;
    i = -1;
    i++;
    SETUP_sel[i] = 3; // Flight Phases
    i++;
    SETUP_sel[i] = 1; // Basic Servo Setup
    i++;
    SETUP_sel[i] = 2; // Advanced Servo Setup
    i++;
    SETUP_sel[i] = 7; // Hook Setup
    i++;
    SETUP_sel[i] = 8; // Flight Data
    i++;
    SETUP_sel[i] = 4; // Setting Selection
    SETUP_steps = i + 1;
    break;
  }
  for (int i = 0; i <= n_Servos; i++)
  {
    Servos[i].pin = Servo_pins[i];
    Servos[i].attach();
    Servos[i].DT(cur_setting);
  }
  for (int i=0; i<n_flights; i++){
    Serial.print(-i);
    Serial.print(" alt_motor: ");
    Serial.print(saved_flights[i][3]);
    Serial.print(" alt_max: ");
    Serial.print(saved_flights[i][4]);
    Serial.print(" alt_DT ");
    Serial.println(saved_flights[i][5]);
  }
  if (AP)
  {
    ssid = "FFTIMER";
    password = "123456789";
  }
  else
  {
    // ssid = "DieAchtenTagsAdventisten";
    // password = "JesusKommtSeiBereit.#42";
    ssid = "DieNeuntenTagsAdventisten";
    password = "JesusKommtSeiBereit.#42";
    // ssid     = "ESP32-Access-Point";
    // password = "123456789";
    // ssid = "fritz!box 14901";
    // password = "3684213675568643";
    // ssid = "FRITZ!Box 7412";
    // password = "85762134669694202712";
  }
  // // Define INPUTS
  pinMode(RDT_pin, INPUT_PULLUP);
  E_max = J_g * TOM;
  phase_assign();
  timer_status = "init";
}

void loop()
{
  delay(1);
  statuscheck();
  Button_1.check();
  Button_2.check();
  Button_Step();
  RDT.check();
  alt();
  // E_max = J_g[cur_setting] * TOM;
  //

  STATUS_LED.check();
  SIGNAL_LED.check();
  // display.setTextAlignment(TEXT_ALIGN_LEFT);
  if (!digitalRead(RDT_pin) && timer_status != "DTed")
  {
    timer_status = "DT";
  }
  if (timer_status == "DT")
  {
    display_status = 3;
    for (int i = 0; i <= n_Servos; i++)
    {
      Servos[i].DT(cur_setting);
    }
    alt_DT = alt() - alt0;
    timer_status = "DTed";
    t_DT = flt_time;
    if (flt_time > 20000)
    {
      save_flight();
    }
    flt_time = 0;
    WiFi_end();
  }
  else
  {
    if (timer_status == "flight")
    {
      display_status = 2;
      switch (F1class)
      {
      case 'Q':
        if ((flt_time >= t_motor_max || E_used >= E_max) && cur_flight_phase == 0)
        {
          Serial.println("limit");
          alt_motor = alt() - alt0;
          Serial.println(flt_time);
          Serial.println(t_motor_max);
          Serial.println(E_used);
          Serial.println(E_max);
          t_motor = flt_time;
          cur_flight_phase = 1;
          step_in_flight_phase = n_steps[cur_setting][0] - 1;
          Servos[0].off();
          t_flight_phase_start = millis();
        }
        else if (flt_time < t_motor_max && E_used < E_max)
        {
          t_motor = flt_time;
        }
        break;
      case 'A':
        break;
      }
      DTCheck();
      if (step_in_flight_phase < used_steps[cur_setting])
      {
        if ((int)(millis() - t_flight_phase_start) >= t_abs[cur_setting][step_in_flight_phase + 1] * 10 && cur_flight_phase == phase_sel[cur_setting][step_in_flight_phase + 1])
        {
          step_in_flight_phase++;
        }
      }
      for (int i = 0; i <= n_Servos; i++)
      {
        Servos[i].gotopos(cur_setting, step_in_flight_phase);
      }

      if (Button_1.long_release || Button_2.long_release)
      {
        if (flt_time > 60000)
        {
          timer_status = "init";
          t_DT = flt_time;
          save_flight();
        }
        else
        {
          timer_status = "prepare";
        }
      }
      if (flt_time >= 60000 * signal_blink)
      {
        if ((flt_time - 60000 * signal_blink) % (t_blink + t_pause) < t_blink)
        {
          SIGNAL_LED.blink(6);
        }
      }
      if (flt_time > (60000 + t_blink + t_pause) * signal_blink - t_pause)
      {
        signal_blink += 1;
      }
    }
    else if (timer_status == "ready")
    {
      display_status = 1;
      // ESC_signal.write(0);
      Servos[0].off();
      for (int i = 0; i <= n_Servos; i++)
      {
        Servos[i].init(cur_setting);
      }
      if (!WiFi_status)
      {
        STATUS_LED.off();
      }
      else
      {
        WiFi_end();
      }
      // cleardisp(0,0,128,20);
      // display.drawString(0,0, "Ready for take-off");
      SIGNAL_LED.off();
      if (Button_1.long_release)
      {
        timer_status = "prog";
      }
      else if (Button_2.status && !Button_1.status)
      {
        timer_status = "start";
      }
    }
    else if (timer_status == "prog" || timer_status == "setup")
    {
      if (new_status)
      {
        display_status = 5;
      }

      // ESC_signal.write(0);
      SIGNAL_LED.off();
      if (WiFi_status)
      {
        STATUS_LED.on();
        WiFiClient client = server.available(); // Listen for incoming clients

        if (client)
        { // If a new client connects,
          system_start_time = millis();
          previousTime = system_start_time;
          // Serial.println("New Client.");          // print a message out in the serial port
          String currentLine = ""; // make a String to hold incoming data from the client

          while (client.connected() && system_start_time - previousTime <= timeoutTime)
          { // loop while the client's connected

            system_start_time = millis();
            if (client.available())
            {                         // if there's bytes to read from the client,
              char c = client.read(); // read a byte, then
              Serial.write(c);        // print it out the serial monitor
              header += c;
              get_line = header.substring(header.indexOf("GET /"), header.indexOf("HTTP"));
              // header = header.substring(0,header.indexOf("Referer:"));
              // Serial.println(header);
              if (c == '\n')
              { // if the byte is a newline character
                // if the current line is blank, you got two newline characters in a row.
                // that's the end of the client HTTP request, so send a response:
                if (currentLine.length() == 0)
                {
                  // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
                  // and a content-type so the client knows what's coming, then a blank line:
                  client.println("HTTP/1.1 200 OK");
                  client.println("Content-type:text/html");
                  client.println("Connection: close");
                  client.println();

                  // turns the GPIOs on and off
                  if (header.substring(header.indexOf("User-Agent"), header.indexOf("Accept")) != User_Agent)
                  {
                    User_Agent = header.substring(header.indexOf("User-Agent"), header.indexOf("Accept"));
                  }
                  else if (header.indexOf("GET /enter_setup") >= 0)
                  {
                    timer_status = "setup";
                  }
                  else if (header.indexOf("GET /exit_setup") >= 0)
                  {
                    timer_status = "prog";
                  }
                  else if (header.indexOf("GET /save_exit") >= 0)
                  {
                    timer_status = "save";
                  }
                  else if (header.indexOf("GET /cancel") >= 0)
                  {
                    timer_status = "cancel";
                  }
                  else if (header.indexOf("GET /do_copy") >= 0)
                  {
                    timer_status = "copy";
                    // } else if (header.indexOf("GET /hibernate") >= 0) {
                    //   timer_status = "hibernation";
                  }
                  else if (get_line.indexOf("/val_") >= 0)
                  {
                    if (get_line.indexOf("/val_p/") >= 0)
                    {
                      delta_sgn = 1;
                    }
                    else if (get_line.indexOf("/val_m/") >= 0)
                    {
                      delta_sgn = -1;
                    }
                    delta_val = get_line.substring(get_line.indexOf("/val_") + 7).toFloat() * delta_sgn;
                    if (header.indexOf("GET /TOM/") >= 0)
                    {
                      lim(&TOM, delta_val, 0, TOM_max);
                    }
                    else if (header.indexOf("GET /DT/") >= 0)
                    {
                      lim(&DT, delta_val, 0);
                    }
                    else if (header.indexOf("GET /sv_su/") >= 0)
                    {
                      jump(&SETUP_step, delta_val, SETUP_steps);
                    }
                    else if (header.indexOf("GET /step/") >= 0)
                    {
                      jump(&step, delta_val, -1, used_steps[cur_setting]);
                    }
                    else if (header.indexOf("GET /servo_sel/") >= 0)
                    {
                      jump(&servo_sel, delta_val, 1, n_Servos);
                    }
                    else if (header.indexOf("GET /J_g/") >= 0)
                    {
                      // lim(&J_g[cur_setting], delta_val, 0, J_g_max);
                      lim(&J_g, delta_val, 0, J_g_max);
                    }
                    else if (header.indexOf("GET /t_motor/") >= 0)
                    {
                      // lim(&t_motor_max[cur_setting], delta_val, 0, t_motor_max_max*1000);
                      lim(&t_motor_max, delta_val * 1000, 0, t_motor_max_max * 1000);
                    }
                    else if (header.indexOf("GET /n_Servos/") >= 0)
                    {
                      lim(&n_Servos, delta_val, 1, n_servos_max);
                    }
                    else if (header.indexOf("GET /ppm_min/") >= 0)
                    {
                      lim(&Servos[servo_sel].ppm_min, delta_val, 0, Servos[servo_sel].ppm_max - 500);
                      Servos[servo_sel].reattach();
                      Servos[servo_sel].write(0);
                    }
                    else if (header.indexOf("GET /ppm_max/") >= 0)
                    {
                      lim(&Servos[servo_sel].ppm_max, delta_val, Servos[servo_sel].ppm_min + 500, 3000);
                      Servos[servo_sel].reattach();
                      Servos[servo_sel].write(Servos[servo_sel].Servo_steps_max - Servos[servo_sel].Servo_steps_min);
                    }
                    else if (header.indexOf("GET /t_step/") >= 0)
                    {
                      lim(&t_steps[cur_setting][step - 1], delta_val * 100, 0, (int)(global_factor_64)-1);
                    }
                    else if (header.indexOf("GET /n_phases/") >= 0)
                    {
                      lim(&flight_phases, delta_val, 1, n_settings);
                    }
                    else if (header.indexOf("GET /copy/") >= 0)
                    {
                      jump(&copy_ID, delta_val, n_settings);
                    }
                    else if (header.indexOf("GET /setting/") >= 0)
                    {
                      jump(&cur_setting, delta_val, n_settings);
                      phase_assign();
                      copy_ID = cur_setting;
                    }
                    else if (header.indexOf("GET /Servo/") >= 0)
                    {
                      int startindex = get_line.indexOf("GET /Servo/") + 11;
                      int i = get_line.substring(startindex, startindex + 1).toInt();
                      int endindex = get_line.indexOf("/val_");
                      String sel_str = get_line.substring(startindex + 2, endindex);
                      // Serial.println("Servo Index I"+String(i) +"I");
                      String headline = "GET /Servo/" + String(i) + "/";
                      Serial.println(headline);
                      Serial.println(sel_str);
                      if (sel_str == "DT")
                      {
                        lim(&Servos[i].DT_pos[cur_setting], delta_val * 10, 0, Servos[i].Servo_steps_max - Servos[i].Servo_steps_min);
                      }
                      else if (sel_str == "init")
                      {
                        lim(&Servos[i].init_pos[cur_setting], delta_val * 10, 0, Servos[i].Servo_steps_max - Servos[i].Servo_steps_min);
                      }
                      else if (sel_str == "name")
                      {
                        jump(&Servos[i], delta_val, n_servonames);
                      }
                      else
                      {
                        // int FP = sel_str.substring(0).toInt();
                        int pos = sel_str.toInt();
                        Serial.println(pos);
                        lim(&Servos[i].pos[cur_setting][pos], delta_val * 10, 0, Servos[i].Servo_steps_max - Servos[i].Servo_steps_min);
                      }
                    }
                    else if (header.indexOf("GET /FP_steps/") >= 0)
                    {
                      int startindex = get_line.indexOf("GET /FP_steps/") + 14;
                      int i = get_line.substring(startindex, startindex + 1).toInt();
                      lim(&n_steps[cur_setting][i], delta_val, 1, min(n_steps[cur_setting][i] + rem_steps, (int)(global_factor_32)-1));
                      // lim(&rem_steps,-delta_val,0,max_steps);
                      // lim(&used_steps[cur_setting],delta_val,0,max_steps);
                      phase_assign();
                    }
                  }
                  else if (header.indexOf("GET /DT/") >= 0)
                  {
                    DT = header.substring(header.indexOf("GET /DT") + 8, header.indexOf("HTTP")).toInt();
                  }
                  else if (header.indexOf("GET /exit_programming") >= 0)
                  {
                    WiFi_end();
                  }
                  // E_max = J_g[cur_setting] * TOM;
                  E_max = J_g * TOM;
                  rem_steps = max_steps - used_steps[cur_setting];
                  // Display the HTML web page
                  client.println("<!DOCTYPE html><html>");
                  client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
                  client.println("<link rel=\"icon\" href=\"data:,\">");
                  // CSS to style the on/off buttons
                  // Feel free to change the background-color and font-size attributes to fit your preferences
                  // client.println("<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}");
                  // client.println(".button { background-color: #4CAF50; border: none; color: white; padding: 16px 40px;");
                  // client.println("text-decoration: none; font-size: 20px; margin: 2px; cursor: pointer;}");
                  // client.println(".button2 {background-color: #ff7f50;}</style></head>");
                  client.println("<style>");
                  client.println(".button {padding: 6px 12px; border-radius: 8px;}");
                  client.println(".pmbutton {height: 40px; width: 40px; border-radius: 50%;}");
                  client.println("p {line-height: 0%;}");
                  client.println("table, th, td {\n"
                                 "border: 1px solid black;\n"
                                 "border-collapse: collapse;\n"
                                 "}");
                  client.println("</style>");
                  client.println("</head>");
                  client.println("<p>");
                  client.println("Setting: ");
                  client.print(Settings[cur_setting]);
                  client.println("</p>");
                  client.println("<hr>");
                  if (timer_status == "prog")
                  {
                    copy_ID = cur_setting;
                    client.println("<p>");
                    client.println("<a href=\"/enter_setup\"><button class=\"button\">ENTER SETUP</button></a>");
                    client.println("<a href=\"/save_exit\"><button class=\"button\">SAVE & EXIT</button></a>");
                    client.println(cancel_button);
                    client.println(reload_button);
                    // client.println("<a href=\"/hibernate\"><button class=\"button\">sleep</button></a>");
                    // client.println("</p>");
                    // client.println("<p>Motor Energy=" + String(E_max) +"J</p>");
                    // client.println("<p>");
                    client.println("<p>");
                    client.println(dirbutton('l', "step"));
                    switch (step)
                    {
                    case -1:
                      client.println("DT");
                      Servo_step = "DT";
                      break;
                    case 0:
                      client.println("INIT");
                      Servo_step = "init";
                      break;
                    default:
                      client.println(String(step));
                      Servo_step = String(step - 1);
                      break;
                    }
                    client.println(dirbutton('r', "step"));
                    if (step > 0)
                    {
                      client.println(String(" (") + flight_phase_names[phase_sel[cur_setting][step - 1]] + String(")"));
                    }
                    client.println("</p>");
                    switch (step)
                    {
                    case -1:
                      client.println("<p4.4>");
                      client.println(disp_cur_val(DT, "DT", "s"));
                      client.println(pm_buttons(1, "DT"));
                      client.println(pm_buttons(0, "DT"));
                      client.println("</p>");
                      client.println("<p>");
                      for (auto var : dt_vals)
                      {
                        client.println("<a href=\"/DT/" + String(60 * var + DT_offset) + "\"><button class=\"button\">" + String(60 * var + DT_offset) + "</button></a>");
                      }
                      client.println("</p>");
                      // client.println("Servo ("+String(i+1) + "): "); // Servos[i].name + " ("+String(i+1) + ")");

                      break;
                    case 0:
                      break;
                    default:
                      phase_assign();
                      client.println("<p>");
                      client.println(disp_cur_val(((float)(t_steps[cur_setting][step - 1])) / 100, "delta", "s", 2));
                      client.print("(");
                      client.print(disp_cur_val(((float)(t_abs[cur_setting][step - 1])) / 100, "absolut", "s", 2));
                      client.println(")");
                      client.println("</p>");
                      client.println("<p>");
                      client.println(pm_buttons(0, "t_step"));
                      client.println(pm_buttons(-1, "t_step"));
                      client.println(pm_buttons(-2, "t_step"));
                      client.println("</p>");

                      break;
                    }
                    for (int i = 0; i <= n_Servos; i++)
                    {

                      switch (step)
                      {
                      case -1:
                        Servos[i].DT(cur_setting);
                        break;
                      case 0:
                        Servos[i].init(cur_setting);
                        break;
                      default:
                        Servos[i].gotopos(cur_setting, step - 1);
                        break;
                      }
                    }
                    print_servo_pos = true;
                    // client.println("<p><a href=\"/exit_programming\"><button class=\"button\">Save and Exit</button></a></p>");
                  }
                  else if (timer_status == "setup")
                  {
                    if (SETUP_sel[SETUP_step] != 4)
                    {
                      copy_ID = cur_setting;
                    }
                    step = -1;
                    client.println("<p>");
                    client.println("<a href=\"/exit_setup\"><button class=\"button\">LEAVE SETUP</button></a>");
                    client.println(reload_button);
                    client.println("</p>");
                    client.println("<p>");
                    client.println(dirbutton('l', "sv_su"));
                    client.println(SETUP_menus[SETUP_sel[SETUP_step]]);
                    client.println(dirbutton('r', "sv_su"));
                    client.println("</p>");
                    client.println("<hr>");
                    switch (SETUP_sel[SETUP_step])
                    {
                    case 0:
                      client.println("<p>Motor Energy = " + String(E_max, 1) + " J</p>");
                      client.println("<hr>");
                      client.println("<p>");
                      client.println(disp_cur_val(TOM, "TOM", "g"));
                      client.println(pm_buttons(1, "TOM"));
                      client.println(pm_buttons(0, "TOM"));
                      client.println("</p>");
                      client.println("<hr>");
                      client.println("<p>");
                      // client.println(disp_cur_val(J_g[cur_setting], "J_g", "J/g"));
                      client.println(disp_cur_val(J_g, "J_g", "J/g"));
                      client.println(pm_buttons(0, "J_g"));
                      client.println(pm_buttons(-1, "J_g"));
                      client.println("</p>");
                      client.println("<hr>");
                      client.println("<p>");
                      // client.println(disp_cur_val(t_motor_max[cur_setting], "t_motor_max", "s"));
                      client.println(disp_cur_val(((float)(t_motor_max)) / 1000, "t_motor_max", "s"));
                      client.println(pm_buttons(0, "t_motor"));
                      client.println(pm_buttons(-1, "t_motor"));
                      client.println("</p>");
                      // client.println(ESCpos(0,"max"));
                      break;
                    case 1:
                      client.println("<p>");
                      client.println("No of Servos");
                      // client.println(disp_cur_val(n_Servos, "No. Servos", ""));
                      client.println("<a href=\"/n_Servos/val_m/1\"><button class=\"pmbutton\">&#151</button></a>");
                      client.println(String(n_Servos));
                      client.println("<a href=\"/n_Servos/val_p/1\"><button class=\"pmbutton\">+</button></a>");
                      // client.println(pm_buttons(0, "n_Servos"));
                      client.println("</p>");
                      client.println("<p>");
                      client.println("Select Servo Names");
                      client.println("</p>");
                      break;
                    case 2: // Advanced Servo Setup
                      client.println("<p>");
                      client.println("Select Servo");
                      // client.println(disp_cur_val(n_Servos, "No. Servos", ""));
                      client.println("<a href=\"/servo_sel/val_m/1\"><button class=\"pmbutton\">&#151</button></a>");
                      client.println(String(servo_sel));
                      client.println("<a href=\"/servo_sel/val_p/1\"><button class=\"pmbutton\">+</button></a>");
                      // client.println(pm_buttons(0, "n_Servos"));
                      client.println("</p>");
                      client.println("Servo " + String(servo_sel) + " (" + Servos[servo_sel].name + ") selected");
                      client.println("<hr>");
                      client.println("<p>");
                      client.println("Minimum PPM Value: " + String(Servos[servo_sel].ppm_min));
                      client.println("</p>");
                      client.println("<p>");
                      for (int j = 2; j >= 0; j--)
                      {
                        client.println(pm_buttons(j, "ppm_min"));
                      }
                      client.println("</p>");
                      client.println("<hr>");
                      client.println("<p>");
                      client.println("Maximum PPM Value: " + String(Servos[servo_sel].ppm_max));
                      client.println("</p>");
                      client.println("<p>");
                      for (int j = 2; j >= 0; j--)
                      {
                        client.println(pm_buttons(j, "ppm_max"));
                      }
                      client.println("</p>");
                      client.println("<hr>");
                      break;
                    case 3:
                      client.println("<p>");
                      client.println("Flight Phases steps. (Remaining: " + String(rem_steps) + ")");
                      // client.println(disp_cur_val(flight_phases, "No. Flight Phases", ""));
                      // client.println(pm_buttons(0, "n_phases"));
                      client.println("</p>");
                      for (int i = 0; i < flight_phases; i++)
                      {
                        client.println("<p>");
                        client.println(String(flight_phase_names[flight_phase_sel[i]]) + ": ");
                        // client.print(": ");

                        client.println("<a href=\"/FP_steps/" + String(i) + "/val_m/1\"><button class=\"pmbutton\">&#151</button></a>");
                        client.println(String(n_steps[cur_setting][i]));
                        client.println("<a href=\"/FP_steps/" + String(i) + "/val_p/1\"><button class=\"pmbutton\">+</button></a>");
                        client.println("</p>");
                      }
                      break;
                    case 4:
                      client.println("<p>");
                      // client.println(disp_cur_val(flight_phases, "No. Flight Phases", ""));
                      // client.println(pm_buttons(0, "n_phases"));
                      // client.println("</p>");
                      client.println("<p>");
                      client.println("Choose the active setting");
                      client.println("</p>");
                      client.println("<p>");
                      // client.println(disp_cur_val(n_Servos, "No. Servos", ""));
                      client.println(dirbutton('l', "setting"));
                      client.println(Settings[cur_setting]);
                      client.println(dirbutton('r', "setting"));
                      // client.println(pm_buttons(0, "n_Servos"));
                      client.println("</p>");
                      client.println("<hr>");
                      client.println("<hr>");
                      client.println("<p>");
                      client.println("Choose the original setting");
                      client.println("</p>");
                      client.println("<p>");
                      // client.println(disp_cur_val(n_Servos, "No. Servos", ""));
                      client.println(dirbutton('l', "copy"));
                      client.println(Settings[copy_ID]);
                      client.println(dirbutton('r', "copy"));
                      // client.println(pm_buttons(0, "n_Servos"));
                      client.println("</p>");
                      if (copy_ID != cur_setting)
                      {
                        client.println("<p>");
                        client.println("<a href=\"/do_copy\"><button class=\"button\">Copy ALL values from " + String(Settings[copy_ID]) + " to " + String(Settings[cur_setting]) + "</button></a>");
                        client.println("</p>");
                      }
                      break;
                    case 5:
                      Servo_step = "DT";
                      print_servo_pos = true;
                      break;
                    case 6:
                      Servo_step = "init";
                      print_servo_pos = true;
                      break;
                    case 8:
                      client.println("<table style=\"width:100%\">\n<tr>");
                      client.println("<th>Flight</th>");
                      for (int j = 0; j < n_savevals; j++)
                      {

                        client.print("<th>");
                        client.print(save_flight_names[j]);
                        client.print(" [");
                        client.print(save_flight_units[j]);
                        client.print("]");
                        client.println("</th>");
                      }
                      client.println("</tr>");
                      for (int i = 0; i < n_flights; i++)
                      {
                        client.println("<tr>");
                        client.print("<th>");
                        client.print(-i);
                        client.println("</th>");

                        for (int j = 0; j < n_savevals; j++)
                        {
                          client.print("<th>");
                          if (j != 2)
                          {
                            client.print(String(saved_flights[i][j] / save_flight_factors[j] / save_flight_displayfactors[j], save_flight_valid_numbers[j]));
                          }
                          else
                          {
                            client.print(mstomssds(saved_flights[i][j] * 100));
                          }
                          client.println("</th>");
                        }
                        client.println("</tr>");
                      }
                      client.println("</table>");

                      break;
                    default:
                      break;
                    }
                    for (int i = 1; i <= n_Servos; i++)
                    {
                      switch (SETUP_sel[SETUP_step])
                      {
                      case 1:
                        client.println("<p>");
                        client.println("Servo (" + String(i) + "): "); // Servos[i].name + " ("+String(i+1) + ")");
                        client.println(dirbutton('l', "Servo/" + String(i) + "/name"));
                        client.println(Servos[i].name);
                        client.println(dirbutton('r', "Servo/" + String(i) + "/name"));
                        client.println("</p>");
                        // client.println(pm_buttons(0, "Servo/"+String(i)+"/name"));
                        break;
                      case 2:
                        break;

                      case 5:
                        Servos[i].DT(cur_setting);
                        break;
                      case 6:
                        Servos[i].init(cur_setting);
                        break;
                      default:
                        break;
                      }
                      // if (SETUP_step >SETUP_steps-Servo_setup_steps-1){
                      //   // client.println(disp_cur_val(cur_Servo_pos[i], Servos[i].name + " ("+String(i+1) + ") "+SETUP_menus[SETUP_step]+" pos.", ""));
                      //   // client.println(pm_buttons(1, "Servo/"+String(i)+"/"+SETUP_menus[SETUP_step]));
                      //   // client.println(pm_buttons(0, "Servo/"+String(i)+"/"+SETUP_menus[SETUP_step]));
                      //   // Servo_step = SETUP_menus[SETUP_step];
                      //   print_servo_pos = true;
                      // }
                    }
                  }
                  else if (timer_status == "copy")
                  {
                    timer_status = "setup";
                    for (int j = 0; j < max_steps; j++)
                    {
                      for (int i = 0; i <= n_Servos; i++)
                      {

                        Servos[i].pos[cur_setting][j] = Servos[i].pos[copy_ID][j];
                        if (j == 0)
                        {
                          Servos[i].DT_pos[cur_setting] = Servos[i].DT_pos[copy_ID];
                          Servos[i].init_pos[cur_setting] = Servos[i].init_pos[copy_ID];
                        }
                      }
                      t_steps[cur_setting][j] = t_steps[copy_ID][j];
                    }
                    for (int j = 0; j < flight_phases; j++)
                    {
                      n_steps[cur_setting][j] = n_steps[copy_ID][j];
                    }
                    // J_g[cur_setting] = J_g[copy_ID];
                    // t_motor_max[cur_setting] = t_motor_max[copy_ID];
                    phase_assign();
                    client.println("<p>");
                    client.println("All values copied from " + String(Settings[copy_ID]) + " to " + String(Settings[cur_setting]));
                    client.println("</p>");
                    copy_ID = cur_setting;
                    client.println("<p>");
                    client.println(reload_button);
                    client.println("</p>");
                  }
                  else
                  {
                    client.println("<p>");
                    client.println(reload_button);
                    client.println("</p>");
                  }

                  if (print_servo_pos)
                  {
                    // i = 0;
                    // while (i<n_Servos){
                    client.println(Servopos(Servos, Servo_step));
                    //   i++;
                    // }
                    print_servo_pos = false;
                  }
                  client.println("<hr>");
                  client.println("<p>");
                  client.println("<span style=\"font-weight:bold;font-size:24px;\">FF Timer </span>");
                  client.println("Version " + Version_String);
                  client.println("</p>");
                  client.println("</body></html>");

                  // The HTTP response ends with another blank line
                  client.println();
                  // Break out of the while loop
                  break;
                }
                else
                { // if you got a newline, then clear currentLine
                  currentLine = "";
                }
              }
              else if (c != '\r')
              {                   // if you got anything else but a carriage return character,
                currentLine += c; // add it to the end of the currentLine
              }
            }
          }
          // Clear the header variable
          header = "";
          // Close the connection
          client.stop();
          // Serial.println("Client disconnected.");
          // Serial.println("");
        }
      }
      else
      {
        WiFi_start();
      }
    }
    else if (timer_status == "start")
    {
      flt_time = 0;
      if (Button_2.long_release)
      {
        alt0 = alt();
        alt_max = 0;
        timer_status = "flight";
        cur_flight_phase = 0;
        step_in_flight_phase = -1;
        t_flight_phase_start = millis();
        t_start = millis();
        t_motor = 0;
        E_used = 0;
        signal_blink = 1;
        Servos[0].FT(cur_setting);
      }
      else if (Button_2.long_push)
      {
        STATUS_LED.blink(10);
        if (Button_1.status)
        {
          timer_status = "ready";
        }
      }
      else if (Button_2.short_push)
      {
        STATUS_LED.blink(3);
      }
      else
      {
        timer_status = "ready";
      }
    }
    else if (timer_status == "DTed")
    {
      display_status = 9;
      if (!WiFi_status)
      {
        SIGNAL_LED.off();
      }
      SIGNAL_LED.blink(0.5);
      if (Button_1.short_release || Button_2.short_release)
      {
        timer_status = "landed";
      }
    }
    else if (timer_status == "landed")
    {
      display_status = 4;
      if (Button_1.long_release || Button_2.long_release)
      {
        timer_status = "init";
        display_status = 0;
      }
    }
    else if (timer_status == "init")
    {
      Servos[0].off();
      for (int i = 1; i <= n_Servos; i++)
      {
        Servos[i].DT(cur_setting);
      }
      display_status = 0;

      // if (startup) {
      //   displine(0, "WELCOME!",'c', 16);
      //   displine(2, owner, 'c');
      // }

      if (Button_1.short_release || Button_2.short_release)
      {
        timer_status = "prepare";
      }
      else if (Button_2.long_push)
      {
        timer_status = "start";
      }
      else if (Button_1.long_release)
      {
        timer_status = "prog";
      }
    }
    else if (timer_status == "prepare")
    {
      Servos[0].off();
      if (millis() - t_status_start > 1000)
      {
        for (int i = 1; i <= n_Servos; i++)
        {
          Servos[i].init(cur_setting);
        }
        display_status = 1;
      }

      if (Button_1.short_release || Button_2.short_release)
      {
        timer_status = "ready";
      }
      else if (Button_2.long_push)
      {
        timer_status = "start";
      }
      else if (Button_1.long_release)
      {
        timer_status = "prog";
      }
    }
    // else if (timer_status == "init"){

    // }
    else if (timer_status == "hibernation")
    {
      // display.init();

      ESP.deepSleep(2000);
      timer_status = "prog";
    }
    else if (timer_status == "save")
    {
      save_vals();
      timer_status = "ready";
    }
    else if (timer_status == "cancel")
    {
      ESP.restart();
    }
  }
  for (int i = 0; i <= n_Servos; i++)
  {
    Servos[i].move();
  }
  switch (display_status)
  {
  case 0: // Startup
    if (startup)
    {
      if (millis() > 3000)
      {
        displine(0, "FF Timer", 'c', 16, true);
        displine(0, "V" + Version_String, 'r', 10);
        displine(1, F1X, 'r', 10);
      }
      else
      {

        displine(0, "WELCOME!", 'c', 16);
        displine(2, owner, 'c');
      }
    }
    else
    {
      displine(1, "Push any key to get ready");
    }
    break;
  case 1: // Ready
    displine(0, Settings[cur_setting], 'l', 10, true);
    DT_disp('r', 16);
    displine(1, "SETUP", 'l', 16, true);
    displine(1, "START", 'r', 16, false);
    break;
  case 2: // Flight
    displine(0, flight_phase_names[flight_phase_sel[cur_flight_phase]], 'r');
    displine(0, String(step_in_flight_phase), 'l');
    displine(2, String(cur_alt));
    break;
  case 3: // DT
    break;
  case 4: // Postflight
    jump(&display_page, button_step, n_savevals);
    if (display_page != 2)
    {
      displine(0,
               String(save_flight_names[display_page]) + ": " +
                   String((float)(saved_flights[0][display_page]) / save_flight_factors[display_page] / save_flight_displayfactors[display_page], save_flight_valid_numbers[display_page]) +
                   String(save_flight_units[display_page]),
               'c', 16, true);
    }
    else
    {
      displine(0, "DT: " + mstomssds(saved_flights[0][display_page] * 100), 'c', 16, true);
    }
    break;
  case 5: // SETUP
    if (Button_1.long_release)
    {
      timer_status = "save";
    }
    else
    {
      cleardisp();
      jump(&setup_menu, button_step, n_setup_menus);
      switch (setup_menu)
      {
      case 2:
        if (Button_2.long_release)
        {
          display_status = 8;
        }
        else
        {
          displine(0, Settings[cur_setting], 'l', 10, true);
          DT_disp();
          displine(1, "EXIT", 'l', 16, true);
          displine(1, "<-WIFI->", 'r', 16);
        }
        break;
      case 0:
        if (Button_2.long_release)
        {
          display_status = 6;
        }
        else
        {
          displine(0, Settings[cur_setting], 'l', 10, true);
          DT_disp();
          displine(1, "EXIT", 'l', 16, true);
          displine(1, "<-DT->", 'r', 16);
        }
        break;
      case 1:
      case 3:
        if (Button_2.long_release)
        {
          display_status = 7;
        }
        else
        {
          displine(0, Settings[cur_setting], 'l', 10, true);
          DT_disp();
          displine(1, "EXIT", 'l', 16, true);
          displine(1, "<-SETTING->", 'r', 16);
        }
        break;
      }
    }
    break;
  case 6: // DT Selection
    if (Button_1.long_release || Button_2.long_release)
    {
      display_status = 5;
      // User_Agent = "";
    }
    else
    {
      lim(&DT, button_step * 30, 3, 9999);
      // displine(0,Settings[cur_setting],'l',10, true);
      // DT_disp();
      cleardisp();
      DT_disp('c', 24);
      displine(0, "-", 'l', 24);
      displine(0, "+", 'r', 24);
    }

    break;
  case 7: // SEtting Selection
    if (Button_1.long_release || Button_2.long_release)
    {
      display_status = 5;
      // User_Agent = "";
    }
    else
    {
      jump(&cur_setting, button_step, n_settings);
      cleardisp();
      displine(0, Settings[cur_setting], 'c', 24);
      displine(0, "-", 'l', 24);
      displine(0, "+", 'r', 24);
    }
    break;
  case 8: // WIFI Information
    if (Button_1.long_release)
    {
      display_status = 5;
    }
    else if (Button_2.long_release)
    {
      display_status = 5;
    }
    else
    {
      jump(&wifi_menu, button_step, wifi_menus);
      cleardisp();
      switch (wifi_menu)
      {
      case 0:
        displine(0, "IP address: ", 'l', 16);
        displine(1, IP.toString(), 'l', 16);
        break;
      case 1:
        displine(0, String(ssid));
        displine(1, String(password));
        displine(2, IP.toString());
        break;
      case 2:
        drawqrcode();
        break;
      }
    }
    break;
  case 9: //DTed
    displine(0,"DT",'c',24);
    break; 
  }
  display.display();
}
