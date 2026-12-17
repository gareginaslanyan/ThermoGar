// rea decompile_all
// name: getSummaryOut
// address: 0x423de2
// body: available
// range: 0x423de2-0x423f96 inclusive
// range: 0x424063-0x4240ba inclusive
// range: 0x424100-0x4241c2 inclusive
// range: 0x424281-0x424431 inclusive
// range: 0x4244f0-0x42458b inclusive
// range: 0x424647-0x42478f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getSummaryOut(char*, std::string, std::vector<std::string, std::allocator<std::string > >,
   std::vector<double, std::allocator<double> >, std::vector<std::string, std::allocator<std::string
   > >, int, int, double, double, double, bool, bool) */

undefined4 __cdecl getSummaryOut(char *param_1)

{
  int iVar1;
  int *piVar2;
  double *pdVar3;
  double *pdVar4;
  int *piVar5;
  ostream *poVar6;
  _func_ostream_ptr_ostream_ptr *p_Var7;
  string *this;
  string *this_00;
  vector<std::string,std::allocator<std::string>> *this_01;
  vector<double,std::allocator<double>> *this_02;
  vector<std::string,std::allocator<std::string>> *this_03;
  string *this_04;
  string *this_05;
  vector<std::string,std::allocator<std::string>> *this_06;
  string *extraout_ECX;
  string *extraout_ECX_00;
  uint extraout_ECX_01;
  uint uVar8;
  string *this_07;
  string *this_08;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  vector<std::string,std::allocator<std::string>> *this_09;
  string *extraout_ECX_04;
  string *extraout_ECX_05;
  string *this_10;
  string *this_11;
  string *extraout_ECX_06;
  string *this_12;
  string *extraout_ECX_07;
  string *extraout_ECX_08;
  string *extraout_ECX_09;
  string *extraout_ECX_10;
  string *psVar9;
  string *extraout_ECX_11;
  ostream *this_13;
  ostream *this_14;
  string *psVar10;
  int *piVar11;
  int in_stack_00000018;
  int in_stack_0000001c;
  double in_stack_00000020;
  double in_stack_00000028;
  double in_stack_00000030;
  char in_stack_00000038;
  char in_stack_0000003c;
  int *local_140;
  string *local_13c;
  int local_128;
  int local_fc;
  undefined4 local_bc;
  int local_84;
  int local_7c;
  string local_6c [16];
  vector local_5c [16];
  vector local_4c [16];
  vector local_3c [30];
  char local_1e;
  char local_1d;
  
  local_1d = in_stack_00000038;
  local_1e = in_stack_0000003c;
  __Unwind_SjLj_Register();
  if (local_1e == '\0') {
    std::vector<std::string,std::allocator<std::string>>::vector(local_3c);
    std::vector<double,std::allocator<double>>::vector(local_4c);
    std::vector<std::string,std::allocator<std::string>>::vector(local_5c);
    std::string::string(this,local_6c);
    local_bc = getSummaryOut();
    std::string::~string(this_00);
    std::vector<std::string,std::allocator<std::string>>::~vector(this_01);
    std::vector<double,std::allocator<double>>::~vector(this_02);
    std::vector<std::string,std::allocator<std::string>>::~vector(this_03);
  }
  else {
    setDefaults();
    if (local_1d == '\0') {
      setPBSearchOff();
    }
    setCalcType(in_stack_00000018);
    std::string::string(this_04,local_6c);
    setMatType_S();
    std::string::~string(this_05);
    readThermoDatabase();
    iVar1 = std::vector<std::string,std::allocator<std::string>>::size(this_06);
    piVar2 = operator_new__(iVar1 * 4 + 4);
    psVar10 = (string *)(piVar2 + 1);
    *piVar2 = iVar1;
    psVar9 = extraout_ECX;
    local_fc = iVar1;
    while (local_fc = local_fc + -1, local_fc != -1) {
      std::string::string(psVar9);
      psVar9 = extraout_ECX_00;
    }
    pdVar3 = operator_new__(iVar1 << 3);
    uVar8 = extraout_ECX_01;
    for (local_7c = 0; local_7c < iVar1; local_7c = local_7c + 1) {
      std::vector<std::string,std::allocator<std::string>>::operator[](uVar8);
      std::string::c_str(this_07);
      std::string::operator=(this_08,(char *)(psVar10 + local_7c * 4));
      pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_02);
      pdVar3[local_7c] = *pdVar4 * 100.0;
      uVar8 = extraout_ECX_03;
    }
    setElements_S(psVar10,iVar1);
    setInputCompo(pdVar3,iVar1,in_stack_0000001c);
    setTemperatureBoundsInK(in_stack_00000020,in_stack_00000028,in_stack_00000030);
    iVar1 = std::vector<std::string,std::allocator<std::string>>::size(this_09);
    piVar5 = operator_new__(iVar1 * 4 + 4);
    piVar11 = piVar5 + 1;
    *piVar5 = iVar1;
    psVar9 = extraout_ECX_04;
    local_128 = iVar1;
    while (local_128 = local_128 + -1, local_128 != -1) {
      std::string::string(psVar9);
      psVar9 = extraout_ECX_05;
    }
    for (local_84 = 0; local_84 < iVar1; local_84 = local_84 + 1) {
      std::vector<std::string,std::allocator<std::string>>::operator[]((uint)psVar9);
      std::string::c_str(this_10);
      std::string::operator=(this_11,(char *)(piVar11 + local_84));
      psVar9 = extraout_ECX_06;
    }
    std::string::string(psVar9,local_6c);
    excludePhases();
    std::string::~string(this_12);
    prepare();
    psolver(param_1);
    psVar9 = extraout_ECX_07;
    if (psVar10 != (string *)0x0) {
      local_13c = psVar10 + *piVar2 * 4;
      while (psVar10 != local_13c) {
        local_13c = local_13c + -4;
        std::string::~string(psVar9);
        psVar9 = extraout_ECX_08;
      }
      operator_delete__(piVar2);
      psVar9 = extraout_ECX_09;
    }
    if (pdVar3 != (double *)0x0) {
      operator_delete__(pdVar3);
      psVar9 = extraout_ECX_10;
    }
    if (piVar11 != (int *)0x0) {
      local_140 = piVar11 + *piVar5;
      while (piVar11 != local_140) {
        local_140 = local_140 + -1;
        std::string::~string(psVar9);
        psVar9 = extraout_ECX_11;
      }
      operator_delete__(piVar5);
    }
    poVar6 = std::operator<<((ostream *)&std::cout,"summary.out generation completes.");
    p_Var7 = (_func_ostream_ptr_ostream_ptr *)
             std::ostream::operator<<(this_13,(_func_ostream_ptr_ostream_ptr *)poVar6);
    std::ostream::operator<<(this_14,p_Var7);
    local_bc = 0;
  }
  __Unwind_SjLj_Unregister();
  return local_bc;
}

