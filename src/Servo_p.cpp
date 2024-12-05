#include <Arduino.h>
#include <Servo_p.h>
// const char
//     *Servonames[] = {
//     "Servo",
//     "HTP",
//     "VTP",
//     "wings",
//     "flaps",
//     "wing_l",
//     "wing_r",
// };
Servo_p::Servo_p(void
    // int n_settings, int max_steps,
    // int Servo_steps_max, int Servo_steps_min
    )
{
//   int DT_pos[n_settings];
  // int *DT_pos_ptr;
//   int init_pos[n_settings];
  // int *init_pos_ptr;
//   int pos[n_settings][max_steps];
//   int cur_pos;
  ppm_min = 1000;
  ppm_max = 2000;
//   for (int jj = 0; jj < 7; jj++)
//   {
//       _Servonames[jj] = Servonames[jj];
//   }
//   int pin;
  String name = "Servo";
  int nameid = 0;
  Servo_steps_max = 1000;
  Servo_steps_min = -1000;

  // Servo_p(void){
  //   DT_pos_ptr = &DT_pos[0];
  //   init_pos_ptr = &init_pos[0];
  // };
}
  void Servo_p::setname(int i)
  {
    nameid = i;
    name = _Servonames[i];
  }
  void Servo_p::attach(void)
  {
    if (name != "Motor")
    {
      _Servo_control.attach(pin, -1, 0, Servo_steps_max - Servo_steps_min, ppm_min, ppm_max);
    }
    else
    {
      _Servo_control.attach(pin, -1, 0, Servo_steps_max, ppm_min, ppm_max);
    }
  }
  void Servo_p::reattach(void)
  {
    _Servo_control.detach();
    attach();
  }
  void Servo_p::write(int servopos)
  {
    _Servo_control.write(servopos);
    cur_pos = servopos;
  }
  void Servo_p::move(void)
  {
    _Servo_control.write(cur_pos);
  }
  void Servo_p::DT(int cur_setting)
  {
    write(DT_pos[cur_setting]);
  }
  void Servo_p::init(int cur_setting)
  {
    write(init_pos[cur_setting]);
  }
  void Servo_p::gotopos(int cur_setting, int i_pos)
  {
    write(pos[cur_setting][i_pos]);
  }
  void Servo_p::open(int cur_setting)
  {
    init(cur_setting);
  }
  void Servo_p::close(int cur_setting)
  {
    DT(cur_setting);
  }
  void Servo_p::off(void)
  {
    write(0);
  }
  void Servo_p::FT(int cur_setting)
  {
    write(pos[cur_setting][1]);
  }
  void Servo_p::start(int cur_setting)
  {
    write(pos[cur_setting][0]);
  }

// private:
//   Servo Servo_control;
// };