
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* readIn(char*) */

undefined4 __cdecl readIn(char *param_1)

{
  double dVar1;
  char cVar2;
  bool bVar3;
  ostream *poVar4;
  string *psVar5;
  undefined8 *puVar6;
  double *pdVar7;
  _func_ostream_ptr_ostream_ptr *p_Var8;
  double *pdVar9;
  ifstream *this;
  istream *this_00;
  ostream *this_01;
  string *this_02;
  string *this_03;
  istream *this_04;
  string *this_05;
  string *this_06;
  istream *this_07;
  istream *this_08;
  istream *this_09;
  string *this_10;
  string *this_11;
  istream *this_12;
  istream *this_13;
  string *this_14;
  vector<std::string,std::allocator<std::string>> *this_15;
  string *this_16;
  allocator<char> *this_17;
  istream *this_18;
  vector<double,std::allocator<double>> *extraout_ECX;
  vector<double,std::allocator<double>> *extraout_ECX_00;
  istream *this_19;
  vector<double,std::allocator<double>> *extraout_ECX_01;
  istream *this_20;
  uint extraout_ECX_02;
  vector<double,std::allocator<double>> *extraout_ECX_03;
  vector<double,std::allocator<double>> *extraout_ECX_04;
  istream *this_21;
  istream *extraout_ECX_05;
  istream *this_22;
  istream *extraout_ECX_06;
  istream *this_23;
  istream *this_24;
  istream *this_25;
  vector<double,std::allocator<double>> *this_26;
  istream *this_27;
  vector<double,std::allocator<double>> *this_28;
  istream *this_29;
  istream *extraout_ECX_07;
  istream *piVar10;
  istream *this_30;
  uint extraout_ECX_08;
  ostream *this_31;
  ostream *this_32;
  ostream *this_33;
  istream *extraout_ECX_09;
  istream *this_34;
  istream *this_35;
  istream *this_36;
  istream *this_37;
  istream *this_38;
  vector<double,std::allocator<double>> *this_39;
  vector<double,std::allocator<double>> *extraout_ECX_10;
  uint extraout_ECX_11;
  vector<double,std::allocator<double>> *extraout_ECX_12;
  vector<double,std::allocator<double>> *extraout_ECX_13;
  vector<double,std::allocator<double>> *pvVar11;
  vector<double,std::allocator<double>> *this_40;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_41;
  uint extraout_ECX_14;
  uint extraout_ECX_15;
  vector<double,std::allocator<double>> *this_42;
  vector<double,std::allocator<double>> *this_43;
  ostream *this_44;
  ostream *this_45;
  ifstream *extraout_ECX_16;
  ifstream *this_46;
  ostream *this_47;
  ostream *this_48;
  ostream *this_49;
  ifstream *extraout_ECX_17;
  istream *this_50;
  uint extraout_ECX_18;
  istream *this_51;
  istream *this_52;
  istream *this_53;
  istream *this_54;
  istream *this_55;
  istream *this_56;
  istream *this_57;
  vector<double,std::allocator<double>> *this_58;
  vector<double,std::allocator<double>> *extraout_ECX_19;
  uint extraout_ECX_20;
  vector<double,std::allocator<double>> *extraout_ECX_21;
  vector<double,std::allocator<double>> *extraout_ECX_22;
  vector<double,std::allocator<double>> *this_59;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_60;
  uint extraout_ECX_23;
  uint extraout_ECX_24;
  vector<double,std::allocator<double>> *this_61;
  vector<double,std::allocator<double>> *this_62;
  ifstream *extraout_ECX_25;
  istream *this_63;
  uint extraout_ECX_26;
  istream *this_64;
  vector<double,std::allocator<double>> *this_65;
  ifstream *extraout_ECX_27;
  ifstream *extraout_ECX_28;
  ostream *this_66;
  ostream *this_67;
  ostream *this_68;
  ostream *this_69;
  ifstream *this_70;
  double local_7ac [28];
  undefined8 local_6cc;
  undefined4 local_6c0;
  undefined4 local_6bc;
  int local_6b8;
  undefined4 local_6b4;
  undefined4 local_6b0;
  undefined8 local_6ac;
  undefined8 local_6a4;
  undefined4 local_69c;
  undefined4 local_698;
  int local_694;
  undefined4 local_690;
  undefined4 local_68c;
  int local_688;
  undefined8 local_684;
  undefined8 local_67c;
  undefined8 local_674;
  undefined8 local_66c;
  int local_660;
  string local_64c [16];
  undefined1 local_63c [800];
  istream local_31c [780];
  
  __Unwind_SjLj_Register();
  strcpy();
  strcat();
  std::ifstream::ifstream();
  cVar2 = std::ifstream::is_open(this);
  if (cVar2 == '\0') {
    poVar4 = std::operator<<((ostream *)&std::cerr,"Couldn\'t open file GUI.dat");
    std::ostream::operator<<(this_01,(_func_ostream_ptr_ostream_ptr *)poVar4);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  std::istream::getline(this_00,(char *)local_31c,(int)local_63c,' ');
  std::getline<char,std::char_traits<char>,std::allocator<char>>(local_31c,(string *)&_sMatType);
  trim(local_64c);
  std::string::operator=(this_02,(string *)&_sMatType);
  std::string::~string(this_03);
  std::istream::getline(this_04,(char *)local_31c,(int)local_63c,' ');
  std::getline<char,std::char_traits<char>,std::allocator<char>>(local_31c,(string *)&_sCalName);
  trim(local_64c);
  std::string::operator=(this_05,(string *)&_sCalName);
  std::string::~string(this_06);
  std::istream::getline(this_07,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_08,(int *)local_31c);
  std::istream::getline(this_09,(char *)local_31c,(int)local_63c,' ');
  std::getline<char,std::char_traits<char>,std::allocator<char>>(local_31c,(string *)&_sAlloyName);
  trim(local_64c);
  std::string::operator=(this_10,(string *)&_sAlloyName);
  std::string::~string(this_11);
  std::istream::getline(this_12,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_13,(int *)local_31c);
  std::allocator<char>::allocator();
  std::string::string(this_14,(char *)local_64c,(allocator *)&DAT_004ef538);
  std::vector<std::string,std::allocator<std::string>>::resize(this_15,0x4f71b4,_nEleNumMat);
  std::string::~string(this_16);
  std::allocator<char>::~allocator(this_17);
  std::istream::getline(this_18,(char *)local_31c,(int)local_63c,' ');
  pvVar11 = extraout_ECX;
  for (local_660 = 0; local_660 < (int)_nEleNumMat; local_660 = local_660 + 1) {
    psVar5 = (string *)
             std::vector<std::string,std::allocator<std::string>>::operator[]((uint)pvVar11);
    std::operator>>(local_31c,psVar5);
    pvVar11 = extraout_ECX_00;
  }
  local_66c = 0;
  std::vector<double,std::allocator<double>>::resize(pvVar11,0x4f71cc,(double *)_nEleNumMat);
  std::istream::getline(this_19,(char *)local_31c,(int)local_63c,' ');
  pvVar11 = extraout_ECX_01;
  for (local_660 = 0; local_660 < (int)_nEleNumMat; local_660 = local_660 + 1) {
    std::vector<double,std::allocator<double>>::operator[]((uint)pvVar11);
    std::istream::operator>>(this_20,(double *)local_31c);
    psVar5 = (string *)
             std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_02);
    bVar3 = std::operator==(psVar5,"C");
    pvVar11 = extraout_ECX_03;
    if (bVar3) {
      puVar6 = (undefined8 *)
               std::vector<double,std::allocator<double>>::operator[]((uint)extraout_ECX_03);
      __dCarbonWT = *puVar6;
      pvVar11 = extraout_ECX_04;
    }
  }
  local_674 = 0;
  std::vector<double,std::allocator<double>>::resize(pvVar11,0x4f71c0,(double *)_nEleNumMat);
  std::istream::getline(this_21,(char *)local_31c,(int)local_63c,' ');
  piVar10 = extraout_ECX_05;
  for (local_660 = 0; local_660 < (int)_nEleNumMat; local_660 = local_660 + 1) {
    std::vector<double,std::allocator<double>>::operator[]((uint)piVar10);
    std::istream::operator>>(this_22,(double *)local_31c);
    piVar10 = extraout_ECX_06;
  }
  std::istream::getline(piVar10,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_23,(double *)local_31c);
  std::istream::getline(this_24,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_25,(double *)local_31c);
  if (_nCalType == 0) {
    std::istream::getline((istream *)this_26,(char *)local_31c,(int)local_63c,' ');
    std::istream::operator>>(this_27,(int *)local_31c);
    local_67c = 0;
    std::vector<double,std::allocator<double>>::resize(this_28,0x4f7224,_nTpTimeStep);
    std::istream::getline(this_29,(char *)local_31c,(int)local_63c,' ');
    piVar10 = extraout_ECX_07;
    for (local_660 = 0; local_660 < (int)_nTpTimeStep; local_660 = local_660 + 1) {
      std::vector<double,std::allocator<double>>::operator[]((uint)piVar10);
      std::istream::operator>>(this_30,(double *)local_31c);
      pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_08);
      dVar1 = *pdVar7;
      poVar4 = std::operator<<((ostream *)&std::cout,"The ");
      poVar4 = (ostream *)std::ostream::operator<<(this_31,(int)poVar4);
      poVar4 = std::operator<<(poVar4,"-th tempering time (hr): ");
      p_Var8 = (_func_ostream_ptr_ostream_ptr *)
               std::ostream::operator<<(this_32,(double)CONCAT44(SUB84(dVar1 / 3600.0,0),poVar4));
      std::ostream::operator<<(this_33,p_Var8);
      piVar10 = extraout_ECX_09;
    }
    std::istream::getline(piVar10,(char *)local_31c,(int)local_63c,' ');
    std::istream::operator>>(this_34,(double *)local_31c);
    std::istream::getline(this_35,(char *)local_31c,(int)local_63c,' ');
    std::istream::operator>>(this_36,(double *)local_31c);
    std::istream::getline(this_37,(char *)local_31c,(int)local_63c,' ');
    std::istream::operator>>(this_38,(double *)local_31c);
    local_660 = 2000;
    local_684 = 0;
    std::vector<double,std::allocator<double>>::resize(this_39,0x4f7218,(double *)0x7d0);
    pvVar11 = extraout_ECX_10;
    for (local_688 = 0; local_688 < local_660; local_688 = local_688 + 1) {
      pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pvVar11);
      *pdVar7 = __dUpperTemp - (double)local_688 * __dStepTemp;
      pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_11);
      if (*pdVar7 - __dLowerTemp < 0.001) {
        _nTpTempStep = local_688 + 1;
        pdVar7 = (double *)
                 std::vector<double,std::allocator<double>>::operator[]((uint)extraout_ECX_12);
        *pdVar7 = __dLowerTemp;
        pvVar11 = extraout_ECX_13;
        break;
      }
      pvVar11 = extraout_ECX_12;
    }
    local_68c = std::vector<double,std::allocator<double>>::end(pvVar11);
    local_694 = std::vector<double,std::allocator<double>>::begin(this_40);
    local_690 = __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
                operator+(this_41,&local_694);
    std::vector<double,std::allocator<double>>::erase();
    pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_14);
    pdVar9 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_15);
    if (*pdVar9 < *pdVar7) {
      local_698 = std::vector<double,std::allocator<double>>::end(this_42);
      local_69c = std::vector<double,std::allocator<double>>::begin(this_43);
      std::reverse<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>
                ();
    }
    poVar4 = std::operator<<((ostream *)&std::cout,"There are ");
    poVar4 = (ostream *)std::ostream::operator<<(this_44,(int)poVar4);
    poVar4 = std::operator<<(poVar4," tempering steps:");
    std::ostream::operator<<(this_45,(_func_ostream_ptr_ostream_ptr *)poVar4);
    this_46 = extraout_ECX_16;
    for (local_688 = 0; local_688 < _nTpTempStep; local_688 = local_688 + 1) {
      puVar6 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[]((uint)this_46);
      poVar4 = (ostream *)std::ostream::operator<<(this_47,0x1c6a720);
      poVar4 = std::operator<<(poVar4," ");
      p_Var8 = (_func_ostream_ptr_ostream_ptr *)
               std::ostream::operator<<(this_48,(double)CONCAT44((int)*puVar6,poVar4));
      std::ostream::operator<<(this_49,p_Var8);
      this_46 = extraout_ECX_17;
    }
  }
  else if (_nCalType == 1) {
    _nTpTimeStep = (double *)0x1;
    local_6a4 = 0;
    std::vector<double,std::allocator<double>>::resize(this_26,0x4f7224,(double *)0x1);
    std::istream::getline(this_50,(char *)local_31c,(int)local_63c,' ');
    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_18);
    std::istream::operator>>(this_51,(double *)local_31c);
    std::istream::getline(this_52,(char *)local_31c,(int)local_63c,' ');
    std::istream::operator>>(this_53,(double *)local_31c);
    std::istream::getline(this_54,(char *)local_31c,(int)local_63c,' ');
    std::istream::operator>>(this_55,(double *)local_31c);
    std::istream::getline(this_56,(char *)local_31c,(int)local_63c,' ');
    std::istream::operator>>(this_57,(double *)local_31c);
    local_688 = 2000;
    local_6ac = 0;
    std::vector<double,std::allocator<double>>::resize(this_58,0x4f7218,(double *)0x7d0);
    pvVar11 = extraout_ECX_19;
    for (local_660 = 0; local_660 < local_688; local_660 = local_660 + 1) {
      pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pvVar11);
      *pdVar7 = __dUpperTemp - (double)local_660 * __dStepTemp;
      pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_20);
      if (*pdVar7 - __dLowerTemp < 0.001) {
        _nTpTempStep = local_660 + 1;
        pdVar7 = (double *)
                 std::vector<double,std::allocator<double>>::operator[]((uint)extraout_ECX_21);
        *pdVar7 = __dLowerTemp;
        pvVar11 = extraout_ECX_22;
        break;
      }
      pvVar11 = extraout_ECX_21;
    }
    local_6b0 = std::vector<double,std::allocator<double>>::end(pvVar11);
    local_6b8 = std::vector<double,std::allocator<double>>::begin(this_59);
    local_6b4 = __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
                operator+(this_60,&local_6b8);
    std::vector<double,std::allocator<double>>::erase();
    pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_23);
    pdVar9 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_24);
    this_46 = (ifstream *)this_61;
    if (*pdVar9 < *pdVar7) {
      local_6bc = std::vector<double,std::allocator<double>>::end(this_61);
      local_6c0 = std::vector<double,std::allocator<double>>::begin(this_62);
      std::reverse<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>
                ();
      this_46 = extraout_ECX_25;
    }
  }
  else {
    if (_nCalType != 2) {
      poVar4 = std::operator<<((ostream *)&std::cout,"There is no type ");
      poVar4 = (ostream *)std::ostream::operator<<(this_66,(int)poVar4);
      poVar4 = std::operator<<(poVar4," yet!");
      std::ostream::operator<<(this_67,(_func_ostream_ptr_ostream_ptr *)poVar4);
                    /* WARNING: Subroutine does not return */
      exit();
    }
    _nTpTempStep = 1;
    local_6cc = 0;
    std::vector<double,std::allocator<double>>::resize(this_26,0x4f7218,(double *)0x1);
    std::istream::getline(this_63,(char *)local_31c,(int)local_63c,' ');
    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_26);
    std::istream::operator>>(this_64,(double *)local_31c);
    __dUpperTime = 0x4115f90000000000;
    __dLowerTime = 0x4076800000000000;
    _nTpTimeStep = (double *)0x1c;
    memcpy();
    std::vector<double,std::allocator<double>>::resize(this_65,0x4f7224,_nTpTimeStep);
    this_46 = extraout_ECX_27;
    for (local_688 = 0; local_688 < (int)_nTpTimeStep; local_688 = local_688 + 1) {
      pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)this_46);
      *pdVar7 = local_7ac[local_688] * 3600.0;
      this_46 = extraout_ECX_28;
    }
  }
  std::ifstream::close(this_46);
  poVar4 = std::operator<<((ostream *)&std::cout,"readIn.cpp completes.");
  p_Var8 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_68,(_func_ostream_ptr_ostream_ptr *)poVar4);
  std::ostream::operator<<(this_69,p_Var8);
  std::ifstream::~ifstream(this_70);
  __Unwind_SjLj_Unregister();
  return 0;
}

