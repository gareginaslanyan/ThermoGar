// rea decompile_all
// name: strOnePhaseInfo::~strOnePhaseInfo
// address: 0x47cd00
// body: available
// range: 0x47cd00-0x47cd4b inclusive
// range: 0x47cdac-0x47cdc2 inclusive
// range: 0x47cde6-0x47cdfc inclusive
// range: 0x47ce20-0x47ce36 inclusive
// range: 0x47ce5a-0x47ce70 inclusive
// range: 0x47ce94-0x47ceaa inclusive
// range: 0x47cedb-0x47ceff inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* strOnePhaseInfo::~strOnePhaseInfo() */

void __thiscall strOnePhaseInfo::~strOnePhaseInfo(strOnePhaseInfo *this)

{
  vector<double,std::allocator<double>> *this_00;
  vector<std::string,std::allocator<std::string>> *this_01;
  vector<double,std::allocator<double>> *this_02;
  vector<double,std::allocator<double>> *this_03;
  vector<std::string,std::allocator<std::string>> *this_04;
  string *this_05;
  string *this_06;
  int in_stack_00000004;
  undefined1 *local_7c [14];
  undefined1 local_44 [4];
  undefined4 local_40;
  code *local_2c;
  undefined *local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_1c = (undefined1 *)local_7c;
  local_2c = ___gxx_personality_sj0;
  local_28 = &DAT_004b82c3;
  local_24 = auStack_18 + 8;
  local_20 = &DAT_0047cd4c;
  local_7c[0] = local_44;
  __Unwind_SjLj_Register();
  local_7c[0] = (undefined1 *)(in_stack_00000004 + 0x58);
  local_40 = 1;
  std::vector<double,std::allocator<double>>::~vector(this_00);
  local_7c[0] = (undefined1 *)(in_stack_00000004 + 0x4c);
  local_40 = 2;
  std::vector<std::string,std::allocator<std::string>>::~vector(this_01);
  local_7c[0] = (undefined1 *)(in_stack_00000004 + 0x28);
  local_40 = 3;
  std::vector<double,std::allocator<double>>::~vector(this_02);
  local_7c[0] = (undefined1 *)(in_stack_00000004 + 0x1c);
  local_40 = 4;
  std::vector<double,std::allocator<double>>::~vector(this_03);
  local_7c[0] = (undefined1 *)(in_stack_00000004 + 0x10);
  local_40 = 5;
  std::vector<std::string,std::allocator<std::string>>::~vector(this_04);
  local_7c[0] = (undefined1 *)(in_stack_00000004 + 4);
  local_40 = 6;
  std::string::~string(this_05);
  local_40 = 0xffffffff;
  std::string::~string(this_06);
  local_7c[0] = local_44;
  __Unwind_SjLj_Unregister();
  return;
}

