// rea decompile_all
// name: Rijndael::padDecrypt
// address: 0x4383a8
// body: available
// range: 0x4383a8-0x43866e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* Rijndael::padDecrypt(unsigned char const*, int, unsigned char*) */

int __thiscall Rijndael::padDecrypt(Rijndael *this,uchar *param_1,int param_2,uchar *param_3)

{
  Rijndael *extraout_ECX;
  Rijndael *extraout_ECX_00;
  Rijndael *this_00;
  Rijndael *extraout_ECX_01;
  int in_stack_00000010;
  uchar *local_44;
  int local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  undefined4 local_2c;
  uint local_28;
  uint local_24;
  undefined4 local_20;
  uint local_18;
  int local_14;
  int local_10;
  
  if (*(int *)param_1 == 0) {
    if (*(int *)(param_1 + 8) == 1) {
      if ((param_2 == 0) || ((int)param_3 < 1)) {
        local_40 = 0;
      }
      else if (((uint)param_3 & 0xf) == 0) {
        local_44 = param_3;
        if ((int)param_3 < 0) {
          local_44 = param_3 + 0xf;
        }
        local_14 = (int)local_44 >> 4;
        if (*(int *)(param_1 + 4) == 0) {
          local_10 = local_14;
          while( true ) {
            local_10 = local_10 + -1;
            if (local_10 < 1) break;
            decrypt(this,param_1,(uchar *)param_2);
            param_2 = param_2 + 0x10;
            in_stack_00000010 = in_stack_00000010 + 0x10;
            this = extraout_ECX;
          }
          decrypt(this,param_1,(uchar *)param_2);
          local_18 = (uint)local_20._3_1_;
          if (0xf < local_18) {
            return -7;
          }
          for (local_10 = 0x10 - local_18; local_10 < 0x10; local_10 = local_10 + 1) {
            if (*(byte *)((int)&local_2c + local_10) != local_18) {
              return -7;
            }
          }
          memcpy(in_stack_00000010,&local_2c,0x10 - local_18);
        }
        else {
          if (*(int *)(param_1 + 4) != 1) {
            return -1;
          }
          memcpy(&local_3c,param_1 + 0xc,0x10);
          this_00 = extraout_ECX_00;
          local_10 = local_14;
          while (local_10 = local_10 + -1, 0 < local_10) {
            decrypt(this_00,param_1,(uchar *)param_2);
            local_2c = local_2c ^ local_3c;
            local_28 = local_28 ^ local_38;
            local_24 = local_24 ^ local_34;
            local_20 = local_20 ^ local_30;
            memcpy(&local_3c,param_2,0x10);
            memcpy(in_stack_00000010,&local_2c,0x10);
            param_2 = param_2 + 0x10;
            in_stack_00000010 = in_stack_00000010 + 0x10;
            this_00 = extraout_ECX_01;
          }
          decrypt(this_00,param_1,(uchar *)param_2);
          local_2c = local_2c ^ local_3c;
          local_28 = local_28 ^ local_38;
          local_24 = local_24 ^ local_34;
          local_20 = local_20 ^ local_30;
          local_18 = local_20 >> 0x18;
          if ((local_18 == 0) || (0x10 < local_18)) {
            return -7;
          }
          for (local_10 = 0x10 - local_18; local_10 < 0x10; local_10 = local_10 + 1) {
            if (*(byte *)((int)&local_2c + local_10) != local_18) {
              return -7;
            }
          }
          memcpy(in_stack_00000010,&local_2c,0x10 - local_18);
        }
        local_40 = local_14 * 0x10 - local_18;
      }
      else {
        local_40 = -7;
      }
    }
    else {
      local_40 = -6;
    }
  }
  else {
    local_40 = -5;
  }
  return local_40;
}

