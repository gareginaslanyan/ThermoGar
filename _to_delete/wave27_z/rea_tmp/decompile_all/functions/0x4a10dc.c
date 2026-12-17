// rea decompile_all
// name: std::fstream::fstream
// address: 0x4a10dc
// body: available
// range: 0x4a10dc-0x4a1262 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::fstream::fstream(char const*, std::_Ios_Openmode) */

void __thiscall std::fstream::fstream(undefined4 param_1_00,ios *param_1)

{
  int iVar1;
  filebuf *this;
  ios *this_00;
  
  __Unwind_SjLj_Register();
  ios_base::ios_base((ios_base *)(param_1 + 0x78));
  param_1[0xec] = (ios)0x0;
  *(undefined ***)(param_1 + 0x78) = &PTR__ios_004c68c0;
  *(undefined4 *)(param_1 + 0xfc) = 0;
  *(undefined4 *)(param_1 + 0xe8) = 0;
  param_1[0xed] = (ios)0x0;
  *(undefined4 *)(param_1 + 0xf0) = 0;
  *(undefined4 *)(param_1 + 0xf4) = 0;
  *(undefined4 *)(param_1 + 0xf8) = 0;
  *(undefined ***)param_1 = &PTR__istream_004c5118;
  *(undefined ***)(param_1 + 0x78) = &PTR__istream_004c512c;
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined ***)(param_1 + 8) = &PTR__ostream_004c5158;
  *(undefined ***)(param_1 + 0x78) = &PTR__ostream_004c516c;
  *(undefined ***)param_1 = &PTR__iostream_004c50d8;
  *(undefined ***)(param_1 + 0x78) = &PTR__iostream_004c5100;
  *(undefined ***)(param_1 + 8) = &PTR__iostream_004c50ec;
  ios::init(param_1,(streambuf *)(param_1 + *(int *)(*(int *)param_1 + -0xc)));
  *(undefined ***)param_1 = &PTR__fstream_004c62f4;
  *(undefined ***)(param_1 + 8) = &PTR__fstream_004c6308;
  *(undefined ***)(param_1 + 0x78) = &PTR__fstream_004c631c;
  filebuf::filebuf(this);
  ios::init(this_00,(streambuf *)(param_1 + 0x78));
  iVar1 = filebuf::open();
  if (iVar1 == 0) {
    ios::clear();
  }
  __Unwind_SjLj_Unregister();
  return;
}

