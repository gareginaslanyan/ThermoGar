// rea decompile_all
// name: calculateMs
// address: 0x4099d4
// body: available
// range: 0x4099d4-0x409a76 inclusive
// range: 0x409ab0-0x409b3e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* calculateMs(int, std::string*) */

int __cdecl calculateMs(int param_1,int param_2)

{
  int iVar1;
  sentry *psVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 uVar4;
  string *this;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  float10 fVar5;
  undefined1 auStackY_10c [128];
  undefined4 local_70;
  undefined4 local_6c;
  code *local_58;
  undefined *local_54;
  undefined1 *local_50;
  undefined *local_4c;
  undefined1 *local_48;
  int local_3c [6];
  int local_24;
  int local_20;
  undefined1 local_1c [12];
  
  local_48 = auStackY_10c + 0x80;
  local_58 = ___gxx_personality_sj0;
  local_54 = &DAT_0044c09a;
  local_50 = local_1c;
  local_4c = &DAT_00409a77;
  __Unwind_SjLj_Register(&local_70);
  local_6c = 0xffffffff;
  local_20 = operator_new__(param_1 << 3);
  uVar4 = extraout_ECX;
  for (local_24 = 0; iVar1 = local_20, local_24 < param_1; local_24 = local_24 + 1) {
    local_6c = 0xffffffff;
    std::string::string(uVar4,local_3c,(int *)(local_24 * 4 + param_2));
    local_6c = 1;
    fVar5 = calculateMs(local_3c);
    *(double *)(local_24 * 8 + local_20) = (double)fVar5;
    local_6c = 0xffffffff;
    std::string::~string(this,local_3c);
    psVar2 = std::operator<<((sentry *)&std::cout,(int *)(local_24 * 4 + param_2));
    psVar2 = std::operator<<(psVar2,"  ");
    piVar3 = std::ostream::operator<<(psVar2,(int *)psVar2);
    std::ostream::operator<<(extraout_ECX_00,piVar3,std::endl<char,std::char_traits<char>>);
    uVar4 = extraout_ECX_01;
  }
  __Unwind_SjLj_Unregister(&local_70);
  return iVar1;
}

