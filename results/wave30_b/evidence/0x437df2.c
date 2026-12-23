// rea decompile_all
// name: dGrowthCalc
// address: 0x437df2
// body: available
// range: 0x437df2-0x437ed2 inclusive
// range: 0x437f02-0x437f18 inclusive
// range: 0x437f5e-0x437ff4 inclusive
// range: 0x438024-0x43803a inclusive
// range: 0x438080-0x438116 inclusive
// range: 0x438146-0x43815c inclusive
// range: 0x4381a2-0x43823b inclusive
// range: 0x4382e1-0x4382f7 inclusive
// range: 0x43833d-0x4383d5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* dGrowthCalc(int, int, double) */

float10 __cdecl dGrowthCalc(int param_1,int param_2,double param_3)

{
  double dVar1;
  double *pdVar2;
  uint extraout_ECX;
  uint extraout_ECX_00;
  vector<double,std::allocator<double>> *this;
  vector<double,std::allocator<double>> *this_00;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  vector<double,std::allocator<double>> *this_01;
  vector<double,std::allocator<double>> *this_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  vector<double,std::allocator<double>> *this_03;
  vector<double,std::allocator<double>> *this_04;
  uint extraout_ECX_05;
  uint extraout_ECX_06;
  vector<double,std::allocator<double>> *this_05;
  vector<double,std::allocator<double>> *this_06;
  uint extraout_ECX_07;
  uint extraout_ECX_08;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  vector local_5c [16];
  vector local_4c [24];
  double local_34;
  double local_2c;
  int local_24;
  int local_20;
  
  __Unwind_SjLj_Register();
  local_20 = param_1;
  local_24 = param_2;
  local_2c = 0.0;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::operator[](extraout_ECX);
  std::vector<double,std::allocator<double>>::vector(local_4c);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::operator[](extraout_ECX_00);
  std::vector<double,std::allocator<double>>::vector(local_5c);
  fVar3 = (float10)dLinInter();
  local_34 = (double)fVar3;
  std::vector<double,std::allocator<double>>::~vector(this);
  std::vector<double,std::allocator<double>>::~vector(this_00);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::operator[](extraout_ECX_01);
  std::vector<double,std::allocator<double>>::vector(local_5c);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::operator[](extraout_ECX_02);
  std::vector<double,std::allocator<double>>::vector(local_4c);
  fVar3 = (float10)dLinInter();
  std::vector<double,std::allocator<double>>::~vector(this_01);
  std::vector<double,std::allocator<double>>::~vector(this_02);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::operator[](extraout_ECX_03);
  std::vector<double,std::allocator<double>>::vector(local_5c);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::operator[](extraout_ECX_04);
  std::vector<double,std::allocator<double>>::vector(local_4c);
  fVar4 = (float10)dLinInter();
  std::vector<double,std::allocator<double>>::~vector(this_03);
  std::vector<double,std::allocator<double>>::~vector(this_04);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::operator[](extraout_ECX_05);
  std::vector<double,std::allocator<double>>::vector(local_5c);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::operator[](extraout_ECX_06);
  std::vector<double,std::allocator<double>>::vector(local_4c);
  dLinInter();
  std::vector<double,std::allocator<double>>::~vector(this_05);
  std::vector<double,std::allocator<double>>::~vector(this_06);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::operator[](extraout_ECX_07);
  pdVar2 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_08);
  dVar1 = *pdVar2;
  fVar5 = (float10)exp();
  dVar1 = (double)(((fVar5 * (float10)(dVar1 * (double)fVar4) * (float10)(double)fVar3) /
                   (float10)8.3144) / (float10)param_3);
  local_2c = dVar1;
  __Unwind_SjLj_Unregister();
  return (float10)dVar1;
}

