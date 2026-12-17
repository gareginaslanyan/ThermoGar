// rea decompile_all
// name: std::fstream::fstream
// address: 0x4a14bc
// body: available
// range: 0x4a14bc-0x4a161e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::fstream::fstream(char const*, std::_Ios_Openmode) */

void __thiscall std::fstream::fstream(undefined4 param_1_00,ios *param_1,int *param_3)

{
  int iVar1;
  
  __Unwind_SjLj_Register();
  iVar1 = param_3[2];
  *(int *)param_1 = iVar1;
  *(int *)(param_1 + *(int *)(iVar1 + -0xc)) = param_3[3];
  *(undefined4 *)(param_1 + 4) = 0;
  iVar1 = param_3[4];
  *(int *)(param_1 + 8) = iVar1;
  *(int *)(param_1 + *(int *)(iVar1 + -0xc) + 8) = param_3[5];
  iVar1 = param_3[1];
  *(int *)param_1 = iVar1;
  *(int *)(param_1 + *(int *)(iVar1 + -0xc)) = param_3[6];
  *(int *)(param_1 + 8) = param_3[7];
  ios::init(param_1,(streambuf *)(param_1 + *(int *)(*(int *)param_1 + -0xc)));
  iVar1 = *param_3;
  *(int *)param_1 = iVar1;
  *(int *)(param_1 + *(int *)(iVar1 + -0xc)) = param_3[8];
  *(int *)(param_1 + 8) = param_3[9];
  filebuf::filebuf((filebuf *)(param_1 + 0xc));
  ios::init(param_1 + 0xc,(streambuf *)(param_1 + *(int *)(*(int *)param_1 + -0xc)));
  iVar1 = filebuf::open();
  if (iVar1 == 0) {
    ios::clear();
  }
  __Unwind_SjLj_Unregister();
  return;
}

