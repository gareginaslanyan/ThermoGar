// rea decompile_all
// name: std::fstream::~fstream
// address: 0x4a192c
// body: available
// range: 0x4a192c-0x4a19e4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::fstream::~fstream() */

void __thiscall std::fstream::~fstream(fstream *this)

{
  filebuf *this_00;
  iostream *this_01;
  ios_base *this_02;
  undefined4 *in_stack_00000004;
  undefined4 *local_5c;
  undefined **local_58;
  undefined4 *local_48;
  undefined4 local_44;
  undefined4 local_40;
  code *local_2c;
  undefined *local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_1c = (undefined1 *)&local_5c;
  local_24 = auStack_18 + 8;
  local_48 = in_stack_00000004;
  local_5c = &local_44;
  local_2c = ___gxx_personality_sj0;
  local_28 = &DAT_004b8ce1;
  local_20 = &DAT_004a19ec;
  __Unwind_SjLj_Register();
  *local_48 = &PTR__fstream_004c62f4;
  local_48[0x1e] = &PTR__fstream_004c631c;
  local_48[2] = &PTR__fstream_004c6308;
  local_5c = local_48 + 3;
  local_40 = 1;
  filebuf::~filebuf(this_00);
  local_40 = 2;
  local_58 = &PTR_PTR_004c5eac;
  local_5c = local_48;
  iostream::~iostream(this_01);
  local_48[0x1e] = &PTR__ios_004c68c0;
  local_5c = local_48 + 0x1e;
  local_40 = 0xffffffff;
  ios_base::~ios_base(this_02);
  local_5c = &local_44;
  __Unwind_SjLj_Unregister();
  return;
}

