// rea decompile_all
// name: getSHValue
// address: 0x4055de
// body: available
// range: 0x4055de-0x405665 inclusive
// range: 0x4056ab-0x4056f9 inclusive
// range: 0x40573f-0x40578d inclusive
// range: 0x4057d3-0x405821 inclusive
// range: 0x405867-0x4058b5 inclusive
// range: 0x4058fb-0x4059b7 inclusive
// range: 0x405a5d-0x405a73 inclusive
// range: 0x405aa3-0x405ab9 inclusive
// range: 0x405aff-0x405fd2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* getSHValue(std::string, std::string, std::string, double, double) */

float10 __cdecl
getSHValue(undefined4 param_1,string *param_2,string *param_3,double param_4,double param_5)

{
  char cVar1;
  bool bVar2;
  _func_ostream_ptr_ostream_ptr *p_Var3;
  char *pcVar4;
  ostream *poVar5;
  string *this;
  string *this_00;
  string *this_01;
  string *this_02;
  string *this_03;
  string *this_04;
  string *this_05;
  string *this_06;
  string *extraout_ECX;
  ostream *this_07;
  ostream *this_08;
  ostream *this_09;
  ostream *this_10;
  string *extraout_ECX_00;
  string *this_11;
  ostream *this_12;
  ostream *this_13;
  float10 fVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 in_stack_ffffff10;
  double local_b4;
  int local_70;
  double local_6c;
  undefined8 local_64;
  char local_5c [16];
  string local_4c [24];
  double local_34;
  string local_2c [28];
  
  __Unwind_SjLj_Register();
  std::operator+((char *)local_2c,(string *)"CoefA-");
  fVar6 = (float10)extractValue();
  __coefA = (double)fVar6;
  std::string::~string(this);
  std::operator+((char *)local_2c,(string *)"CoefB-");
  fVar6 = (float10)extractValue();
  __coefB = (double)fVar6;
  std::string::~string(this_00);
  std::operator+((char *)local_2c,(string *)"CoefC-");
  fVar6 = (float10)extractValue();
  __coefC = (double)fVar6;
  std::string::~string(this_01);
  std::operator+((char *)local_2c,(string *)"CoefD-");
  fVar6 = (float10)extractValue();
  __coefD = (double)fVar6;
  std::string::~string(this_02);
  std::operator+((char *)local_2c,(string *)"CoefE-");
  fVar6 = (float10)extractValue();
  __coefE = (double)fVar6;
  std::string::~string(this_03);
  __dTempConv = param_5;
  std::operator+(local_5c,(string *)"maxValue-");
  std::operator+(local_4c,local_5c);
  std::operator+(local_2c,local_4c);
  fVar6 = (float10)extractValue();
  local_34 = (double)fVar6;
  std::string::~string(this_04);
  std::string::~string(this_05);
  std::string::~string(this_06);
  local_64 = 0x3eb0c6f7a0b5ed8d;
  local_6c = 0.0;
  local_70 = 0;
  bVar2 = std::operator==(param_2,param_3);
  if (bVar2) {
    local_b4 = param_4;
    goto LAB_00405fb7;
  }
  uVar7 = SUB84(param_4,0);
  uVar8 = (undefined4)((ulonglong)param_4 >> 0x20);
  if ((param_4 < 0.0) || (this_11 = extraout_ECX, local_34 < param_4)) {
    poVar5 = std::operator<<((ostream *)&std::cout,"CAUTION Value may be out of range for ");
    poVar5 = std::operator<<(poVar5,param_2);
    poVar5 = std::operator<<(poVar5,": ");
    p_Var3 = (_func_ostream_ptr_ostream_ptr *)
             std::ostream::operator<<(this_07,(double)CONCAT44(uVar7,poVar5));
    std::ostream::operator<<(this_08,p_Var3);
    poVar5 = std::operator<<((ostream *)&std::cout,"Suggested maximum: ");
    p_Var3 = (_func_ostream_ptr_ostream_ptr *)
             std::ostream::operator<<(this_09,(double)CONCAT44(SUB84(local_34,0),poVar5));
    std::ostream::operator<<(this_10,p_Var3);
    this_11 = extraout_ECX_00;
  }
  pcVar4 = (char *)std::string::operator[](this_11,(uint)param_2);
  cVar1 = *pcVar4;
  uVar9 = (undefined4)((ulonglong)local_64 >> 0x20);
  if (cVar1 == 'T') {
    fVar6 = (float10)Newton(ys_to_ts,(double)CONCAT44(uVar7,uVar8),
                            (double)CONCAT44((int)local_64,uVar8),(double)CONCAT44(&local_70,uVar9),
                            (int *)0x1,(bool)in_stack_ffffff10);
    local_6c = (double)fVar6;
    if (local_70 != 0) {
      poVar5 = std::operator<<((ostream *)&std::cout,"No root found for the conversion from ");
      poVar5 = std::operator<<(poVar5,param_2);
      poVar5 = std::operator<<(poVar5," to Yield Stress");
      std::ostream::operator<<(this_13,(_func_ostream_ptr_ostream_ptr *)poVar5);
      local_b4 = 0.0;
      goto LAB_00405fb7;
    }
    bVar2 = std::operator==(param_3,"Yield Stress");
    if ((bVar2) || (bVar2 = std::operator==(param_3,"YS"), bVar2)) {
      local_b4 = local_6c;
      goto LAB_00405fb7;
    }
    bVar2 = std::operator==(param_3,"Hardness");
    if ((bVar2) || (bVar2 = std::operator==(param_3,"H"), bVar2)) {
      fVar6 = (float10)ys_to_h(local_6c,__dTempConv);
      local_b4 = (double)fVar6;
      goto LAB_00405fb7;
    }
LAB_00405faf:
    local_b4 = 0.0;
  }
  else {
    if (cVar1 < 'U') {
      if (cVar1 == 'H') {
        fVar6 = (float10)Newton(ys_to_h,(double)CONCAT44(uVar7,uVar8),
                                (double)CONCAT44((int)local_64,uVar8),
                                (double)CONCAT44(&local_70,uVar9),(int *)0x1,(bool)in_stack_ffffff10
                               );
        local_6c = (double)fVar6;
        if (local_70 != 0) {
          poVar5 = std::operator<<((ostream *)&std::cout,"No root found for the conversion from ");
          poVar5 = std::operator<<(poVar5,param_2);
          poVar5 = std::operator<<(poVar5," to Yield Stress");
          std::ostream::operator<<(this_12,(_func_ostream_ptr_ostream_ptr *)poVar5);
          local_b4 = 0.0;
          goto LAB_00405fb7;
        }
        bVar2 = std::operator==(param_3,"Yield Stress");
        if ((bVar2) || (bVar2 = std::operator==(param_3,"YS"), bVar2)) {
          local_b4 = local_6c;
          goto LAB_00405fb7;
        }
        bVar2 = std::operator==(param_3,"Tensile Stress");
        if ((bVar2) || (bVar2 = std::operator==(param_3,"TS"), bVar2)) {
          fVar6 = (float10)ys_to_ts(local_6c,__dTempConv);
          local_b4 = (double)fVar6;
          goto LAB_00405fb7;
        }
        goto LAB_00405faf;
      }
    }
    else if (cVar1 == 'Y') {
      bVar2 = std::operator==(param_3,"Tensile Stress");
      if ((bVar2) || (bVar2 = std::operator==(param_3,"TS"), bVar2)) {
        fVar6 = (float10)ys_to_ts(param_4,__dTempConv);
        local_b4 = (double)fVar6;
        goto LAB_00405fb7;
      }
      bVar2 = std::operator==(param_3,"Hardness");
      if ((bVar2) || (bVar2 = std::operator==(param_3,"H"), bVar2)) {
        fVar6 = (float10)ys_to_h(param_4,__dTempConv);
        local_b4 = (double)fVar6;
        goto LAB_00405fb7;
      }
      goto LAB_00405faf;
    }
    local_b4 = 0.0;
  }
LAB_00405fb7:
  __Unwind_SjLj_Unregister();
  return (float10)local_b4;
}

