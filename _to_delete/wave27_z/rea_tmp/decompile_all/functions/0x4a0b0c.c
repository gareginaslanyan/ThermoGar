// rea decompile_all
// name: std::filebuf::filebuf
// address: 0x4a0b0c
// body: available
// range: 0x4a0b0c-0x4a0cbe inclusive
// range: 0x4a0d1c-0x4a0d30 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::filebuf() */

void __thiscall std::filebuf::filebuf(filebuf *this)

{
  id *this_00;
  int iVar1;
  bool bVar2;
  uint uVar3;
  id *this_01;
  locale *in_stack_00000004;
  
  __Unwind_SjLj_Register();
  *(undefined ***)in_stack_00000004 = &PTR__streambuf_004c6440;
  *(undefined4 *)(in_stack_00000004 + 4) = 0;
  *(undefined4 *)(in_stack_00000004 + 8) = 0;
  *(undefined4 *)(in_stack_00000004 + 0xc) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x10) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x14) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x18) = 0;
  locale::locale(in_stack_00000004);
  *(undefined ***)in_stack_00000004 = &PTR__filebuf_004c62b0;
  *(undefined4 *)(in_stack_00000004 + 0x20) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x24) = 0;
  __basic_file<char>::__basic_file((__gthread_mutex_t *)(in_stack_00000004 + 0x28));
  *(undefined4 *)(in_stack_00000004 + 0x30) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x34) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x38) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x3c) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x40) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x44) = 0x200;
  in_stack_00000004[0x48] = (locale)0x0;
  in_stack_00000004[0x49] = (locale)0x0;
  in_stack_00000004[0x4a] = (locale)0x0;
  in_stack_00000004[0x4b] = (locale)0x0;
  *(undefined4 *)(in_stack_00000004 + 0x4c) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x50) = 0;
  in_stack_00000004[0x54] = (locale)0x0;
  *(undefined4 *)(in_stack_00000004 + 0x58) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x5c) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x60) = 0;
  *(undefined4 *)(in_stack_00000004 + 100) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x68) = 0;
  uVar3 = locale::id::_M_id(this_01);
  bVar2 = false;
  this_00 = *(id **)(*(int *)(in_stack_00000004 + 0x1c) + 4);
  if ((uVar3 < *(uint *)(*(int *)(in_stack_00000004 + 0x1c) + 8)) &&
     (*(int *)(this_00 + uVar3 * 4) != 0)) {
    bVar2 = true;
  }
  if (bVar2) {
    uVar3 = locale::id::_M_id(this_00);
    iVar1 = *(int *)(*(int *)(in_stack_00000004 + 0x1c) + 4);
    if ((*(uint *)(*(int *)(in_stack_00000004 + 0x1c) + 8) <= uVar3) ||
       (*(int *)(iVar1 + uVar3 * 4) == 0)) {
      __throw_bad_cast();
    }
    *(undefined4 *)(in_stack_00000004 + 0x58) = *(undefined4 *)(iVar1 + uVar3 * 4);
  }
  __Unwind_SjLj_Unregister();
  return;
}

