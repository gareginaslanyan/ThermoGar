// rea decompile_all
// name: std::filebuf::_M_destroy_internal_buffer
// address: 0x49efec
// body: available
// range: 0x49efec-0x49f034 inclusive
// range: 0x49f03c-0x49f078 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::_M_destroy_internal_buffer() */

void * __thiscall std::filebuf::_M_destroy_internal_buffer(filebuf *this)

{
  int in_stack_00000004;
  void *in_stack_fffffff4;
  void *pvVar1;
  void *pvVar2;
  
  pvVar2 = in_stack_fffffff4;
  if (*(char *)(in_stack_00000004 + 0x48) != '\0') {
    pvVar2 = *(void **)(in_stack_00000004 + 0x40);
    if (pvVar2 == (void *)0x0) {
      *(undefined4 *)(in_stack_00000004 + 0x40) = 0;
      *(undefined1 *)(in_stack_00000004 + 0x48) = 0;
      pvVar2 = in_stack_fffffff4;
    }
    else {
      operator_delete__(pvVar2);
      *(undefined4 *)(in_stack_00000004 + 0x40) = 0;
      *(undefined1 *)(in_stack_00000004 + 0x48) = 0;
    }
  }
  pvVar1 = *(void **)(in_stack_00000004 + 0x5c);
  if (pvVar1 == (void *)0x0) {
    *(undefined4 *)(in_stack_00000004 + 0x5c) = 0;
    *(undefined4 *)(in_stack_00000004 + 0x60) = 0;
    *(undefined4 *)(in_stack_00000004 + 100) = 0;
    *(undefined4 *)(in_stack_00000004 + 0x68) = 0;
    return pvVar2;
  }
  operator_delete__(pvVar1);
  *(undefined4 *)(in_stack_00000004 + 0x5c) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x60) = 0;
  *(undefined4 *)(in_stack_00000004 + 100) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x68) = 0;
  return pvVar1;
}

