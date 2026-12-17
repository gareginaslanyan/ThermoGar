// rea decompile_all
// name: getSummaryOut
// address: 0x421dee
// body: available
// range: 0x421dee-0x421e7a inclusive
// range: 0x421eab-0x421f6a inclusive
// range: 0x422014-0x42217d inclusive
// range: 0x422253-0x422435 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getSummaryOut(char*, strEquilibIn*) */

undefined4 __cdecl getSummaryOut(char *param_1,strEquilibIn *param_2)

{
  int iVar1;
  int *piVar2;
  string *psVar3;
  double *pdVar4;
  double *pdVar5;
  int iVar6;
  int *piVar7;
  string *psVar8;
  ostream *poVar9;
  _func_ostream_ptr_ostream_ptr *p_Var10;
  string *this;
  string *this_00;
  vector<std::string,std::allocator<std::string>> *this_01;
  string *extraout_ECX;
  string *extraout_ECX_00;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_01;
  vector<std::string,std::allocator<std::string>> *this_02;
  string *this_03;
  string *this_04;
  uint extraout_ECX_02;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_03;
  string *extraout_ECX_04;
  string *extraout_ECX_05;
  string *this_05;
  string *this_06;
  string *extraout_ECX_06;
  void *this_07;
  string *extraout_ECX_07;
  string *extraout_ECX_08;
  string *extraout_ECX_09;
  string *extraout_ECX_10;
  string *psVar11;
  string *extraout_ECX_11;
  ostream *this_08;
  ostream *this_09;
  string *local_dc;
  string *local_d8;
  int local_c8;
  int local_9c;
  int local_44;
  int local_3c;
  string local_2c [28];
  
  __Unwind_SjLj_Register();
  setDefaults();
  if (param_2[0x48] == (strEquilibIn)0x0) {
    setPBSearchOff();
  }
  setCalcType(*(int *)(param_2 + 0x1c));
  std::string::string(this,local_2c);
  setMatType_S();
  std::string::~string(this_00);
  readThermoDatabase();
  iVar1 = std::vector<std::string,std::allocator<std::string>>::size(this_01);
  piVar2 = operator_new__(iVar1 * 4 + 4);
  psVar3 = (string *)(piVar2 + 1);
  *piVar2 = iVar1;
  psVar11 = extraout_ECX;
  local_9c = iVar1;
  while (local_9c = local_9c + -1, local_9c != -1) {
    std::string::string(psVar11);
    psVar11 = extraout_ECX_00;
  }
  pdVar4 = operator_new__(iVar1 << 3);
  this_02 = extraout_ECX_01;
  for (local_3c = 0; local_3c < iVar1; local_3c = local_3c + 1) {
    std::vector<std::string,std::allocator<std::string>>::operator[]((uint)this_02);
    std::string::c_str(this_03);
    std::string::operator=(this_04,(char *)(psVar3 + local_3c * 4));
    pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_02);
    pdVar4[local_3c] = *pdVar5 * 100.0;
    this_02 = extraout_ECX_03;
  }
  iVar6 = std::vector<std::string,std::allocator<std::string>>::size(this_02);
  piVar7 = operator_new__(iVar6 * 4 + 4);
  psVar8 = (string *)(piVar7 + 1);
  *piVar7 = iVar6;
  psVar11 = extraout_ECX_04;
  local_c8 = iVar6;
  while (local_c8 = local_c8 + -1, local_c8 != -1) {
    std::string::string(psVar11);
    psVar11 = extraout_ECX_05;
  }
  for (local_44 = 0; local_44 < iVar6; local_44 = local_44 + 1) {
    std::vector<std::string,std::allocator<std::string>>::operator[]((uint)psVar11);
    std::string::c_str(this_05);
    std::string::operator=(this_06,(char *)(psVar8 + local_44 * 4));
    psVar11 = extraout_ECX_06;
  }
  setElements_S(psVar3,iVar1);
  setInputCompo(pdVar4,iVar1,*(int *)(param_2 + 0x20));
  setTemperatureBoundsInK
            (*(double *)(param_2 + 0x30),*(double *)(param_2 + 0x38),*(double *)(param_2 + 0x40));
  setPhases_S(this_07,psVar8,iVar6);
  prepare();
  psolver(param_1);
  psVar11 = extraout_ECX_07;
  if (psVar3 != (string *)0x0) {
    local_d8 = psVar3 + *piVar2 * 4;
    while (psVar3 != local_d8) {
      local_d8 = local_d8 + -4;
      std::string::~string(psVar11);
      psVar11 = extraout_ECX_08;
    }
    operator_delete__(piVar2);
    psVar11 = extraout_ECX_09;
  }
  if (pdVar4 != (double *)0x0) {
    operator_delete__(pdVar4);
    psVar11 = extraout_ECX_10;
  }
  if (psVar8 != (string *)0x0) {
    local_dc = psVar8 + *piVar7 * 4;
    while (psVar8 != local_dc) {
      local_dc = local_dc + -4;
      std::string::~string(psVar11);
      psVar11 = extraout_ECX_11;
    }
    operator_delete__(piVar7);
  }
  poVar9 = std::operator<<((ostream *)&std::cout,"summary.out generation completes.");
  p_Var10 = (_func_ostream_ptr_ostream_ptr *)
            std::ostream::operator<<(this_08,(_func_ostream_ptr_ostream_ptr *)poVar9);
  std::ostream::operator<<(this_09,p_Var10);
  __Unwind_SjLj_Unregister();
  return 0;
}

