// rea decompile_all
// name: Rijndael::init
// address: 0x4377c8
// body: available
// range: 0x4377c8-0x437952 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* Rijndael::init(Rijndael::Mode, Rijndael::Direction, unsigned char const*, Rijndael::KeyLength,
   unsigned char*) */

undefined4 __thiscall
Rijndael::init(Rijndael *this,unsigned_char *param_2,int param_3,int param_4,int param_5,int param_6
              ,int param_7)

{
  Rijndael *this_00;
  undefined4 local_44;
  uint local_40;
  Rijndael local_3c [44];
  Rijndael *local_10;
  Rijndael local_c [8];
  
  *(undefined4 *)param_2 = 1;
  if (((param_3 != 1) && (param_3 != 0)) && (param_3 != 2)) {
    return 0xffffffff;
  }
  *(int *)(param_2 + 4) = param_3;
  if ((param_4 != 0) && (param_4 != 1)) {
    return 0xfffffffe;
  }
  *(int *)(param_2 + 8) = param_4;
  if (param_7 == 0) {
    for (local_10 = (Rijndael *)0x0; (int)local_10 < 0x10;
        local_10 = (Rijndael *)((int)local_10 + 1)) {
      param_2[(int)local_10 + 0xc] = (unsigned_char)0x0;
    }
  }
  else {
    for (local_10 = (Rijndael *)0x0; (int)local_10 < 0x10; local_10 = local_10 + 1) {
      *(Rijndael *)(param_2 + 0xc + (int)local_10) = local_10[param_7];
      this = local_10;
    }
  }
  if (param_6 == 1) {
    local_10 = (Rijndael *)0x18;
    *(undefined4 *)(param_2 + 0x1c) = 0xc;
LAB_004378cf:
    if (param_5 == 0) {
      local_44 = 0xfffffffc;
    }
    else {
      for (local_40 = 0; local_40 < local_10; local_40 = local_40 + 1) {
        this = local_c;
        this[(local_40 & 3) + (local_40 & 0xfffffffc) + -0x30] = *(Rijndael *)(local_40 + param_5);
      }
      keySched(this,param_2);
      if (*(int *)(param_2 + 8) == 1) {
        keyEncToDec(this_00);
      }
      *(undefined4 *)param_2 = 0;
      local_44 = 0;
    }
  }
  else {
    if (param_6 < 2) {
      if (param_6 == 0) {
        local_10 = (Rijndael *)0x10;
        *(undefined4 *)(param_2 + 0x1c) = 10;
        goto LAB_004378cf;
      }
    }
    else if (param_6 == 2) {
      local_10 = (Rijndael *)0x20;
      *(undefined4 *)(param_2 + 0x1c) = 0xe;
      goto LAB_004378cf;
    }
    local_44 = 0xfffffffd;
  }
  return local_44;
}

