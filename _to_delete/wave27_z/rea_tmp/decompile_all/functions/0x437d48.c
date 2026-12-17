// rea decompile_all
// name: Rijndael::padEncrypt
// address: 0x437d48
// body: available
// range: 0x437d48-0x437fb6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* Rijndael::padEncrypt(unsigned char const*, int, unsigned char*) */

int __thiscall Rijndael::padEncrypt(Rijndael *this,uchar *param_1,int param_2,uchar *param_3)

{
  Rijndael *extraout_ECX;
  Rijndael *this_00;
  Rijndael *extraout_ECX_00;
  uint *in_stack_00000010;
  uchar *local_38;
  int local_34;
  uint *local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  undefined1 auStack_1c [4];
  int local_18;
  int local_14;
  int local_10;
  
  if (*(int *)param_1 == 0) {
    if (*(int *)(param_1 + 8) == 0) {
      if ((param_2 == 0) || ((int)param_3 < 1)) {
        local_34 = 0;
      }
      else {
        local_38 = param_3;
        if ((int)param_3 < 0) {
          local_38 = param_3 + 0xf;
        }
        local_14 = (int)local_38 >> 4;
        local_10 = local_14;
        if (*(int *)(param_1 + 4) == 0) {
          for (; 0 < local_10; local_10 = local_10 + -1) {
            encrypt(this,param_1,(uchar *)param_2);
            param_2 = param_2 + 0x10;
            this = extraout_ECX;
          }
          local_18 = 0x10 - (int)(param_3 + local_14 * -0x10);
          memcpy(&local_2c,param_2,0x10 - local_18);
          memset(auStack_1c + -local_18,local_18,local_18);
          encrypt(this_00,param_1,(uchar *)&local_2c);
        }
        else {
          if (*(int *)(param_1 + 4) != 1) {
            return -1;
          }
          local_30 = (uint *)(param_1 + 0xc);
          for (; 0 < local_10; local_10 = local_10 + -1) {
            local_2c = *local_30 ^ *(uint *)param_2;
            local_28 = local_30[1] ^ *(uint *)(param_2 + 4);
            local_24 = local_30[2] ^ *(uint *)(param_2 + 8);
            local_20 = local_30[3] ^ *(uint *)(param_2 + 0xc);
            encrypt(this,param_1,(uchar *)&local_2c);
            local_30 = in_stack_00000010;
            param_2 = param_2 + 0x10;
            in_stack_00000010 = in_stack_00000010 + 4;
            this = extraout_ECX_00;
          }
          local_18 = 0x10 - (int)(param_3 + local_14 * -0x10);
          for (local_10 = 0; local_10 < 0x10 - local_18; local_10 = local_10 + 1) {
            this = (Rijndael *)(auStack_1c + local_10 + -0x10);
            *this = (Rijndael)(*(byte *)(local_10 + (int)local_30) ^ *(byte *)(param_2 + local_10));
          }
          for (local_10 = 0x10 - local_18; local_10 < 0x10; local_10 = local_10 + 1) {
            this = (Rijndael *)(auStack_1c + local_10 + -0x10);
            *this = (Rijndael)(*(byte *)(local_10 + (int)local_30) ^ (byte)local_18);
          }
          encrypt(this,param_1,(uchar *)&local_2c);
        }
        local_34 = local_14 * 0x10 + 0x10;
      }
    }
    else {
      local_34 = -5;
    }
  }
  else {
    local_34 = -5;
  }
  return local_34;
}

