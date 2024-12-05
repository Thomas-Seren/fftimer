#ifndef Servo_p_h
#define Servo_p_h

#include <Arduino.h>
#include <Servo.h>


const int n_settings = 6;
const int max_steps = 25;

// const char *Servonames[] = {
//     "Servo",
//     "HTP",
//     "VTP",
//     "wings",
//     "flaps",
//     "wing_l",
//     "wing_r",
// };

class Servo_p
{
public:
    Servo_p(void);
  int Servo_steps_max;
  int Servo_steps_min;
  int DT_pos[n_settings];
  // int *DT_pos_ptr;
  int init_pos[n_settings];
  // int *init_pos_ptr;
  int pos[n_settings][max_steps];
//   int n_settings=n_settings;
//   int max_steps=max_steps;
  int cur_pos;
  int ppm_min;// = 1000;
  int ppm_max;// = 2000;
  int pin;
  String name;// = "Servo";
  int nameid;// = 0;
  // Servo_p(void){
  //   DT_pos_ptr = &DT_pos[0];
  //   init_pos_ptr = &init_pos[0];
  // };
  void setname(int i);//
//   {
//     nameid = i;
//     name = Servonames[i];
//   }
  void attach(void);//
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
  void reattach(void);//
//   {
//     Servo_control.detach();
//     attach();
//   }
  void write(int servopos);//
//   {
//     Servo_control.write(servopos);
//     cur_pos = servopos;
//   }
  void move(void);//
//   {
//     Servo_control.write(cur_pos);
//   }
  void DT(int cur_setting);//
//   {
//     write(DT_pos[cur_setting]);
//   }
  void init(int cur_setting);//
//   {
//     write(init_pos[cur_setting]);
//   }
  void gotopos(int cur_setting, int i_pos);//
//   {
//     write(pos[cur_setting][i_pos]);
//   }
  void open(int cur_setting);//
//   {
//     init();
//   }
  void close(int cur_setting);//
//   {
//     DT();
//   }
  void off(void);//
//   {
//     write(0);
//   }
  void FT(int cur_setting);//
//   {
//     write(pos[cur_setting][1]);
//   }
  void start(int cur_setting);//
//   {
//     write(pos[cur_setting][0]);
//   }

private:
  Servo _Servo_control;
  char *_Servonames[7]= {
    "Servo",
    "HTP",
    "VTP",
    "wings",
    "flaps",
    "wing_l",
    "wing_r",
};
  int _test=1000;
};

#endif