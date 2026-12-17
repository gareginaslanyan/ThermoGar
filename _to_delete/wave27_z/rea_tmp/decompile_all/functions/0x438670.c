// rea decompile_all
// name: Rijndael::keySched
// address: 0x438670
// body: available
// range: 0x438670-0x438981 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* Rijndael::keySched(unsigned char (*) [4]) */

void __thiscall Rijndael::keySched(Rijndael *this,unsigned_char *param_1)

{
  byte *pbVar1;
  int in_stack_00000008;
  int local_44;
  undefined4 local_40;
  byte local_3c;
  byte abStack_3b [3];
  uint local_38 [8];
  int local_18;
  int local_14;
  int local_10;
  
  local_14 = 0;
  local_18 = *(int *)(param_1 + 0x1c) + -6;
  for (local_10 = 0; local_10 < local_18; local_10 = local_10 + 1) {
    local_38[local_10 + -1] = *(uint *)(local_10 * 4 + in_stack_00000008);
  }
  local_40 = 0;
  local_44 = 0;
  local_10 = 0;
  while ((local_10 < local_18 && (local_40 <= *(uint *)(param_1 + 0x1c)))) {
    for (; (local_10 < local_18 && (local_44 < 4)); local_44 = local_44 + 1) {
      *(uint *)(param_1 + local_40 * 0x10 + local_44 * 4 + 0x20) = local_38[local_10 + -1];
      local_10 = local_10 + 1;
    }
    if (local_44 == 4) {
      local_40 = local_40 + 1;
      local_44 = 0;
    }
  }
  while (local_40 <= *(uint *)(param_1 + 0x1c)) {
    local_3c = local_3c ^ (&_S)[*(byte *)((int)local_38 + local_18 * 4 + -7)];
    abStack_3b[0] = abStack_3b[0] ^ (&_S)[*(byte *)((int)local_38 + local_18 * 4 + -6)];
    abStack_3b[1] = abStack_3b[1] ^ (&_S)[*(byte *)((int)local_38 + local_18 * 4 + -5)];
    abStack_3b[2] = abStack_3b[2] ^ (&_S)[(byte)local_38[local_18 + -2]];
    local_3c = local_3c ^ (byte)*(undefined4 *)(&_rcon + local_14 * 4);
    local_14 = local_14 + 1;
    if (local_18 == 8) {
      for (local_10 = 1; local_10 < local_18 / 2; local_10 = local_10 + 1) {
        local_38[local_10 + -1] = local_38[local_10 + -2] ^ local_38[local_10 + -1];
      }
      *(byte *)(local_38 + local_18 / 2 + -1) =
           (byte)local_38[local_18 / 2 + -1] ^ (&_S)[(byte)local_38[local_18 / 2 + -2]];
      pbVar1 = (byte *)((int)local_38 + (local_18 / 2) * 4 + -3);
      *pbVar1 = *pbVar1 ^ (&_S)[*(byte *)((int)local_38 + (local_18 / 2) * 4 + -7)];
      pbVar1 = (byte *)((int)local_38 + (local_18 / 2) * 4 + -2);
      *pbVar1 = *pbVar1 ^ (&_S)[*(byte *)((int)local_38 + (local_18 / 2) * 4 + -6)];
      pbVar1 = (byte *)((int)local_38 + (local_18 / 2) * 4 + -1);
      *pbVar1 = *pbVar1 ^ (&_S)[*(byte *)((int)local_38 + (local_18 / 2) * 4 + -5)];
      for (local_10 = local_18 / 2 + 1; local_10 < local_18; local_10 = local_10 + 1) {
        local_38[local_10 + -1] = local_38[local_10 + -2] ^ local_38[local_10 + -1];
      }
    }
    else {
      for (local_10 = 1; local_10 < local_18; local_10 = local_10 + 1) {
        local_38[local_10 + -1] = local_38[local_10 + -2] ^ local_38[local_10 + -1];
      }
    }
    local_10 = 0;
    while ((local_10 < local_18 && (local_40 <= *(uint *)(param_1 + 0x1c)))) {
      for (; (local_10 < local_18 && (local_44 < 4)); local_44 = local_44 + 1) {
        *(uint *)(param_1 + local_40 * 0x10 + local_44 * 4 + 0x20) = local_38[local_10 + -1];
        local_10 = local_10 + 1;
      }
      if (local_44 == 4) {
        local_40 = local_40 + 1;
        local_44 = 0;
      }
    }
  }
  return;
}

