// rea decompile_all
// name: __gnu_cxx::stdio_filebuf<char,std::char_traits<char>>::stdio_filebuf
// address: 0x47ec68
// body: available
// range: 0x47ec68-0x47ed52 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __gnu_cxx::stdio_filebuf<char, std::char_traits<char> >::stdio_filebuf(_iobuf*,
   std::_Ios_Openmode, unsigned int) */

void __thiscall
__gnu_cxx::stdio_filebuf<char,std::char_traits<char>>::stdio_filebuf
          (undefined4 param_1_00,undefined4 *param_1,undefined4 param_3,undefined4 param_4,
          undefined4 param_5)

{
  undefined4 uVar1;
  char cVar2;
  filebuf *this;
  __basic_file<char> *this_00;
  filebuf *this_01;
  undefined4 *local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 *local_4c;
  undefined4 *local_48;
  undefined4 local_44;
  undefined4 local_40;
  code *local_2c;
  undefined **local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_24 = auStack_18 + 8;
  local_1c = (undefined1 *)&local_6c;
  local_2c = ___gxx_personality_sj0;
  local_48 = param_1;
  local_6c = &local_44;
  local_28 = &PTR_DAT_004b92d0;
  local_20 = &DAT_0047ed58;
  __Unwind_SjLj_Register();
  local_40 = 0xffffffff;
  local_6c = local_48;
  std::filebuf::filebuf(this);
  *local_48 = &PTR__stdio_filebuf_004c5fd0;
  local_6c = local_48 + 10;
  local_64 = param_4;
  local_68 = param_3;
  local_40 = 3;
  local_4c = local_6c;
  std::__basic_file<char>::sys_open();
  local_40 = 2;
  local_6c = local_4c;
  cVar2 = std::__basic_file<char>::is_open(this_00);
  if (cVar2 != '\0') {
    local_48[0xc] = param_4;
    local_48[0x11] = param_5;
    local_6c = local_48;
    local_40 = 3;
    std::filebuf::_M_allocate_internal_buffer(this_01);
    *(undefined1 *)((int)local_48 + 0x49) = 0;
    *(undefined1 *)((int)local_48 + 0x4a) = 0;
    uVar1 = local_48[0x10];
    local_48[5] = 0;
    local_48[4] = 0;
    local_48[1] = uVar1;
    local_48[2] = uVar1;
    local_48[3] = uVar1;
    local_48[6] = 0;
  }
  local_6c = &local_44;
  __Unwind_SjLj_Unregister();
  return;
}

