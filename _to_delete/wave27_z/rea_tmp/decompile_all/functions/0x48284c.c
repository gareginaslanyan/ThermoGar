// rea decompile_all
// name: std::collate<char>::do_compare
// address: 0x48284c
// body: available
// range: 0x48284c-0x4829b9 inclusive
// range: 0x482a13-0x482ae2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::collate<char>::do_compare(char const*, char const*, char const*, char const*) const */

int __thiscall
std::collate<char>::do_compare
          (collate<char> *this,char *param_1,char *param_2,char *param_3,char *param_4)

{
  int iVar1;
  int iVar2;
  string *this_00;
  string *this_01;
  collate<char> *this_02;
  string *this_03;
  string *this_04;
  string *this_05;
  string *this_06;
  string *this_07;
  string *this_08;
  collate<char> *pcVar3;
  allocator *in_stack_00000014;
  int local_98;
  collate<char> *local_90;
  int local_84;
  int local_4c [8];
  collate<char> *local_2c [7];
  
  __Unwind_SjLj_Register();
  std::string::string<char_const*>(this_00,(char *)local_2c,param_2,(allocator *)param_3);
  std::string::string<char_const*>(this_01,(char *)local_4c,param_4,in_stack_00000014);
  this_02 = *(collate<char> **)(local_2c[0] + -0xc);
  local_90 = local_2c[0];
  local_98 = local_4c[0];
  pcVar3 = local_2c[0] + (int)this_02;
  iVar1 = local_4c[0] + *(int *)(local_4c[0] + -0xc);
  do {
    local_84 = _M_compare(this_02,param_1,(char *)local_90);
    if (local_84 != 0) {
      std::string::~string(this_03);
      std::string::~string(this_05);
LAB_00482a40:
      __Unwind_SjLj_Unregister();
      return local_84;
    }
    iVar2 = strlen();
    local_90 = local_90 + iVar2;
    iVar2 = strlen();
    local_98 = local_98 + iVar2;
    if (local_98 == iVar1 && local_90 == pcVar3) {
      std::string::~string(this_04);
      std::string::~string(this_06);
      local_84 = 0;
      goto LAB_00482a40;
    }
    if (local_90 == pcVar3) {
      std::string::~string(this_04);
      std::string::~string(this_07);
      local_84 = -1;
      goto LAB_00482a40;
    }
    if (local_98 == iVar1) {
      std::string::~string(this_04);
      std::string::~string(this_08);
      local_84 = 1;
      goto LAB_00482a40;
    }
    local_90 = local_90 + 1;
    local_98 = local_98 + 1;
    this_02 = (collate<char> *)this_04;
  } while( true );
}

