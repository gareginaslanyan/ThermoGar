// rea decompile_all
// name: std::fstream::fstream
// address: 0x4a131c
// body: available
// range: 0x4a131c-0x4a143c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::fstream::fstream() */

void __thiscall std::fstream::fstream(fstream *this)

{
  ios *this_00;
  undefined4 *in_stack_00000004;
  
  __Unwind_SjLj_Register();
  ios_base::ios_base((ios_base *)(in_stack_00000004 + 0x1e));
  in_stack_00000004[0x1e] = &PTR__ios_004c68c0;
  *(undefined1 *)(in_stack_00000004 + 0x3b) = 0;
  in_stack_00000004[0x3e] = 0;
  in_stack_00000004[0x3f] = 0;
  in_stack_00000004[0x3a] = 0;
  *(undefined1 *)((int)in_stack_00000004 + 0xed) = 0;
  in_stack_00000004[0x3c] = 0;
  in_stack_00000004[0x3d] = 0;
  *in_stack_00000004 = &PTR__istream_004c5118;
  in_stack_00000004[0x1e] = &PTR__istream_004c512c;
  in_stack_00000004[1] = 0;
  in_stack_00000004[2] = &PTR__ostream_004c5158;
  in_stack_00000004[0x1e] = &PTR__ostream_004c516c;
  *in_stack_00000004 = &PTR__iostream_004c50d8;
  in_stack_00000004[0x1e] = &PTR__iostream_004c5100;
  *in_stack_00000004 = &PTR__fstream_004c62f4;
  in_stack_00000004[2] = &PTR__fstream_004c6308;
  in_stack_00000004[0x1e] = &PTR__fstream_004c631c;
  filebuf::filebuf((filebuf *)(in_stack_00000004 + 3));
  ios::init(this_00,(streambuf *)(in_stack_00000004 + 0x1e));
  __Unwind_SjLj_Unregister();
  return;
}

