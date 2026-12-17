// rea decompile_all
// name: std::filebuf::showmanyc
// address: 0x4a035c
// body: available
// range: 0x4a035c-0x4a0446 inclusive
// range: 0x4a0476-0x4a0486 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::showmanyc() */

int __thiscall std::filebuf::showmanyc(filebuf *this)

{
  char cVar1;
  int iVar2;
  __basic_file<char> *this_00;
  int in_stack_00000004;
  int *local_6c [6];
  int local_54;
  int *local_50;
  int local_4c;
  int local_48;
  int local_44 [6];
  code *local_2c;
  undefined **local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_1c = (undefined1 *)local_6c;
  local_24 = auStack_18 + 8;
  local_48 = in_stack_00000004;
  local_6c[0] = local_44;
  local_2c = ___gxx_personality_sj0;
  local_28 = &PTR_DAT_004b8c94;
  local_20 = &DAT_004a044c;
  __Unwind_SjLj_Register();
  local_4c = -1;
  if ((*(byte *)(local_48 + 0x30) & 8) != 0) {
    local_44[1] = 1;
    local_6c[0] = (int *)(local_48 + 0x28);
    cVar1 = __basic_file<char>::is_open(this_00);
    if (cVar1 != '\0') {
      local_50 = *(int **)(local_48 + 0x58);
      local_4c = *(int *)(local_48 + 0xc) - *(int *)(local_48 + 8);
      if (local_50 == (int *)0x0) {
        local_44[1] = 0xffffffff;
        __throw_bad_cast();
      }
      local_6c[0] = local_50;
      iVar2 = (**(code **)(*local_50 + 0x14))();
      if (-1 < iVar2) {
        local_44[1] = 0xffffffff;
        local_6c[0] = (int *)(local_48 + 0x28);
        local_54 = __basic_file<char>::showmanyc();
        local_6c[0] = *(int **)(local_48 + 0x58);
        iVar2 = (**(code **)(*local_6c[0] + 0x20))();
        local_4c = local_4c + local_54 / iVar2;
      }
    }
  }
  local_6c[0] = local_44;
  __Unwind_SjLj_Unregister();
  return local_4c;
}

