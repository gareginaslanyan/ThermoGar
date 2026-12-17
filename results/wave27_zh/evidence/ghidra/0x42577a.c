
/* iniCoarsenParams(strCoarsenParams*, int) */

void __cdecl iniCoarsenParams(strCoarsenParams *param_1,int param_2)

{
  string *this;
  string *this_00;
  vector<std::string,std::allocator<std::string>> *this_01;
  string *this_02;
  allocator<char> *this_03;
  vector<double,std::allocator<double>> *this_04;
  string *this_05;
  vector<double,std::allocator<double>> *this_06;
  string *this_07;
  vector<double,std::allocator<double>> *this_08;
  char local_2c [28];
  
  __Unwind_SjLj_Register();
  std::string::operator=(this,(char *)param_1);
  std::allocator<char>::allocator();
  std::string::string(this_00,local_2c,(allocator *)&DAT_004eef40);
  std::vector<std::string,std::allocator<std::string>>::resize
            (this_01,(uint)(param_1 + 4),(string *)param_2);
  std::string::~string(this_02);
  std::allocator<char>::~allocator(this_03);
  std::vector<double,std::allocator<double>>::resize
            (this_04,(uint)(param_1 + 0x10),(double *)param_2);
  std::string::operator=(this_05,(char *)(param_1 + 0x1c));
  *(undefined8 *)(param_1 + 0x20) = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_06,(uint)(param_1 + 0x28),(double *)param_2);
  std::string::operator=(this_07,(char *)(param_1 + 0x34));
  *(undefined8 *)(param_1 + 0x38) = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_08,(uint)(param_1 + 0x40),(double *)param_2);
  *(undefined8 *)(param_1 + 0x50) = 0;
  *(undefined8 *)(param_1 + 0x58) = 0;
  *(undefined8 *)(param_1 + 0x60) = 0;
  __Unwind_SjLj_Unregister();
  return;
}

