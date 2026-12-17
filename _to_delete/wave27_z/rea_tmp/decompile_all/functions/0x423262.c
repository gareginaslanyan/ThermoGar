// rea decompile_all
// name: getSummaryOut
// address: 0x423262
// body: available
// range: 0x423262-0x4232f1 inclusive
// range: 0x423331-0x4233ed inclusive
// range: 0x4234a6-0x42365d inclusive
// range: 0x423716-0x42380c inclusive
// range: 0x423888-0x423978 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getSummaryOut(char*, std::string, std::vector<std::string, std::allocator<std::string > >,
   std::vector<double, std::allocator<double> >, std::vector<std::string, std::allocator<std::string
   > >, int, int, double, double, double, bool) */

undefined4 __cdecl getSummaryOut(char *param_1)

{
  int iVar1;
  int *piVar2;
  string *psVar3;
  double *pdVar4;
  double *pdVar5;
  int *piVar6;
  string *psVar7;
  ostream *poVar8;
  _func_ostream_ptr_ostream_ptr *p_Var9;
  string *this;
  string *this_00;
  vector<std::string,std::allocator<std::string>> *this_01;
  string *extraout_ECX;
  string *extraout_ECX_00;
  uint extraout_ECX_01;
  uint uVar10;
  string *this_02;
  string *this_03;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  vector<std::string,std::allocator<std::string>> *this_04;
  string *this_05;
  string *extraout_ECX_04;
  string *extraout_ECX_05;
  string *this_06;
  string *this_07;
  string *extraout_ECX_06;
  string *extraout_ECX_07;
  string *psVar11;
  string *extraout_ECX_08;
  string *this_08;
  string *extraout_ECX_09;
  string *extraout_ECX_10;
  ostream *this_09;
  ostream *this_10;
  int in_stack_00000018;
  int in_stack_0000001c;
  double in_stack_00000020;
  double in_stack_00000028;
  double in_stack_00000030;
  char in_stack_00000038;
  string *local_f0;
  string *local_e8;
  int local_d8;
  int local_ac;
  int local_54;
  int local_4c;
  string local_3c [31];
  char local_1d;
  
  local_1d = in_stack_00000038;
  __Unwind_SjLj_Register();
  setDefaults();
  if (local_1d == '\0') {
    setPBSearchOff();
  }
  setCalcType(in_stack_00000018);
  std::string::string(this,local_3c);
  setMatType_S();
  std::string::~string(this_00);
  readThermoDatabase();
  iVar1 = std::vector<std::string,std::allocator<std::string>>::size(this_01);
  piVar2 = operator_new__(iVar1 * 4 + 4);
  psVar3 = (string *)(piVar2 + 1);
  *piVar2 = iVar1;
  psVar11 = extraout_ECX;
  local_ac = iVar1;
  while (local_ac = local_ac + -1, local_ac != -1) {
    std::string::string(psVar11);
    psVar11 = extraout_ECX_00;
  }
  pdVar4 = operator_new__(iVar1 << 3);
  uVar10 = extraout_ECX_01;
  for (local_4c = 0; local_4c < iVar1; local_4c = local_4c + 1) {
    std::vector<std::string,std::allocator<std::string>>::operator[](uVar10);
    std::string::c_str(this_02);
    std::string::operator=(this_03,(char *)(psVar3 + local_4c * 4));
    pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_02);
    pdVar4[local_4c] = *pdVar5 * 100.0;
    uVar10 = extraout_ECX_03;
  }
  setElements_S(psVar3,iVar1);
  setInputCompo(pdVar4,iVar1,in_stack_0000001c);
  setTemperatureBoundsInK(in_stack_00000020,in_stack_00000028,in_stack_00000030);
  iVar1 = std::vector<std::string,std::allocator<std::string>>::size(this_04);
  if (iVar1 == 0) {
    std::string::string(this_05,local_3c);
    setDefaultPhases();
    std::string::~string(this_08);
  }
  else {
    iVar1 = std::vector<std::string,std::allocator<std::string>>::size
                      ((vector<std::string,std::allocator<std::string>> *)this_05);
    piVar6 = operator_new__(iVar1 * 4 + 4);
    psVar7 = (string *)(piVar6 + 1);
    *piVar6 = iVar1;
    psVar11 = extraout_ECX_04;
    local_d8 = iVar1;
    while (local_d8 = local_d8 + -1, local_d8 != -1) {
      std::string::string(psVar11);
      psVar11 = extraout_ECX_05;
    }
    for (local_54 = 0; local_54 < iVar1; local_54 = local_54 + 1) {
      std::vector<std::string,std::allocator<std::string>>::operator[]((uint)psVar11);
      std::string::c_str(this_06);
      std::string::operator=(this_07,(char *)(psVar7 + local_54 * 4));
      psVar11 = extraout_ECX_06;
    }
    setPhases_S(psVar11,psVar7,iVar1);
    if (psVar7 != (string *)0x0) {
      local_e8 = psVar7 + *piVar6 * 4;
      psVar11 = extraout_ECX_07;
      while (psVar7 != local_e8) {
        local_e8 = local_e8 + -4;
        std::string::~string(psVar11);
        psVar11 = extraout_ECX_08;
      }
      operator_delete__(piVar6);
    }
  }
  prepare();
  psolver(param_1);
  if (psVar3 != (string *)0x0) {
    local_f0 = psVar3 + *piVar2 * 4;
    psVar11 = extraout_ECX_09;
    while (psVar3 != local_f0) {
      local_f0 = local_f0 + -4;
      std::string::~string(psVar11);
      psVar11 = extraout_ECX_10;
    }
    operator_delete__(piVar2);
  }
  if (pdVar4 != (double *)0x0) {
    operator_delete__(pdVar4);
  }
  poVar8 = std::operator<<((ostream *)&std::cout,"summary.out generation completes.");
  p_Var9 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_09,(_func_ostream_ptr_ostream_ptr *)poVar8);
  std::ostream::operator<<(this_10,p_Var9);
  __Unwind_SjLj_Unregister();
  return 0;
}

