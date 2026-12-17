// rea decompile_all
// name: getPropInfo
// address: 0x421478
// body: available
// range: 0x421478-0x4214f3 inclusive
// range: 0x421539-0x4215bd inclusive
// range: 0x421603-0x421654 inclusive
// range: 0x4216c9-0x421862 inclusive
// range: 0x4218a8-0x4218c3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getPropInfo(char*, std::string, strPropInfo*, std::vector<double, std::allocator<double> >,
   std::string, std::string) */

void * __cdecl getPropInfo(void)

{
  bool bVar1;
  int iVar2;
  void *pvVar3;
  string *psVar4;
  double *pdVar5;
  double *pdVar6;
  undefined8 *puVar7;
  string *this;
  string *this_00;
  vector<double,std::allocator<double>> *this_01;
  vector<std::string,std::allocator<std::string>> *this_02;
  string *this_03;
  string *this_04;
  string *this_05;
  vector<double,std::allocator<double>> *this_06;
  string *extraout_ECX;
  string *extraout_ECX_00;
  uint extraout_ECX_01;
  string *extraout_ECX_02;
  uint extraout_ECX_03;
  string *extraout_ECX_04;
  float10 fVar8;
  char *in_stack_00000018;
  int local_60;
  int local_5c;
  int local_58;
  string local_4c [24];
  int local_34;
  int local_30;
  string local_2c [28];
  
  __Unwind_SjLj_Register();
  std::string::string(this,local_2c);
  getAllPropInfo();
  std::string::~string(this_00);
  local_30 = std::vector<double,std::allocator<double>>::size(this_01);
  local_34 = std::vector<std::string,std::allocator<std::string>>::size(this_02);
  std::operator+(local_4c,in_stack_00000018);
  std::operator+(local_2c,local_4c);
  std::string::~string(this_03);
  trim(local_4c);
  std::string::operator=(this_04,local_2c);
  std::string::~string(this_05);
  iVar2 = std::vector<double,std::allocator<double>>::size(this_06);
  pvVar3 = operator_new__(iVar2 << 3);
  psVar4 = extraout_ECX;
  for (local_58 = 0; local_58 < local_34; local_58 = local_58 + 1) {
    psVar4 = (string *)
             std::vector<std::string,std::allocator<std::string>>::operator[]((uint)psVar4);
    bVar1 = std::operator==(psVar4,local_2c);
    psVar4 = extraout_ECX_00;
    if (bVar1) {
      for (local_5c = 0; local_5c < local_30; local_5c = local_5c + 1) {
        for (local_60 = 0; local_60 < local_30; local_60 = local_60 + 1) {
          pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)psVar4);
          pdVar6 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_01)
          ;
          fVar8 = (float10)std::abs(*pdVar5 - *pdVar6);
          psVar4 = extraout_ECX_02;
          if (fVar8 < (float10)1e-06) {
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[]((uint)extraout_ECX_02);
            puVar7 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_03);
            *(undefined8 *)(local_60 * 8 + (int)pvVar3) = *puVar7;
            psVar4 = extraout_ECX_04;
          }
        }
      }
    }
  }
  std::string::~string(psVar4);
  __Unwind_SjLj_Unregister();
  return pvVar3;
}

