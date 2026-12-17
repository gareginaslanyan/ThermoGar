
/* dCalcAPBE(std::vector<std::string, std::allocator<std::string > >, std::vector<double,
   std::allocator<double> >, double, double) */

float10 __cdecl dCalcAPBE(undefined4 *param_1,undefined4 param_2,double param_3,double param_4)

{
  double dVar1;
  bool bVar2;
  int *piVar3;
  sentry *psVar4;
  undefined4 extraout_ECX;
  vector<std::string,std::allocator<std::string>> *this;
  string *extraout_ECX_00;
  string *this_00;
  void *this_01;
  string *this_02;
  string *this_03;
  undefined4 extraout_ECX_01;
  vector<double,std::allocator<double>> *extraout_ECX_02;
  vector<double,std::allocator<double>> *extraout_ECX_03;
  string *extraout_ECX_04;
  vector<double,std::allocator<double>> *pvVar5;
  string *extraout_ECX_05;
  string *this_04;
  undefined4 extraout_ECX_06;
  undefined4 extraout_EDX;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined1 auStackY_19c [128];
  undefined4 local_d8;
  undefined4 local_d4;
  code *local_c0;
  undefined *local_bc;
  undefined1 *local_b8;
  undefined *local_b4;
  undefined1 *local_b0;
  double local_a4;
  double local_9c;
  double local_94;
  double local_8c;
  double local_84;
  double local_7c;
  double local_74;
  double local_6c;
  double local_64;
  undefined8 local_5c;
  undefined8 local_54;
  int local_4c;
  int local_48;
  double local_44;
  int local_3c [4];
  int local_2c [4];
  undefined1 local_1c [12];
  
  local_b0 = auStackY_19c + 0x80;
  local_c0 = ___gxx_personality_sj0;
  local_bc = &_gcc_except_table;
  local_b8 = local_1c;
  local_b4 = &DAT_00425247;
  __Unwind_SjLj_Register(&local_d8);
  std::allocator<char>::allocator();
  local_d4 = 3;
  std::string::string(extraout_ECX,local_2c,"",local_3c);
  std::allocator<char>::~allocator();
  local_44 = 1.0;
  local_d4 = 2;
  uVar7 = std::vector<std::string,std::allocator<std::string>>::size(this,param_1);
  local_4c = 0;
  this_04 = extraout_ECX_00;
  while( true ) {
    local_48 = (int)uVar7;
    if (local_48 <= local_4c) break;
    local_d4 = 2;
    piVar3 = (int *)std::vector<std::string,std::allocator<std::string>>::operator[]
                              ((vector<std::string,std::allocator<std::string>> *)this_04,
                               (int)((ulonglong)uVar7 >> 0x20),param_1,local_4c);
    std::string::operator=(this_00,local_2c,piVar3);
    upperCase(this_01,local_3c,local_2c);
    local_d4 = 1;
    std::string::operator=(this_02,local_2c,local_3c);
    local_d4 = 2;
    std::string::~string(this_03,local_3c);
    bVar2 = std::operator==(extraout_ECX_01,local_2c,&DAT_0047bd41);
    pvVar5 = extraout_ECX_02;
    if (((bVar2) ||
        (bVar2 = std::operator==(extraout_ECX_02,local_2c,&DAT_0047bd44), pvVar5 = extraout_ECX_03,
        bVar2)) ||
       (bVar2 = std::operator==(extraout_ECX_03,local_2c,&DAT_0047bd47),
       pvVar5 = (vector<double,std::allocator<double>> *)extraout_ECX_04, this_04 = extraout_ECX_04,
       uVar6 = extraout_EDX, bVar2)) {
      local_d4 = 2;
      uVar7 = std::vector<double,std::allocator<double>>::operator[]
                        (pvVar5,param_2,(undefined4 *)param_2,local_4c);
      uVar6 = (undefined4)((ulonglong)uVar7 >> 0x20);
      local_44 = local_44 - *(double *)uVar7;
      this_04 = extraout_ECX_05;
    }
    uVar7 = CONCAT44(uVar6,local_48);
    local_4c = local_4c + 1;
  }
  if ((local_44 == 0.0) || (local_44 == 1.0)) {
    local_d4 = 2;
    psVar4 = std::operator<<((sentry *)&std::cerr,"Total solute cannot be zero or one!");
    std::ostream::operator<<(extraout_ECX_06,psVar4,std::endl<char,std::char_traits<char>>);
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
  local_54 = 0x4020a0f9096bb98c;
  local_5c = 0x3fd70a3d70a3d70a;
  local_64 = param_3;
  local_6c = param_4;
  local_74 = param_3 / 1.075;
  local_7c = param_4 - local_74;
  local_84 = (((1.0 - local_44) * local_7c) / local_44 + local_74 * 3.0) /
             ((1.0 - local_44) * local_44 * -199.54559999999998);
  local_8c = local_84 * 0.75;
  local_94 = ((1.0 - local_44) * local_7c - local_74 * local_44) /
             ((1.0 - local_44) * local_44 * 99.77279999999999 * local_44);
  local_9c = local_84 * 0.125;
  dVar1 = (((local_9c * 4.0 + (local_8c - local_94 * 3.0)) * 0.013806) / 0.22446719999999998) /
          1000.0;
  local_d4 = 0xffffffff;
  local_a4 = dVar1;
  std::string::~string(this_04,local_2c);
  __Unwind_SjLj_Unregister(&local_d8);
  return (float10)dVar1;
}

