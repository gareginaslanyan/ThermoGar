// rea decompile_all
// name: std::ios::copyfmt
// address: 0x4af330
// body: available
// range: 0x4af330-0x4af4ad inclusive
// range: 0x4af4b0-0x4af52a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ios::copyfmt(std::ios const&) */

ios * __thiscall std::ios::copyfmt(ios *this,ios *param_1)

{
  int iVar1;
  undefined4 uVar2;
  ios iVar3;
  ios_base *extraout_ECX;
  ios_base *this_00;
  locale *this_01;
  locale *this_02;
  locale *this_03;
  ios *this_04;
  int iVar4;
  ios_base *extraout_ECX_00;
  locale *extraout_ECX_01;
  ios *extraout_ECX_02;
  ios *extraout_ECX_03;
  ios *piVar5;
  ios *in_stack_00000008;
  ios *local_38;
  ios *local_34;
  locale local_2c [28];
  
  if (param_1 != in_stack_00000008) {
    if (*(int *)(in_stack_00000008 + 100) < 9) {
      local_34 = param_1 + 0x24;
    }
    else {
      local_34 = operator_new__(*(int *)(in_stack_00000008 + 100) << 3);
      iVar4 = *(int *)(in_stack_00000008 + 100);
      piVar5 = local_34;
      while (iVar4 = iVar4 + -1, iVar4 != -1) {
        *(undefined4 *)piVar5 = 0;
        *(undefined4 *)(piVar5 + 4) = 0;
        piVar5 = piVar5 + 8;
      }
    }
    local_38 = param_1 + 0x24;
    iVar4 = *(int *)(in_stack_00000008 + 0x18);
    if (iVar4 != 0) {
      __gnu_cxx::__atomic_add((int *)(iVar4 + 0xc),1);
    }
    ios_base::_M_call_callbacks();
    piVar5 = *(ios **)(param_1 + 0x68);
    this_00 = extraout_ECX;
    if (piVar5 != local_38) {
      if (piVar5 != (ios *)0x0) {
        operator_delete__(piVar5);
        this_00 = extraout_ECX_00;
      }
      *(undefined4 *)(param_1 + 0x68) = 0;
    }
    ios_base::_M_dispose_callbacks(this_00);
    *(int *)(param_1 + 0x18) = iVar4;
    this_01 = (locale *)0x0;
    iVar4 = *(int *)(in_stack_00000008 + 100);
    if (0 < iVar4) {
      iVar1 = *(int *)(in_stack_00000008 + 0x68);
      do {
        uVar2 = *(undefined4 *)(iVar1 + 4 + (int)this_01 * 8);
        *(undefined4 *)(local_34 + (int)this_01 * 8) = *(undefined4 *)(iVar1 + (int)this_01 * 8);
        *(undefined4 *)(local_34 + (int)this_01 * 8 + 4) = uVar2;
        this_01 = this_01 + 1;
      } while ((int)this_01 < iVar4);
    }
    piVar5 = *(ios **)(param_1 + 0x68);
    if ((piVar5 != local_38) && (piVar5 != (ios *)0x0)) {
      operator_delete__(piVar5);
      iVar4 = *(int *)(in_stack_00000008 + 100);
      this_01 = (locale *)extraout_ECX_03;
    }
    *(int *)(param_1 + 100) = iVar4;
    iVar3 = in_stack_00000008[0x75];
    uVar2 = *(undefined4 *)(in_stack_00000008 + 0xc);
    *(ios **)(param_1 + 0x68) = local_34;
    *(undefined4 *)(param_1 + 0xc) = uVar2;
    *(undefined4 *)(param_1 + 8) = *(undefined4 *)(in_stack_00000008 + 8);
    *(undefined4 *)(param_1 + 4) = *(undefined4 *)(in_stack_00000008 + 4);
    *(undefined4 *)(param_1 + 0x70) = *(undefined4 *)(in_stack_00000008 + 0x70);
    if (iVar3 == (ios)0x0) {
      iVar3 = (ios)widen((ios *)this_01,(char)in_stack_00000008);
      in_stack_00000008[0x74] = iVar3;
      in_stack_00000008[0x75] = (ios)0x1;
      this_01 = (locale *)extraout_ECX_02;
    }
    else {
      iVar3 = in_stack_00000008[0x74];
    }
    if (param_1[0x75] == (ios)0x0) {
      widen((ios *)this_01,(char)param_1);
      param_1[0x75] = (ios)0x1;
      this_01 = extraout_ECX_01;
    }
    param_1[0x74] = iVar3;
    locale::locale(this_01,local_2c);
    locale::operator=(this_02,(locale *)(param_1 + 0x6c));
    locale::~locale(this_03);
    _M_cache_locale(this_04,(locale *)param_1);
    ios_base::_M_call_callbacks();
    *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(in_stack_00000008 + 0x10);
    clear();
  }
  return param_1;
}

