// rea decompile_all
// name: getProp1T1Ph1P
// address: 0x4210a2
// body: available
// range: 0x4210a2-0x42111d inclusive
// range: 0x421163-0x4211f0 inclusive
// range: 0x421236-0x421287 inclusive
// range: 0x4212f9-0x421416 inclusive
// range: 0x42145c-0x421477 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getProp1T1Ph1P(char*, std::string, strPropInfo*, double, std::string, std::string) */

float10 __cdecl getProp1T1Ph1P(void)

{
  bool bVar1;
  double dVar2;
  bool bVar3;
  double *pdVar4;
  string *psVar5;
  string *this;
  string *this_00;
  vector<double,std::allocator<double>> *this_01;
  vector<std::string,std::allocator<std::string>> *this_02;
  string *this_03;
  string *this_04;
  string *this_05;
  string *extraout_ECX;
  string *extraout_ECX_00;
  string *extraout_ECX_01;
  uint extraout_ECX_02;
  string *extraout_ECX_03;
  float10 fVar6;
  double in_stack_00000010;
  char *in_stack_0000001c;
  int local_58;
  int local_54;
  string local_4c [16];
  double local_3c;
  int local_34;
  int local_30;
  string local_2c [28];
  
  __Unwind_SjLj_Register();
  std::string::string(this,local_2c);
  getAllPropInfo();
  std::string::~string(this_00);
  local_30 = std::vector<double,std::allocator<double>>::size(this_01);
  local_34 = std::vector<std::string,std::allocator<std::string>>::size(this_02);
  local_3c = -1.0;
  std::operator+(local_4c,in_stack_0000001c);
  std::operator+(local_2c,local_4c);
  std::string::~string(this_03);
  trim(local_4c);
  std::string::operator=(this_04,local_2c);
  std::string::~string(this_05);
  bVar1 = false;
  local_54 = 0;
  psVar5 = extraout_ECX;
  while ((dVar2 = local_3c, local_54 < local_30 && (!bVar1))) {
    pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)psVar5);
    fVar6 = (float10)std::abs(*pdVar4 - in_stack_00000010);
    psVar5 = extraout_ECX_00;
    if (fVar6 < (float10)1e-06) {
      for (local_58 = 0; local_58 < local_34; local_58 = local_58 + 1) {
        psVar5 = (string *)
                 std::vector<std::string,std::allocator<std::string>>::operator[]((uint)psVar5);
        bVar3 = std::operator==(psVar5,local_2c);
        psVar5 = extraout_ECX_01;
        if (bVar3) {
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[]((uint)extraout_ECX_01);
          pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_02)
          ;
          local_3c = *pdVar4;
          bVar1 = true;
          psVar5 = extraout_ECX_03;
        }
      }
    }
    local_54 = local_54 + 1;
  }
  std::string::~string(psVar5);
  __Unwind_SjLj_Unregister();
  return (float10)dVar2;
}

