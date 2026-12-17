// rea decompile_all
// name: std::filebuf::underflow
// address: 0x4a048c
// body: available
// range: 0x4a048c-0x4a08bf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::underflow() */

uint __thiscall std::filebuf::underflow(filebuf *this)

{
  int *piVar1;
  undefined4 uVar2;
  bool bVar3;
  char cVar4;
  byte *pbVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  void *pvVar9;
  __basic_file<char> *this_00;
  __basic_file<char> *this_01;
  __basic_file<char> *extraout_ECX;
  uint *puVar10;
  int in_stack_00000004;
  uint local_2c;
  int local_28;
  uint local_1c;
  uint local_18;
  int local_14;
  
  if ((*(byte *)(in_stack_00000004 + 0x30) & 8) == 0) {
    return 0xffffffff;
  }
  if (*(char *)(in_stack_00000004 + 0x4a) != '\0') {
    return 0xffffffff;
  }
  if (*(char *)(in_stack_00000004 + 0x54) == '\0') {
    pbVar5 = *(byte **)(in_stack_00000004 + 8);
    if (pbVar5 < *(byte **)(in_stack_00000004 + 0xc)) {
LAB_004a04dc:
      return (uint)*pbVar5;
    }
  }
  else {
    *(undefined1 *)(in_stack_00000004 + 0x54) = 0;
    *(byte **)(in_stack_00000004 + 0xc) = *(byte **)(in_stack_00000004 + 0x50);
    pbVar5 = (byte *)((uint)(*(int *)(in_stack_00000004 + 8) != *(int *)(in_stack_00000004 + 4)) +
                     *(int *)(in_stack_00000004 + 0x4c));
    *(byte **)(in_stack_00000004 + 0x4c) = pbVar5;
    *(byte **)(in_stack_00000004 + 8) = pbVar5;
    *(undefined4 *)(in_stack_00000004 + 4) = *(undefined4 *)(in_stack_00000004 + 0x40);
    if (pbVar5 < *(byte **)(in_stack_00000004 + 0x50)) goto LAB_004a04dc;
  }
  local_1c = 1;
  if (1 < *(uint *)(in_stack_00000004 + 0x44)) {
    local_1c = *(uint *)(in_stack_00000004 + 0x44) - 1;
  }
  piVar1 = *(int **)(in_stack_00000004 + 0x58);
  bVar3 = false;
  local_28 = 0;
  if (piVar1 == (int *)0x0) {
    __throw_bad_cast();
  }
  cVar4 = (**(code **)(*piVar1 + 0x18))(piVar1);
  if (cVar4 == '\0') {
    iVar7 = (**(code **)(**(int **)(in_stack_00000004 + 0x58) + 0x14))
                      (*(int **)(in_stack_00000004 + 0x58));
    if (iVar7 < 1) {
      iVar7 = (**(code **)(**(int **)(in_stack_00000004 + 0x58) + 0x20))
                        (*(int **)(in_stack_00000004 + 0x58));
      uVar6 = iVar7 + -1 + local_1c;
      local_2c = local_1c;
    }
    else {
      uVar6 = iVar7 * local_1c;
      local_2c = uVar6;
    }
    uVar8 = 0;
    iVar7 = *(int *)(in_stack_00000004 + 0x68) - *(int *)(in_stack_00000004 + 100);
    if (iVar7 < (int)local_2c) {
      uVar8 = local_2c - iVar7;
    }
    local_2c = uVar8;
    if ((*(char *)(in_stack_00000004 + 0x49) != '\0') &&
       (*(int *)(in_stack_00000004 + 0xc) == *(int *)(in_stack_00000004 + 4))) {
      local_2c = uVar8 & -(uint)(iVar7 == 0);
    }
    if (*(int *)(in_stack_00000004 + 0x60) < (int)uVar6) {
      pvVar9 = operator_new__(uVar6);
      if (iVar7 != 0) {
        memcpy(pvVar9,*(undefined4 *)(in_stack_00000004 + 100),iVar7);
      }
      if (*(void **)(in_stack_00000004 + 0x5c) != (void *)0x0) {
        operator_delete__(*(void **)(in_stack_00000004 + 0x5c));
      }
      *(uint *)(in_stack_00000004 + 0x60) = uVar6;
      *(void **)(in_stack_00000004 + 0x5c) = pvVar9;
    }
    else {
      if (iVar7 != 0) {
        memmove(*(undefined4 *)(in_stack_00000004 + 0x5c),*(int *)(in_stack_00000004 + 100),iVar7);
      }
      pvVar9 = *(void **)(in_stack_00000004 + 0x5c);
    }
    *(void **)(in_stack_00000004 + 100) = pvVar9;
    iVar7 = (int)pvVar9 + iVar7;
    *(int *)(in_stack_00000004 + 0x68) = iVar7;
    *(undefined4 *)(in_stack_00000004 + 0x3c) = *(undefined4 *)(in_stack_00000004 + 0x38);
    if ((int)local_2c < 1) goto LAB_004a0688;
    this_01 = *(__basic_file<char> **)(in_stack_00000004 + 0x5c);
    if (*(int *)(in_stack_00000004 + 0x60) < (int)((iVar7 - (int)this_01) + local_2c))
    goto LAB_004a071f;
    while( true ) {
      iVar7 = __basic_file<char>::xsgetn(this_01,(char *)(in_stack_00000004 + 0x28),iVar7);
      if (iVar7 == 0) {
        bVar3 = true;
      }
      else if (iVar7 == -1) goto LAB_004a07c2;
      iVar7 = *(int *)(in_stack_00000004 + 0x68) + iVar7;
      *(int *)(in_stack_00000004 + 0x68) = iVar7;
LAB_004a0688:
      local_28 = (**(code **)(**(int **)(in_stack_00000004 + 0x58) + 0x10))
                           (*(undefined4 *)(in_stack_00000004 + 0x58),in_stack_00000004 + 0x38,
                            *(undefined4 *)(in_stack_00000004 + 100),iVar7,in_stack_00000004 + 100,
                            *(int *)(in_stack_00000004 + 4),
                            *(int *)(in_stack_00000004 + 4) + local_1c,&local_14);
      if (local_28 == 3) {
        puVar10 = &local_1c;
        local_18 = *(int *)(in_stack_00000004 + 0x68) - *(int *)(in_stack_00000004 + 0x5c);
        if (local_18 <= local_1c) {
          puVar10 = &local_18;
        }
        uVar6 = *puVar10;
        memcpy(*(undefined4 *)(in_stack_00000004 + 4),*(int *)(in_stack_00000004 + 0x5c),uVar6);
        *(uint *)(in_stack_00000004 + 100) = *(int *)(in_stack_00000004 + 0x5c) + uVar6;
      }
      else {
        uVar6 = local_14 - *(int *)(in_stack_00000004 + 4);
        if (local_28 == 2) goto LAB_004a0575;
      }
      if (uVar6 != 0) goto LAB_004a0575;
      if (bVar3) break;
      iVar7 = *(int *)(in_stack_00000004 + 0x68);
      this_01 = *(__basic_file<char> **)(in_stack_00000004 + 0x5c);
      if (*(int *)(in_stack_00000004 + 0x60) < (iVar7 - (int)this_01) + 1) {
LAB_004a071f:
        __throw_ios_failure("basic_filebuf::underflow codecvt::max_length() is not valid");
        iVar7 = *(int *)(in_stack_00000004 + 0x68);
        this_01 = extraout_ECX;
      }
    }
  }
  else {
    uVar6 = __basic_file<char>::xsgetn
                      (this_00,(char *)(in_stack_00000004 + 0x28),*(int *)(in_stack_00000004 + 4));
    if (uVar6 != 0) {
LAB_004a0575:
      if (0 < (int)uVar6) {
        if ((*(uint *)(in_stack_00000004 + 0x30) & 8) == 0) {
          pbVar5 = *(byte **)(in_stack_00000004 + 0x40);
          *(byte **)(in_stack_00000004 + 4) = pbVar5;
          *(byte **)(in_stack_00000004 + 8) = pbVar5;
          *(byte **)(in_stack_00000004 + 0xc) = pbVar5;
        }
        else {
          pbVar5 = *(byte **)(in_stack_00000004 + 0x40);
          *(byte **)(in_stack_00000004 + 4) = pbVar5;
          *(byte **)(in_stack_00000004 + 8) = pbVar5;
          *(byte **)(in_stack_00000004 + 0xc) = pbVar5 + uVar6;
        }
        if ((((*(uint *)(in_stack_00000004 + 0x30) & 0x10) == 0) || (uVar6 != 0)) ||
           (*(uint *)(in_stack_00000004 + 0x44) < 2)) {
          *(undefined4 *)(in_stack_00000004 + 0x14) = 0;
          *(undefined4 *)(in_stack_00000004 + 0x10) = 0;
          *(undefined4 *)(in_stack_00000004 + 0x18) = 0;
        }
        else {
          *(byte **)(in_stack_00000004 + 0x14) = pbVar5;
          *(byte **)(in_stack_00000004 + 0x10) = pbVar5;
          *(byte **)(in_stack_00000004 + 0x18) = pbVar5 + (*(uint *)(in_stack_00000004 + 0x44) - 1);
        }
        *(undefined1 *)(in_stack_00000004 + 0x49) = 1;
        return (uint)*pbVar5;
      }
      if (!bVar3) {
LAB_004a07c2:
        if (local_28 == 2) {
          __throw_ios_failure("basic_filebuf::underflow invalid byte sequence in file");
          return 0xffffffff;
        }
        __throw_ios_failure("basic_filebuf::underflow error reading the file");
        return 0xffffffff;
      }
    }
  }
  *(undefined4 *)(in_stack_00000004 + 0x14) = 0;
  uVar2 = *(undefined4 *)(in_stack_00000004 + 0x40);
  *(undefined4 *)(in_stack_00000004 + 0x10) = 0;
  *(undefined4 *)(in_stack_00000004 + 0x18) = 0;
  *(undefined4 *)(in_stack_00000004 + 4) = uVar2;
  *(undefined4 *)(in_stack_00000004 + 8) = uVar2;
  *(undefined4 *)(in_stack_00000004 + 0xc) = uVar2;
  *(undefined1 *)(in_stack_00000004 + 0x49) = 0;
  if (local_28 == 1) {
    __throw_ios_failure("basic_filebuf::underflow incomplete character in file");
  }
  return 0xffffffff;
}

