// rea decompile_all
// name: getScheilOut
// address: 0x42397a
// body: available
// range: 0x42397a-0x4239fa inclusive
// range: 0x423a2b-0x423ad5 inclusive
// range: 0x423b79-0x423c9d inclusive
// range: 0x423d00-0x423de0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getScheilOut(char*, std::string, std::vector<std::string, std::allocator<std::string > >,
   std::vector<double, std::allocator<double> >, int, double, double, double, double) */

undefined4 __cdecl getScheilOut(char *param_1)

{
  int iVar1;
  int *piVar2;
  string *psVar3;
  double *pdVar4;
  double *pdVar5;
  ostream *poVar6;
  _func_ostream_ptr_ostream_ptr *p_Var7;
  string *this;
  string *this_00;
  vector<std::string,std::allocator<std::string>> *this_01;
  string *extraout_ECX;
  string *extraout_ECX_00;
  uint extraout_ECX_01;
  uint uVar8;
  string *this_02;
  string *this_03;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  string *this_04;
  string *this_05;
  string *extraout_ECX_04;
  string *psVar9;
  string *extraout_ECX_05;
  ostream *this_06;
  ostream *this_07;
  int in_stack_00000014;
  double in_stack_00000018;
  double in_stack_00000020;
  double in_stack_00000028;
  double in_stack_00000030;
  string *local_b0;
  int local_94;
  int local_3c;
  string local_2c [28];
  
  __Unwind_SjLj_Register();
  setDefaults();
  setCalcType(3);
  setScheilFractionLimit(in_stack_00000030);
  std::string::string(this,local_2c);
  setMatType_S();
  std::string::~string(this_00);
  readThermoDatabase();
  iVar1 = std::vector<std::string,std::allocator<std::string>>::size(this_01);
  piVar2 = operator_new__(iVar1 * 4 + 4);
  psVar3 = (string *)(piVar2 + 1);
  *piVar2 = iVar1;
  psVar9 = extraout_ECX;
  local_94 = iVar1;
  while (local_94 = local_94 + -1, local_94 != -1) {
    std::string::string(psVar9);
    psVar9 = extraout_ECX_00;
  }
  pdVar4 = operator_new__(iVar1 << 3);
  uVar8 = extraout_ECX_01;
  for (local_3c = 0; local_3c < iVar1; local_3c = local_3c + 1) {
    std::vector<std::string,std::allocator<std::string>>::operator[](uVar8);
    std::string::c_str(this_02);
    std::string::operator=(this_03,(char *)(psVar3 + local_3c * 4));
    pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_02);
    pdVar4[local_3c] = *pdVar5 * 100.0;
    uVar8 = extraout_ECX_03;
  }
  setElements_S(psVar3,iVar1);
  setInputCompo(pdVar4,iVar1,in_stack_00000014);
  setTemperatureBoundsInK(in_stack_00000018,in_stack_00000020,in_stack_00000028);
  std::string::string(this_04,local_2c);
  setDefaultPhases();
  std::string::~string(this_05);
  prepare();
  psolver(param_1);
  if (psVar3 != (string *)0x0) {
    local_b0 = psVar3 + *piVar2 * 4;
    psVar9 = extraout_ECX_04;
    while (psVar3 != local_b0) {
      local_b0 = local_b0 + -4;
      std::string::~string(psVar9);
      psVar9 = extraout_ECX_05;
    }
    operator_delete__(piVar2);
  }
  if (pdVar4 != (double *)0x0) {
    operator_delete__(pdVar4);
  }
  poVar6 = std::operator<<((ostream *)&std::cout,"Scheil.out generation completes.");
  p_Var7 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_06,(_func_ostream_ptr_ostream_ptr *)poVar6);
  std::ostream::operator<<(this_07,p_Var7);
  __Unwind_SjLj_Unregister();
  return 0;
}

