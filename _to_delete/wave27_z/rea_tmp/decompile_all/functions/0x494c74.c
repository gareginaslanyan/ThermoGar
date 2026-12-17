// rea decompile_all
// name: std::istream::getline
// address: 0x494c74
// body: available
// range: 0x494c74-0x494e7e inclusive
// range: 0x494e84-0x494f21 inclusive
// range: 0x494f4f-0x494f92 inclusive
// range: 0x494fc3-0x494fdb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::istream::getline(char*, int, char) */

char * __thiscall std::istream::getline(istream *this,char *param_1,int param_2,char param_3)

{
  int *piVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  sentry *this_00;
  uint uVar5;
  int *piVar6;
  undefined3 in_stack_0000000d;
  byte in_stack_00000010;
  undefined1 auStackY_10c [128];
  uint local_74;
  int local_68;
  uint local_5c;
  int local_50;
  int local_4c;
  istream local_45 [5];
  undefined4 local_40;
  code *local_2c;
  undefined **local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_24 = auStack_18 + 8;
  local_1c = auStackY_10c + 0x80;
  local_2c = ___gxx_personality_sj0;
  local_28 = &PTR_DAT_004b9008;
  local_20 = &DAT_00494f22;
  __Unwind_SjLj_Register();
  param_1[4] = '\0';
  param_1[5] = '\0';
  param_1[6] = '\0';
  param_1[7] = '\0';
  local_5c = 0;
  local_40 = 0xffffffff;
  sentry::sentry(this_00,local_45,SUB41(param_1,0));
  if (local_45[0] == (istream)0x0) {
LAB_00494e0b:
    *(undefined1 *)param_2 = 0;
    iVar4 = *(int *)(param_1 + 4);
joined_r0x00494efa:
    if (iVar4 == 0) {
LAB_00494e38:
      local_5c = local_5c | 4;
    }
joined_r0x00494e41:
    if (local_5c == 0) {
      __Unwind_SjLj_Unregister();
      return param_1;
    }
    local_40 = 0xffffffff;
    ios::clear();
    __Unwind_SjLj_Unregister();
    return param_1;
  }
  piVar1 = *(int **)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 0x78);
  pbVar2 = (byte *)piVar1[2];
  if ((byte *)piVar1[3] <= pbVar2) {
    iVar4 = *piVar1;
    goto LAB_00494dd8;
  }
  do {
    local_74 = (uint)*pbVar2;
    while( true ) {
      iVar4 = *(int *)(param_1 + 4);
      while( true ) {
        if (((_param_3 <= iVar4 + 1) || (local_74 == 0xffffffff)) || (local_74 == in_stack_00000010)
           ) {
          if (local_74 == 0xffffffff) {
            local_5c = 2;
            *(undefined1 *)param_2 = 0;
            iVar4 = *(int *)(param_1 + 4);
            goto joined_r0x00494efa;
          }
          if (local_74 != in_stack_00000010) {
            local_5c = 4;
            *(undefined1 *)param_2 = 0;
            if (*(int *)(param_1 + 4) != 0) goto joined_r0x00494e41;
            goto LAB_00494e38;
          }
          *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
          if ((uint)piVar1[2] < (uint)piVar1[3]) {
            piVar1[2] = piVar1[2] + 1;
          }
          else {
            local_40 = 2;
            (**(code **)(*piVar1 + 0x28))();
          }
          goto LAB_00494e0b;
        }
        local_4c = piVar1[3] - piVar1[2];
        piVar6 = &local_50;
        local_50 = (_param_3 - *(int *)(param_1 + 4)) + -1;
        if (piVar1[3] - piVar1[2] <= local_50) {
          piVar6 = &local_4c;
        }
        local_68 = *piVar6;
        if (1 < local_68) break;
        *(char *)param_2 = (char)local_74;
        *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
        local_74 = 0xffffffff;
        pbVar2 = (byte *)piVar1[2];
        if (pbVar2 < (byte *)piVar1[3]) {
          uVar5 = (uint)*pbVar2;
          piVar1[2] = (int)(pbVar2 + 1);
        }
        else {
          local_40 = 2;
          uVar5 = (**(code **)(*piVar1 + 0x28))();
        }
        if (uVar5 != 0xffffffff) {
          if ((byte *)piVar1[2] < (byte *)piVar1[3]) {
            local_74 = (uint)*(byte *)piVar1[2];
          }
          else {
            local_40 = 2;
            local_74 = (**(code **)(*piVar1 + 0x24))();
          }
        }
        iVar4 = *(int *)(param_1 + 4);
        param_2 = (int)(param_2 + 1);
      }
      iVar4 = piVar1[2];
      iVar3 = memchr();
      if (iVar3 != 0) {
        local_68 = iVar3 - iVar4;
      }
      memcpy();
      param_2 = param_2 + local_68;
      piVar1[2] = piVar1[2] + local_68;
      *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + local_68;
      pbVar2 = (byte *)piVar1[2];
      if (pbVar2 < (byte *)piVar1[3]) break;
      iVar4 = *piVar1;
LAB_00494dd8:
      local_40 = 2;
      local_74 = (**(code **)(iVar4 + 0x24))();
    }
  } while( true );
}

