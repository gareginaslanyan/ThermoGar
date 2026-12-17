// rea decompile_all
// name: std::ofstream::ofstream
// address: 0x4a267c
// body: available
// range: 0x4a267c-0x4a27a5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ofstream::ofstream(char const*, std::_Ios_Openmode) */

void __thiscall std::ofstream::ofstream(undefined4 param_1_00,undefined4 *param_1)

{
  int iVar1;
  ios *this;
  
  __Unwind_SjLj_Register();
  ios_base::ios_base((ios_base *)(param_1 + 0x1c));
  *(undefined1 *)(param_1 + 0x39) = 0;
  param_1[0x1c] = &PTR__ios_004c68c0;
  param_1[0x3c] = 0;
  param_1[0x38] = 0;
  *(undefined1 *)((int)param_1 + 0xe5) = 0;
  param_1[0x3a] = 0;
  param_1[0x3b] = 0;
  param_1[0x3d] = 0;
  *param_1 = &PTR__ostream_004c51d8;
  param_1[0x1c] = &PTR__ostream_004c51ec;
  *param_1 = &PTR__ofstream_004c638c;
  param_1[0x1c] = &PTR__ofstream_004c63a0;
  filebuf::filebuf((filebuf *)(param_1 + 1));
  ios::init(this,(streambuf *)(param_1 + 0x1c));
  iVar1 = filebuf::open();
  if (iVar1 == 0) {
    ios::clear();
  }
  __Unwind_SjLj_Unregister();
  return;
}

