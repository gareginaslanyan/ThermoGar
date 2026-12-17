// rea decompile_all
// name: std::filebuf::close
// address: 0x49f2ec
// body: available
// range: 0x49f2ec-0x49f368 inclusive
// range: 0x49f3a2-0x49f41d inclusive
// range: 0x49f430-0x49f456 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::close() */

filebuf * __thiscall std::filebuf::close(filebuf *this)

{
  undefined4 uVar1;
  char cVar2;
  int iVar3;
  __basic_file<char> *this_00;
  __basic_file<char> *this_01;
  filebuf *this_02;
  filebuf *in_stack_00000004;
  filebuf *local_6c [7];
  char local_4d;
  filebuf *local_4c;
  filebuf *local_48;
  filebuf local_44 [4];
  undefined4 local_40;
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
  local_28 = &PTR_DAT_004b8c58;
  local_20 = &DAT_0049f36c;
  __Unwind_SjLj_Register();
  local_4c = (filebuf *)0x0;
  local_40 = 2;
  local_6c[0] = local_48 + 0x28;
  cVar2 = __basic_file<char>::is_open(this_00);
  if (cVar2 != '\0') {
    local_4d = '\0';
    local_40 = 1;
    local_6c[0] = local_48;
    cVar2 = _M_terminate_output(local_48);
    if (cVar2 == '\0') {
      local_4d = '\x01';
    }
    *(undefined4 *)(local_48 + 0x30) = 0;
    local_48[0x54] = (filebuf)0x0;
    local_6c[0] = local_48;
    _M_destroy_internal_buffer(this_02);
    uVar1 = *(undefined4 *)(local_48 + 0x40);
    local_48[0x49] = (filebuf)0x0;
    local_48[0x4a] = (filebuf)0x0;
    *(undefined4 *)(local_48 + 4) = uVar1;
    *(undefined4 *)(local_48 + 8) = uVar1;
    *(undefined4 *)(local_48 + 0xc) = uVar1;
    *(undefined4 *)(local_48 + 0x14) = 0;
    *(undefined4 *)(local_48 + 0x10) = 0;
    *(undefined4 *)(local_48 + 0x38) = *(undefined4 *)(local_48 + 0x34);
    *(undefined4 *)(local_48 + 0x3c) = *(undefined4 *)(local_48 + 0x34);
    local_6c[0] = local_48 + 0x28;
    *(undefined4 *)(local_48 + 0x18) = 0;
    local_40 = 3;
    iVar3 = __basic_file<char>::close(this_01);
    if (iVar3 == 0) {
      local_4d = '\x01';
    }
    if (local_4d == '\0') {
      local_4c = local_48;
    }
  }
  local_6c[0] = local_44;
  __Unwind_SjLj_Unregister();
  return local_4c;
}

