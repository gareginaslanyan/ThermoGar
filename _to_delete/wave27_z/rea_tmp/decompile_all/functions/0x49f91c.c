// rea decompile_all
// name: std::filebuf::xsgetn
// address: 0x49f91c
// body: available
// range: 0x49f91c-0x49fb17 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::xsgetn(char*, int) */

int __thiscall std::filebuf::xsgetn(filebuf *this,char *param_1,int param_2)

{
  byte bVar1;
  int *piVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  char cVar5;
  int iVar6;
  streambuf *extraout_ECX;
  __basic_file<char> *this_00;
  __basic_file<char> *extraout_ECX_00;
  __basic_file<char> *extraout_ECX_01;
  streambuf *extraout_ECX_02;
  int in_stack_0000000c;
  int local_14;
  
  local_14 = 0;
  cVar5 = param_1[0x54];
  if (cVar5 != '\0') {
    if ((0 < in_stack_0000000c) && (*(undefined1 **)(param_1 + 8) == *(undefined1 **)(param_1 + 4)))
    {
      in_stack_0000000c = in_stack_0000000c + -1;
      *(undefined1 *)param_2 = **(undefined1 **)(param_1 + 8);
      *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
      cVar5 = param_1[0x54];
      local_14 = 1;
      param_2 = param_2 + 1;
    }
    if (cVar5 != '\0') {
      param_1[0x54] = '\0';
      this = *(filebuf **)(param_1 + 0x50);
      *(filebuf **)(param_1 + 0xc) = this;
      iVar6 = (uint)(*(int *)(param_1 + 8) != *(int *)(param_1 + 4)) + *(int *)(param_1 + 0x4c);
      *(int *)(param_1 + 0x4c) = iVar6;
      *(int *)(param_1 + 8) = iVar6;
      *(undefined4 *)(param_1 + 4) = *(undefined4 *)(param_1 + 0x40);
    }
  }
  bVar1 = param_1[0x30];
  iVar6 = 1;
  if (1 < *(uint *)(param_1 + 0x44)) {
    iVar6 = *(uint *)(param_1 + 0x44) - 1;
  }
  if (iVar6 < in_stack_0000000c) {
    piVar2 = *(int **)(param_1 + 0x58);
    if (piVar2 == (int *)0x0) {
      __throw_bad_cast();
    }
    cVar5 = (**(code **)(*piVar2 + 0x18))(piVar2);
    this = (filebuf *)extraout_ECX;
    if (((cVar5 != '\0') && ((bVar1 & 8) != 0)) && (param_1[0x4a] == '\0')) {
      puVar3 = *(undefined1 **)(param_1 + 8);
      iVar6 = *(int *)(param_1 + 0xc) - (int)puVar3;
      this_00 = (__basic_file<char> *)extraout_ECX;
      if (iVar6 != 0) {
        if (iVar6 == 1) {
          *(undefined1 *)param_2 = *puVar3;
        }
        else {
          memcpy(param_2,puVar3,iVar6);
          this_00 = (__basic_file<char> *)extraout_ECX_02;
        }
        param_2 = param_2 + iVar6;
        in_stack_0000000c = in_stack_0000000c - iVar6;
        *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + iVar6;
        local_14 = local_14 + iVar6;
      }
      do {
        iVar6 = __basic_file<char>::xsgetn(this_00,param_1 + 0x28,param_2);
        if (iVar6 == -1) {
          __throw_ios_failure("basic_filebuf::xsgetn error reading the file");
          this_00 = extraout_ECX_01;
        }
        else {
          this_00 = extraout_ECX_00;
          if (iVar6 == 0) {
            if (in_stack_0000000c != 0) {
              param_1[0x14] = '\0';
              param_1[0x15] = '\0';
              param_1[0x16] = '\0';
              param_1[0x17] = '\0';
              uVar4 = *(undefined4 *)(param_1 + 0x40);
              param_1[0x10] = '\0';
              param_1[0x11] = '\0';
              param_1[0x12] = '\0';
              param_1[0x13] = '\0';
              param_1[0x18] = '\0';
              param_1[0x19] = '\0';
              param_1[0x1a] = '\0';
              param_1[0x1b] = '\0';
              *(undefined4 *)(param_1 + 4) = uVar4;
              *(undefined4 *)(param_1 + 8) = uVar4;
              *(undefined4 *)(param_1 + 0xc) = uVar4;
              param_1[0x49] = '\0';
              return local_14;
            }
LAB_0049fa77:
            iVar6 = *(int *)(param_1 + 0x40);
            *(int *)(param_1 + 4) = iVar6;
            *(int *)(param_1 + 8) = iVar6;
            *(int *)(param_1 + 0xc) = iVar6;
            if (((param_1[0x30] & 0x10U) == 0) || (*(uint *)(param_1 + 0x44) < 2)) {
              param_1[0x14] = '\0';
              param_1[0x15] = '\0';
              param_1[0x16] = '\0';
              param_1[0x17] = '\0';
              param_1[0x10] = '\0';
              param_1[0x11] = '\0';
              param_1[0x12] = '\0';
              param_1[0x13] = '\0';
              param_1[0x18] = '\0';
              param_1[0x19] = '\0';
              param_1[0x1a] = '\0';
              param_1[0x1b] = '\0';
              param_1[0x49] = '\x01';
              return local_14;
            }
            *(int *)(param_1 + 0x14) = iVar6;
            *(int *)(param_1 + 0x10) = iVar6;
            *(uint *)(param_1 + 0x18) = iVar6 + -1 + *(uint *)(param_1 + 0x44);
            param_1[0x49] = '\x01';
            return local_14;
          }
        }
        local_14 = local_14 + iVar6;
        in_stack_0000000c = in_stack_0000000c - iVar6;
        if (in_stack_0000000c == 0) goto LAB_0049fa77;
        param_2 = param_2 + iVar6;
      } while( true );
    }
  }
  iVar6 = streambuf::xsgetn((streambuf *)this,param_1,param_2);
  return local_14 + iVar6;
}

