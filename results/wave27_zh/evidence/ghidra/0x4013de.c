
/* getSHValue(std::string, std::string, std::string, double) */

float10 __cdecl getSHValue(void)

{
  string *this;
  string *this_00;
  string *this_01;
  string *this_02;
  string *this_03;
  string *this_04;
  float10 fVar1;
  string local_4c [16];
  string local_3c [16];
  string local_2c [28];
  
  __Unwind_SjLj_Register();
  std::string::string(this,local_2c);
  std::string::string(this_00,local_3c);
  std::string::string(this_01,local_4c);
  fVar1 = (float10)getSHValue();
  std::string::~string(this_02);
  std::string::~string(this_03);
  std::string::~string(this_04);
  __Unwind_SjLj_Unregister();
  return (float10)(double)fVar1;
}

