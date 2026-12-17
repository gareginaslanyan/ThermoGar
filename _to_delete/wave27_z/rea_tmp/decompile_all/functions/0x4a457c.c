// rea decompile_all
// name: std::__numpunct_cache<char>::_M_cache
// address: 0x4a457c
// body: available
// range: 0x4a457c-0x4a48c1 inclusive
// range: 0x4a490c-0x4a4955 inclusive
// range: 0x4a495c-0x4a4972 inclusive
// range: 0x4a498a-0x4a4996 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::__numpunct_cache<char>::_M_cache(std::locale const&) */

void __thiscall std::__numpunct_cache<char>::_M_cache(__numpunct_cache<char> *this,locale *param_1)

{
  int iVar1;
  int *piVar2;
  bool bVar3;
  locale lVar4;
  uint uVar5;
  void *pvVar6;
  void *pvVar7;
  ctype *pcVar8;
  locale *plVar9;
  id *this_00;
  string *this_01;
  string *this_02;
  string *this_03;
  string *extraout_ECX;
  string *this_04;
  string *this_05;
  string *this_06;
  string *this_07;
  string *this_08;
  string *this_09;
  ctype<char> *this_10;
  ctype<char> *this_11;
  string *this_12;
  string *this_13;
  string *extraout_ECX_00;
  locale *in_stack_00000008;
  undefined *puVar10;
  char *pcVar11;
  undefined4 uVar12;
  undefined1 auStack_a6 [41];
  locale local_7d;
  undefined1 local_60 [4];
  undefined4 local_5c;
  code *local_48;
  undefined *local_44;
  undefined1 *local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  char *local_2c [4];
  undefined1 local_1c [12];
  
  local_38 = auStack_a6 + -6;
  local_48 = ___gxx_personality_sj0;
  local_44 = &DAT_004b976b;
  local_40 = local_1c;
  local_3c = &LAB_004a48c2;
  __Unwind_SjLj_Register();
  param_1[100] = (locale)0x1;
  local_5c = 0xffffffff;
  uVar5 = locale::id::_M_id(this_00);
  iVar1 = *(int *)(*(int *)in_stack_00000008 + 4);
  if ((*(uint *)(*(int *)in_stack_00000008 + 8) <= uVar5) || (*(int *)(iVar1 + uVar5 * 4) == 0)) {
    local_5c = 0xffffffff;
    __throw_bad_cast();
  }
  piVar2 = *(int **)(iVar1 + uVar5 * 4);
  local_5c = 0xffffffff;
  (**(code **)(*piVar2 + 0x10))();
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(local_2c[0] + -0xc);
  std::string::~string(this_01);
  pvVar6 = operator_new__(*(uint *)(param_1 + 0xc));
  (**(code **)(*piVar2 + 0x10))(local_2c);
  local_5c = 4;
  std::string::copy(this_02,(char *)local_2c,(uint)pvVar6,*(uint *)(param_1 + 0xc));
  local_5c = 0xffffffff;
  std::string::~string(this_03);
  bVar3 = false;
  local_7d = (locale)0x0;
  *(void **)(param_1 + 8) = pvVar6;
  this_13 = extraout_ECX;
  if (*(int *)(param_1 + 0xc) != 0) {
    local_5c = 3;
    (**(code **)(*piVar2 + 0x10))(local_2c,piVar2);
    bVar3 = true;
    this_13 = this_12;
    if (-1 < *(int *)(local_2c[0] + -4)) {
      std::string::_M_leak_hard(this_12);
      this_13 = extraout_ECX_00;
    }
    if (*local_2c[0] != '\0') {
      local_7d = (locale)0x1;
    }
  }
  param_1[0x10] = local_7d;
  if (bVar3) {
    local_5c = 0xffffffff;
    std::string::~string(this_13);
  }
  local_5c = 0xffffffff;
  (**(code **)(*piVar2 + 0x14))(local_2c,piVar2);
  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(local_2c[0] + -0xc);
  std::string::~string(this_04);
  pvVar6 = operator_new__(*(uint *)(param_1 + 0x18));
  (**(code **)(*piVar2 + 0x14))(local_2c,piVar2);
  uVar12 = 0;
  uVar5 = *(uint *)(param_1 + 0x18);
  local_5c = 2;
  std::string::copy(this_05,(char *)local_2c,(uint)pvVar6,uVar5);
  local_5c = 0xffffffff;
  std::string::~string(this_06);
  *(void **)(param_1 + 0x14) = pvVar6;
  (**(code **)(*piVar2 + 0x18))(local_2c,piVar2,uVar5,uVar12);
  *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(local_2c[0] + -0xc);
  std::string::~string(this_07);
  pvVar7 = operator_new__(*(uint *)(param_1 + 0x20));
  (**(code **)(*piVar2 + 0x18))(local_2c,piVar2);
  uVar12 = 0;
  uVar5 = *(uint *)(param_1 + 0x20);
  local_5c = 1;
  pvVar6 = pvVar7;
  std::string::copy(this_08,(char *)local_2c,(uint)pvVar7,uVar5);
  local_5c = 0xffffffff;
  std::string::~string(this_09);
  *(void **)(param_1 + 0x1c) = pvVar7;
  lVar4 = (locale)(**(code **)(*piVar2 + 8))(piVar2,pvVar6,uVar5,uVar12);
  param_1[0x24] = lVar4;
  lVar4 = (locale)(**(code **)(*piVar2 + 0xc))(piVar2);
  param_1[0x25] = lVar4;
  pcVar8 = use_facet<std::ctype<char>>(in_stack_00000008);
  ctype<char>::widen(this_10,(char *)pcVar8,__num_base::_S_atoms_out,__num_base::_S_atoms_out + 0x24
                    );
  plVar9 = param_1 + 0x4a;
  pcVar11 = __num_base::_S_atoms_in + 0x1a;
  puVar10 = __num_base::_S_atoms_in;
  ctype<char>::widen(this_11,(char *)pcVar8,__num_base::_S_atoms_in,pcVar11);
  __Unwind_SjLj_Unregister(local_60,puVar10,pcVar11,plVar9);
  return;
}

