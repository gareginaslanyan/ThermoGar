// rea decompile_all
// name: Rijndael::blockEncrypt
// address: 0x437954
// body: available
// range: 0x437954-0x437d47 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* Rijndael::blockEncrypt(unsigned char const*, int, unsigned char*) */

int __thiscall Rijndael::blockEncrypt(Rijndael *this,uchar *param_1,int param_2,uchar *param_3)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  byte bVar9;
  byte bVar10;
  Rijndael *extraout_ECX;
  Rijndael *extraout_ECX_00;
  Rijndael *this_00;
  Rijndael *extraout_ECX_01;
  uint *in_stack_00000010;
  uint local_50;
  uint local_48;
  uchar *local_44;
  int local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  int local_18;
  uint local_14;
  int local_10;
  
  if (*(int *)param_1 != 0) {
    return -5;
  }
  if (*(int *)(param_1 + 8) != 0) {
    return -6;
  }
  if ((param_2 == 0) || ((int)param_3 < 1)) {
    return 0;
  }
  local_44 = param_3;
  if ((int)param_3 < 0) {
    local_44 = param_3 + 0x7f;
  }
  local_18 = (int)local_44 >> 7;
  iVar1 = *(int *)(param_1 + 4);
  if (iVar1 == 1) {
    local_2c = *(uint *)param_2 ^ *(uint *)(param_1 + 0xc);
    local_28 = *(uint *)(param_2 + 4) ^ *(uint *)(param_1 + 0x10);
    local_24 = *(uint *)(param_2 + 8) ^ *(uint *)(param_1 + 0x14);
    local_20 = *(uint *)(param_2 + 0xc) ^ *(uint *)(param_1 + 0x18);
    encrypt(this,param_1,(uchar *)&local_2c);
    this_00 = extraout_ECX_00;
    iVar1 = param_2;
    local_10 = local_18;
    while( true ) {
      local_10 = local_10 + -1;
      param_2 = iVar1 + 0x10;
      if (local_10 < 1) break;
      local_2c = *(uint *)param_2 ^ *in_stack_00000010;
      local_28 = *(uint *)(iVar1 + 0x14) ^ in_stack_00000010[1];
      local_24 = *(uint *)(iVar1 + 0x18) ^ in_stack_00000010[2];
      local_20 = *(uint *)(iVar1 + 0x1c) ^ in_stack_00000010[3];
      in_stack_00000010 = in_stack_00000010 + 4;
      encrypt(this_00,param_1,(uchar *)&local_2c);
      this_00 = extraout_ECX_01;
      iVar1 = param_2;
    }
LAB_00437d35:
    local_40 = local_18 << 7;
  }
  else {
    local_10 = local_18;
    if (iVar1 < 2) {
      if (iVar1 == 0) {
        for (; 0 < local_10; local_10 = local_10 + -1) {
          encrypt(this,param_1,(uchar *)param_2);
          param_2 = param_2 + 0x10;
          this = extraout_ECX;
        }
        goto LAB_00437d35;
      }
    }
    else if (iVar1 == 2) {
      local_3c = *(uint *)(param_1 + 0xc);
      local_38 = *(undefined4 *)(param_1 + 0x10);
      local_34 = *(undefined4 *)(param_1 + 0x14);
      local_30 = *(undefined4 *)(param_1 + 0x18);
      for (; 0 < local_10; local_10 = local_10 + -1) {
        local_14 = 0;
        while( true ) {
          uVar8 = local_30;
          uVar7 = local_34;
          uVar6 = local_38;
          uVar5 = local_3c;
          if (0x7f < (int)local_14) break;
          local_2c = local_3c;
          local_28 = local_38;
          local_24 = local_34;
          local_20 = local_30;
          encrypt(this,param_1,(uchar *)&local_2c);
          local_48 = local_14;
          if ((int)local_14 < 0) {
            local_48 = local_14 + 7;
          }
          *(byte *)(((int)local_48 >> 3) + (int)in_stack_00000010) =
               (byte)((int)(local_2c & 0x80) >> ((byte)local_14 & 7)) ^
               *(byte *)(((int)local_48 >> 3) + (int)in_stack_00000010);
          bVar2 = (char)local_3c * '\x02';
          bVar9 = local_3c._1_1_ >> 7;
          bVar3 = local_3c._1_1_ * '\x02';
          bVar10 = local_3c._2_1_ >> 7;
          bVar4 = local_3c._2_1_ * '\x02';
          local_3c._3_1_ = SUB41(uVar5,3);
          local_3c = CONCAT13((byte)local_38 >> 7 | local_3c._3_1_ * '\x02',
                              CONCAT12(local_3c._3_1_ >> 7 | bVar4,
                                       CONCAT11(bVar10 | bVar3,bVar9 | bVar2)));
          bVar2 = (byte)local_38 * '\x02';
          bVar9 = local_38._1_1_ >> 7;
          bVar3 = local_38._1_1_ * '\x02';
          bVar10 = local_38._2_1_ >> 7;
          bVar4 = local_38._2_1_ * '\x02';
          local_38._3_1_ = SUB41(uVar6,3);
          local_38 = CONCAT13((byte)local_34 >> 7 | local_38._3_1_ * '\x02',
                              CONCAT12(local_38._3_1_ >> 7 | bVar4,
                                       CONCAT11(bVar10 | bVar3,bVar9 | bVar2)));
          bVar2 = (byte)local_34 * '\x02';
          bVar9 = local_34._1_1_ >> 7;
          bVar3 = local_34._1_1_ * '\x02';
          bVar10 = local_34._2_1_ >> 7;
          bVar4 = local_34._2_1_ * '\x02';
          local_34._3_1_ = SUB41(uVar7,3);
          local_34 = CONCAT13((byte)local_30 >> 7 | local_34._3_1_ * '\x02',
                              CONCAT12(local_34._3_1_ >> 7 | bVar4,
                                       CONCAT11(bVar10 | bVar3,bVar9 | bVar2)));
          bVar2 = (byte)local_30 * '\x02';
          bVar9 = local_30._1_1_ >> 7;
          bVar3 = local_30._1_1_ * '\x02';
          bVar10 = local_30._2_1_ >> 7;
          bVar4 = local_30._2_1_ * '\x02';
          local_30._3_1_ = SUB41(uVar8,3);
          local_50 = local_14;
          if ((int)local_14 < 0) {
            local_50 = local_14 + 7;
          }
          this = (Rijndael *)(~local_14 & 7);
          local_30 = CONCAT13((byte)((int)(uint)*(byte *)(((int)local_50 >> 3) +
                                                         (int)in_stack_00000010) >> (sbyte)this) & 1
                              | local_30._3_1_ * '\x02',
                              CONCAT12(local_30._3_1_ >> 7 | bVar4,
                                       CONCAT11(bVar10 | bVar3,bVar9 | bVar2)));
          local_14 = local_14 + 1;
        }
      }
      goto LAB_00437d35;
    }
    local_40 = -1;
  }
  return local_40;
}

